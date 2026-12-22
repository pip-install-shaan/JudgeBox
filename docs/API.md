

# JudgeBox API Documentation

## 1. Overview

JudgeBox provides a REST API for user authentication, problem submissions, and code execution. Users can register, log in, submit C++ code, and view their submission results and history.

The API is built using **FastAPI** and uses **JWT (JSON Web Token)** authentication to protect authorized endpoints.

## 2. API Information

| Property | Value |
|---|---|
| API Name | JudgeBox API |
| Version | 0.2.0 |
| Framework | FastAPI |
| API Prefix | `/api` |
| Supported Language | C++ |
| Authentication | JWT Bearer Token |

### Base URL

```text
http://localhost:8000
```

### API Documentation

- Swagger UI: `http://localhost:8000/docs`
- OpenAPI JSON: `http://localhost:8000/openapi.json`

## 3. General Endpoints

### 3.1 Root Endpoint

**Endpoint:** `GET /`

Returns a message confirming that the JudgeBox API is running.

**Example Response:**

```json
{
  "message": "JudgeBox API is running",
  "docs": "/docs"
}
```

### 3.2 Health Check

**Endpoint:** `GET /health`

Checks whether the API is operational.

**Example Response:**

```json
{
  "status": "ok"
}
```

## 4. User Authentication

JudgeBox provides endpoints for user registration and login.

### 4.1 Register a User

**Endpoint:** `POST /api/users`

Creates a new user account.

**Request Body:**

```json
{
  "username": "student123",
  "email": "student@example.com",
  "password": "password123"
}
```

**Validation Rules:**

- Username must contain between 2 and 50 characters.
- Email must contain between 5 and 255 characters.
- Password must contain between 8 and 128 characters.
- Username and email must be unique.
- Passwords are securely hashed using Argon2.

**Successful Response:** `201 Created`

Returns the registered user's information according to the `UserOut` schema.

**Possible Errors:**

| Status Code | Description |
|---|---|
| 409 Conflict | Username or email already exists |
| 422 Unprocessable Entity | Invalid request data |

### 4.2 Login User

**Endpoint:** `POST /api/users/login`

Authenticates a registered user and generates an access token.

**Request Format:** Form data (`application/x-www-form-urlencoded`).

**Required Fields:**

```text
username=student123
password=password123
```

**Successful Response:** `200 OK`

```json
{
  "access_token": "your_jwt_access_token",
  "token_type": "bearer"
}
```

**Possible Errors:**

| Status Code | Description |
|---|---|
| 401 Unauthorized | Incorrect username or password |
| 422 Unprocessable Entity | Missing or invalid form fields |

### 4.3 Get All Users

**Endpoint:** `GET /api/users`

Returns user information to an authenticated user.

**Authentication:** Bearer Token required.

**Header:**

```text
Authorization: Bearer YOUR_ACCESS_TOKEN
```

**Successful Response:** `200 OK`

Returns a list of users according to the `UserOut` response schema.

## 5. Authentication and Authorization

JudgeBox uses JWT-based authentication to protect its API endpoints.

After successful login, the server generates an access token. The client must include this token in the Authorization header when accessing protected endpoints.

**Authorization Header:**

```text
Authorization: Bearer YOUR_ACCESS_TOKEN
```

### Token Information

- Token Type: Bearer
- Algorithm: HS256 (default configuration)
- Default Expiration: 30 minutes
- Authentication is handled through the JWT authentication dependency.
- Missing, invalid, or expired tokens result in an authentication error.

**Authentication Error Response:** `401 Unauthorized`

```json
{
  "detail": "Invalid or expired authentication token"
}
```

## 6. Submission Management

The submission endpoints allow authenticated users to submit C++ source code and retrieve execution results.

### 6.1 Create a Submission

**Endpoint:** `POST /api/submissions`

Submits C++ source code for execution against a configured test case.

**Authentication:** Bearer Token required.

**Request Body:**

