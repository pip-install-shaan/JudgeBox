
from types import SimpleNamespace

from app.routes import submissions as submissions_routes


def register_and_login(client, username, email):
    registration = client.post(
        "/api/users",
        json={
            "username": username,
            "email": email,
            "password": "TestPassword123"
        }
    )

    assert registration.status_code == 201

    user_id = registration.json()["id"]

    login = client.post(
        "/api/users/login",
        data={
            "username": username,
            "password": "TestPassword123"
        }
    )

    assert login.status_code == 200

    token = login.json()["access_token"]

    return user_id, token


def create_test_problem(client, token):
    response = client.post(
        "/api/problems",
        headers={"Authorization": "Bearer " + token},
        json={
            "title": "Addition Test",
            "description": "Add two numbers",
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


def create_test_submission(client, token, problem_id):
    return client.post(
        "/api/submissions",
        headers={"Authorization": "Bearer " + token},
        json={
            "problem_id": problem_id,
            "language": "cpp",
            "source_code": "int main() { return 0; }"
        }
    )


def test_submission_requires_authentication(client):
    response = client.post(
        "/api/submissions",
        json={
            "problem_id": 1,
            "language": "cpp",
            "source_code": "int main() { return 0; }"
        }
    )

    assert response.status_code == 401


def test_authenticated_submission(
    client,
    monkeypatch
):
    monkeypatch.setattr(
        submissions_routes,
        "judge_cpp",
        fake_judge_cpp
    )

    user_id, token = register_and_login(
        client,
        "submit_user",
        "submit_user@example.com"
    )

    problem_id = create_test_problem(client, token)

    response = create_test_submission(
        client,
        token,
        problem_id
    )

    assert response.status_code == 201
    assert response.json()["verdict"] == "Accepted"
    assert response.json()["user_id"] == user_id


def test_user_cannot_view_another_users_submission(
    client,
    monkeypatch
):
    monkeypatch.setattr(
        submissions_routes,
        "judge_cpp",
        fake_judge_cpp
    )

    user1_id, token1 = register_and_login(
        client,
        "owner_user",
        "owner@example.com"
    )

    problem_id = create_test_problem(client, token1)

    submission = create_test_submission(
        client,
        token1,
        problem_id
    )

    assert submission.status_code == 201

    submission_id = submission.json()["id"]

    user2_id, token2 = register_and_login(
        client,
        "other_user",
        "other@example.com"
    )

    response = client.get(
        "/api/submissions/" + str(submission_id),
        headers={"Authorization": "Bearer " + token2}
    )

    assert response.status_code == 403


def test_user_cannot_view_another_users_history(client):
    user1_id, token1 = register_and_login(
        client,
        "history_owner",
        "history_owner@example.com"
    )

    user2_id, token2 = register_and_login(
        client,
        "history_other",
        "history_other@example.com"
    )

    response = client.get(
        "/api/submissions/user/" + str(user1_id) + "/history",
        headers={"Authorization": "Bearer " + token2}
    )

    assert response.status_code == 403


def test_user_can_view_own_submission_history(
    client,
    monkeypatch
):
    monkeypatch.setattr(
        submissions_routes,
        "judge_cpp",
        fake_judge_cpp
    )

    user_id, token = register_and_login(
        client,
        "history_user",
        "history_user@example.com"
    )

    problem_id = create_test_problem(client, token)

    submission = create_test_submission(
        client,
        token,
        problem_id
    )

    assert submission.status_code == 201

    response = client.get(
        "/api/submissions/user/" + str(user_id) + "/history",
        headers={"Authorization": "Bearer " + token}
    )

    assert response.status_code == 200
    assert len(response.json()) == 1
