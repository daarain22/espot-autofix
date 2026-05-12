import json
import re

from langchain_ollama import OllamaLLM

llm = OllamaLLM(
    model="qwen2.5-coder:7b"
)

def extract_json(text):

    # Remove markdown wrappers
    text = re.sub(r"```json", "", text)
    text = re.sub(r"```", "", text)

    # Remove extra spaces/newlines
    text = text.strip()

    return text


def analyze_error(logs):

    prompt = f"""
    You are an AI CI/CD remediation engineer.

    Analyze the build logs.

    Return ONLY valid JSON.

    AVAILABLE ACTIONS:
    1. append_dependency
    2. replace_code

    RULES:
    - append_dependency:
        file = requirements.txt
        content = dependency name

    - replace_code:
        file = source file
        old = old code
        new = replacement code

    Build Logs:
    {logs}

    JSON FORMAT:

    FOR DEPENDENCY FIX:
    {{
        "root_cause": "...",
        "action": "append_dependency",
        "file": "requirements.txt",
        "content": "python-dotenv"
    }}

    FOR CODE FIX:
    {{
        "root_cause": "...",
        "action": "replace_code",
        "file": "main.py",
        "old": "return hello",
        "new": "return 'hello'"
    }}
    """

    response = llm.invoke(prompt)

    print("RAW LLM RESPONSE:")
    print(response)

    cleaned_response = extract_json(response)

    print("\\nCLEANED JSON:")
    print(cleaned_response)

    return json.loads(cleaned_response)