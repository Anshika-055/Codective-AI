import os
import json
import requests
import logging

logger = logging.getLogger(__name__)

OPENROUTER_API_KEY = os.getenv("OPENROUTER_API_KEY")

OPENROUTER_URL = "https://openrouter.ai/api/v1/chat/completions"
CLAUDE_MODEL = "anthropic/claude-3.5-sonnet"


def detect_ai_with_claude(
    code: str,
    question: str,
    language: str,
    similarity_hint: float = 0.0
):
    """
    Claude via OpenRouter — semantic AI detector
    """

    if not OPENROUTER_API_KEY:
        logger.error("OPENROUTER_API_KEY not set")
        return None

    prompt = f"""
You are an academic integrity expert.

Assignment question:
{question}

Student {language.upper()} code:
{code}

Other detectors estimate AI probability ≈ {similarity_hint:.2f}

Tasks:
1. Estimate probability (0–1) that this code is AI-generated
2. Explain reasoning
3. Mention semantic and reasoning signals

Respond STRICTLY in JSON:
{{
  "ai_probability": number,
  "signals": {{
    "semantic_similarity": number,
    "algorithmic_optimality": number,
    "coding_maturity": number
  }},
  "explanation": string
}}
"""

    headers = {
        "Authorization": f"Bearer {OPENROUTER_API_KEY}",
        "Content-Type": "application/json",
        "HTTP-Referer": "http://localhost:5000",
        "X-Title": "AI Code Plagiarism Detector"
    }

    payload = {
        "model": CLAUDE_MODEL,
        "messages": [
            {"role": "user", "content": prompt}
        ],
        "temperature": 0.1,
        "max_tokens": 500
    }

    try:
        response = requests.post(
            OPENROUTER_URL,
            headers=headers,
            json=payload,
            timeout=30
        )
        response.raise_for_status()

        data = response.json()
        text = data["choices"][0]["message"]["content"]

        result = json.loads(text)

        # --- Clamp and normalize Claude output ---
        prob = float(result.get("ai_probability", 0.0))
        result["ai_probability"] = max(0.0, min(prob, 1.0))

        return result


    except Exception as e:
        logger.error(f"OpenRouter Claude error: {e}")
        return None
