from validator import run_tests
from llm_engine import analyze_error
from fixer import apply_fix, install_requirements

from git_manager import (
    create_fix_branch,
    commit_changes,
    push_branch
)

from pr_manager import create_pull_request

print("Running tests...")

code, logs = run_tests()

if code != 0:

    print("Build failed.\n")

    print(logs)

    print("\nCreating autofix branch...\n")

    branch_name = create_fix_branch()

    print("\nSending logs to Qwen...\n")

    response = analyze_error(logs)

    print("\nPARSED JSON RESPONSE:\n")
    print(response)

    print("\nApplying fix...\n")

    apply_fix(response)

    # Install dependencies only for dependency fixes
    if response["action"] == "append_dependency":

        print("\nInstalling dependencies...\n")

        install_requirements()

    print("\nRe-running tests...\n")

    code, logs = run_tests()

    if code == 0:

        print("AUTOFIX SUCCESS")

        commit_changes(
            message=f"AutoFix applied on branch {branch_name}"
        )

        print("\nPushing branch to GitHub...\n")

        push_branch(branch_name)

        print("\nCreating Pull Request...\n")

        create_pull_request(branch_name)

    else:

        print("Fix failed.")
        print(logs)

else:
    print("Build passed.")