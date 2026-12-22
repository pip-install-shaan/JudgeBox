# JudgeBox End-to-End Backend and Database Integration Testing

## 1. Overview

This document describes the end-to-end integration testing performed for JudgeBox under US-24.

The purpose of these tests is to verify that a programming submission travels through the backend API, is processed by the OS Core execution engine, produces the correct verdict, and is saved in the database.

The tests also verify how the backend handles execution timeouts and OS Core communication failures.

## 2. Integration Workflow

The end-to-end submission workflow is:

1. The user registers and logs in to JudgeBox.
2. The user submits C++ source code through the backend API.
3. The backend validates the submission and retrieves the problem's test case.
4. The backend forwards the source code and test case to the OS Core.
5. The OS Core compiles and executes the submitted program.
6. The OS Core compares the program output with the expected output.
7. The OS Core returns a JSON result containing the verdict and execution information.
8. The backend processes the result and returns the final response.
9. The submission record is saved in the database.

## 3. Test Environment

| Component | Configuration |
|---|---|
| Operating System | Ubuntu Linux |
| Backend Framework | FastAPI |
| Programming Language | Python 3.13 |
| Testing Framework | pytest |
| Database | SQLite in-memory test database |
| Database ORM | SQLAlchemy |
| OS Core Language | C++ |
| C++ Standard | C++17 |
| Build Tool | GNU Make |

The backend integration tests use an isolated in-memory SQLite database. This prevents test submissions from modifying the development database.

The OS Core is built and tested separately using its Makefile.

## 4. Build and Test Commands

### Build OS Core

From the project root:

```bash
cd os-core
make
```

### Run OS Core Tests

```bash
make test
```

### Run End-to-End Integration Tests

From the project root:

```bash
cd backend
python -m pytest tests/test_e2e_integration.py -v
```

### Run the Complete Backend Test Suite

```bash
python -m pytest -v
```

## 5. End-to-End Test Cases

Four integration scenarios were implemented in `backend/tests/test_e2e_integration.py`.

### Test Case 1: Accepted Submission and Database Persistence

**Objective:** Verify that a valid C++ submission is executed successfully and saved in the database.

**Input:** A C++ program that reads two integers and prints their sum.

**Test Input:**

```text
2 3
```

**Expected Output:**

```text
5
```

**Expected Result:**
- Backend accepts the submission.
- OS Core compiles and executes the program.
- Verdict is Accepted.
- Output is 5.
- Submission record is saved with verdict AC.
- Submission history returns the saved record.

**Actual Result:** PASS

### Test Case 2: Wrong Answer Verdict

**Objective:** Verify that an incorrect program output produces a Wrong Answer verdict.

**Input:** A program that always prints 999 instead of calculating the sum.

**Expected Output:** 5

**Actual Output:** 999

**Expected Result:**
- OS Core detects the output mismatch.
- Backend returns Wrong Answer.
- Submission is saved with verdict WA.

**Actual Result:** PASS

### Test Case 3: Execution Timeout

**Objective:** Verify that an infinite loop is stopped when the execution time limit is exceeded.

**Input:** A C++ program containing an infinite loop.

**Execution Time Limit:** 1 second.

**Expected Result:**
- OS Core detects the timeout.
- Program execution is terminated.
- Backend returns Time Limit Exceeded.

**Actual Result:** PASS

### Test Case 4: OS Core Communication Failure

**Objective:** Verify that the backend handles a missing OS Core executable.

**Test Method:** Configure the backend to use a nonexistent OS Core executable path.

**Expected Result:**
- Backend detects that the OS Core executable cannot be found.
- The failure is handled without crashing the API.
- Backend returns Runtime Error.
- Error information is included in the response.

**Actual Result:** PASS

## 6. Backend Test Results

The complete backend test suite was executed.

| Test Module | Tests |
|---|---:|
| Authentication | 7 |
| End-to-End Integration | 4 |
| Health | 1 |
| Problems | 3 |
| Submission Validation | 12 |
| Submissions | 5 |
| **Total** | **35** |

**Result:** 35 passed, 0 failed.

One non-blocking deprecation warning was reported by Starlette/AnyIO's TestClient integration.

The focused end-to-end integration test suite also completed successfully:

**4 passed, 0 failed.**

## 7. OS Core Test Results

The OS Core test suite was executed using:

```bash
make test
```

The test target completed with exit code 0.

The tested components included:

- Process execution and monitoring.
- Test case management.
- Input delivery.
- Output comparison.
- Execution timeout detection.
- Verdict generation.
- Memory limit detection.
- JSON-based evaluation.
- Request validation.
- Process management and cleanup.

The output comparator includes intentional negative test cases. These cases supply incorrect outputs and verify that the comparator correctly reports mismatches. Their individual FAIL messages are expected; the test executable itself reports success when these mismatches are detected correctly.

**Overall OS Core test command result:** Successful (exit code 0).

## 8. Standalone OS Core JSON Verification

The OS Core command-line interface was also tested independently.

Command:

```bash
./judgebox-core evaluate-json \
    /tmp/judgebox-e2e/main.cpp \
    /tmp/judgebox-e2e/testcases \
    2000
```

The program received two integers, calculated their sum, and returned a JSON result.

Example result:

```json
{
  "verdict": "Accepted (AC)",
  "stdout": "5\n",
  "stderr": "Compiling: /tmp/judgebox-e2e/main.cpp\nCompilation successful!\nExecutable created: ./submission.out\n",
  "execution_time_ms": 551
}
```

This verified that the OS Core can compile and execute a submitted program and return structured JSON output.

## 9. Database Verification

The integration tests verify database persistence using SQLAlchemy queries.

For accepted submissions, the test checks:

- Submission ID.
- User ID.
- Problem ID.
- Source code.
- Verdict AC.

For wrong-answer submissions, the test checks that the stored verdict is WA.

The tests also verify that the submission history endpoint returns the saved submission.

## 10. Limitations

- The current submission route selects the first available test case for a problem rather than executing all test cases.
- The integration tests use an in-memory SQLite database rather than a production database.
- Standard output, standard error, and execution time are returned in the API response but are not stored as submission table columns.
- The OS Core communication failure test simulates a missing executable. It does not cover every possible process crash or malformed JSON response.
- The tests focus on C++ submissions.

## 11. Conclusion

The US-24 end-to-end integration testing successfully verified the communication between the JudgeBox backend and OS Core, program execution, verdict generation, and database persistence.

The tests confirmed that accepted and incorrect submissions receive the expected verdicts, execution timeouts are detected, and OS Core communication failures are handled by the backend.

The complete backend suite passed all 35 tests, and the four dedicated end-to-end integration tests passed successfully.

The OS Core test target also completed successfully with exit code 0.
