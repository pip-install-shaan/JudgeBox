from pathlib import Path

from app.config import settings
from app.models import Submission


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


def create_test_problem(client, token, expected_output="5\n"):
    response = client.post(
        "/api/problems",
        headers={"Authorization": f"Bearer {token}"},
        json={
            "title": "E2E Addition Test",
            "description": "Add two numbers",
            "input_data": "2 3",
            "expected_output": expected_output
        }
    )

    assert response.status_code == 201

    return response.json()["id"]


def submit_cpp(client, token, problem_id, source_code):
    return client.post(
        "/api/submissions",
        headers={"Authorization": f"Bearer {token}"},
        json={
            "problem_id": problem_id,
            "language": "cpp",
            "source_code": source_code
        }
    )


ADDITION_PROGRAM = """
#include <iostream>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;
    cout << a + b << endl;
    return 0;
}
"""


def test_e2e_accepted_submission_and_database_persistence(
    client,
    test_db
):
    user_id, token = register_and_login(
        client,
        "e2e_accepted",
        "e2e_accepted@example.com"
    )

    problem_id = create_test_problem(client, token)

    response = submit_cpp(
        client,
        token,
        problem_id,
        ADDITION_PROGRAM
    )

    assert response.status_code == 201

    result = response.json()

    assert result["verdict"] == "Accepted"
    assert result["user_id"] == user_id
    assert result["problem_id"] == problem_id
    assert result["language"] == "cpp"
    assert result["stdout"].strip() == "5"
    assert result["execution_time_ms"] is not None
    assert result["execution_time_ms"] >= 0

    db = test_db()
    try:
        saved_submission = db.query(Submission).filter(
            Submission.id == result["id"]
        ).first()

        assert saved_submission is not None
        assert saved_submission.user_id == user_id
        assert saved_submission.problem_id == problem_id
        assert saved_submission.verdict == "AC"
        assert saved_submission.source_code == ADDITION_PROGRAM
    finally:
        db.close()

    history = client.get(
        f"/api/submissions/user/{user_id}/history",
        headers={"Authorization": f"Bearer {token}"}
    )

    assert history.status_code == 200
    assert len(history.json()) == 1
    assert history.json()[0]["id"] == result["id"]


def test_e2e_wrong_answer_verdict(client, test_db):
    user_id, token = register_and_login(
        client,
        "e2e_wrong",
        "e2e_wrong@example.com"
    )

    problem_id = create_test_problem(client, token)

    wrong_program = """
#include <iostream>
using namespace std;

int main() {
    cout << 999 << endl;
    return 0;
}
"""

    response = submit_cpp(
        client,
        token,
        problem_id,
        wrong_program
    )

    assert response.status_code == 201

    result = response.json()

    assert result["verdict"] == "Wrong Answer"
    assert result["user_id"] == user_id

    db = test_db()
    try:
        saved_submission = db.query(Submission).filter(
            Submission.id == result["id"]
        ).first()

        assert saved_submission is not None
        assert saved_submission.verdict == "WA"
        assert saved_submission.user_id == user_id
    finally:
        db.close()


def test_e2e_execution_timeout(
    client,
    monkeypatch
):
    monkeypatch.setattr(
        settings,
        "execution_timeout_seconds",
        1
    )

    _, token = register_and_login(
        client,
        "e2e_timeout",
        "e2e_timeout@example.com"
    )

    problem_id = create_test_problem(client, token)

    infinite_loop_program = """
int main() {
    while (true) {}
    return 0;
}
"""

    response = submit_cpp(
        client,
        token,
        problem_id,
        infinite_loop_program
    )

    assert response.status_code == 201
    assert response.json()["verdict"] == "Time Limit Exceeded"


def test_e2e_os_core_communication_failure(
    client,
    monkeypatch,
    tmp_path
):
    missing_executable = tmp_path / "missing-judgebox-core"

    monkeypatch.setattr(
        settings,
        "os_core_executable",
        str(missing_executable)
    )

    _, token = register_and_login(
        client,
        "e2e_core_failure",
        "e2e_core_failure@example.com"
    )

    problem_id = create_test_problem(client, token)

    response = submit_cpp(
        client,
        token,
        problem_id,
        ADDITION_PROGRAM
    )

    assert response.status_code == 201

    result = response.json()

    assert result["verdict"] == "Runtime Error"
    assert "OS-Core executable not found" in result["stderr"]
