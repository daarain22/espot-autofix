from pathlib import Path
import subprocess

BASE_PATH = "../synthetic_app/app/"


def apply_fix(response):

    action = response["action"]

    # -------------------------
    # Dependency Fix
    # -------------------------

    if action == "append_dependency":

        content = response["content"]

        req_file = Path(BASE_PATH + "requirements.txt")

        existing = req_file.read_text()

        if content not in existing:

            with open(req_file, "a") as f:
                f.write(f"\n{content}\n")

            print(f"Added {content} to requirements.txt")

    # -------------------------
    # Code Replacement Fix
    # -------------------------

    elif action == "replace_code":

        file_name = response["file"]
        old_code = response["old"]
        new_code = response["new"]

        target_file = Path(BASE_PATH + file_name)

        content = target_file.read_text()

        updated_content = content.replace(old_code, new_code)

        target_file.write_text(updated_content)

        print(f"Replaced code in {file_name}")


def install_requirements():

    subprocess.run(
        ["pip", "install", "-r", "../synthetic_app/app/requirements.txt"]
    )