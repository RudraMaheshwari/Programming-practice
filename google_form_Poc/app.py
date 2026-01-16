import streamlit as st
import os
import logging
from dotenv import load_dotenv
from src.services.google_form_service import GoogleFormService
from src.services.email_service import EmailService
from src.services.stripe_service import StripeService

load_dotenv()

logging.basicConfig(
    level=logging.INFO,
    format='%(asctime)s - %(name)s - %(levelname)s - %(message)s'
)
logger = logging.getLogger(__name__)

st.set_page_config(
    page_title="Google Form Payment Manager",
    page_icon="📋",
    layout="wide"
)

st.title("📋 Google Form Payment Manager")
st.markdown("---")

if 'form_service' not in st.session_state:
    try:
        st.session_state.form_service = GoogleFormService()
        st.session_state.email_service = EmailService()
        st.session_state.stripe_service = StripeService()
        st.session_state.initialized = True
    except Exception as e:
        st.error(f"Failed to initialize services: {str(e)}")
        st.session_state.initialized = False

if st.session_state.get('initialized', False):
    
    tab1, tab2, tab3 = st.tabs(["📤 Send Form", "📊 Check Status", "📝 Batch Process"])
    
    with tab1:
        st.header("Send Personalized Form to User")
        
        st.info("ℹ️ **User Email** goes in the payment link. **Recipient Email** is where the form is sent.")
        st.warning("⚠️ Use the **full Google Form URL** (starts with `https://docs.google.com/forms/d/e/`), not shortened `forms.gle` links!")
        
        col1, col2 = st.columns(2)
        
        with col1:
            user_name = st.text_input("User Name", placeholder="John Doe")
            user_email = st.text_input("User Email (for payment link)", placeholder="user@example.com")
        
        with col2:
            recipient_email = st.text_input("Recipient Email (where to send)", placeholder="recipient@example.com")
            base_form_url = st.text_input(
                "Base Form URL", 
                value=os.getenv("BASE_FORM_URL", "https://docs.google.com/forms/d/1mpZqKSAFVasyAl3eUOLWi7goAZLvXG8dBRRER8xt5mw/edit")
            )
        
        if st.button("🚀 Generate & Send Form", type="primary"):
            if not user_name or not user_email or not recipient_email:
                st.error("Please fill in all fields")
            elif not recipient_email or '@' not in recipient_email:
                st.error("Please provide a valid recipient email address")
            else:
                try:
                    with st.spinner("Processing..."):
                        # Generate payment link with user email
                        payment_link = st.session_state.stripe_service.generate_payment_link(
                            user_email=user_email,
                            user_name=user_name
                        )
                        
                        # Extract form ID and validate
                        form_id = st.session_state.form_service.extract_form_id(base_form_url)
                        
                        if not form_id:
                            st.error("Invalid Google Form URL. Please provide a valid form URL.")
                        else:
                            # Create prefilled form
                            updated_form_url = st.session_state.form_service.create_prefilled_form_with_payment_link(
                                form_id=form_id,
                                payment_link=payment_link,
                                user_name=user_name,
                                user_email=user_email
                            )
                            
                            # Send email to recipient (which may be different from user_email)
                            st.session_state.email_service.send_form_email(
                                to_email=recipient_email,
                                user_name=user_name,
                                form_url=updated_form_url,
                                form_id=form_id
                            )
                            
                            st.success(f"✅ Form sent successfully to {recipient_email}")
                            
                            st.info("**Generated Details:**")
                            st.code(f"Form ID: {form_id}", language="text")
                            st.code(f"Payment Link: {payment_link}", language="text")
                            st.code(f"Payment Link contains: {user_email}", language="text")
                            st.code(f"Email sent to: {recipient_email}", language="text")
                            st.code(f"Form URL: {updated_form_url}", language="text")
                        
                except Exception as e:
                    st.error(f"Error: {str(e)}")
                    logger.error(f"Error in send form: {e}", exc_info=True)
    
    with tab2:
        st.header("Check Form Submission Status")
        
        form_id_input = st.text_input("Enter Form ID or URL")
        
        col1, col2 = st.columns(2)
        
        with col1:
            if st.button("🔍 Check Status"):
                if form_id_input:
                    try:
                        with st.spinner("Checking status..."):
                            if 'forms.gle' in form_id_input or 'docs.google.com' in form_id_input:
                                form_id = st.session_state.form_service.extract_form_id(form_id_input)
                            else:
                                form_id = form_id_input
                            
                            status = st.session_state.form_service.check_form_status(form_id)
                            
                            st.success("Status Retrieved!")
                            
                            col_a, col_b, col_c = st.columns(3)
                            
                            with col_a:
                                st.metric("Form ID", form_id[:12] + "...")
                            with col_b:
                                st.metric("Status", status['status'].upper())
                            with col_c:
                                st.metric("Responses", status['response_count'])
                            
                            if status['submitted']:
                                st.success("✅ Form has been submitted")
                            else:
                                st.warning("⏳ Form is still pending")
                                
                    except Exception as e:
                        st.error(f"Error: {str(e)}")
                else:
                    st.warning("Please enter a Form ID or URL")
        
        with col2:
            if st.button("📥 Get All Responses"):
                if form_id_input:
                    try:
                        with st.spinner("Fetching responses..."):
                            if 'forms.gle' in form_id_input or 'docs.google.com' in form_id_input:
                                form_id = st.session_state.form_service.extract_form_id(form_id_input)
                            else:
                                form_id = form_id_input
                            
                            responses = st.session_state.form_service.get_form_responses(form_id)
                            
                            if responses:
                                st.success(f"Found {len(responses)} responses")
                                
                                for idx, response in enumerate(responses, 1):
                                    with st.expander(f"Response #{idx}"):
                                        st.json(response)
                            else:
                                st.info("No responses found yet")
                                
                    except Exception as e:
                        st.error(f"Error: {str(e)}")
                else:
                    st.warning("Please enter a Form ID or URL")
    
    with tab3:
        st.header("Batch Process Multiple Users")
        
        st.markdown("Enter user details (one per line): `Name, Email`")
        
        users_text = st.text_area(
            "Users List",
            placeholder="John Doe, john@example.com\nJane Smith, jane@example.com",
            height=200
        )
        
        base_form_url_batch = st.text_input(
            "Base Form URL for Batch", 
            value=os.getenv("BASE_FORM_URL", "https://docs.google.com/forms/d/1mpZqKSAFVasyAl3eUOLWi7goAZLvXG8dBRRER8xt5mw/edit"),
            key="batch_form_url"
        )
        
        if st.button("🚀 Process Batch", type="primary"):
            if not users_text:
                st.error("Please enter user details")
            else:
                users = []
                for line in users_text.strip().split('\n'):
                    if ',' in line:
                        parts = line.split(',')
                        if len(parts) >= 2:
                            users.append({
                                'name': parts[0].strip(),
                                'email': parts[1].strip()
                            })
                
                if not users:
                    st.error("No valid users found. Format: Name, Email")
                else:
                    st.info(f"Processing {len(users)} users...")
                    
                    progress_bar = st.progress(0)
                    status_container = st.empty()
                    
                    results = []
                    
                    for idx, user in enumerate(users):
                        try:
                            payment_link = st.session_state.stripe_service.generate_payment_link(
                                user_email=user['email'],
                                user_name=user['name']
                            )
                            
                            form_id = st.session_state.form_service.extract_form_id(base_form_url_batch)
                            
                            updated_form_url = st.session_state.form_service.create_prefilled_form_with_payment_link(
                                form_id=form_id,
                                payment_link=payment_link,
                                user_name=user['name'],
                                user_email=user['email']
                            )
                            
                            st.session_state.email_service.send_form_email(
                                to_email=user['email'],
                                user_name=user['name'],
                                form_url=updated_form_url,
                                form_id=form_id
                            )
                            
                            results.append({
                                'name': user['name'],
                                'email': user['email'],
                                'status': 'Success',
                                'form_url': updated_form_url
                            })
                            
                        except Exception as e:
                            results.append({
                                'name': user['name'],
                                'email': user['email'],
                                'status': f'Failed: {str(e)}',
                                'form_url': 'N/A'
                            })
                        
                        progress_bar.progress((idx + 1) / len(users))
                        status_container.text(f"Processed {idx + 1}/{len(users)} users")
                    
                    st.success(f"✅ Batch processing complete!")
                    
                    st.subheader("Results Summary")
                    
                    success_count = sum(1 for r in results if r['status'] == 'Success')
                    fail_count = len(results) - success_count
                    
                    col1, col2, col3 = st.columns(3)
                    with col1:
                        st.metric("Total Processed", len(results))
                    with col2:
                        st.metric("Successful", success_count)
                    with col3:
                        st.metric("Failed", fail_count)
                    
                    st.subheader("Detailed Results")
                    for result in results:
                        with st.expander(f"{result['name']} - {result['email']}"):
                            st.write(f"**Status:** {result['status']}")
                            if result['form_url'] != 'N/A':
                                st.code(result['form_url'], language="text")

else:
    st.error("⚠️ Failed to initialize services. Please check your credentials and configuration.")
    st.info("Make sure you have:")
    st.markdown("""
    - `credentials.json` file in the project root
    - `.env` file with all required variables
    - All required API keys configured
    """)