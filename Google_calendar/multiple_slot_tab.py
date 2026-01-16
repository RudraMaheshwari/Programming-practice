import streamlit as st
from google.oauth2.credentials import Credentials
from google_auth_oauthlib.flow import InstalledAppFlow
from google.auth.transport.requests import Request
from googleapiclient.discovery import build
import pickle
import os
from datetime import datetime, timedelta
import pytz
from urllib.parse import quote

# If modifying these scopes, delete the file token.pickle.
SCOPES = ['https://www.googleapis.com/auth/calendar']

def get_calendar_service():
    """Authenticates and returns Google Calendar service."""
    creds = None
    
    if os.path.exists('token.pickle'):
        with open('token.pickle', 'rb') as token:
            creds = pickle.load(token)
    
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
        
        with open('token.pickle', 'wb') as token:
            pickle.dump(creds, token)
    
    return build('calendar', 'v3', credentials=creds)

def create_event(service, summary, start_time, end_time, description="", timezone='Asia/Kolkata'):
    """Creates a calendar event and returns the event link and event ID."""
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
    return event.get('htmlLink'), event.get('id')

def generate_add_to_calendar_link(event_title, start_time, end_time, description="", timezone='Asia/Kolkata'):
    """Generates a Google Calendar 'Add to Calendar' link that works for anyone."""
    # Format: YYYYMMDDTHHmmssZ
    start_str = start_time.strftime('%Y%m%dT%H%M%S')
    end_str = end_time.strftime('%Y%m%dT%H%M%S')
    
    # Build the URL
    base_url = "https://calendar.google.com/calendar/render"
    params = f"action=TEMPLATE&text={quote(event_title)}&dates={start_str}/{end_str}"
    
    if description:
        params += f"&details={quote(description)}"
    
    params += f"&ctz={timezone}"
    
    return f"{base_url}?{params}"

def main():
    st.set_page_config(page_title="Google Calendar Booking", page_icon="📅", layout="wide")
    
    st.title("📅 Google Calendar Multi-Slot Booking")
    st.markdown("---")
    
    if 'authenticated' not in st.session_state:
        st.session_state.authenticated = False
    
    # Sidebar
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
    
    if not st.session_state.authenticated:
        st.info("👈 Please connect to Google Calendar using the sidebar")
        return
    
    # Create tabs for different booking methods
    tab1, tab2 = st.tabs(["📅 Single Event", "🗓️ Multiple Slots"])
    
    with tab1:
        st.header("Create Single Event")
        single_event_form()
    
    with tab2:
        st.header("Create Multiple Time Slots")
        st.info("💡 Create multiple time slots and generate a single shareable link for all slots")
        multiple_slots_form()

def single_event_form():
    """Form for creating a single event."""
    col1, col2 = st.columns(2)
    
    with col1:
        event_title = st.text_input("Event Title", placeholder="e.g., Team Meeting", key="single_title")
        event_description = st.text_area("Description", placeholder="Add event details...", key="single_desc")
        
    with col2:
        event_date = st.date_input("Event Date", min_value=datetime.now().date(), key="single_date")
        
        time_col1, time_col2 = st.columns(2)
        with time_col1:
            start_time = st.time_input("Start Time", value=datetime.now().time(), key="single_start")
        with time_col2:
            duration = st.selectbox("Duration (minutes)", [15, 30, 45, 60, 90, 120], index=2, key="single_duration")
    
    timezone = st.selectbox("Timezone", ['Asia/Kolkata', 'UTC', 'America/New_York', 'Europe/London'], index=0, key="single_tz")
    
    link_type = st.radio(
        "Link Type",
        ["My Calendar Link (Only you can see)", "Universal 'Add to Calendar' Link (Anyone can add)"],
        key="single_link_type"
    )
    
    st.markdown("---")
    
    if st.button("📅 Create Event", type="primary", use_container_width=True, key="single_create"):
        if not event_title:
            st.warning("⚠️ Please enter an event title")
            return
        
        try:
            start_datetime = datetime.combine(event_date, start_time)
            start_datetime = pytz.timezone(timezone).localize(start_datetime)
            end_datetime = start_datetime + timedelta(minutes=duration)
            
            if "Only you" in link_type:
                with st.spinner("Creating event in your calendar..."):
                    event_link, _ = create_event(
                        st.session_state.service,
                        event_title,
                        start_datetime,
                        end_datetime,
                        event_description,
                        timezone
                    )
                
                st.success("✅ Event created in your calendar!")
                st.markdown("### 🔗 Your Calendar Link")
                st.code(event_link, language=None)
                st.link_button("Open in Google Calendar", event_link, use_container_width=True)
            else:
                universal_link = generate_add_to_calendar_link(
                    event_title,
                    start_datetime,
                    end_datetime,
                    event_description,
                    timezone
                )
                
                st.success("✅ Universal link generated!")
                st.markdown("### 🔗 Shareable 'Add to Calendar' Link")
                st.info("Anyone with this link can add this event to their own Google Calendar")
                st.code(universal_link, language=None)
                st.link_button("Preview Link", universal_link, use_container_width=True)
            
            st.balloons()
            
        except Exception as e:
            st.error(f"❌ Error: {str(e)}")

