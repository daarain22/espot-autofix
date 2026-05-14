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
- identify correct source file
- generate safe remediation

CRITICAL RULES:
- NEVER modify test files
- NEVER modify files inside tests/
- ALWAYS prefer fixing source code
- Use ONLY files present in repository context
- Use EXACT existing code snippets
- NEVER hallucinate old code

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

    # EXTRA SAFETY GUARD
    forbidden_paths = [
        "tests/",
        "test_"
    ]

    file_path = parsed.get("file", "").replace("\\", "/")

    for forbidden in forbidden_paths:

        if forbidden in file_path:

            raise Exception(
                f"Unsafe remediation blocked: {file_path}"
            )

    return parsed