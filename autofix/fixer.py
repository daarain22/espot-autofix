from pathlib import Path
import shutil
import subprocess

BASE_PATH = "../synthetic_app/app/"


def create_backup(file_path):

    backup_path = file_path + ".bak"

    shutil.copy(file_path, backup_path)

    print(f"Backup created: {backup_path}")


def restore_backup(file_path):

    backup_path = file_path + ".bak"

    if Path(backup_path).exists():

        shutil.copy(backup_path, file_path)

        print(f"Rollback restored: {file_path}")


def remove_backup(file_path):

    backup_path = file_path + ".bak"

    if Path(backup_path).exists():

        Path(backup_path).unlink()

        print(f"Backup removed: {backup_path}")


def apply_fix(response):

    action = response["action"]

    # -------------------------------------
    # Dependency Fix
    # -------------------------------------

    if action == "append_dependency":

        content = response["content"]

        req_file = Path(BASE_PATH + "requirements.txt")

        create_backup(str(req_file))

        existing = req_file.read_text()

        if content not in existing:

            with open(req_file, "a") as f:
                f.write(f"\n{content}\n")

            print(f"Added {content} to requirements.txt")

    # -------------------------------------
    # Code Replacement Fix
    # -------------------------------------

    elif action == "replace_code":

        file_name = response["file"]

        # -------------------------------------
        # Normalize LLM path hallucinations
        # -------------------------------------

        file_name = file_name.replace("app/", "")

        old_code = response["old"]

        new_code = response["new"]

        target_file = Path(BASE_PATH + file_name)

        create_backup(str(target_file))

        content = target_file.read_text()

        updated_content = content.replace(old_code, new_code)

        target_file.write_text(updated_content)

        print(f"Replaced code in {file_name}")


def install_requirements():

    subprocess.run(
        ["pip", "install", "-r", "../synthetic_app/app/requirements.txt"]
    )