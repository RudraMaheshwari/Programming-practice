from src.config.metrics import log_metrics
import time

def invoke_with_metrics(self, llm, prompt_text, agent_name="ConversationalCoach"):
    start_time = time.time()
    result = llm.invoke(prompt_text)
    latency = time.time() - start_time

    usage_info = getattr(result, "response_metadata", {}).get("usage_metadata", {})
    input_tokens = usage_info.get('input_tokens', 0)
    output_tokens = usage_info.get('output_tokens', 0)
    total_tokens = usage_info.get('total_tokens', input_tokens + output_tokens)

    log_metrics(
        agent_name=agent_name,
        input_tokens=input_tokens,
        output_tokens=output_tokens,
        latency=latency,
        total_tokens=total_tokens
    )

    return result
