import json
import subprocess
import tempfile
import time
from pathlib import Path

from app.config import settings


class JudgeResult:
    def __init__(self, verdict, stdout="", stderr="", execution_time_ms=None):
        self.verdict = verdict
        self.stdout = stdout
        self.stderr = stderr
        self.execution_time_ms = execution_time_ms


def judge_cpp(source_code: str, input_data: str, expected_output: str) -> JudgeResult:

    # Check source code size
    if len(source_code.encode("utf-8")) > settings.max_source_bytes:
        return JudgeResult(
            "Rejected",
            stderr="Source code exceeds size limit."
        )

    started = time.perf_counter()

    # Locate OS-Core executable
    project_root = Path(__file__).resolve().parents[3]

    if settings.os_core_executable:
        core_path = Path(settings.os_core_executable)
    else:
        core_path = project_root / "os-core" / "judgebox-core"

    # Create temporary files for OS-Core
    with tempfile.TemporaryDirectory(prefix="judgebox_") as temp_dir:

        work = Path(temp_dir)

        source_path = work / "main.cpp"
        testcase_dir = work / "testcases"

        testcase_dir.mkdir()

        input_path = testcase_dir / "1.in"
        output_path = testcase_dir / "1.out"

        source_path.write_text(source_code, encoding="utf-8")
        input_path.write_text(input_data, encoding="utf-8")
        output_path.write_text(expected_output, encoding="utf-8")

        command = [
            str(core_path),
            "evaluate-json",
            str(source_path),
            str(testcase_dir),
            str(settings.execution_timeout_seconds * 1000)
        ]

        try:
            result = subprocess.run(
                command,
                capture_output=True,
                text=True,
                timeout=(
                    settings.compile_timeout_seconds
                    + settings.execution_timeout_seconds
                    + 5
                ),
                cwd=temp_dir
            )

        except subprocess.TimeoutExpired:
            return JudgeResult(
                "Time Limit Exceeded",
                stderr="OS-Core process timed out."
            )

        except FileNotFoundError:
            return JudgeResult(
                "System Error",
                stderr=f"OS-Core executable not found: {core_path}"
            )

        except OSError as exc:
            return JudgeResult(
                "System Error",
                stderr=str(exc)
            )

        # Parse OS-Core JSON response
        try:
            data = json.loads(result.stdout)
        except (json.JSONDecodeError, TypeError):
            return JudgeResult(
                "System Error",
                stderr="Invalid JSON response from OS-Core: "
                       + result.stderr[-4000:]
            )

        if result.returncode != 0:
            return JudgeResult(
                "System Error",
                stderr=data.get("stderr", "OS-Core execution failed.")
            )

        verdict = data.get("verdict", "System Error")

        # Normalize OS-Core verdicts for the backend
        verdict_mapping = {
            "Accepted (AC)": "Accepted",
            "Wrong Answer (WA)": "Wrong Answer",
            "Compilation Error (CE)": "Compilation Error",
            "Runtime Error (RE)": "Runtime Error",
            "Time Limit Exceeded (TLE)": "Time Limit Exceeded"
        }

        verdict = verdict_mapping.get(verdict, verdict)

        elapsed = data.get(
            "execution_time_ms",
            int((time.perf_counter() - started) * 1000)
        )

        return JudgeResult(
            verdict=verdict,
            stdout=data.get("stdout", "")[-4000:],
            stderr=data.get("stderr", "")[-4000:],
            execution_time_ms=elapsed
        )
