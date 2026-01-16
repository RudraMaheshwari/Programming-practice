from typing import TypedDict, Optional, List, Dict

class PDFContent:
    """Schema for PDF content extraction results"""
    def __init__(self, text: str = "", page_count: int = 0, word_count: int = 0, 
                    extracted_successfully: bool = False, error_message: Optional[str] = None):
        self.text = text
        self.page_count = page_count
        self.word_count = word_count
        self.extracted_successfully = extracted_successfully
        self.error_message = error_message

class CompanyKnowledgeState(TypedDict, total=False):
    """State schema for comprehensive company knowledge collection"""

    company_name: Optional[str]
    data_type: Optional[str] 
    categories_completed: List[str]
    current_category: Optional[str]
    skip_requested: bool
    collection_complete: bool
    validation_required: Dict[str, bool] 

    category_answers: Dict[str, str]
    messages: List[dict]
    last_response: Optional[str]

    saved_to_db: bool
    db_id: Optional[int]

COMPANY_CATEGORIES = [
    "mission_vision_values", "strategic_imperatives", "research_insights",
    "references_case_studies", "products_services", "value_propositions",
    "marketing_programs", "news_announcements", "tender_response_data", "ceo_sales_plan"
]

INDUSTRY_CATEGORIES = [
    "market_research", "industry_news_events", "legislation_regulation",
    "industry_frameworks", "industry_reviews_analysis", "subscription_services",
    "disruptors_innovators", "board_level_concerns_pestel"
]

CLIENT_CATEGORIES = [
    "leadership_profiles", "strategic_direction", "client_public_announcements",
    "client_news", "budgets_financial_reports", "supply_chain_customers",
    "client_reviews_feedback", "client_references_history", "org_charts_profiles"
]

DEALS_CATEGORIES = [
    "deal_strategic_imperative", "deal_compelling_event", "deal_budget_allocation",
    "deal_buyers_backers_beneficiaries", "deal_partners_suppliers", "deal_unique_value",
    "deal_client_profile", "deal_references", "deal_formal_process", "deal_internal_competition"
]

ALL_CATEGORIES = {
    "company": COMPANY_CATEGORIES,
    "industry": INDUSTRY_CATEGORIES,
    "client": CLIENT_CATEGORIES,
    "deals": DEALS_CATEGORIES
}

