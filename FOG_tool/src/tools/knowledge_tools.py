from langchain_core.tools import tool
from typing import Dict
from src.utils.database import DatabaseManager
from src.schema.state import CompanyKnowledgeState, ALL_CATEGORIES, CATEGORY_DESCRIPTIONS
from src.services.vector_store import PDFVectorStore

@tool
def save_to_database(state: Dict) -> str:
    """Save collected knowledge into ImpactWon SQLite database."""
    try:
        db = DatabaseManager()
        record_id = db.save_company_data(state)
        return f"Data saved to ImpactWon.db with ID {record_id}"
    except Exception as e:
        return f"Error saving data: {str(e)}"

@tool
def check_existing_company_data(company_name: str) -> str:
    """Check if company already exists in database."""
    try:
        db = DatabaseManager()
        existing = db.get_company_data(company_name)
        return f"Found existing record created at {existing['created_at']}" if existing else "No existing data found."
    except Exception as e:
        return f"Error checking database: {str(e)}"

@tool
def validate_answer_with_vector_store(category: str, answer: str, company_name: str) -> str:
    """Validate user answer against company data in vector store."""
    try:
        vector_store = PDFVectorStore()
        validation_result = vector_store.validate_answer_against_company_data(
            category=category,
            user_answer=answer,
            company_name=company_name
        )
        
        if validation_result["is_consistent"]:
            return f"Answer validated successfully (confidence: {validation_result['confidence']:.2f})"
        else:
            return f"Validation concern: {validation_result['reason']} (confidence: {validation_result['confidence']:.2f})"
            
    except Exception as e:
        return f"Error during validation: {str(e)}"

@tool
def view_collected_data(state: CompanyKnowledgeState) -> str:
    """View collected knowledge summary."""
    summary = [f"Company: {state.get('company_name', 'Not specified')}"]
    data_type = state.get('data_type', 'unknown')
    summary.append(f"Data Type: {data_type.title()}")
    
    completed = state.get("categories_completed", [])
    total_categories = len(ALL_CATEGORIES.get(data_type, []))
    summary.append(f"Completed Categories: {len(completed)}/{total_categories}")
    
    category_answers = state.get("category_answers", {})
    for category in completed:
        if category in category_answers:
            category_name = CATEGORY_DESCRIPTIONS.get(category, {}).get("name", category)
            preview = category_answers[category][:100] + "..." if len(category_answers[category]) > 100 else category_answers[category]
            summary.append(f"{category_name}: {preview}")
    
    return "\n".join(summary)

@tool 
def list_all_companies() -> str:
    """List all companies in database."""
    try:
        db = DatabaseManager()
        companies = db.list_companies()
        if not companies:
            return "No companies found in database."
        
        result = "Companies in database:\n"
        for company in companies[-10:]:
            result += f"- {company['company_name']} (ID: {company['id']}, Created: {company['created_at']})\n"
        return result
    except Exception as e:
        return f"Error listing companies: {str(e)}"

KNOWLEDGE_TOOLS = [
    save_to_database,
    check_existing_company_data,
    validate_answer_with_vector_store,
    view_collected_data,
    list_all_companies
]