import time
from langchain_google_genai import ChatGoogleGenerativeAI
from langgraph.prebuilt import create_react_agent

GOOGLE_API_KEY = "AIzaSyDUVWbyHmn2MmJB3lSXph7q8UJ0M4rgJWQ"

llm = ChatGoogleGenerativeAI(
    model="gemini-2.0-flash",
    google_api_key=GOOGLE_API_KEY
)

agent = create_react_agent(
    model=llm,
    tools=[],
    prompt="You are an intelligent assistant that answers questions."
)

input_prompt = "What is the capital of India?"
start_time = time.time()

response = agent.invoke({"messages": [{"role": "user", "content": input_prompt}]})

latency = time.time() - start_time
ai_message = response['messages'][-1]
print("AI Message:", ai_message)
usage_info = getattr(ai_message, "usage_metadata", {})
print(usage_info)
input_tokens = usage_info.get('input_tokens', 0)
output_tokens = usage_info.get('output_tokens', 0)
total_tokens = usage_info.get('total_tokens', input_tokens + output_tokens)


print("Response:", response)
# print(f"Input Tokens: {input_tokens}, Output Tokens: {output_tokens}, Total Tokens: {total_tokens}, Latency: {latency:.2f} seconds")

