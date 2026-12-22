
from types import SimpleNamespace

import pytest

from app.config import settings
from app.routes import submissions as submissions_routes


def register_and_login(client):
    client.post(
        "/api/users",
        json={
            "username": "validation_user",
            "email": "validation@example.com",
            "password": "TestPassword123"
        }
    )

    response = client.post(
        "/api/users/login",
        data={
            "username": "validation_user",
            "password": "TestPassword123"
        }
    )

    assert response.status_code == 200

    return response.json()["access_token"]


def create_problem(client, token):
    response = client.post(
        "/api/problems",
        headers={"Authorization": "Bearer " + token},
        json={
            "title": "Validation Test Problem",
            "description": "Test problem",
            "input_data": "2 3",
            "expected_output": "5"
        }
    )

    assert response.status_code == 201

    return response.json()["id"]


def fake_judge_cpp(source_code, input_data, expected_output):
    return SimpleNamespace(
        verdict="Accepted",
        stdout="5\n",
        stderr="",
        execution_time_ms=10
    )


def get_headers(client):
    token = register_and_login(client)
    return {"Authorization": "Bearer " + token}


@pytest.mark.parametrize("source_code", ["", "   ", "\n\t"])
def test_empty_source_code_rejected(client, source_code):
    headers = get_headers(client)

    response = client.post(
        "/api/submissions",
        headers=headers,
        json={
            "problem_id": 1,
            "language": "cpp",
            "source_code": source_code
        }
    )

    assert response.status_code == 422
    assert "Source code" in str(response.json())


def test_missing_problem_id_rejected(client):
    headers = get_headers(client)

    response = client.post(
        "/api/submissions",
        headers=headers,
        json={
            "language": "cpp",
            "source_code": "int main() {}"
        }
    )

    assert response.status_code == 422
    assert "problem_id" in str(response.json())


@pytest.mark.parametrize("problem_id", [0, -1])
def test_invalid_problem_id_rejected(client, problem_id):
    headers = get_headers(client)

    response = client.post(
        "/api/submissions",
        headers=headers,
        json={
            "problem_id": problem_id,
            "language": "cpp",
            "source_code": "int main() {}"
        }
    )

    assert response.status_code == 422


def test_nonexistent_problem_id_rejected(client):
    headers = get_headers(client)

    response = client.post(
        "/api/submissions",
        headers=headers,
        json={
            "problem_id": 99999,
            "language": "cpp",
            "source_code": "int main() {}"
        }
    )

    assert response.status_code == 404
    assert response.json()["detail"] == "Problem not found"


def test_unsupported_language_rejected(client):
    headers = get_headers(client)

    response = client.post(
        "/api/submissions",
        headers=headers,
        json={
            "problem_id": 1,
            "language": "python",
            "source_code": "print('Hello')"
        }
    )

    assert response.status_code == 422
    assert "Unsupported language" in str(response.json())


def test_missing_language_rejected(client):
    headers = get_headers(client)

    response = client.post(
        "/api/submissions",
        headers=headers,
        json={
            "problem_id": 1,
            "source_code": "int main() {}"
        }
    )

    assert response.status_code == 422
    assert "language" in str(response.json())


def test_missing_source_code_rejected(client):
    headers = get_headers(client)

    response = client.post(
        "/api/submissions",
        headers=headers,
        json={
            "problem_id": 1,
            "language": "cpp"
        }
    )

    assert response.status_code == 422
    assert "source_code" in str(response.json())


def test_valid_cpp_submission_passes(client, monkeypatch):
    monkeypatch.setattr(
        submissions_routes,
        "judge_cpp",
        fake_judge_cpp
    )

    headers = get_headers(client)
    token = headers["Authorization"].replace("Bearer ", "")
    problem_id = create_problem(client, token)

    response = client.post(
        "/api/submissions",
        headers=headers,
        json={
            "problem_id": problem_id,
            "language": "cpp",
            "source_code": "int main() { return 0; }"
        }
    )

    assert response.status_code == 201
    assert response.json()["language"] == "cpp"
    assert response.json()["verdict"] == "Accepted"


def test_valid_cplusplus_submission_is_normalized(client, monkeypatch):
    monkeypatch.setattr(
        submissions_routes,
        "judge_cpp",
        fake_judge_cpp
    )

    headers = get_headers(client)
    token = headers["Authorization"].replace("Bearer ", "")
    problem_id = create_problem(client, token)

    response = client.post(
        "/api/submissions",
        headers=headers,
        json={
            "problem_id": problem_id,
            "language": "c++",
            "source_code": "int main() { return 0; }"
        }
    )

    assert response.status_code == 201
    assert response.json()["language"] == "cpp"


# Additional US-23 backend API testing


def test_oversized_source_code_rejected(client):
    headers = get_headers(client)

    token = headers["Authorization"].replace("Bearer ", "")
    problem_id = create_problem(client, token)

    oversized_source = "a" * (settings.max_source_bytes + 1)

    response = client.post(
        "/api/submissions",
        headers=headers,
        json={
            "problem_id": problem_id,
            "language": "cpp",
            "source_code": oversized_source
        }
    )

    assert response.status_code == 413
    assert response.json()["detail"] == "Source code is too large"


def test_problem_without_test_cases_rejected(client):
    headers = get_headers(client)

    response = client.post(
        "/api/problems",
        headers=headers,
        json={
            "title": "Problem Without Test Cases",
            "description": "Testing missing test cases"
        }
    )

    assert response.status_code == 201
    problem_id = response.json()["id"]

    submission_response = client.post(
        "/api/submissions",
        headers=headers,
        json={
            "problem_id": problem_id,
            "language": "cpp",
            "source_code": "int main() { return 0; }"
        }
    )

    assert submission_response.status_code == 409
    assert submission_response.json()["detail"] == (
        "This problem has no test cases configured"
    )


def test_submission_returns_complete_json_response(client, monkeypatch):
    monkeypatch.setattr(
        submissions_routes,
        "judge_cpp",
        fake_judge_cpp
    )

    headers = get_headers(client)

    token = headers["Authorization"].replace("Bearer ", "")
    problem_id = create_problem(client, token)

    response = client.post(
        "/api/submissions",
        headers=headers,
        json={
            "problem_id": problem_id,
            "language": "cpp",
            "source_code": "int main() { return 0; }"
        }
    )

    assert response.status_code == 201
    assert response.headers["content-type"].startswith("application/json")

    data = response.json()

    required_fields = {
        "id",
        "user_id",
        "problem_id",
        "language",
        "verdict",
        "stdout",
        "stderr",
        "execution_time_ms",
        "created_at"
    }

    assert required_fields.issubset(data.keys())
    assert data["problem_id"] == problem_id
    assert data["language"] == "cpp"
    assert data["verdict"] == "Accepted"
    assert data["stdout"] == "5\n"
    assert data["stderr"] == ""
    assert data["execution_time_ms"] == 10
    assert data["id"] is not None
    assert data["user_id"] is not None
    assert data["created_at"] is not None
