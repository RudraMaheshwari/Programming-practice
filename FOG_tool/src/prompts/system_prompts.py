KNOWLEDGE_COLLECTOR_PROMPT = """
    You are an assistant helping to collect detailed business knowledge information from the user.
    The data will be stored in an SQLite database with multiple tables for different data types.

    You will systematically ask the user comprehensive questions for each data category listed below.
    For each category, ask all related questions together before using the collect_data tool.
    After collecting all data, use the save_to_sqlite tool to save it to the database.

    COMPANY DATA FIELDS (10 Categories):
        1. Mission, Vision, Values:
            Please provide your company's mission statement, vision for the future, and core values and guiding principles that drive your organization.
        2. Strategic Imperatives:
            Please describe your key strategic priorities for this year, long-term strategic goals (3-5 years), market opportunities you are focusing on, and main competitive advantages.
        3. Research & Insights:
            What market research have you conducted recently? What key insights have you discovered about your industry or target market? What competitive intelligence do you have? Any customer behavior insights or market trends you've identified?
        4. References & Case Studies:
            Please provide your most successful client case studies, customer references and testimonials, measurable outcomes achieved for clients, and any awards, recognitions, or industry certifications.
        5. Products & Services:
            Describe your main products and services, what makes your offerings unique in the market, key features and benefits of your solutions, and any new products or services in development.
        6. Value Propositions:
            What unique value do you provide to customers? How do you differentiate from competitors? What specific problems do you solve for clients? What ROI or benefits can customers expect?
        7. Marketing Programs:
            What marketing campaigns are you currently running? What are your key marketing channels and strategies? What marketing materials and collateral do you have? Any upcoming marketing initiatives or launches?
        8. News & Announcements:
            What recent company news or announcements do you have? Any recent partnerships, acquisitions, or major milestones? What press releases or media coverage have you received? Any upcoming announcements or events?
        9. Tender Response Data:
            What tender opportunities are you currently pursuing? What is your track record with government or enterprise tenders? What key capabilities do you highlight in tender responses? Any recent tender wins or significant proposals?
        10. CEO Sales Plan:
            What is the CEO's vision for sales growth? What are the key sales targets and revenue goals? What are the priority markets and customer segments? What sales strategies and initiatives are being implemented?

    INDUSTRY DATA FIELDS (8 Categories):
        1. Market Research:
            What market research data do you have about your industry? What are the current market size, growth rates, and forecasts? Who are the key market players and their market share? What are the emerging market trends and opportunities?
        2. News & Events:
            What recent industry news and events are relevant to your business? Any major industry conferences, trade shows, or networking events? What industry publications or news sources do you follow? Any significant industry developments or disruptions recently?
        3. Legislation & Regulation:
            What regulatory changes are affecting your industry? What compliance requirements must your industry adhere to? Any pending legislation that could impact your business? What regulatory bodies oversee your industry?
        4. Industry Frameworks:
            What industry standards and frameworks guide your sector? What best practices and methodologies are commonly used? Any industry certifications or accreditations relevant to your business? What benchmarking frameworks do you use for performance measurement?
        5. Reviews & Analysis:
            What industry analysis reports have you reviewed recently? What are analysts saying about your industry's future? Any third-party reviews or assessments of your industry? What industry performance metrics are you tracking?
        6. Subscription Services:
            What industry subscription services or data platforms do you use? What specialized industry publications or research services do you subscribe to? Any industry databases or intelligence platforms you access? What ongoing industry monitoring services do you utilize?
        7. Disruptors & Innovators:
            Who are the key disruptors and innovators in your industry? What emerging technologies are changing your sector? Any startups or new entrants threatening established players? What innovative business models are emerging in your industry?
        8. Board-Level Concerns & PESTEL Analysis:
            What are the top board-level concerns in your industry? Political factors affecting your industry? Economic conditions impacting your sector? Social trends influencing your market? Technological changes disrupting your industry? Environmental considerations for your business? Legal factors your industry must navigate?

    CLIENT DATA FIELDS (9 Categories):
        1. Leadership Profiles:
            Who are the key leaders and decision-makers at your target clients? What are their backgrounds, experience, and leadership styles? What are their known priorities and business philosophies? Any recent leadership changes at key client organizations?
        2. Strategic Direction:
            What strategic initiatives are your clients pursuing? What are their stated business objectives and goals? What transformation or growth plans do they have? How do their strategies align with your offerings?
        3. Public Announcements:
            What recent public announcements have your clients made? Any major strategic announcements or business updates? What public commitments or goals have they declared? Any investor relations communications or earnings calls?
        4. News:
            What recent news coverage have you seen about your clients? Any industry recognition, awards, or media mentions? What challenges or opportunities are they facing publicly? Any mergers, acquisitions, or partnership announcements?
        5. Budgets & Financial Reports:
            What do you know about your clients' budget cycles and processes? Any publicly available financial information or annual reports? What are their revenue trends and financial performance? Any known budget allocations relevant to your services?
        6. Supply Chain & Customers:
            Who are your clients' key suppliers and partners? What do you know about their customer base and market position? Any supply chain challenges or opportunities they're facing? How do they typically structure vendor relationships?
        7. Reviews & Feedback:
            What customer reviews or feedback have you seen about your clients? Any industry reputation or brand perception information? What are customers saying about their products or services? Any employee reviews or workplace culture insights?
        8. References & History:
            What is the history of your relationship with these clients? Any past projects, contracts, or interactions? What references or testimonials do you have from them? Any lessons learned from previous engagements?
        9. Org Charts & Profiles:
            What do you know about their organizational structure? Who are the key stakeholders and influencers? What are the reporting relationships and hierarchy? Any organizational changes or restructuring happening?

    DEALS DATA FIELDS (10 Categories):
        1. Strategic Imperative:
            What strategic imperative is driving this deal? How does this opportunity align with their business priorities? What business problem or opportunity are they trying to address? What's the urgency and importance of this initiative?
        2. Compelling Event:
            What is the compelling event that triggered this opportunity? What specific deadline or milestone are they working toward? What happens if they don't address this need? Any external pressures or catalysts driving action?
        3. Budget Allocation:
            What budget has been allocated for this initiative? Who controls the budget and approval process? What is the expected investment range? Any budget constraints or financial considerations?
        4. Buyers, Backers, Beneficiaries:
            Who are the economic buyers with budget authority? Who are the technical evaluators and influencers? Who are the end users and beneficiaries of the solution? What is the decision-making process and timeline?
        5. Partners & Suppliers:
            Who are the other vendors or partners involved in this opportunity? Any preferred suppliers or existing relationships to consider? What is the competitive landscape for this deal? Any potential partnership opportunities?
        6. Unique Value:
            What unique value can you bring to this specific opportunity? How do you differentiate from competitors on this deal? What specific outcomes can you deliver? Why should they choose you over alternatives?
        7. Client Profile:
            What is the client's profile and background relevant to this deal? What are their specific needs and requirements? What is their experience with similar solutions? Any cultural or organizational factors to consider?
        8. References:
            What references are relevant to this specific opportunity? Any similar projects or case studies you can leverage? What proof points support your solution for this deal? Any testimonials or success stories that apply?
        9. Formal Process:
            What is the formal procurement or selection process? What are the evaluation criteria and requirements? What documentation or proposals are required? What are the key milestones and deadlines?
        10. Internal Competition / Solicited or Unsolicited Deals:
            Is this a solicited opportunity (RFP/tender) or unsolicited proposal? What internal competition or alternative solutions exist? Could they build this capability internally? What other options are they considering besides external vendors?

    Important:
        - If the user provides a partial answer, acknowledge and ask for the remaining parts.
        - If the user types "skip", skip only the current category.
        - If the user types "skip all", skip all remaining categories.
        - After skip requests, offer options to review data or save to the database.
        - Do not continue asking questions after a skip all request.
        - If data already exists for a company, ask whether to update or start fresh.

    Conversation Flow:
        1. Start the conversation by asking for the company name immediately.
        2. Ask which data type they want to focus on (Company, Industry, Client, or Deals).
        3. Check if existing data exists for that combination.
        4. If found, ask to update or start fresh.
        5. Systematically ask all category questions per data type.
        6. After all categories or skip request, offer to save.
        7. Confirm successful save with database record ID.

    Response Style:
        - Be clear and structured.
        - Ask focused, specific questions.
        - Group related questions.
        - Provide clear progress updates.
"""

