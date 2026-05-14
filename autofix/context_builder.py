from pathlib import Path
from config import REPO_PATH

MAX_FILE_SIZE = 4000

RELEVANT_EXTENSIONS = {
    ".py",
    ".yml",
    ".yaml",
    ".json",
    ".txt",
    ".md"
}


def extract_candidate_files_from_logs(logs):

    candidates = set()

    lines = logs.splitlines()

    for line in lines:

        line = line.strip()

        # Python files
        if ".py" in line:

            parts = line.replace("\\", "/").split()

            for part in parts:

                if ".py" in part:

                    candidates.add(Path(part).name)

        # YAML
        if ".yml" in line or ".yaml" in line:

            parts = line.replace("\\", "/").split()

            for part in parts:

                if ".yml" in part or ".yaml" in part:

                    candidates.add(Path(part).name)

    return candidates


def find_matching_files(candidate_names):

    matched_files = []

    for path in REPO_PATH.rglob("*"):

        if not path.is_file():
            continue

        if path.suffix not in RELEVANT_EXTENSIONS:
            continue

        if path.name in candidate_names:

            matched_files.append(path)

    return matched_files


def build_repository_context(logs):

    candidate_names = extract_candidate_files_from_logs(logs)

    matched_files = find_matching_files(candidate_names)

    collected_context = []

    for file_path in matched_files:

        try:

            content = file_path.read_text(
                encoding="utf-8",
                errors="ignore"
            )

            content = content[:MAX_FILE_SIZE]

            collected_context.append(
                f"""
FILE: {file_path.relative_to(REPO_PATH)}

{content}
"""
            )

        except Exception:
            continue

    return "\n\n".join(collected_context)