```json
{
  "problem_id": 1,
  "language": "cpp",
  "source_code": "#include <iostream>\nusing namespace std;\nint main() {\n    cout << \"Hello World\";\n    return 0;\n}"
}
```

**Request Fields:**

| Field | Type | Description |
|---|---|---|
| `problem_id` | Integer | ID of the problem |
| `language` | String | Programming language (`cpp` or `c++`) |
| `source_code` | String | Source code submitted by the user |

**Validation Rules:**

1. `problem_id` must be a positive integer.
2. The supported language is C++.
3. Both `cpp` and `c++` are accepted and normalized to `cpp`.
4. Source code cannot be empty or contain only whitespace.
5. Maximum source code size is 50,000 bytes by default.
6. The submitted problem must exist.

**Execution Process:**

1. The API validates the submitted request.
2. The system checks whether the requested problem exists.
3. The system selects one configured test case. Sample test cases are prioritized, followed by the lowest test-case ID.
4. The submission is stored in the database.
5. The C++ execution engine compiles and executes the submitted code.
6. The system determines the verdict from the execution result.
7. The API returns the submission information.

**Successful Response:** `201 Created`

```json
{
  "id": 1,
  "user_id": 1,
  "problem_id": 1,
  "language": "cpp",
  "verdict": "Accepted",
  "stdout": "Hello World",
  "stderr": "",
  "execution_time_ms": 25,
  "created_at": "2026-12-22T10:30:00"
}
```

*Note: The response values above are illustrative examples.*

**Possible Errors:**

| Status Code | Description |
|---|---|
| 401 Unauthorized | Missing or invalid authentication token |
| 404 Not Found | Requested problem does not exist |
| 409 Conflict | Problem has no configured test cases |
| 413 Content Too Large | Source code exceeds the maximum allowed size |
| 422 Unprocessable Entity | Invalid request data |

**Example Error Response:**

```json
{
  "detail": "This problem has no test cases configured"
}
```

### 6.2 Submission Verdicts

The execution engine determines the submission verdict.

| Verdict | Description |
|---|---|
| Accepted (AC) | Program executed successfully and produced the expected output |
| Wrong Answer (WA) | Program output did not match the expected output |
| Compilation Error (CE) | Source code could not be compiled |
| Runtime Error (RE) | Program encountered an error during execution |
| Time Limit Exceeded (TLE) | Program exceeded the allowed execution time |

### 6.3 Get Submission Details

**Endpoint:** `GET /api/submissions/{submission_id}`

Retrieves the details of a specific submission.

**Authentication:** Bearer Token required.

**Example Request:**

```text
GET /api/submissions/1
```

**Successful Response:** `200 OK`

Returns the submission information according to the `SubmissionOut` schema.

**Possible Errors:**

| Status Code | Description |
|---|---|
| 401 Unauthorized | Missing or invalid authentication token |
| 403 Forbidden | User is not authorized to access this submission |
| 404 Not Found | Submission does not exist |

Users can only access their own submissions.

### 6.4 Get User Submission History

**Endpoint:** `GET /api/submissions/user/{user_id}/history`

Retrieves the submission history of a specific user.

**Authentication:** Bearer Token required.

**Example Request:**

```text
GET /api/submissions/user/1/history
```

**Successful Response:** `200 OK`

Returns a list of the user's submissions according to the `SubmissionOut` schema.

**Possible Errors:**

| Status Code | Description |
|---|---|
| 401 Unauthorized | Missing or invalid authentication token |
| 403 Forbidden | User is not authorized to access another user's history |

Users can only access their own submission history.

## 7. Submission Response Fields

The submission endpoints return information using the `SubmissionOut` response schema.

| Field | Type | Description |
|---|---|---|
| `id` | Integer | Unique submission ID |
| `user_id` | Integer | ID of the submitting user |
| `problem_id` | Integer | ID of the associated problem |
| `language` | String | Programming language |
| `verdict` | String | Result of code execution |
| `stdout` | String | Standard output produced by the program |
| `stderr` | String | Standard error produced by the program |
| `execution_time_ms` | Integer | Execution time in milliseconds |
| `created_at` | DateTime | Submission creation timestamp |

