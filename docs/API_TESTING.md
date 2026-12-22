# JudgeBox Backend API Testing and Validation

## 1. Overview

This document describes the backend API testing and validation performed for JudgeBox under US-23.

The purpose of testing is to verify that backend API endpoints correctly process valid requests, reject invalid requests, enforce authentication, return appropriate HTTP status codes, and provide properly structured JSON responses.

## 2. Testing Environment

| Component | Version / Tool |
|---|---|
| Operating System | Ubuntu Linux |
| Programming Language | Python 3.13.18 |
| Backend Framework | FastAPI |
| Testing Framework | Pytest 8.3.4 |
| HTTP Testing Client | HTTPX |
| Database | SQLite (in-memory for tests) |
| API Validation | FastAPI / Pydantic |

## 3. Testing Approach

The backend was tested using automated tests written with Pytest and FastAPI TestClient.

The tests use an in-memory SQLite database to isolate test data and avoid modifying the actual application database.

Authentication tests verify registration, login, invalid credentials, and JWT token validation.

Submission tests verify valid submissions, missing parameters, invalid problem IDs, empty source code, unsupported languages, authentication requirements, and JSON response structure.

The C++ judging function is mocked in successful submission tests to test the API independently of the actual code execution environment.

## 4. Test Scenarios and Expected Results

| Test Scenario | Expected HTTP Status | Result |
|---|---:|---|
| User registration | 201 Created | Passed |
| Successful login | 200 OK | Passed |
| Login with incorrect password | 401 Unauthorized | Passed |
| Access protected endpoint without authentication | 401 Unauthorized | Passed |
| Access protected endpoint with valid JWT | 200 OK | Passed |
| Invalid JWT token | 401 Unauthorized | Passed |
| Expired JWT token | 401 Unauthorized | Passed |
| Health endpoint | 200 OK | Passed |
| Create problem without authentication | 401 Unauthorized | Passed |
| Create problem with valid authentication | 201 Created | Passed |
| List public problems | 200 OK | Passed |
| Empty source code | 422 Unprocessable Entity | Passed |
| Missing problem ID | 422 Unprocessable Entity | Passed |
| Zero or negative problem ID | 422 Unprocessable Entity | Passed |
| Nonexistent problem ID | 404 Not Found | Passed |
| Unsupported programming language | 422 Unprocessable Entity | Passed |
| Missing language parameter | 422 Unprocessable Entity | Passed |
| Missing source code parameter | 422 Unprocessable Entity | Passed |
| Valid C++ submission | 201 Created | Passed |
| C++ language normalization | 201 Created | Passed |
| Oversized source code | 413 Payload Too Large | Passed |
| Problem without test cases | 409 Conflict | Passed |
| Complete submission JSON response | 201 Created | Passed |
| Submission without authentication | 401 Unauthorized | Passed |
| Access another user's submission | 403 Forbidden | Passed |
| Access another user's submission history | 403 Forbidden | Passed |
| View own submission history | 200 OK | Passed |

## 5. JSON Response Validation

The successful submission response was checked for the following required fields:

- id
- user_id
- problem_id
- language
- verdict
- stdout
- stderr
- execution_time_ms
- created_at

The test also verifies the JSON content type and checks that the returned values match the expected submission data.

Invalid requests are checked for meaningful error responses, including the appropriate HTTP status code and error details.

## 6. Running the Tests

Navigate to the backend directory:

```bash
cd ~/JudgeBox/backend
```

Activate the virtual environment:

```bash
source .venv/bin/activate
```

Run the complete test suite:

```bash
python -m pytest -v
```

Run individual test files:

```bash
python -m pytest tests/test_auth.py -v
python -m pytest tests/test_submission_validation.py -v
python -m pytest tests/test_submissions.py -v
```

## 7. Test Execution Results

The complete backend test suite was executed successfully.

| Metric | Result |
|---|---:|
| Total Tests | 31 |
| Passed | 31 |
| Failed | 0 |
| Execution Time | 8.68 seconds |

**Final Result: 31 passed, 0 failed.**

One non-blocking deprecation warning was reported by Starlette concerning the AnyIO BlockingPortal alias. It did not affect test execution or results.

## 8. Conclusion

The JudgeBox backend API successfully passed all 31 automated tests.

The testing verified valid API requests, input validation, authentication and authorization, invalid request handling, HTTP status codes, and JSON response formats.

The results demonstrate that the tested backend API functionality behaves as expected and satisfies the testing requirements of US-23.
