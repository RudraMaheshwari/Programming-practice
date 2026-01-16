import streamlit as st
from google.oauth2.credentials import Credentials
from google_auth_oauthlib.flow import InstalledAppFlow
from google.auth.transport.requests import Request
from googleapiclient.discovery import build
import pickle
import os
from datetime import datetime, timedelta
import pytz

# If modifying these scopes, delete the file token.pickle.
SCOPES = ['https://www.googleapis.com/auth/calendar']

def get_calendar_service():
    """Authenticates and returns Google Calendar service."""
    creds = None
    
    # The file token.pickle stores the user's access and refresh tokens
    if os.path.exists('token.pickle'):
        with open('token.pickle', 'rb') as token:
            creds = pickle.load(token)
    
    # If there are no (valid) credentials available, let the user log in
    if not creds or not creds.valid:
        if creds and creds.expired and creds.refresh_token:
            creds.refresh(Request())
        else:
            if not os.path.exists('credentials.json'):
                st.error("⚠️ credentials.json file not found! Please add your Google Cloud credentials.")
                st.stop()
            
            flow = InstalledAppFlow.from_client_secrets_file(
                'credentials.json', SCOPES)
            creds = flow.run_local_server(port=0)
        
        # Save the credentials for the next run
        with open('token.pickle', 'wb') as token:
            pickle.dump(creds, token)
    
    return build('calendar', 'v3', credentials=creds)

def create_event(service, summary, start_time, end_time, description="", timezone='Asia/Kolkata'):
    """Creates a calendar event and returns the event link."""
    event = {
        'summary': summary,
        'description': description,
        'start': {
            'dateTime': start_time.isoformat(),
            'timeZone': timezone,
        },
        'end': {
            'dateTime': end_time.isoformat(),
            'timeZone': timezone,
        },
        'reminders': {
            'useDefault': False,
            'overrides': [
                {'method': 'email', 'minutes': 24 * 60},
                {'method': 'popup', 'minutes': 30},
            ],
        },
    }
    
    event = service.events().insert(calendarId='primary', body=event).execute()
    return event.get('htmlLink')

def main():
    st.set_page_config(page_title="Google Calendar Booking", page_icon="📅", layout="wide")
    
    st.title("📅 Google Calendar Booking POC")
    st.markdown("---")
    
    # Initialize session state
    if 'authenticated' not in st.session_state:
        st.session_state.authenticated = False
    
    # Sidebar for authentication
    with st.sidebar:
        st.header("🔐 Authentication")
        if st.button("Connect to Google Calendar"):
            try:
                service = get_calendar_service()
                st.session_state.authenticated = True
                st.session_state.service = service
                st.success("✅ Connected successfully!")
            except Exception as e:
                st.error(f"❌ Authentication failed: {str(e)}")
        
        if st.session_state.authenticated:
            st.success("🟢 Connected")
        
        st.markdown("---")
        st.markdown("### 📝 Setup Instructions")
        st.markdown("""
        1. Create a project in Google Cloud Console
        2. Enable Google Calendar API
        3. Create OAuth 2.0 credentials
        4. Download as `credentials.json`
        5. Place it in the same folder as this app
        """)
    
    # Main content
    if not st.session_state.authenticated:
        st.info("👈 Please connect to Google Calendar using the sidebar")
        return
    
    # Event creation form
    st.header("Create New Calendar Event")
    
    col1, col2 = st.columns(2)
    
    with col1:
        event_title = st.text_input("Event Title", placeholder="e.g., Team Meeting")
        event_description = st.text_area("Description", placeholder="Add event details...")
        
    with col2:
        event_date = st.date_input("Event Date", min_value=datetime.now().date())
        
        time_col1, time_col2 = st.columns(2)
        with time_col1:
            start_time = st.time_input("Start Time", value=datetime.now().time())
        with time_col2:
            duration = st.selectbox("Duration (minutes)", [15, 30, 45, 60, 90, 120], index=2)
    
    timezone = st.selectbox("Timezone", ['Asia/Kolkata', 'UTC', 'America/New_York', 'Europe/London'], index=0)
    
    st.markdown("---")
    
    if st.button("📅 Create Event & Generate Link", type="primary", use_container_width=True):
        if not event_title:
            st.warning("⚠️ Please enter an event title")
            return
        
        try:
            # Combine date and time
            start_datetime = datetime.combine(event_date, start_time)
            start_datetime = pytz.timezone(timezone).localize(start_datetime)
            end_datetime = start_datetime + timedelta(minutes=duration)
            
            # Create event
            with st.spinner("Creating event..."):
                event_link = create_event(
                    st.session_state.service,
                    event_title,
                    start_datetime,
                    end_datetime,
                    event_description,
                    timezone
                )
            
            # Display success message with link
            st.success("✅ Event created successfully!")
            
            st.markdown("### 🔗 Shareable Link")
            st.code(event_link, language=None)
            
            col_a, col_b = st.columns(2)
            with col_a:
                st.link_button("Open in Google Calendar", event_link, use_container_width=True)
            with col_b:
                st.button("📋 Copy Link", on_click=lambda: st.write("Link copied!"), use_container_width=True)
            
            st.balloons()
            
        except Exception as e:
            st.error(f"❌ Error creating event: {str(e)}")

if __name__ == "__main__":
    main()