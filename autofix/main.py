from validator import run_tests
from llm_engine import analyze_error

from fixer import (
    apply_fix,
    install_requirements,
    restore_backup,
    remove_backup
)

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

    # ---------------------------------
    # Install dependencies if required
    # ---------------------------------

    if response["action"] == "append_dependency":

        print("\nInstalling dependencies...\n")

        install_requirements()

    print("\nRe-running tests...\n")

    code, logs = run_tests()

    # ---------------------------------
    # SUCCESS
    # ---------------------------------

    if code == 0:

        print("AUTOFIX SUCCESS")

        target_file = response["file"]

        # Normalize path hallucinations
        target_file = target_file.replace("app/", "")

        # Remove backup after success
        if target_file == "requirements.txt":

            remove_backup(
                "../synthetic_app/app/requirements.txt"
            )

        else:

            remove_backup(
                f"../synthetic_app/app/{target_file}"
            )

        commit_changes(
            message=f"AutoFix applied on branch {branch_name}"
        )

        print("\nPushing branch to GitHub...\n")

        push_branch(branch_name)

        print("\nCreating Pull Request...\n")

        create_pull_request(branch_name)

    # ---------------------------------
    # FAILURE → ROLLBACK
    # ---------------------------------

    else:

        print("Fix failed.")

        print("\nRestoring backup...\n")

        target_file = response["file"]

        # Normalize path hallucinations
        target_file = target_file.replace("app/", "")

        if target_file == "requirements.txt":

            restore_backup(
                "../synthetic_app/app/requirements.txt"
            )

        else:

            restore_backup(
                f"../synthetic_app/app/{target_file}"
            )

        print("\nRollback completed.\n")

        print(logs)

else:

    print("Build passed.")