import time
import json
from datetime import datetime
from pathlib import Path

METRICS_DIR = Path(__file__).parent.parent / "data" / "log_metrices"
METRICS_DIR.mkdir(parents=True, exist_ok=True)
METRICS_FILE = METRICS_DIR / "llm_metrics.json"

def log_metrics(agent_name, input_tokens, output_tokens, latency):
    entry = {
        "timestamp": datetime.utcnow().isoformat(),
        "agent": agent_name,
        "input_tokens": input_tokens,
        "output_tokens": output_tokens,
        "total_tokens": input_tokens + output_tokens,
        "latency": latency
    }
    try:
        data = []
        if METRICS_FILE.exists():
            with open(METRICS_FILE, "r", encoding="utf-8") as f:
                data = json.load(f) or []
        data.append(entry)
        with open(METRICS_FILE, "w", encoding="utf-8") as f:
            json.dump(data, f, indent=2)
    except Exception as e:
        print(f"Error logging metrics: {e}")

def get_all_metrics():
    if METRICS_FILE.exists():
        try:
            with open(METRICS_FILE, "r", encoding="utf-8") as f:
                return json.load(f) or []
        except json.JSONDecodeError:
            return []
    return []
