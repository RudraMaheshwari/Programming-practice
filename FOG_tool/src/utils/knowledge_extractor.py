from typing import Dict
from pydantic import BaseModel, Field
from langchain_google_genai import ChatGoogleGenerativeAI
import os
from dotenv import load_dotenv

load_dotenv()

class ComprehensiveKnowledgeExtraction(BaseModel):
    """Extraction model for all data categories"""
    company_name: str = Field(default="", description="Name of the company")
    
    mission_vision_values: str = Field(default="", description="Mission, vision, values of the company")
    strategic_imperatives: str = Field(default="", description="Strategic imperatives and priorities")
    research_insights: str = Field(default="", description="Research insights and market intelligence")
    references_case_studies: str = Field(default="", description="References or case studies")
    products_services: str = Field(default="", description="Products or services offered")
    value_propositions: str = Field(default="", description="Value propositions and differentiators")
    marketing_programs: str = Field(default="", description="Marketing programs and campaigns")
    news_announcements: str = Field(default="", description="News or announcements")
    tender_response_data: str = Field(default="", description="Tender response data and capabilities")
    ceo_sales_plan: str = Field(default="", description="CEO's sales plan and strategy")
    
    market_research: str = Field(default="", description="Market research and industry analysis")
    industry_news_events: str = Field(default="", description="Industry news and events")
    legislation_regulation: str = Field(default="", description="Relevant legislation and regulations")
    industry_frameworks: str = Field(default="", description="Industry frameworks and standards")
    industry_reviews_analysis: str = Field(default="", description="Industry reviews and third-party analysis")
    subscription_services: str = Field(default="", description="Industry subscription services and platforms")
    disruptors_innovators: str = Field(default="", description="Industry disruptors and innovators")
    board_level_concerns_pestel: str = Field(default="", description="Board-level concerns and PESTEL factors")
    
    leadership_profiles: str = Field(default="", description="Client leadership profiles and backgrounds")
    strategic_direction: str = Field(default="", description="Client strategic direction and initiatives")
    client_public_announcements: str = Field(default="", description="Client public announcements")
    client_news: str = Field(default="", description="Client news and media coverage")
    budgets_financial_reports: str = Field(default="", description="Client budgets and financial information")
    supply_chain_customers: str = Field(default="", description="Client supply chain and customer information")
    client_reviews_feedback: str = Field(default="", description="Client reviews and feedback")
    client_references_history: str = Field(default="", description="Client relationship history and references")
    org_charts_profiles: str = Field(default="", description="Client organizational charts and profiles")
    
    deal_strategic_imperative: str = Field(default="", description="Deal strategic imperative")
    deal_compelling_event: str = Field(default="", description="Deal compelling event and timeline")
    deal_budget_allocation: str = Field(default="", description="Deal budget allocation and authority")
    deal_buyers_backers_beneficiaries: str = Field(default="", description="Deal buyers, backers, and beneficiaries")
    deal_partners_suppliers: str = Field(default="", description="Deal partners and suppliers involved")
    deal_unique_value: str = Field(default="", description="Unique value proposition for the deal")
    deal_client_profile: str = Field(default="", description="Deal-specific client profile")
    deal_references: str = Field(default="", description="Deal-relevant references and proof points")
    deal_formal_process: str = Field(default="", description="Deal formal process and requirements")
    deal_internal_competition: str = Field(default="", description="Deal internal competition and alternatives")

llm = ChatGoogleGenerativeAI(
    model="gemini-2.0-flash", 
    temperature=0,
    google_api_key=os.getenv("GEMINI_API_KEY"),
)

def extract_company_data(user_text: str) -> Dict:
    """Extract comprehensive company knowledge from user text."""
    structured = llm.with_structured_output(ComprehensiveKnowledgeExtraction)
    
    extraction_prompt = f"""
    Extract all relevant business information from the following text and categorize it appropriately.
    Look for information about:
    
    COMPANY DATA: mission, vision, values, strategies, products, services, marketing, news
    INDUSTRY DATA: market research, trends, regulations, frameworks, disruptors
    CLIENT DATA: leadership, strategies, announcements, financials, relationships
    DEALS DATA: opportunities, budgets, stakeholders, processes, competition
    
    Text to analyze:
    {user_text}
    
    Only fill in fields where you find relevant information. Leave empty if no information is present for that category.
    """
    
    try:
        result: ComprehensiveKnowledgeExtraction = structured.invoke(extraction_prompt)
        return result.dict()
    except Exception as e:
        print(f"Extraction error: {str(e)}")
        return {"company_name": "", "error": str(e)}

def extract_category_specific_data(user_text: str, category: str, context: str = "") -> str:
    """Extract data for a specific category with additional context."""
    
    extraction_prompt = f"""
        You are extracting information specifically for the category: {category}
        
        {f"Additional context: {context}" if context else ""}
        
        User provided text:
        {user_text}
        
        Extract and return only the information relevant to {category}. 
        Be comprehensive but focused. If no relevant information is found, return an empty string.
    """
    
    try:
        result = llm.invoke(extraction_prompt)
        return result.content.strip()
    except Exception as e:
        print(f"Category extraction error for {category}: {str(e)}")
        return ""