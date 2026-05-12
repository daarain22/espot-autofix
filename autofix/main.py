from validator import run_tests
from llm_engine import analyze_error
from fixer import apply_fix, install_requirements

print("Running tests...")

code, logs = run_tests()

if code != 0:

    print("Build failed.\n")

    print(logs)

    print("\nSending logs to Qwen...\n")

    response = analyze_error(logs)

    print("\nPARSED JSON RESPONSE:\n")
    print(response)

    print("\nApplying fix...\n")

    apply_fix(response)

    print("\nInstalling dependencies...\n")

    install_requirements()

    print("\nRe-running tests...\n")

    code, logs = run_tests()

    if code == 0:
        print("AUTOFIX SUCCESS")

    else:
        print("Fix failed.")
        print(logs)

else:
    print("Build passed.")