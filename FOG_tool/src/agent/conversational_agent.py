import json
import time
import os
from langgraph.prebuilt import create_react_agent
from langmem import create_manage_memory_tool, create_search_memory_tool
from langgraph.store.memory import InMemoryStore
from sentence_transformers import SentenceTransformer
from datetime import datetime
from src.services.vector_store import PDFVectorStore
from src.agent.fog_agent import FOGAnalysisAgent
from src.prompts.conversational_coach_system_prompt import get_system_prompt
from src.config.llm_config import LLMConfig
from src.config.metrics import log_metrics

class ConversationalCoachAgent:
    def __init__(self, api_key: str):
        self.name = "ConversationalCoach"
        self.llm = LLMConfig.get_gemini().with_config({"run_name": "Conversational_Coach"})
        self.vector_store = PDFVectorStore(persist_directory="src/data/vector_store")
        self.fog_agent = FOGAnalysisAgent(api_key)
        
        st_model = SentenceTransformer("all-MiniLM-L6-v2")
        def embed(texts):
            vecs = st_model.encode(texts, normalize_embeddings=True)
            return vecs.tolist()
        self.store = InMemoryStore(index={"dims": 384, "embed": embed})
        self.manage_memory_tool = create_manage_memory_tool(namespace=("memories",), store=self.store)
        self.search_memory_tool = create_search_memory_tool(namespace=("memories",), store=self.store)

        self.conversation_history = []
        self.fog_outputs = []
        self.session_context = {
            "topics_discussed": [],
            "current_focus": None,
            "user_preferences": {},
            "business_context": {}
        }

        self.react_agent = create_react_agent(
            model=self.llm,
            tools=[self.manage_memory_tool, self.search_memory_tool],
            prompt=get_system_prompt(),
            store=self.store,
        )

        self.react_agent.name = "conversational_coach"
        self.react_agent.run_conversation = self.run_conversation
        self.input_token_count = 0
        self.output_token_count = 0

        original_invoke = self.react_agent.invoke

        def enhanced_invoke(input_data, config=None):
            if isinstance(input_data, dict):
                messages = input_data.get("messages", [])
            else:
                messages = input_data

            if messages:
                latest_message = messages[-1]
                if isinstance(latest_message, dict):
                    user_input = latest_message.get("content", "")
                else:
                    user_input = getattr(latest_message, "content", str(latest_message))

                response = self.run_conversation(user_input)

                ai_message = {"role": "coach", "content": response, "type": "ai"}
                try:
                    combined_messages = list(messages) + [ai_message]
                except Exception:
                    combined_messages = [ai_message]

                return {
                    "messages": combined_messages,
                    "active_agent": self.react_agent.name,
                }
            return original_invoke(input_data, config)

        self.react_agent.invoke = enhanced_invoke

    def generate_dynamic_welcome(self, company_name: str = None) -> str:
        try:
            memory_search = self.search_memory_tool.invoke({
                "query": "previous conversations business context user preferences"
            })
            
            context_prompt = f"""Generate a personalized welcome message for a business coaching session. Consider:

                Company context: {company_name if company_name else 'Not specified'}
                Previous context: {memory_search if memory_search else 'First interaction'}
                Current date: {datetime.now().strftime('%B %d, %Y')}

                Create a warm, professional welcome that:
                    1. Acknowledges any previous context if available
                    2. Sets the stage for an open business discussion
                    3. Asks 2-3 opening questions about their current business priorities
                    4. Feels natural and conversational (not templated)
                    5. Don't mention things like "Here is your welcome message." etc.

                Focus the opening questions around:
                    - What's top of mind for them today business-wise
                    - Current deals, challenges, or strategic initiatives they're working on
                    - What they'd find most valuable to discuss

                Keep it concise but engaging.
            """

            welcome_response = self.llm.invoke(context_prompt)
            
            welcome_message = welcome_response.content if hasattr(welcome_response, 'content') else str(welcome_response)
            
            self.manage_memory_tool.invoke({
                "operation": "store",
                "data": f"Session started on {datetime.now().isoformat()}. Company: {company_name or 'Not specified'}. Welcome message delivered."
            })
            
            return welcome_message
            
        except Exception as e:
            fallback_welcome = f"""Welcome! I'm excited to dive into your business priorities today. 

                What's capturing most of your attention right now? Are you working on closing a particular deal, navigating a strategic challenge, or exploring new opportunities? 

                I'd love to understand what's driving your current focus and how I can help you think through the situation more effectively."""
            return fallback_welcome

    def run_conversation(self, user_input: str) -> str:
        try:
            self.conversation_history.append({
                "role": "user",
                "content": user_input,
                "timestamp": datetime.now().isoformat(),
            })

            fog_result = self.fog_agent.analyze_conversation_message(user_input, self.vector_store)
            fog_output = {
                "timestamp": datetime.now().isoformat(),
                "user_message": user_input,
                "fog_analysis": fog_result,
            }
            self.fog_outputs.append(fog_output)
            self._save_fog_output(fog_output)

            memory_context = self.search_memory_tool.invoke({
                "query": f"business context deals challenges {user_input[:50]}"
            })

            response = self._generate_coaching_response(user_input, fog_result, memory_context)

            self.conversation_history.append({
                "role": "coach", 
                "content": response,
                "timestamp": datetime.now().isoformat(),
            })

            self.manage_memory_tool.invoke({
                "operation": "store",
                "data": f"User discussed: {user_input[:100]}... Coach response covered: {response[:100]}... FOG analysis found {len(fog_result.get('facts', []))} facts, {len(fog_result.get('opinions', []))} opinions, {len(fog_result.get('gossips', []))} unverified items. Timestamp: {datetime.now().isoformat()}"
            })

            return response

        except Exception as e:
            return f"I appreciate you sharing that with me. Let me refocus on what's most important to your business right now. What's the biggest challenge or opportunity you're dealing with this week?"

    def _generate_coaching_response(self, user_input: str, fog_result: dict, memory_context: str) -> str:
        fog_insights = self._extract_fog_insights(fog_result)
        
        coaching_prompt = f"""As a business coach, respond to this user message: "{user_input}"

            CONTEXT:
            Previous conversation context: {memory_context}
            FOG Analysis Results:
                - Facts identified: {len(fog_insights.get('facts', []))}
                - Opinions stated: {len(fog_insights.get('opinions', []))}
                - Unverified information: {len(fog_insights.get('gossips', []))}

            COACHING GUIDELINES:
                1. Acknowledge what they've shared authentically
                2. If there's unverified information, gently probe for validation without being accusatory
                3. If there are opinions without facts, ask for supporting evidence naturally
                4. Ask 2-3 follow-up questions that dig deeper into the business situation
                5. Focus on actionable insights and next steps
                6. Maintain conversational flow - no bullet points or lists

            QUESTION FOCUS AREAS:
                - Business impact and outcomes
                - Stakeholders and decision-makers  
                - Timelines and urgency
                - Resources and constraints
                - Success metrics and validation
                - Next actions and testing

            Generate a response that feels like a natural business conversation between an experienced coach and a professional. Be curious, supportive, and focused on driving toward clarity and action.
        """

        try:
            start_time = time.time()
            coaching_response = self.llm.invoke(coaching_prompt)
            latency = time.time() - start_time
            input_tokens = coaching_response.usage_metadata['input_tokens']
            output_tokens = coaching_response.usage_metadata['output_tokens']
            log_metrics("conversational_coach", input_tokens, output_tokens, latency)

            return coaching_response.content if hasattr(coaching_response, 'content') else str(coaching_response)
        except Exception as e:
            return self._generate_fallback_response(user_input, fog_insights)

    def _generate_fallback_response(self, user_input: str, fog_insights: dict) -> str:
        if fog_insights.get('has_gossips'):
            return "That's interesting context. I'm curious about the sources behind some of those points. What evidence or data can you point to that supports those observations? Also, what's the business impact if those assumptions prove correct or incorrect?"
        
        if fog_insights.get('has_opinions') and not fog_insights.get('has_facts'):
            return "I hear several strong perspectives in what you've shared. What specific data or experiences are shaping these views? How might you test or validate these assumptions in the market?"
        
        return "Tell me more about the business impact here. What's at stake, who are the key players involved, and what success looks like from your perspective?"

    def _extract_fog_insights(self, fog_result: dict) -> dict:
        if not fog_result:
            return {"facts": [], "opinions": [], "gossips": [], "concerns": []}
        
        facts = fog_result.get("facts", [])
        opinions = fog_result.get("opinions", [])
        gossips = fog_result.get("gossips", [])
        
        return {
            "facts": facts,
            "opinions": opinions, 
            "gossips": gossips,
            "has_facts": len(facts) > 0,
            "has_opinions": len(opinions) > 0,
            "has_gossips": len(gossips) > 0
        }

    def _save_fog_output(self, fog_output: dict):
        try:
            fog_data_dir = "src/data/fog_outputs"
            os.makedirs(fog_data_dir, exist_ok=True)
            timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
            filename = f"fog_analysis_{timestamp}.json"
            filepath = os.path.join(fog_data_dir, filename)
            with open(filepath, "w", encoding="utf-8") as f:
                json.dump(fog_output, f, indent=2, ensure_ascii=False)
        except Exception as e:
            pass

    def get_conversation_summary(self) -> dict:
        try:
            total_facts = sum(len(fog.get("fog_analysis", {}).get("facts", [])) for fog in self.fog_outputs)
            total_opinions = sum(len(fog.get("fog_analysis", {}).get("opinions", [])) for fog in self.fog_outputs)
            total_gossips = sum(len(fog.get("fog_analysis", {}).get("gossips", [])) for fog in self.fog_outputs)
            
            return {
                "total_messages": len([msg for msg in self.conversation_history if msg["role"] == "user"]),
                "total_fog_analyses": len(self.fog_outputs),
                "total_facts_identified": total_facts,
                "total_opinions_identified": total_opinions,
                "total_gossips_identified": total_gossips,
                "conversation_length": len(self.conversation_history),
                "session_context": self.session_context
            }
        except Exception:
            return {"error": "Unable to generate summary"}

    def handoff_to_knowledge_collector(self) -> str:
        return "I understand you'd like to return to knowledge collection. Use the transfer_to_knowledge_collector tool to proceed back to data gathering."

def create_conversational_coach(api_key: str) -> ConversationalCoachAgent:
    return ConversationalCoachAgent(api_key)