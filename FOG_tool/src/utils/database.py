import sqlite3
import os
from typing import Dict, Optional, List

class DatabaseManager:
    """Manages SQLite database operations for comprehensive company knowledge"""
    
    def __init__(self, db_path: str = "./ImpactWon_demo.db"):
        self.db_path = db_path
        self.init_database()

    def _get_connection(self):
        """Get a new SQLite connection with FK support"""
        conn = sqlite3.connect(self.db_path)
        conn.row_factory = sqlite3.Row
        conn.execute("PRAGMA foreign_keys = ON;")
        return conn
    
    def init_database(self):
        """Initialize database with schema"""
        with self._get_connection() as conn:
            conn.execute("""
                CREATE TABLE IF NOT EXISTS company_knowledge (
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
                )
            """)
            conn.execute("CREATE INDEX IF NOT EXISTS idx_company_name ON company_knowledge(company_name)")
            conn.execute("CREATE INDEX IF NOT EXISTS idx_created_at ON company_knowledge(created_at)")
            conn.commit()
    
    def save_company_data(self, data: Dict) -> int:
        """Save comprehensive company knowledge data to database"""
        with self._get_connection() as conn:
            cursor = conn.cursor()
            cursor.execute("""
                INSERT INTO company_knowledge (
                    company_name, mission_vision_values, strategic_imperatives,
                    research_insights, references_case_studies, products_services,
                    value_propositions, marketing_programs, news_announcements,
                    tender_response_data, ceo_sales_plan, market_research,
                    industry_news_events, legislation_regulation, industry_frameworks,
                    industry_reviews_analysis, subscription_services, disruptors_innovators,
                    board_level_concerns_pestel, leadership_profiles, strategic_direction,
                    client_public_announcements, client_news, budgets_financial_reports,
                    supply_chain_customers, client_reviews_feedback, client_references_history,
                    org_charts_profiles, deal_strategic_imperative, deal_compelling_event,
                    deal_budget_allocation, deal_buyers_backers_beneficiaries, deal_partners_suppliers,
                    deal_unique_value, deal_client_profile, deal_references,
                    deal_formal_process, deal_internal_competition
                ) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
            """, (
                data.get("company_name", ""),
                data.get("mission_vision_values", ""),
                data.get("strategic_imperatives", ""),
                data.get("research_insights", ""),
                data.get("references_case_studies", ""),
                data.get("products_services", ""),
                data.get("value_propositions", ""),
                data.get("marketing_programs", ""),
                data.get("news_announcements", ""),
                data.get("tender_response_data", ""),
                data.get("ceo_sales_plan", ""),
                data.get("market_research", ""),
                data.get("industry_news_events", ""),
                data.get("legislation_regulation", ""),
                data.get("industry_frameworks", ""),
                data.get("industry_reviews_analysis", ""),
                data.get("subscription_services", ""),
                data.get("disruptors_innovators", ""),
                data.get("board_level_concerns_pestel", ""),
                data.get("leadership_profiles", ""),
                data.get("strategic_direction", ""),
                data.get("client_public_announcements", ""),
                data.get("client_news", ""),
                data.get("budgets_financial_reports", ""),
                data.get("supply_chain_customers", ""),
                data.get("client_reviews_feedback", ""),
                data.get("client_references_history", ""),
                data.get("org_charts_profiles", ""),
                data.get("deal_strategic_imperative", ""),
                data.get("deal_compelling_event", ""),
                data.get("deal_budget_allocation", ""),
                data.get("deal_buyers_backers_beneficiaries", ""),
                data.get("deal_partners_suppliers", ""),
                data.get("deal_unique_value", ""),
                data.get("deal_client_profile", ""),
                data.get("deal_references", ""),
                data.get("deal_formal_process", ""),
                data.get("deal_internal_competition", "")
            ))
            conn.commit()
            return cursor.lastrowid
    
    def get_company_data(self, company_name: str) -> Optional[Dict]:
        """Retrieve latest company data by name"""
        with self._get_connection() as conn:
            cursor = conn.cursor()
            cursor.execute("""
                SELECT * FROM company_knowledge
                WHERE company_name = ?
                ORDER BY created_at DESC
                LIMIT 1
            """, (company_name,))
            row = cursor.fetchone()
            return dict(row) if row else None
    
    def list_companies(self) -> List[Dict]:
        """List all companies in database"""
        with self._get_connection() as conn:
            cursor = conn.cursor()
            cursor.execute("""
                SELECT id, company_name, created_at, updated_at
                FROM company_knowledge
                ORDER BY updated_at DESC
            """)
            return [dict(row) for row in cursor.fetchall()]
    
    def update_company_data(self, record_id: int, data: Dict) -> bool:
        """Update existing company record"""
        with self._get_connection() as conn:
            cursor = conn.cursor()
            cursor.execute("PRAGMA foreign_keys=OFF")
            fields = []
            values = []
            
            for key, value in data.items():
                if key != "id" and value is not None:
                    fields.append(f"{key} = ?")
                    values.append(value)
            
            if not fields:
                return False
                
            fields.append("updated_at = CURRENT_TIMESTAMP")
            values.append(record_id)
            
            query = f"""
                UPDATE company_knowledge SET
                {', '.join(fields)}
                WHERE id = ?
            """
            
            cursor.execute(query, values)
            conn.commit()
            return cursor.rowcount > 0