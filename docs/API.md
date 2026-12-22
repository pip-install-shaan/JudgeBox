# JudgeBox API Documentation

## 1. Overview

JudgeBox provides a backend API for submitting C++ programs, executing submissions against test cases, and retrieving submission results.

- **Framework:** FastAPI
- **API Version:** 0.2.0
- **Base URL:** `http://127.0.0.1:8000`
- **API Prefix:** `/api`
- **Content Type:** `application/json`

## 2. API Documentation Interface

The interactive Swagger documentation is available at:

`http://127.0.0.1:8000/docs`

The OpenAPI JSON specification is available at:

`http://127.0.0.1:8000/openapi.json`

## 3. Authentication

JudgeBox uses JWT (JSON Web Token) authentication with OAuth2 Bearer tokens.

Protected endpoints require an access token in the Authorization header.

**Header format:**

```http
Authorization: Bearer YOUR_ACCESS_TOKEN
```

To obtain a token, use the login endpoint:

`POST /api/users/login`

The token must be included when accessing submission endpoints.

Missing, invalid, or expired tokens return HTTP `401 Unauthorized`.

## 4. Submit a Program

### Endpoint

`POST /api/submissions`

**Description:** Submits C++ source code for a selected problem. The backend saves the submission, executes the program against a configured test case, and returns its verdict and execution information.

**Authentication:** Required.

### Request Headers

| Header | Value |
|---|---|
| Content-Type | application/json |
| Authorization | Bearer YOUR_ACCESS_TOKEN |

### Request Body

| Parameter | Type | Required | Description |
|---|---|---|---|
| problem_id | Integer | Yes | ID of the problem |
| language | String | Yes | Supported language: cpp or c++ |
| source_code | String | Yes | C++ source code |

### JSON Request Example

```json
{
  "problem_id": 1,
  "language": "cpp",
  "source_code": "#include <iostream>\nusing namespace std;\nint main(){int a,b;cin>>a>>b;cout<<a+b<<endl;}"
}
```

### Successful Response

**HTTP Status:** `201 Created`

```json
{
  "id": 1,
  "user_id": 1,
  "problem_id": 1,
  "language": "cpp",
  "verdict": "Accepted",
  "stdout": "5\n",
  "stderr": "",
  "execution_time_ms": 25,
  "created_at": "2026-12-22T10:30:00"
}
```

The response contains the submission ID, authenticated user's ID, problem ID, programming language, verdict, standard output, standard error, execution time, and submission creation time.

The example values are illustrative.

## 5. Possible Verdicts

| Verdict | Meaning |
|---|---|
| Accepted | Program produced the expected output |
| Wrong Answer | Program output did not match expected output |
| Compilation Error | Program failed to compile |
| Runtime Error | Program encountered an execution error |
| Time Limit Exceeded | Program exceeded the execution time limit |

## 6. Error Responses

| HTTP Status | Error | Description |
|---|---|---|
| 401 | Unauthorized | Missing, invalid, or expired authentication token |
| 403 | Forbidden | User attempts to access another user's submission |
| 404 | Not Found | Requested problem or submission does not exist |
| 409 | Conflict | Problem has no configured test cases |
| 413 | Payload Too Large | Source code exceeds the configured size limit |
| 422 | Unprocessable Entity | Invalid request body or unsupported programming language |
| 500 | Internal Server Error | Unexpected server-side failure |

### Error Response Examples

**401 Unauthorized**

```json
{
  "detail": "Invalid or expired authentication token"
}
```

**404 Not Found**

```json
{
  "detail": "Problem not found"
}
```

**409 Conflict**

```json
{
  "detail": "This problem has no test cases configured"
}
```

**413 Payload Too Large**

```json
{
  "detail": "Source code is too large"
}
```

**422 Unprocessable Entity**

Returned when required fields are missing, the problem ID is invalid, the source code is empty, or an unsupported language is provided.

## 7. Other Submission Endpoints

### Get Submission Details

- **Method:** GET
- **Endpoint:** `/api/submissions/{submission_id}`
- **Authentication:** Required

Returns details of a particular submission belonging to the authenticated user.

### Get User Submission History

- **Method:** GET
- **Endpoint:** `/api/submissions/user/{user_id}/history`
- **Authentication:** Required

Returns the authenticated user's submission history. Users cannot access another user's history.

## 8. Testing the API

The API can be tested using Swagger UI or cURL.

### Testing Through Swagger UI

1. Start the JudgeBox backend.
2. Open `http://127.0.0.1:8000/docs`.
3. Register or log in to obtain an access token.
4. Authorize using the Bearer token.
5. Expand `POST /api/submissions`.
6. Click **Try it out**.
7. Enter the JSON request body.
8. Click **Execute**.
9. Check the HTTP status and JSON response.

### Testing Through cURL

```bash
curl -X POST "http://127.0.0.1:8000/api/submissions" \
-H "Content-Type: application/json" \
-H "Authorization: Bearer YOUR_ACCESS_TOKEN" \
-d '{
  "problem_id": 1,
  "language": "cpp",
  "source_code": "#include <iostream>\nusing namespace std;\nint main(){int a,b;cin>>a>>b;cout<<a+b<<endl;}"
}'
```

Replace `YOUR_ACCESS_TOKEN` with a valid access token.

## 9. Security Considerations

- Protected submission endpoints require JWT authentication.
- Users can only view their own submissions.
- Source code size is restricted by the backend configuration.
- Only C++ submissions are currently supported.
- The current local C++ runner is intended for coursework demonstrations and is not a production-grade security sandbox.

## 10. Conclusion

This documentation describes the JudgeBox submission API, including its request parameters, authentication requirements, JSON request and response formats, verdicts, error codes, and testing procedures. Developers can use Swagger UI to interactively test the API and understand its functionality.
