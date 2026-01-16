import os
import logging
import certifi
import re
from sendgrid import SendGridAPIClient
from sendgrid.helpers.mail import Mail, CustomArg, To

os.environ["SSL_CERT_FILE"] = certifi.where()
logger = logging.getLogger(__name__)

class EmailService:
    def __init__(self, api_key: str | None = None, from_email: str | None = None):
        self.api_key = api_key or os.getenv("SENDGRID_API_KEY")
        self.from_email = from_email or os.getenv("SENDER_EMAIL")
        self.sender_name = os.getenv("SENDER_NAME", "Support Team")
        
        if not self.api_key:
            raise ValueError("SENDGRID_API_KEY is not set.")
        if not self.from_email:
            raise ValueError("SENDER_EMAIL is not set.")
        
        self._client = SendGridAPIClient(self.api_key)
    
    def validate_email(self, email: str) -> bool:
        """Validate email format using regex"""
        pattern = r'^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$'
        return re.match(pattern, email) is not None
    
    def send_email(self, message: Mail):
        try:
            response = self._client.send(message)
            logger.info("Email sent. Status: %s", response.status_code)
            logger.debug("Email response body: %s", response.body)
            logger.debug("Email response headers: %s", response.headers)
            
            message_id = None
            if response.headers:
                message_id = response.headers.get("X-Message-Id")
                if not message_id:
                    for key, value in response.headers.items():
                        if key.lower() == "x-message-id":
                            message_id = value
                            break
            
            if message_id:
                response.message_id = message_id
                logger.debug(f"Extracted message ID: {message_id}")
            
            return response
        except Exception as exc:
            logger.exception("Failed to send email: %s", exc)
            return None
    
    def send_form_email(self, to_email: str, user_name: str, form_url: str, form_id: str):
        # Validate email format
        if not self.validate_email(to_email):
            logger.error(f"Invalid email format: {to_email}")
            raise ValueError(f"Invalid email format: {to_email}")
        
        logger.info(f"Preparing to send form email to: {to_email} for user: {user_name}")
        
        subject = "Your Personalized Payment Form - Action Required"
        
        html_content = f"""
        <!DOCTYPE html>
        <html>
        <head>
            <style>
                body {{
                    font-family: Arial, sans-serif;
                    line-height: 1.6;
                    color: #333;
                    max-width: 600px;
                    margin: 0 auto;
                    padding: 20px;
                }}
                .header {{
                    background-color: #4CAF50;
                    color: white;
                    padding: 20px;
                    text-align: center;
                    border-radius: 5px;
                }}
                .content {{
                    padding: 20px;
                    background-color: #f9f9f9;
                    margin-top: 20px;
                    border-radius: 5px;
                }}
                .cta-button {{
                    display: inline-block;
                    padding: 15px 30px;
                    background-color: #4CAF50;
                    color: white;
                    text-decoration: none;
                    border-radius: 5px;
                    margin: 20px 0;
                    font-weight: bold;
                }}
                .info-box {{
                    background-color: #e8f5e9;
                    border-left: 4px solid #4CAF50;
                    padding: 15px;
                    margin: 20px 0;
                }}
                .footer {{
                    margin-top: 30px;
                    text-align: center;
                    color: #777;
                    font-size: 12px;
                }}
            </style>
        </head>
        <body>
            <div class="header">
                <h1>Hello, {user_name}!</h1>
            </div>

            <div class="content">
                <h2>Your Personalized Form is Ready</h2>

                <p>We've prepared a custom form with your payment link included. This form is specifically created for you.</p>

                <div class="info-box">
                    <strong>📋 What's included:</strong>
                    <ul style="margin: 10px 0;">
                        <li>Your personalized payment link</li>
                        <li>Pre-filled information where applicable</li>
                        <li>Secure submission process</li>
                    </ul>
                </div>

                <center>
                    <a href="{form_url}" class="cta-button">
                        📝 Open Your Form
                    </a>
                </center>

                <p><strong>Next Steps:</strong></p>
                <ol>
                    <li>Click the button above to access your personalized form</li>
                    <li>Review the payment link provided in the form</li>
                    <li>Complete and submit the form</li>
                </ol>

                <p>If you have any questions or need assistance, please don't hesitate to reach out to us.</p>

                <p>Best regards,<br>
                <strong>{self.sender_name}</strong></p>
            </div>

            <div class="footer">
                <p>This is a personalized form created specifically for you.</p>
                <p>Form Reference: {form_id[:8]}</p>
                <p>&copy; 2024 Morgan Management Group</p>
            </div>
        </body>
        </html>
        """
        
        # Create proper SendGrid email objects
        # Use To object for recipient as required by SendGrid
        to_email_obj = To(to_email, user_name)
        
        logger.debug(f"From email: {self.from_email}, To email: {to_email}")
        
        message = Mail(
            from_email=(self.from_email, self.sender_name),
            to_emails=to_email_obj,
            subject=subject,
            html_content=html_content,
        )
        
        message.custom_arg = [
            CustomArg(key="form_id", value=form_id),
            CustomArg(key="user_email", value=to_email)
        ]
        
        response = self.send_email(message)
        logger.info(f"Form email sent to {to_email}")
        return response