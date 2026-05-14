import shutil
import subprocess

from pathlib import Path

from config import REPO_PATH


def create_backup(file_path):

    backup_path = f"{file_path}.bak"

    shutil.copy(file_path, backup_path)

    print(f"Backup created: {backup_path}")

    return backup_path


def restore_backup(backup_path):

    original_path = backup_path.replace(".bak", "")

    shutil.copy(backup_path, original_path)

    print(f"Rollback restored: {original_path}")


def remove_backup(backup_path):

    backup = Path(backup_path)

    if backup.exists():

        backup.unlink()

        print(f"Backup removed: {backup_path}")


def install_requirements():

    requirements_files = list(
        REPO_PATH.rglob("requirements.txt")
    )

    if not requirements_files:

        print("No requirements.txt found")

        return

    requirements_path = requirements_files[0]

    print(f"Installing from: {requirements_path}")

    subprocess.run(
        [
            "pip",
            "install",
            "-r",
            str(requirements_path)
        ],
        check=False
    )


def resolve_target_file(file_name):

    file_name = file_name.replace("\\", "/")

    candidate = REPO_PATH / file_name

    if candidate.exists():

        return candidate

    # fallback filename-only search
    matches = list(
        REPO_PATH.rglob(Path(file_name).name)
    )

    if matches:

        return matches[0]

    return None


def apply_fix(response):

    action = response["action"]

    file_name = response["file"]

    target_file = resolve_target_file(file_name)

    if not target_file:

        print(f"\nCould not resolve file: {file_name}")

        return None

    print(f"\nResolved target file: {target_file}")

    backup_path = create_backup(str(target_file))

    content = target_file.read_text(
        encoding="utf-8",
        errors="ignore"
    )

    if action == "replace_code":

        old_code = response["old"]

        new_code = response["new"]

        # STRICT SAFETY VALIDATION
        if old_code not in content:

            print("\nPATCH MISMATCH DETECTED\n")

            print("Expected old code not found.")

            print("\nEXPECTED:\n")
            print(old_code)

            print("\nACTUAL FILE CONTENT:\n")
            print(content)

            return None

        updated_content = content.replace(
            old_code,
            new_code
        )

        target_file.write_text(
            updated_content,
            encoding="utf-8"
        )

        print(f"\nSuccessfully patched: {target_file.name}")

    elif action == "append_dependency":

        dependency = response["content"]

        if dependency not in content:

            with open(
                target_file,
                "a",
                encoding="utf-8"
            ) as f:

                f.write(f"\n{dependency}")

            print(f"\nAdded dependency: {dependency}")

    return backup_path