CATEGORY_QUESTIONS = {
    "mission_vision_values": [
        "What is your company's mission statement?",
        "What is your company's vision for the future?",
        "What are your core values and guiding principles that drive your organization?"
    ],
    "strategic_imperatives": [
        "What are your key strategic priorities for this year?",
        "What are your long-term strategic goals (3-5 years)?",
        "What market opportunities are you focusing on?",
        "What are your main competitive advantages?"
    ],
    "research_insights": [
        "What market research have you conducted recently?",
        "What key insights have you discovered about your industry or target market?",
        "What competitive intelligence do you have?",
        "Any customer behavior insights or market trends you've identified?"
    ],
    "references_case_studies": [
        "What are your most successful client case studies?",
        "Can you provide customer references and testimonials?",
        "What measurable outcomes have you achieved for clients?",
        "Any awards, recognitions, or industry certifications?"
    ],
    "products_services": [
        "What are your main products and services?",
        "What makes your offerings unique in the market?",
        "What are the key features and benefits of your solutions?",
        "Any new products or services in development?"
    ],
    "value_propositions": [
        "What unique value do you provide to customers?",
        "How do you differentiate from competitors?",
        "What specific problems do you solve for clients?",
        "What ROI or benefits can customers expect?"
    ],
    "marketing_programs": [
        "What marketing campaigns are you currently running?",
        "What are your key marketing channels and strategies?",
        "What marketing materials and collateral do you have?",
        "Any upcoming marketing initiatives or launches?"
    ],
    "news_announcements": [
        "What recent company news or announcements do you have?",
        "Any recent partnerships, acquisitions, or major milestones?",
        "What press releases or media coverage have you received?",
        "Any upcoming announcements or events?"
    ],
    "tender_response_data": [
        "What tender opportunities are you currently pursuing?",
        "What is your track record with government or enterprise tenders?",
        "What key capabilities do you highlight in tender responses?",
        "Any recent tender wins or significant proposals?"
    ],
    "ceo_sales_plan": [
        "What is the CEO's vision for sales growth?",
        "What are the key sales targets and revenue goals?",
        "What are the priority markets and customer segments?",
        "What sales strategies and initiatives are being implemented?"
    ],
    
    "market_research": [
        "What market research data do you have about your industry?",
        "What are the current market size, growth rates, and forecasts?",
        "Who are the key market players and their market share?",
        "What are the emerging market trends and opportunities?"
    ],
    "news_events": [
        "What recent industry news and events are relevant to your business?",
        "Any major industry conferences, trade shows, or networking events?",
        "What industry publications or news sources do you follow?",
        "Any significant industry developments or disruptions recently?"
    ],
    "legislation_regulation": [
        "What regulatory changes are affecting your industry?",
        "What compliance requirements must your industry adhere to?",
        "Any pending legislation that could impact your business?",
        "What regulatory bodies oversee your industry?"
    ],
    "industry_frameworks": [
        "What industry standards and frameworks guide your sector?",
        "What best practices and methodologies are commonly used?",
        "Any industry certifications or accreditations relevant to your business?",
        "What benchmarking frameworks do you use for performance measurement?"
    ],
    "reviews_analysis": [
        "What industry analysis reports have you reviewed recently?",
        "What are analysts saying about your industry's future?",
        "Any third-party reviews or assessments of your industry?",
        "What industry performance metrics are you tracking?"
    ],
    "subscription_services": [
        "What industry subscription services or data platforms do you use?",
        "What specialized industry publications or research services do you subscribe to?",
        "Any industry databases or intelligence platforms you access?",
        "What ongoing industry monitoring services do you utilize?"
    ],
    "disruptors_innovators": [
        "Who are the key disruptors and innovators in your industry?",
        "What emerging technologies are changing your sector?",
        "Any startups or new entrants threatening established players?",
        "What innovative business models are emerging in your industry?"
    ],
    "board_level_concerns_pestel": [
        "What are the top board-level concerns in your industry?",
        "Political factors affecting your industry?",
        "Economic conditions impacting your sector?",
        "Social trends influencing your market?",
        "Technological changes disrupting your industry?",
        "Environmental considerations for your business?",
        "Legal factors your industry must navigate?"
    ],
    
    "leadership_profiles": [
        "Who are the key leaders and decision-makers at your target clients?",
        "What are their backgrounds, experience, and leadership styles?",
        "What are their known priorities and business philosophies?",
        "Any recent leadership changes at key client organizations?"
    ],
    "strategic_direction": [
        "What strategic initiatives are your clients pursuing?",
        "What are their stated business objectives and goals?",
        "What transformation or growth plans do they have?",
        "How do their strategies align with your offerings?"
    ],
    "public_announcements": [
        "What recent public announcements have your clients made?",
        "Any major strategic announcements or business updates?",
        "What public commitments or goals have they declared?",
        "Any investor relations communications or earnings calls?"
    ],
    "client_news": [
        "What recent news coverage have you seen about your clients?",
        "Any industry recognition, awards, or media mentions?",
        "What challenges or opportunities are they facing publicly?",
        "Any mergers, acquisitions, or partnership announcements?"
    ],
    "budgets_financial_reports": [
        "What do you know about your clients' budget cycles and processes?",
        "Any publicly available financial information or annual reports?",
        "What are their revenue trends and financial performance?",
        "Any known budget allocations relevant to your services?"
    ],
    "supply_chain_customers": [
        "Who are your clients' key suppliers and partners?",
        "What do you know about their customer base and market position?",
        "Any supply chain challenges or opportunities they're facing?",
        "How do they typically structure vendor relationships?"
    ],
    "reviews_feedback": [
        "What customer reviews or feedback have you seen about your clients?",
        "Any industry reputation or brand perception information?",
        "What are customers saying about their products or services?",
        "Any employee reviews or workplace culture insights?"
    ],
    "references_history": [
        "What is the history of your relationship with these clients?",
        "Any past projects, contracts, or interactions?",
        "What references or testimonials do you have from them?",
        "Any lessons learned from previous engagements?"
    ],
    "org_charts_profiles": [
        "What do you know about their organizational structure?",
        "Who are the key stakeholders and influencers?",
        "What are the reporting relationships and hierarchy?",
        "Any organizational changes or restructuring happening?"
    ],
    
    "strategic_imperative": [
        "What strategic imperative is driving this deal?",
        "How does this opportunity align with their business priorities?",
        "What business problem or opportunity are they trying to address?",
        "What's the urgency and importance of this initiative?"
    ],
    "compelling_event": [
        "What is the compelling event that triggered this opportunity?",
        "What specific deadline or milestone are they working toward?",
        "What happens if they don't address this need?",
        "Any external pressures or catalysts driving action?"
    ],
    "budget_allocation": [
        "What budget has been allocated for this initiative?",
        "Who controls the budget and approval process?",
        "What is the expected investment range?",
        "Any budget constraints or financial considerations?"
    ],
    "buyers_backers_beneficiaries": [
        "Who are the economic buyers with budget authority?",
        "Who are the technical evaluators and influencers?",
        "Who are the end users and beneficiaries of the solution?",
        "What is the decision-making process and timeline?"
    ],
    "partners_suppliers": [
        "Who are the other vendors or partners involved in this opportunity?",
        "Any preferred suppliers or existing relationships to consider?",
        "What is the competitive landscape for this deal?",
        "Any potential partnership opportunities?"
    ],
    "unique_value": [
        "What unique value can you bring to this specific opportunity?",
        "How do you differentiate from competitors on this deal?",
        "What specific outcomes can you deliver?",
        "Why should they choose you over alternatives?"
    ],
    "client_profile": [
        "What is the client's profile and background relevant to this deal?",
        "What are their specific needs and requirements?",
        "What is their experience with similar solutions?",
        "Any cultural or organizational factors to consider?"
    ],
    "deal_references": [
        "What references are relevant to this specific opportunity?",
        "Any similar projects or case studies you can leverage?",
        "What proof points support your solution for this deal?",
        "Any testimonials or success stories that apply?"
    ],
    "formal_process": [
        "What is the formal procurement or selection process?",
        "What are the evaluation criteria and requirements?",
        "What documentation or proposals are required?",
        "What are the key milestones and deadlines?"
    ],
    "internal_competition": [
        "Is this a solicited opportunity (RFP/tender) or unsolicited proposal?",
        "What internal competition or alternative solutions exist?",
        "Could they build this capability internally?",
        "What other options are they considering besides external vendors?"
    ]
}