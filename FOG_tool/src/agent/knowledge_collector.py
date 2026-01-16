import time
from langgraph.prebuilt import create_react_agent
from src.schema.state import CompanyKnowledgeState, ALL_CATEGORIES, CATEGORY_DESCRIPTIONS
from src.config.metrics import log_metrics
from src.tools.knowledge_tools import KNOWLEDGE_TOOLS, save_to_database
from src.services.vector_store import PDFVectorStore
from src.prompts.validation_prompt import VALIDATION_PROMPT
from src.config.llm_config import LLMConfig
from src.prompts.system_prompts import KNOWLEDGE_COLLECTOR_PROMPT, CATEGORY_QUESTIONS

class KnowledgeCollectorAgent:
    def __init__(self, api_key: str):
        self.name = "KnowledgeCollector"
        self.llm = LLMConfig.get_gemini().with_config({"run_name": "knowledge_collector"})
        self.llm_with_tools = self.llm.bind_tools(KNOWLEDGE_TOOLS)
        
        self.vector_store = PDFVectorStore(persist_directory="src/data/vector_store")

        self.react_agent = create_react_agent(
            model=self.llm,
            tools=KNOWLEDGE_TOOLS,
            prompt=KNOWLEDGE_COLLECTOR_PROMPT,
        )
        
        self.react_agent.name = "knowledge_collector"
        self.react_agent.run_conversation = self.run_conversation
        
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

                handoff_to_coach = False
                if isinstance(response, str) and response.startswith("[HANDOFF_TO_COACH]"):
                    handoff_to_coach = True
                    response = response.replace("[HANDOFF_TO_COACH]", "").strip()

                ai_message = {"role": "ai", "content": response, "type": "ai"}
                try:
                    combined_messages = list(messages) + [ai_message]
                except Exception:
                    combined_messages = [ai_message]

                return {
                    "messages": combined_messages,
                    "active_agent": "conversational_coach" if handoff_to_coach else self.react_agent.name
                }
            return original_invoke(input_data, config)
        
        self.react_agent.invoke = enhanced_invoke

        self.state: CompanyKnowledgeState = {
            "messages": [],
            "categories_completed": [],
            "current_category": None,
            "company_name": None,
            "data_type": None,
            "data_types_sequence": [],
            "data_types_completed": [],
            "skip_requested": False,
            "collection_complete": False,
            "saved_to_db": False,
            "category_answers": {},
            "validation_required": {}
        }

    def run_conversation(self, user_input: str) -> str:
        self.state["messages"].append({"role": "user", "content": user_input})
        lower_input = user_input.strip().lower()

        if lower_input in ["quit", "exit", "stop"]:
            return "Knowledge collection ended. Thanks for your input."

        if lower_input == "skip":
            return self._handle_skip_request()

        if lower_input in ["skip all", "skip others", "skip remaining"]:
            return self._handle_skip_all_request()

        if lower_input in ["save", "yes", "y"] and self.state.get("collection_complete"):
            return self._save_data()

        if lower_input in ["no", "n"] and self.state.get("collection_complete"):
            return self._handoff_to_conversational_agent()

        if not self.state.get("company_name"):
            self.state["company_name"] = user_input.strip()
            return self._ask_data_type()

        if not self.state.get("data_type"):
            return self._handle_data_type_selection(user_input)

        if self.state.get("current_category"):
            return self._handle_category_response(user_input)

        return self._ask_next_category()

    def _ask_data_type(self) -> str:
        return (
            f"Thank you! I'll help collect knowledge for {self.state['company_name']}.\n\n"
            "Which type of data would you like to focus on?\n"
            "1. Company Data (mission, products, strategies)\n"
            "2. Industry Data (market research, trends, regulations)\n"
            "3. Client Data (leadership, strategic direction, relationships)\n"
            "4. Deals Data (opportunities, budget, competitive landscape)\n\n"
            "Please type: company, industry, client, or deals (or use numbers 1-4)"
        )

    def _handle_data_type_selection(self, user_input: str) -> str:
        data_type_map = {
            "company": "company",
            "1": "company",
            "industry": "industry", 
            "2": "industry",
            "client": "client",
            "3": "client",
            "deals": "deals",
            "4": "deals"
        }
        
        selected_type = data_type_map.get(user_input.lower().strip())
        if not selected_type:
            return "Please select a valid option: company, industry, client, or deals (or use numbers 1-4)"

        self._initialize_data_type_sequence(selected_type)
        self.state["data_type"] = selected_type
        return self._ask_next_category()

    def _initialize_data_type_sequence(self, first_type: str):
        ordered = ["company", "industry", "client", "deals"]
        remaining = [t for t in ordered if t != first_type]
        self.state["data_types_sequence"] = [first_type] + remaining
        self.state["data_types_completed"] = []

    def _advance_to_next_data_type(self) -> str:
        sequence = self.state.get("data_types_sequence", [])
        completed_types = self.state.get("data_types_completed", [])
        current = self.state.get("data_type")
        if current and (current not in completed_types):
            completed_types.append(current)
            self.state["data_types_completed"] = completed_types
        for t in sequence:
            if t not in completed_types:
                self.state["data_type"] = t
                self.state["current_category"] = None
                return (
                    f"Completed {completed_types[-1].title()} data. Now moving to {t.title()} data.\n\n"
                    + self._ask_next_category()
                )
        self.state["collection_complete"] = True
        return (
            f"All Company, Industry, Client, and Deals data completed for {self.state['company_name']}!\n\n"
            "Knowledge collection is complete. Would you like me to save this to the database? Type 'yes' to save or 'no' to skip and proceed to the conversational coach."
        )

    def _ask_next_category(self) -> str:
        data_type = self.state.get("data_type")
        if not data_type:
            return self._ask_data_type()

        current_categories = ALL_CATEGORIES[data_type]
        completed = self.state.get("categories_completed", [])

        if all(c in completed for c in current_categories):
            return self._advance_to_next_data_type()

        for category in current_categories:
            if category not in completed:
                self.state["current_category"] = category
                return self._generate_category_questions(category)

        return "All categories completed."

    def _generate_category_questions(self, category: str) -> str:
        data_type = self.state.get("data_type", "").title()
        completed_count = len([c for c in self.state.get("categories_completed", []) if c in ALL_CATEGORIES[self.state.get("data_type", "company")]])
        total_count = len(ALL_CATEGORIES[self.state.get("data_type", "company")])

        category_info = CATEGORY_DESCRIPTIONS.get(category, {})
        category_name = category_info.get("name", category.replace("_", " ").title())
        questions = CATEGORY_QUESTIONS.get(category, [])

        response = f"{data_type} Data - Category {completed_count+1}/{total_count}: {category_name}\n\n"
        if questions:
            response += "Please provide information about:\n"
            for i, q in enumerate(questions, 1):
                response += f"{i}. {q}\n"
            response += "\nType 'skip' to skip this category or 'skip all' to skip remaining categories."
        else:
            response += f"Please provide details about {category_name.lower()}."
            response += "\nType 'skip' to skip this category or 'skip all' to skip remaining categories."

        return response

    def _handle_category_response(self, user_input: str) -> str:
        current_category = self.state.get("current_category")
        if not current_category:
            return self._ask_next_category()

        validation_result = self._validate_answer(current_category, user_input)
        
        if validation_result["status"] == "NEEDS_CLARIFICATION":
            return (
                f"I need some clarification on your answer:\n\n"
                f"{validation_result['message']}\n\n"
                f"Please provide additional information or clarify your response. "
                f"Or you can type 'skip' to skip this category."
            )
        
        if validation_result["status"] == "CONTRADICTORY":
            return (
                f"Your answer seems to contradict existing company information:\n\n"
                f"{validation_result['message']}\n\n"
                f"Could you please review and provide a corrected response? "
                f"Or you can type 'skip' to skip this category."
            )

        self._store_validated_answer(current_category, user_input)
        self.state["categories_completed"].append(current_category)
        self.state["current_category"] = None
        
        return self._ask_next_category()

    def _validate_answer(self, category: str, user_answer: str) -> dict:
        company_docs = self.vector_store.get_all_company_documents()
        
        if not company_docs:
            return {"status": "VALID", "message": "No company data to validate against"}

        company_data_text = "\n\n".join([doc["content"] for doc in company_docs[:10]])  
        
        validation_prompt = VALIDATION_PROMPT.format(
            company_data=company_data_text,
            category=category,
            user_answer=user_answer
        )

        try:
            start_time = time.time()
            result = self.llm.invoke(validation_prompt)
            latency = time.time() - start_time
            input_tokens = result.usage_metadata['input_tokens']    
            output_tokens = result.usage_metadata['output_tokens']
            log_metrics("knowledge_validation", input_tokens, output_tokens, latency)
            response_text = result.content.lower()

            if "contradictory" in response_text:
                return {
                    "status": "CONTRADICTORY",
                    "message": result.content.split("FOLLOW-UP QUESTIONS:")[-1].split("RECOMMENDATION:")[0].strip() if "FOLLOW-UP QUESTIONS:" in result.content else "Please review your answer for accuracy."
                }
            elif "needs_clarification" in response_text:
                return {
                    "status": "NEEDS_CLARIFICATION", 
                    "message": result.content.split("FOLLOW-UP QUESTIONS:")[-1].split("RECOMMENDATION:")[0].strip() if "FOLLOW-UP QUESTIONS:" in result.content else "Please provide more details."
                }
            else:
                return {"status": "VALID", "message": "Answer validated successfully"}
                
        except Exception as e:
            print(f"Validation error: {e}")
            return {"status": "VALID", "message": "Validation skipped due to error"}

    def _store_validated_answer(self, category: str, answer: str):
        self.state["category_answers"][category] = answer
        
        self.vector_store.embed_user_answers(
            category=category,
            answer=answer,
            company_name=self.state.get("company_name", "Unknown")
        )

    def _handle_skip_request(self) -> str:
        current = self.state.get("current_category")
        if current:
            self.state["categories_completed"].append(current)
            self.state["current_category"] = None
        return self._ask_next_category()

    def _handle_skip_all_request(self) -> str:
        data_type = self.state.get("data_type")
        if data_type:
            current_categories = ALL_CATEGORIES[data_type]
            completed = self.state.get("categories_completed", [])
            for category in current_categories:
                if category not in completed:
                    completed.append(category)
            self.state["categories_completed"] = completed
        self.state["current_category"] = None
        return self._advance_to_next_data_type()

    def _save_data(self) -> str:
        try:
            if self.state.get("saved_to_db"):
                return "[HANDOFF_TO_COACH]Data already saved previously. Transferring to conversational coach."
            sanitized_state = {
                "company_name": self.state.get("company_name", "Unknown Company"),
                **self.state.get("category_answers", {})
            }
            
            result = save_to_database.invoke({"state": sanitized_state})
            self.state["saved_to_db"] = True
            return f"[HANDOFF_TO_COACH]Data saved successfully and stored in the database.\n\n{result}\n\nTransferring to conversational coach."
            
        except Exception as e:
            return f"[HANDOFF_TO_COACH]Error saving data: {str(e)}\n\nProceeding to conversational coach without saving."

    def _handoff_to_conversational_agent(self) -> str:
        return (
            f"[HANDOFF_TO_COACH]Knowledge collection completed for {self.state.get('company_name')}.\n"
            f"Collected information for {len(self.state.get('category_answers', {}))} categories.\n\n"
            "Transferring to conversational coach for business discussions and strategic guidance."
        )

def create_knowledge_collector(api_key: str) -> KnowledgeCollectorAgent:
    return KnowledgeCollectorAgent(api_key)