def multiple_slots_form():
    """Form for creating multiple slots."""
    event_title = st.text_input("Event Title (same for all slots)", placeholder="e.g., Consultation Session", key="multi_title")
    event_description = st.text_area("Description", placeholder="Add event details...", key="multi_desc")
    
    col1, col2 = st.columns(2)
    
    with col1:
        base_date = st.date_input("Base Date", min_value=datetime.now().date(), key="multi_date")
        timezone = st.selectbox("Timezone", ['Asia/Kolkata', 'UTC', 'America/New_York', 'Europe/London'], index=0, key="multi_tz")
    
    with col2:
        slot_duration = st.selectbox("Slot Duration (minutes)", [15, 30, 45, 60, 90, 120], index=1, key="multi_duration")
        num_slots = st.number_input("Number of Slots", min_value=2, max_value=10, value=3, key="multi_num")
    
    st.markdown("### ⏰ Define Time Slots")
    
    slots = []
    for i in range(num_slots):
        col_a, col_b = st.columns([1, 2])
        with col_a:
            slot_time = st.time_input(f"Slot {i+1} Start Time", value=datetime.now().replace(hour=9+i, minute=0).time(), key=f"slot_time_{i}")
        with col_b:
            same_day = st.checkbox(f"Same day", value=True, key=f"same_day_{i}")
            if not same_day:
                slot_date = st.date_input(f"Date for Slot {i+1}", value=base_date, key=f"slot_date_{i}")
            else:
                slot_date = base_date
        
        slots.append((slot_date, slot_time))
    
    link_type = st.radio(
        "Link Type",
        ["Create in My Calendar (separate events)", "Generate Universal Links (anyone can add)"],
        key="multi_link_type"
    )
    
    st.markdown("---")
    
    if st.button("📅 Create All Slots", type="primary", use_container_width=True, key="multi_create"):
        if not event_title:
            st.warning("⚠️ Please enter an event title")
            return
        
        try:
            generated_links = []
            
            if "My Calendar" in link_type:
                with st.spinner(f"Creating {num_slots} events in your calendar..."):
                    for idx, (slot_date, slot_time) in enumerate(slots):
                        start_datetime = datetime.combine(slot_date, slot_time)
                        start_datetime = pytz.timezone(timezone).localize(start_datetime)
                        end_datetime = start_datetime + timedelta(minutes=slot_duration)
                        
                        event_link, _ = create_event(
                            st.session_state.service,
                            f"{event_title} - Slot {idx+1}",
                            start_datetime,
                            end_datetime,
                            event_description,
                            timezone
                        )
                        generated_links.append({
                            'slot': idx+1,
                            'datetime': start_datetime.strftime('%Y-%m-%d %H:%M'),
                            'link': event_link
                        })
                
                st.success(f"✅ Created {num_slots} events in your calendar!")
                
            else:
                for idx, (slot_date, slot_time) in enumerate(slots):
                    start_datetime = datetime.combine(slot_date, slot_time)
                    start_datetime = pytz.timezone(timezone).localize(start_datetime)
                    end_datetime = start_datetime + timedelta(minutes=slot_duration)
                    
                    universal_link = generate_add_to_calendar_link(
                        f"{event_title} - Slot {idx+1}",
                        start_datetime,
                        end_datetime,
                        event_description,
                        timezone
                    )
                    generated_links.append({
                        'slot': idx+1,
                        'datetime': start_datetime.strftime('%Y-%m-%d %H:%M'),
                        'link': universal_link
                    })
                
                st.success(f"✅ Generated {num_slots} shareable links!")
            
            st.markdown("### 🔗 All Slot Links")
            
            for link_info in generated_links:
                with st.expander(f"Slot {link_info['slot']} - {link_info['datetime']}", expanded=True):
                    st.code(link_info['link'], language=None)
                    st.link_button(f"Open Slot {link_info['slot']}", link_info['link'], key=f"btn_{link_info['slot']}")
            
            # Create a combined text with all links
            all_links_text = f"📅 {event_title} - Available Slots:\n\n"
            for link_info in generated_links:
                all_links_text += f"Slot {link_info['slot']} ({link_info['datetime']}):\n{link_info['link']}\n\n"
            
            st.markdown("### 📋 Copy All Links")
            st.text_area("All links (copy and share)", all_links_text, height=200)
            
            st.balloons()
            
        except Exception as e:
            st.error(f"❌ Error: {str(e)}")

if __name__ == "__main__":
    main()