import os
import logging

logger = logging.getLogger(__name__)

class StripeService:
    def __init__(self, api_key: str | None = None):
        self.api_key = api_key or os.getenv("STRIPE_API_KEY")
        self.static_payment_link = os.getenv("STRIPE_PAYMENT_LINK", "https://buy.stripe.com/test_default_link")
        
        if not self.api_key:
            logger.warning("STRIPE_API_KEY is not set. Using static payment link.")
    
    def generate_payment_link(
        self, 
        user_email: str = None,
        user_name: str = None,
        amount: float = None, 
        description: str = None
    ) -> str:
        logger.info(f"Generating payment link for {user_email}")
        
        payment_link = f"{self.static_payment_link}?prefilled_email={user_email}" if user_email else self.static_payment_link
        
        logger.info(f"Payment link generated: {payment_link}")
        return payment_link