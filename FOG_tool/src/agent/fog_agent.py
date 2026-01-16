import json
import re
import time
from datetime import datetime
from src.prompts.FOG_extraction_prompt import FOG_EXTRACTION_PROMPT
from src.config.llm_config import LLMConfig
from src.config.metrics import log_metrics

class FOGAnalysisAgent:
    def __init__(self, api_key: str):
        self.llm = LLMConfig.get_gemini().with_config({"run_name": "Fog_Analysis_Agent"})
        self.fog_data = {
            "company_name": "",
            "fog_analysis": [],
            "conversation_history": [],
        }

    def analyze_user_reply(self, user_reply: str, vector_store, company_name: str = "") -> dict:
        """Analyze user reply for FOG (Facts, Opinions, Gossips, Unclassified) with vector store validation."""

        if company_name:
            self.fog_data["company_name"] = company_name

        self.fog_data["conversation_history"].append(user_reply)

        vector_context = self._get_vector_context(user_reply, vector_store)
        conversation_history = "\n".join(self.fog_data["conversation_history"][-10:])

        prompt = (
            FOG_EXTRACTION_PROMPT
            .replace("{vector_context}", vector_context)
            .replace("{user_reply}", user_reply)
            .replace("{conversation_history}", conversation_history)
        )

        try:
            start_time = time.time()
            result = self.llm.invoke(prompt)
            latency = time.time() - start_time
            input_tokens = result.usage_metadata['input_tokens']
            output_tokens = result.usage_metadata['output_tokens']

            log_metrics("fog_analysis_agent", input_tokens, output_tokens, latency)
            parsed_obj = self._extract_json_from_response(result.content)

            if isinstance(parsed_obj, dict):
                statement_analysis = parsed_obj.get("statement_analysis", [])
                overall_classification = parsed_obj.get("overall_reply_classification", {})
            elif isinstance(parsed_obj, list):
                statement_analysis = parsed_obj
                overall_classification = {}
            else:
                statement_analysis, overall_classification = [], {}

            if statement_analysis:
                for item in statement_analysis:
                    item["original_reply"] = user_reply
                    item["timestamp"] = self._get_timestamp()

                self.fog_data["fog_analysis"].extend(statement_analysis)

                return {
                    "success": True,
                    "new_items": len(statement_analysis),
                    "total_items": len(self.fog_data["fog_analysis"]),
                    "current_analysis": statement_analysis,
                    "overall_classification": overall_classification,
                }
            else:
                return {"success": False, "error": "No significant claims found to analyze"}

        except Exception as e:
            return {"success": False, "error": f"Analysis failed: {str(e)}"}

    def analyze_conversation_message(self, user_input: str, vector_store) -> dict:
        """
        Compatibility wrapper for conversational coach.
        Returns dict with keys: facts, opinions, gossips, unclassified, and overall classification.
        """
        result = self.analyze_user_reply(user_input, vector_store)
        facts, opinions, gossips, unclassified = [], [], [], []

        if result.get("success"):
            for item in result.get("current_analysis", []) or []:
                simplified = {
                    "statement": item.get("statement"),
                    "classification": item.get("classification"),
                    "confidence_score": item.get("confidence_score"),
                    "reason": item.get("reason"),
                    "vector_validation": item.get("vector_validation"),
                    "opinion_indicators": item.get("opinion_indicators", []),
                    "gossip_indicators": item.get("gossip_indicators", []),
                    "original_reply": item.get("original_reply"),
                    "timestamp": item.get("timestamp"),
                }
                cls = (item.get("classification") or "").upper()
                if cls == "FACT":
                    facts.append(simplified)
                elif cls == "OPINION":
                    opinions.append(simplified)
                elif cls == "GOSSIP":
                    gossips.append(simplified)
                elif cls == "UNCLASSIFIED":
                    unclassified.append(simplified)

        return {
            "facts": facts,
            "opinions": opinions,
            "gossips": gossips,
            "unclassified": unclassified,
            "overall_reply_classification": result.get("overall_classification", {}),
        }

    def _get_vector_context(self, query: str, vector_store, max_docs: int = 5) -> str:
        """Get relevant context from vector store for validation."""
        try:
            company_results = vector_store.query_company_data(query, n_results=max_docs)
            user_results = vector_store.query_user_data(query, n_results=max_docs)

            context = "VECTOR STORE CONTEXT:\n\n"

            if company_results.get("documents"):
                context += "Company Data:\n"
                for i, doc in enumerate(company_results["documents"][:2], 1):
                    context += f"{i}. {doc.get('content', '')[:200]}...\n"

            if user_results.get("documents"):
                context += "\nPrevious User Data:\n"
                for i, doc in enumerate(user_results["documents"][:2], 1):
                    context += f"{i}. {doc.get('content', '')[:200]}...\n"

            return context if len(context) > 30 else "No relevant context found in vector store."

        except Exception as e:
            return f"Error retrieving vector context: {str(e)}"

    def _extract_json_from_response(self, response_text: str):
        text = (response_text or "").strip()
        if text.startswith("```"):
            text = re.sub(r"^```(?:json)?\s*", "", text)
            text = re.sub(r"\s*```$", "", text)

        def try_parse(candidate: str):
            try:
                return json.loads(candidate)
            except json.JSONDecodeError:
                cleaned = re.sub(r",(\s*[}\]])", r"\1", candidate)
                try:
                    return json.loads(cleaned)
                except json.JSONDecodeError:
                    return None

        parsed = try_parse(text)
        if isinstance(parsed, str):
            parsed = try_parse(parsed)
        if parsed is not None:
            return parsed

        obj_match = re.search(r"\{[\s\S]*\}", text)
        if obj_match:
            candidate = obj_match.group(0)
            parsed = try_parse(candidate)
            if isinstance(parsed, str):
                parsed = try_parse(parsed)
            if parsed is not None:
                return parsed

        analysis_match = re.search(r'"statement_analysis"\s*:\s*\[[\s\S]*?\]', text)
        if analysis_match:
            candidate_obj = "{" + analysis_match.group(0) + "}"
            parsed = try_parse(candidate_obj)
            if parsed is not None:
                return parsed

        return None

    def _get_timestamp(self) -> str:
        """Get current timestamp."""
        return datetime.now().strftime("%Y-%m-%d %H:%M:%S")