CATEGORY_DESCRIPTIONS = {
    "mission_vision_values": {
        "name": "Mission, Vision & Values",
        "questions": [
            "What is your company's mission statement?",
            "What is your vision for the company's future?", 
            "What are your core values and guiding principles?"
        ]
    },
    "strategic_imperatives": {
        "name": "Strategic Imperatives",
        "questions": [
            "What are your key strategic priorities for this year?",
            "What are your long-term strategic goals?",
            "What market opportunities are you focusing on?"
        ]
    },
    "research_insights": {
        "name": "Research & Insights", 
        "questions": [
            "What market research have you conducted recently?",
            "What key insights have you discovered about your industry?",
            "What competitive intelligence do you have?"
        ]
    },
    "references_case_studies": {
        "name": "References & Case Studies",
        "questions": [
            "What are your most successful client case studies?",
            "Can you provide customer references and testimonials?",
            "What measurable outcomes have you achieved for clients?"
        ]
    },
    "products_services": {
        "name": "Products & Services",
        "questions": [
            "What are your main products and services?",
            "What makes your offerings unique?",
            "What are the key features and benefits?"
        ]
    },
    "value_propositions": {
        "name": "Value Propositions",
        "questions": [
            "What unique value do you provide to customers?",
            "How do you differentiate from competitors?",
            "What problems do you solve for clients?"
        ]
    },
    "marketing_programs": {
        "name": "Marketing Programs",
        "questions": [
            "What marketing campaigns are you currently running?",
            "What are your key marketing channels and strategies?",
            "What marketing materials and collateral do you have?"
        ]
    },
    "news_announcements": {
        "name": "News & Announcements",
        "questions": [
            "What recent company news or announcements do you have?",
            "Any recent partnerships, acquisitions, or milestones?",
            "What press releases or media coverage have you had?"
        ]
    },
    "tender_response_data": {
        "name": "Tender Response Data",
        "questions": [
            "What tender opportunities are you pursuing?",
            "What is your track record with government/enterprise tenders?",
            "What capabilities do you highlight in tender responses?"
        ]
    },
    "ceo_sales_plan": {
        "name": "CEO Sales Plan",
        "questions": [
            "What is the CEO's vision for sales growth?",
            "What are the key sales targets and strategies?",
            "What are the priority markets and customer segments?"
        ]
    },

    "market_research": {
        "name": "Market Research",
        "questions": [
            "What market research data do you have about your industry?",
            "What are the current market size, growth rates, and forecasts?",
            "Who are the key market players and their market share?"
        ]
    },
    "industry_news_events": {
        "name": "Industry News & Events",
        "questions": [
            "What recent industry news and events are relevant to your business?",
            "Any major industry conferences, trade shows, or networking events?",
            "What industry publications or news sources do you follow?"
        ]
    },
    "legislation_regulation": {
        "name": "Legislation & Regulation",
        "questions": [
            "What regulatory changes are affecting your industry?",
            "What compliance requirements must your industry adhere to?",
            "Any pending legislation that could impact your business?"
        ]
    },
    "industry_frameworks": {
        "name": "Industry Frameworks",
        "questions": [
            "What industry standards and frameworks guide your sector?",
            "What best practices and methodologies are commonly used?",
            "Any industry certifications or accreditations relevant to your business?"
        ]
    },
    "industry_reviews_analysis": {
        "name": "Industry Reviews & Analysis",
        "questions": [
            "What industry analysis reports have you reviewed recently?",
            "What are analysts saying about your industry's future?",
            "Any third-party reviews or assessments of your industry?"
        ]
    },
    "subscription_services": {
        "name": "Subscription Services",
        "questions": [
            "What industry subscription services or data platforms do you use?",
            "What specialized industry publications or research services do you subscribe to?",
            "Any industry databases or intelligence platforms you access?"
        ]
    },
    "disruptors_innovators": {
        "name": "Disruptors & Innovators",
        "questions": [
            "Who are the key disruptors and innovators in your industry?",
            "What emerging technologies are changing your sector?",
            "Any startups or new entrants threatening established players?"
        ]
    },
    "board_level_concerns_pestel": {
        "name": "Board-Level Concerns & PESTEL Analysis",
        "questions": [
            "What are the top board-level concerns in your industry?",
            "Political, Economic, Social, Technological, Environmental, Legal factors affecting your industry?"
        ]
    },

    "leadership_profiles": {
        "name": "Leadership Profiles",
        "questions": [
            "Who are the key leaders and decision-makers at your target clients?",
            "What are their backgrounds, experience, and leadership styles?",
            "What are their known priorities and business philosophies?"
        ]
    },
    "strategic_direction": {
        "name": "Strategic Direction",
        "questions": [
            "What strategic initiatives are your clients pursuing?",
            "What are their stated business objectives and goals?",
            "What transformation or growth plans do they have?"
        ]
    },
    "client_public_announcements": {
        "name": "Public Announcements",
        "questions": [
            "What recent public announcements have your clients made?",
            "Any major strategic announcements or business updates?",
            "What public commitments or goals have they declared?"
        ]
    },
    "client_news": {
        "name": "Client News",
        "questions": [
            "What recent news coverage have you seen about your clients?",
            "Any industry recognition, awards, or media mentions?",
            "What challenges or opportunities are they facing publicly?"
        ]
    },
    "budgets_financial_reports": {
        "name": "Budgets & Financial Reports",
        "questions": [
            "What do you know about your clients' budget cycles and processes?",
            "Any publicly available financial information or annual reports?",
            "What are their revenue trends and financial performance?"
        ]
    },
    "supply_chain_customers": {
        "name": "Supply Chain & Customers",
        "questions": [
            "Who are your clients' key suppliers and partners?",
            "What do you know about their customer base and market position?",
            "Any supply chain challenges or opportunities they're facing?"
        ]
    },
    "client_reviews_feedback": {
        "name": "Reviews & Feedback",
        "questions": [
            "What customer reviews or feedback have you seen about your clients?",
            "Any industry reputation or brand perception information?",
            "What are customers saying about their products or services?"
        ]
    },
    "client_references_history": {
        "name": "References & History",
        "questions": [
            "What is the history of your relationship with these clients?",
            "Any past projects, contracts, or interactions?",
            "What references or testimonials do you have from them?"
        ]
    },
    "org_charts_profiles": {
        "name": "Organizational Charts & Profiles",
        "questions": [
            "What do you know about their organizational structure?",
            "Who are the key stakeholders and influencers?",
            "What are the reporting relationships and hierarchy?"
        ]
    },

    "deal_strategic_imperative": {
        "name": "Strategic Imperative",
        "questions": [
            "What strategic imperative is driving this deal?",
            "How does this opportunity align with their business priorities?",
            "What business problem or opportunity are they trying to address?"
        ]
    },
    "deal_compelling_event": {
        "name": "Compelling Event",
        "questions": [
            "What is the compelling event that triggered this opportunity?",
            "What specific deadline or milestone are they working toward?",
            "What happens if they don't address this need?"
        ]
    },
    "deal_budget_allocation": {
        "name": "Budget Allocation",
        "questions": [
            "What budget has been allocated for this initiative?",
            "Who controls the budget and approval process?",
            "What is the expected investment range?"
        ]
    },
    "deal_buyers_backers_beneficiaries": {
        "name": "Buyers, Backers & Beneficiaries",
        "questions": [
            "Who are the economic buyers with budget authority?",
            "Who are the technical evaluators and influencers?",
            "Who are the end users and beneficiaries of the solution?"
        ]
    },
    "deal_partners_suppliers": {
        "name": "Partners & Suppliers",
        "questions": [
            "Who are the other vendors or partners involved in this opportunity?",
            "Any preferred suppliers or existing relationships to consider?",
            "What is the competitive landscape for this deal?"
        ]
    },
    "deal_unique_value": {
        "name": "Unique Value",
        "questions": [
            "What unique value can you bring to this specific opportunity?",
            "How do you differentiate from competitors on this deal?",
            "What specific outcomes can you deliver?"
        ]
    },
    "deal_client_profile": {
        "name": "Client Profile",
        "questions": [
            "What is the client's profile and background relevant to this deal?",
            "What are their specific needs and requirements?",
            "What is their experience with similar solutions?"
        ]
    },
    "deal_references": {
        "name": "Deal References",
        "questions": [
            "What references are relevant to this specific opportunity?",
            "Any similar projects or case studies you can leverage?",
            "What proof points support your solution for this deal?"
        ]
    },
    "deal_formal_process": {
        "name": "Formal Process",
        "questions": [
            "What is the formal procurement or selection process?",
            "What are the evaluation criteria and requirements?",
            "What documentation or proposals are required?"
        ]
    },
    "deal_internal_competition": {
        "name": "Internal Competition",
        "questions": [
            "Is this a solicited opportunity (RFP/tender) or unsolicited proposal?",
            "What internal competition or alternative solutions exist?",
            "Could they build this capability internally?"
        ]
    }
}