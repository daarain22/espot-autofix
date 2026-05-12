import subprocess

def run_tests():

    result = subprocess.run(
        ["pytest"],
        capture_output=True,
        text=True,
        cwd="../synthetic_app"
    )

    return result.returncode, result.stdout + result.stderr