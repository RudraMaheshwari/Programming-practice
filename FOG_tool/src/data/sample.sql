CREATE TABLE company_knowledge (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    company_name TEXT NOT NULL,

    -- Company Data Fields
    mission_vision_values TEXT,
    strategic_imperatives TEXT,
    research_insights TEXT,
    references_case_studies TEXT,
    products_services TEXT,
    value_propositions TEXT,
    marketing_programs TEXT,
    news_announcements TEXT,
    tender_response_data TEXT,
    ceo_sales_plan TEXT,

    -- Industry Data Fields
    market_research TEXT,
    industry_news_events TEXT,
    legislation_regulation TEXT,
    industry_frameworks TEXT,
    industry_reviews_analysis TEXT,
    subscription_services TEXT,
    disruptors_innovators TEXT,
    board_level_concerns_pestel TEXT,

    -- Client Data Fields
    leadership_profiles TEXT,
    strategic_direction TEXT,
    client_public_announcements TEXT,
    client_news TEXT,
    budgets_financial_reports TEXT,
    supply_chain_customers TEXT,
    client_reviews_feedback TEXT,
    client_references_history TEXT,
    org_charts_profiles TEXT,

    -- Deals Data Fields
    deal_strategic_imperative TEXT,
    deal_compelling_event TEXT,
    deal_budget_allocation TEXT,
    deal_buyers_backers_beneficiaries TEXT,
    deal_partners_suppliers TEXT,
    deal_unique_value TEXT,
    deal_client_profile TEXT,
    deal_references TEXT,
    deal_formal_process TEXT,
    deal_internal_competition TEXT,

    -- Metadata
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- Useful Indexes
CREATE INDEX idx_company_name ON company_knowledge(company_name);
CREATE INDEX idx_created_at ON company_knowledge(created_at);
