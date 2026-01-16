import time
from typing import Dict, Any
from langgraph_swarm import create_swarm, create_handoff_tool
from src.agent.knowledge_collector import create_knowledge_collector
from src.agent.conversational_agent import create_conversational_coach
from src.agent.fog_agent import FOGAnalysisAgent
from src.services.vector_store import PDFVectorStore
from src.tools.pdf_processor import PDFProcessor
from src.config.metrics import log_metrics

class LangGraphOrchestrator:
    def __init__(self, api_key: str):
        self.api_key = api_key
        self.vector_store = PDFVectorStore(persist_directory="src/data/vector_store")
        
        self.knowledge_collector = create_knowledge_collector(api_key)
        self.conversational_coach = create_conversational_coach(api_key)
        self.fog_agent = FOGAnalysisAgent(api_key)
        
        self.session_state = {
            "company_name": None,
            "knowledge_collection_complete": False,
            "current_phase": "initialization",
            "current_agent": "knowledge_collector",
            "coach_initialized": False
        }
        
        self._prepare_agents_for_swarm()
        self.swarm = self._create_swarm()

    def _prepare_agents_for_swarm(self):
        transfer_to_conversational_coach = create_handoff_tool(
            agent_name="conversational_coach",
            description="Transfer user to the conversational coach for business discussions, deal analysis, strategic guidance, and FOG analysis of conversations.",
        )
        
        transfer_to_knowledge_collector = create_handoff_tool(
            agent_name="knowledge_collector", 
            description="Transfer user back to knowledge collector to gather more company, industry, client, or deals data.",
        )
        
        if hasattr(self.knowledge_collector, 'react_agent'):
            self.knowledge_collector.react_agent.name = "knowledge_collector"
            existing_tools = getattr(self.knowledge_collector.react_agent, 'tools', [])
            self.knowledge_collector.react_agent.tools = existing_tools + [transfer_to_conversational_coach]
            
        if hasattr(self.conversational_coach, 'react_agent'):
            self.conversational_coach.react_agent.name = "conversational_coach"
            existing_tools = getattr(self.conversational_coach.react_agent, 'tools', [])
            self.conversational_coach.react_agent.tools = existing_tools + [transfer_to_knowledge_collector]

    def _create_swarm(self):
        return create_swarm(
            agents=[
                self.knowledge_collector.react_agent, 
                self.conversational_coach.react_agent  
            ],
            default_active_agent="knowledge_collector"
        ).compile()

    def initialize_system(self, pdf_directory: str = "src/data/company_pdf's") -> str:
        try:
            pdf_processor = PDFProcessor()
            
            if self.vector_store.count_company_docs() == 0:
                pdf_documents = pdf_processor.extract_texts_from_local_files(pdf_directory)
                if pdf_documents:
                    self.vector_store.embed_company_documents(pdf_documents)
                    return f"System initialized. Processed {len(pdf_documents)} PDF documents into vector store."
                else:
                    return "System initialized but no PDF documents found. Vector store will be empty."
            else:
                return f"System already initialized. Vector store contains {self.vector_store.count_company_docs()} document chunks."
                
        except Exception as e:
            return f"System initialization failed: {str(e)}"

    def process_message(self, user_input: str) -> Dict[str, Any]:
        if user_input.lower().strip() in ["quit", "exit", "stop"]:
            return self._create_response("System", "Session ended. Thank you!", "terminated")
        
        try:
            config = {"configurable": {"thread_id": "1"}}
            input_data = {"messages": [{"role": "user", "content": user_input}]}

            target_agent = self.session_state.get("current_agent", "knowledge_collector")

            if target_agent == "conversational_coach":
                result = self.conversational_coach.react_agent.invoke(input_data, config)
                
                if not self.session_state.get("coach_initialized", False):
                    company_name = self.session_state.get("company_name")
                    welcome_message = self.conversational_coach.generate_dynamic_welcome(company_name)
                    self.session_state["coach_initialized"] = True
                    self.session_state["current_phase"] = "coaching"
                    
                    return self._create_response("conversational_coach", welcome_message, "coach_initialized")
                    
            else:
                result = self.knowledge_collector.react_agent.invoke(input_data, config)

            messages = result.get("messages", [])
            active_agent = result.get("active_agent", target_agent)

            swarm_response = "I'm ready to help you. What would you like to do?"
            for msg in reversed(messages):
                content = getattr(msg, 'content', None) if not isinstance(msg, dict) else msg.get('content')
                msg_type = getattr(msg, 'type', '') if not isinstance(msg, dict) else msg.get('type', '')
                if content and msg_type == 'ai':
                    swarm_response = content
                    break

            self._update_session_state(active_agent, user_input)

            return self._create_response(active_agent, swarm_response, "success")
        
        except Exception as e:
            return self._create_response("System", f"Error: {str(e)}", "error")

    def _update_session_state(self, active_agent: str, user_input: str):
        previous_agent = self.session_state.get("current_agent")
        self.session_state["current_agent"] = active_agent
        
        if active_agent == "conversational_coach":
            if previous_agent != "conversational_coach":
                self.session_state["coach_initialized"] = False
            self.session_state["current_phase"] = "coaching"
            self.session_state["knowledge_collection_complete"] = True
        elif active_agent == "knowledge_collector":
            self.session_state["current_phase"] = "collecting"
            self.session_state["coach_initialized"] = False
            
            if hasattr(self.knowledge_collector, 'state'):
                if self.knowledge_collector.state.get("company_name"):
                    self.session_state["company_name"] = self.knowledge_collector.state["company_name"]

    def _create_response(self, agent: str, message: str, status: str) -> Dict[str, Any]:
        return {
            "agent": agent,
            "message": message,
            "status": status,
            "session_state": self.session_state.copy(),
            "current_agent": self.session_state["current_agent"],
            "coach_ready": self.session_state.get("coach_initialized", False)
        }

    def get_system_status(self) -> Dict[str, Any]:
        try:
            status = {
                "current_agent": self.session_state["current_agent"],
                "session_state": self.session_state,
                "vector_store": {
                    "company_documents": self.vector_store.count_company_docs(),
                    "user_documents": self.vector_store.count_user_docs()
                },
                "knowledge_collector_state": {
                    "categories_completed": len(self.knowledge_collector.state.get("categories_completed", [])),
                    "current_category": self.knowledge_collector.state.get("current_category"),
                    "data_type": self.knowledge_collector.state.get("data_type"),
                    "company_name": self.knowledge_collector.state.get("company_name")
                }
            }
            
            if self.session_state["current_agent"] == "conversational_coach":
                status["conversational_coach"] = self.conversational_coach.get_conversation_summary()
            
            return status
            
        except Exception as e:
            return {"error": str(e)}

    def reset_session(self) -> str:
        try:
            self.session_state = {
                "company_name": None,
                "knowledge_collection_complete": False,
                "current_phase": "initialization", 
                "current_agent": "knowledge_collector",
                "coach_initialized": False
            }
            
            self.knowledge_collector = create_knowledge_collector(self.api_key)
            self.conversational_coach = create_conversational_coach(self.api_key)
            
            self._prepare_agents_for_swarm()
            self.swarm = self._create_swarm()
            
            return "Session reset successfully. Ready to start knowledge collection."
            
        except Exception as e:
            return f"Session reset failed: {str(e)}"

    def force_handoff_to_coach(self) -> Dict[str, Any]:
        try:
            self.session_state["current_agent"] = "conversational_coach"
            self.session_state["current_phase"] = "coaching"
            self.session_state["knowledge_collection_complete"] = True
            self.session_state["coach_initialized"] = False
            
            company_name = self.session_state.get("company_name")
            welcome_message = self.conversational_coach.generate_dynamic_welcome(company_name)
            self.session_state["coach_initialized"] = True
            
            return self._create_response(
                "conversational_coach",
                welcome_message,
                "handoff_complete"
            )
                
        except Exception as e:
            return self._create_response("System", f"Handoff error: {str(e)}", "error")

    def get_conversation_history(self) -> Dict[str, Any]:
        try:
            return {
                "knowledge_collector": {
                    "messages": self.knowledge_collector.state.get("messages", []),
                    "categories_completed": self.knowledge_collector.state.get("categories_completed", []),
                    "category_answers": self.knowledge_collector.state.get("category_answers", {})
                },
                "conversational_coach": {
                    "conversation_history": getattr(self.conversational_coach, 'conversation_history', []),
                    "fog_outputs": getattr(self.conversational_coach, 'fog_outputs', [])
                }
            }
        except Exception as e:
            return {"error": str(e)}

def create_orchestrator(api_key: str) -> "LangGraphOrchestrator":
    return LangGraphOrchestrator(api_key)