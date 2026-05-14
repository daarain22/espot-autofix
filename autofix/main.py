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

    print(f"Created and switched to branch: {branch_name}")

    print("\nSending logs + repository context to Qwen...\n")

    response = analyze_error(logs)

    print("\nPARSED JSON RESPONSE:\n")

    print(response)

    print("\nApplying fix...\n")

    backup_path = apply_fix(response)

    # SAFE PATCH FAILURE EXIT
    if backup_path is None:

        print("\nPatch application failed safely.\n")

        exit()

    # Dependency install only if needed
    if response["action"] == "append_dependency":

        print("\nInstalling dependencies...\n")

        install_requirements()

    print("\nRe-running tests...\n")

    code, logs = run_tests()

    if code == 0:

        print("AUTOFIX SUCCESS")

        remove_backup(backup_path)

        commit_changes(
            message=f"AutoFix applied on branch {branch_name}"
        )

        print("\nPushing branch to GitHub...\n")

        push_branch(branch_name)

        print(f"Pushed branch: {branch_name}")

        print("\nCreating Pull Request...\n")

        create_pull_request(branch_name)

    else:

        print("Fix failed.")

        print(logs)

        print("\nRestoring backup...\n")

        restore_backup(backup_path)

        print("\nRollback completed.\n")

else:

    print("Build passed.")