import os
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
    # IMPORTANT: This is a development-only runner, NOT a secure sandbox.
    # Never expose this endpoint publicly or run untrusted submissions on a
    # production host. Use isolated containers/VMs with CPU, memory, process,
    # filesystem and network restrictions before deployment.
    if len(source_code.encode("utf-8")) > settings.max_source_bytes:
        return JudgeResult("Rejected", stderr="Source code exceeds size limit.")

    started = time.perf_counter()
    with tempfile.TemporaryDirectory(prefix="judgebox_") as temp_dir:
        work = Path(temp_dir)
        source_path = work / "main.cpp"
        binary_path = work / "program"
        source_path.write_text(source_code, encoding="utf-8")

        try:
            compile_result = subprocess.run(
                [settings.cxx_compiler, "-std=c++17", "-O2", "-pipe",
                 str(source_path), "-o", str(binary_path)],
                capture_output=True, text=True,
                timeout=settings.compile_timeout_seconds,
                cwd=temp_dir
            )
        except subprocess.TimeoutExpired:
            return JudgeResult("Compilation Error", stderr="Compilation timed out.")
        except FileNotFoundError:
            return JudgeResult("System Error", stderr=f"Compiler not found: {settings.cxx_compiler}")

        if compile_result.returncode != 0:
            return JudgeResult("Compilation Error", stderr=compile_result.stderr[-4000:])

        try:
            run_result = subprocess.run(
                [str(binary_path)],
                input=input_data,
                capture_output=True,
                text=True,
                timeout=settings.execution_timeout_seconds,
                cwd=temp_dir
            )
        except subprocess.TimeoutExpired:
            return JudgeResult("Time Limit Exceeded", stderr="Execution time limit exceeded.")
        except OSError as exc:
            return JudgeResult("Runtime Error", stderr=str(exc))

        elapsed = int((time.perf_counter() - started) * 1000)
        if run_result.returncode != 0:
            verdict = "Runtime Error"
        elif run_result.stdout.strip() == expected_output.strip():
            verdict = "Accepted"
        else:
            verdict = "Wrong Answer"

        return JudgeResult(
            verdict,
            stdout=run_result.stdout[-4000:],
            stderr=run_result.stderr[-4000:],
            execution_time_ms=elapsed
        )
