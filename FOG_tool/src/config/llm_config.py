import os
from pydantic import SecretStr
from langchain_google_genai import ChatGoogleGenerativeAI
from langfuse.langchain import CallbackHandler
from dotenv import load_dotenv

load_dotenv()

class LLMConfig:
    @staticmethod
    def get_gemini():
        api_key = os.getenv("GEMINI_API_KEY")
        if not api_key:
            raise ValueError("Gemini API key not found in environment variables")
        
        langfuse_handler = CallbackHandler()
        return ChatGoogleGenerativeAI(
            model="gemini-2.0-flash",
            google_api_key=SecretStr(api_key),
            temperature=0.7,
            callbacks=[langfuse_handler],
        )
