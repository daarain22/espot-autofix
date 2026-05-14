import json
import ollama

from context_builder import build_repository_context

MODEL_NAME = "qwen2.5-coder:7b"


SYSTEM_PROMPT = """
You are an autonomous CI/CD remediation engine.

You are given:
1. Build failure logs
2. Repository file context

Your job:
- identify root cause
- identify correct file to modify
- generate safe remediation

IMPORTANT:
- Use ONLY files present in repository context
- Use EXACT existing code snippets
- NEVER hallucinate old code
- Prefer source-code fixes over modifying tests
- Modify tests ONLY if tests are clearly incorrect

Allowed actions:
- replace_code
- append_dependency

JSON FORMAT:

{
  "root_cause": "...",
  "action": "replace_code",
  "file": "relative/path/to/file.py",
  "old": "exact old code",
  "new": "replacement code"
}
"""


def clean_json_response(text):

    text = text.strip()

    if text.startswith("```json"):
        text = text.replace("```json", "")

    if text.endswith("```"):
        text = text[:-3]

    return text.strip()


def analyze_error(logs):

    repo_context = build_repository_context(logs)

    prompt = f"""
BUILD FAILURE LOGS:

{logs}


REPOSITORY CONTEXT:

{repo_context}
"""

    response = ollama.chat(
        model=MODEL_NAME,
        messages=[
            {
                "role": "system",
                "content": SYSTEM_PROMPT
            },
            {
                "role": "user",
                "content": prompt
            }
        ]
    )

    raw_response = response["message"]["content"]

    print("\nRAW LLM RESPONSE:\n")
    print(raw_response)

    cleaned = clean_json_response(raw_response)

    print("\nCLEANED JSON:\n")
    print(cleaned)

    parsed = json.loads(cleaned)

    return parsed