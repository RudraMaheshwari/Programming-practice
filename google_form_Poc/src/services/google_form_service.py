import os
import logging
import re
from urllib.parse import urlencode
from google.oauth2 import service_account
from googleapiclient.discovery import build
from googleapiclient.errors import HttpError

logger = logging.getLogger(__name__)

class GoogleFormService:
    SCOPES = [
        'https://www.googleapis.com/auth/forms.body',
        'https://www.googleapis.com/auth/forms.responses.readonly',
        'https://www.googleapis.com/auth/drive'
    ]
    
    def __init__(self, credentials_file: str | None = None):
        self.credentials_file = credentials_file or os.getenv("GOOGLE_CREDENTIALS_FILE", "credentials.json")
        self.credentials = None
        self.forms_service = None
        self.drive_service = None
        self._authenticate()
    
    def _authenticate(self):
        try:
            self.credentials = service_account.Credentials.from_service_account_file(
                self.credentials_file,
                scopes=self.SCOPES
            )
            self.forms_service = build('forms', 'v1', credentials=self.credentials)
            self.drive_service = build('drive', 'v3', credentials=self.credentials)
            logger.info("Successfully authenticated with Google APIs")
        except Exception as e:
            logger.error(f"Failed to authenticate: {e}")
            raise
    
    def extract_form_id(self, form_url: str) -> str:
        """
        Extract form ID from Google Forms URL.
        Note: forms.gle shortened links may not work properly.
        Use the full Google Forms URL from the form editor.
        """
        patterns = [
            r'/forms/d/e/([a-zA-Z0-9_-]+)',  # Full form URL with /e/
            r'/forms/d/([a-zA-Z0-9_-]+)',     # Form edit URL
            r'forms\.gle/([a-zA-Z0-9_-]+)',   # Shortened URL (may not work)
        ]
        
        for pattern in patterns:
            match = re.search(pattern, form_url)
            if match:
                form_id = match.group(1)
                logger.info(f"Extracted form ID: {form_id}")
                
                # Warn if using shortened URL
                if 'forms.gle' in form_url:
                    logger.warning(f"Shortened URL detected. This may not work properly. Please use the full Google Forms URL.")
                
                return form_id
        
        logger.error(f"Could not extract form ID from URL: {form_url}")
        raise ValueError(
            f"Could not extract form ID from URL: {form_url}\n"
            f"Please use a full Google Forms URL like:\n"
            f"https://docs.google.com/forms/d/e/YOUR_FORM_ID/viewform"
        )
    
    def get_form_structure(self, form_id: str) -> dict:
        try:
            form = self.forms_service.forms().get(formId=form_id).execute()
            logger.info(f"Retrieved form structure for {form_id}")
            return form
        except HttpError as e:
            logger.error(f"Error getting form structure: {e}")
            raise
    
    def extract_entry_ids_from_html(self, form_url: str) -> dict:
        """
        Scrape the published form HTML to get the actual entry IDs.
        The API returns different IDs than what the published form uses.
        """
        import requests
        from bs4 import BeautifulSoup
        
        try:
            logger.info(f"Scraping form HTML to get real entry IDs: {form_url}")
            response = requests.get(form_url)
            response.raise_for_status()
            
            # Parse HTML
            soup = BeautifulSoup(response.text, 'html.parser')
            
            # Find all data-params attributes which contain question info
            entry_mapping = {}
            data_params_elements = soup.find_all(attrs={"data-params": True})
            
            for elem in data_params_elements:
                data_params = elem.get('data-params', '')
                # Extract question ID and title from data-params
                # Format: %.@.[QUESTION_ID,"TITLE",... or %.@.[QUESTION_ID,&quot;TITLE&quot;,...
                # Try both patterns since BeautifulSoup might decode HTML entities
                match = re.search(r'\[(\d+),"([^"]+)"', data_params)
                if not match:
                    match = re.search(r'\[(\d+),&quot;([^&]+)&quot;', data_params)
                
                if match:
                    question_id = match.group(1)
                    title = match.group(2)
                    title_lower = title.lower()
                    entry_mapping[title_lower] = f"entry.{question_id}"
                    logger.info(f"Found entry ID from HTML: '{title}' -> entry.{question_id}")
            
            logger.info(f"Total entry IDs extracted from HTML: {len(entry_mapping)}")
            return entry_mapping
            
        except Exception as e:
            logger.error(f"Error scraping form HTML: {e}")
            return {}
    
    def create_prefilled_form_with_payment_link(
        self, 
        form_id: str, 
        payment_link: str,
        user_name: str = "",
        user_email: str = ""
    ) -> str:
        try:
            form = self.get_form_structure(form_id)
            
            # Get the published form ID first
            responder_uri = form.get('responderUri', '')
            published_form_id = form_id
            
            if responder_uri:
                match = re.search(r'/forms/d/e/([^/]+)', responder_uri)
                if match:
                    published_form_id = match.group(1)
                    logger.info(f"Found published form ID: {published_form_id}")
            
            # Construct the viewform URL
            if '/e/' in published_form_id or published_form_id != form_id:
                base_url = f"https://docs.google.com/forms/d/e/{published_form_id}/viewform"
            else:
                base_url = f"https://docs.google.com/forms/d/{form_id}/viewform"
            
            # Scrape the HTML to get real entry IDs
            entry_mapping = self.extract_entry_ids_from_html(base_url)
            
            prefill_params = {}
            
            # Use the HTML-scraped entry IDs instead of API question IDs
            logger.info("=== Matching fields with HTML entry IDs ===")
            for title_lower, entry_id in entry_mapping.items():
                logger.info(f"Checking field: '{title_lower}' ({entry_id})")
                
                if 'name' in title_lower and user_name:
                    prefill_params[entry_id] = user_name
                    logger.info(f"  ✓ Prefilling with user_name: {user_name}")
                elif 'email' in title_lower and user_email:
                    prefill_params[entry_id] = user_email
                    logger.info(f"  ✓ Prefilling with user_email: {user_email}")
                elif 'payment' in title_lower or 'link' in title_lower:
                    prefill_params[entry_id] = payment_link
                    logger.info(f"  ✓ Prefilling with payment_link: {payment_link}")
            
            logger.info(f"=== Total prefill params: {len(prefill_params)} ===")
            logger.info(f"Prefill params: {prefill_params}")
            
            if prefill_params:
                query_string = urlencode(prefill_params)
                prefilled_url = f"{base_url}?{query_string}"
            else:
                prefilled_url = base_url
            
            logger.info(f"Created prefilled form URL for {user_email}")
            logger.info(f"Final URL: {prefilled_url}")
            return prefilled_url
            
        except Exception as e:
            logger.error(f"Error creating prefilled form: {e}")
            base_url = f"https://docs.google.com/forms/d/{form_id}/viewform"
            return base_url
    
    def get_form_url(self, form_id: str) -> str:
        return f"https://docs.google.com/forms/d/{form_id}/viewform"
    
    def check_form_status(self, form_id: str) -> dict:
        try:
            responses = self.forms_service.forms().responses().list(
                formId=form_id
            ).execute()
            
            response_count = len(responses.get('responses', []))
            
            status = {
                "form_id": form_id,
                "submitted": response_count > 0,
                "response_count": response_count,
                "status": "submitted" if response_count > 0 else "pending"
            }
            
            logger.info(f"Form {form_id} status: {status['status']}")
            return status
        except HttpError as e:
            logger.error(f"Error checking form status: {e}")
            return {
                "form_id": form_id,
                "submitted": False,
                "response_count": 0,
                "status": "error",
                "error": str(e)
            }
    
    def get_form_responses(self, form_id: str) -> list:
        try:
            responses = self.forms_service.forms().responses().list(
                formId=form_id
            ).execute()
            return responses.get('responses', [])
        except HttpError as e:
            logger.error(f"Error getting form responses: {e}")
            return []
    
    def get_latest_response_for_user(self, form_id: str, user_email: str) -> dict | None:
        try:
            responses = self.get_form_responses(form_id)
            
            for response in responses:
                answers = response.get('answers', {})
                for answer_data in answers.values():
                    text_answers = answer_data.get('textAnswers', {})
                    for text_answer in text_answers.get('answers', []):
                        if user_email.lower() in text_answer.get('value', '').lower():
                            return response
            
            return None
        except Exception as e:
            logger.error(f"Error getting user response: {e}")
            return None