## 8. Error Handling

JudgeBox uses standard HTTP status codes to communicate API errors.

| Status Code | Meaning | Description |
|---|---|---|
| 200 | OK | Request completed successfully |
| 201 | Created | Resource created successfully |
| 401 | Unauthorized | Authentication failed or token is missing |
| 403 | Forbidden | User does not have permission to access the resource |
| 404 | Not Found | Requested resource does not exist |
| 409 | Conflict | Request conflicts with the current system state |
| 413 | Content Too Large | Submitted source code exceeds the size limit |
| 422 | Unprocessable Entity | Request validation failed |
| 500 | Internal Server Error | Unexpected server-side error |

## 9. API Testing

The JudgeBox API can be tested using the interactive Swagger UI provided by FastAPI.

**Testing Steps:**

1. Start the JudgeBox backend server.
2. Open `http://localhost:8000/docs` in a browser.
3. Select the required API endpoint.
4. Click **Try it out**.
5. Enter the required request parameters or body.
6. For protected endpoints, click **Authorize** and provide a valid Bearer token.
7. Click **Execute** to send the request.
8. Review the response code and response body.

### Example cURL Requests

**Register a User:**

```bash
curl -X POST "http://localhost:8000/api/users" \
-H "Content-Type: application/json" \
-d '{
  "username": "student123",
  "email": "student@example.com",
  "password": "password123"
}'
```

**Login:**

```bash
curl -X POST "http://localhost:8000/api/users/login" \
-H "Content-Type: application/x-www-form-urlencoded" \
-d "username=student123&password=password123"
```

**Create a Submission:**

```bash
curl -X POST "http://localhost:8000/api/submissions" \
-H "Content-Type: application/json" \
-H "Authorization: Bearer YOUR_ACCESS_TOKEN" \
-d '{
  "problem_id": 1,
  "language": "cpp",
  "source_code": "#include <iostream>\nint main(){std::cout << \"Hello World\";}"
}'
```

**Get Submission Details:**

```bash
curl -X GET "http://localhost:8000/api/submissions/1" \
-H "Authorization: Bearer YOUR_ACCESS_TOKEN"
```

**Get Submission History:**

```bash
curl -X GET "http://localhost:8000/api/submissions/user/1/history" \
-H "Authorization: Bearer YOUR_ACCESS_TOKEN"
```

## 10. Security Considerations

JudgeBox implements several security measures:

- **Password Hashing:** Passwords are hashed using Argon2 rather than stored as plain text.
- **JWT Authentication:** Protected endpoints require a valid access token.
- **Authorization Checks:** Users cannot access another user's submission details or history.
- **Input Validation:** Request data is validated before processing.
- **Source Code Size Limit:** Source code is restricted to a maximum of 50,000 bytes by default.
- **Execution Security:** The current local C++ runner is intended for coursework demonstrations and is not a production-grade security sandbox.

## 11. API Endpoint Summary

| Method | Endpoint | Authentication | Purpose |
|---|---|---|---|
| GET | `/` | No | Check API availability |
| GET | `/health` | No | Health check |
| POST | `/api/users` | No | Register a user |
| POST | `/api/users/login` | No | Login and obtain JWT token |
| GET | `/api/users` | Yes | Retrieve user information |
| POST | `/api/submissions` | Yes | Create a code submission |
| GET | `/api/submissions/{submission_id}` | Yes | Retrieve submission details |
| GET | `/api/submissions/user/{user_id}/history` | Yes | Retrieve user submission history |

## 12. Conclusion

The JudgeBox API provides the backend functionality required for user registration, authentication, C++ code submission, execution, and submission history management.

It uses FastAPI, JWT authentication, request validation, and structured HTTP responses to provide a clear interface between the frontend and backend components of the JudgeBox platform.
