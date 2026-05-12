from git import Repo
from datetime import datetime

REPO_PATH = "../"

def create_fix_branch():

    repo = Repo(REPO_PATH)

    branch_name = f"autofix/fix-{datetime.now().strftime('%Y%m%d-%H%M%S')}"

    new_branch = repo.create_head(branch_name)

    new_branch.checkout()

    print(f"Created and switched to branch: {repo.active_branch}")

    return branch_name


def commit_changes(message="AutoFix remediation applied"):

    repo = Repo(REPO_PATH)

    repo.git.add(A=True)

    repo.index.commit(message)

    print("Changes committed successfully.")