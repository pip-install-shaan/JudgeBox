
def register_and_login(client):
    client.post(
        "/api/users",
        json={
            "username": "problem_tester",
            "email": "problem_tester@example.com",
            "password": "TestPassword123"
        }
    )

    response = client.post(
        "/api/users/login",
        data={
            "username": "problem_tester",
            "password": "TestPassword123"
        }
    )

    return response.json()["access_token"]


def test_create_problem_requires_authentication(client):
    response = client.post(
        "/api/problems",
        json={
            "title": "Test Addition",
            "description": "Add two numbers",
            "input_data": "2 3",
            "expected_output": "5"
        }
    )

    assert response.status_code == 401


def test_create_problem_with_valid_token(client):
    token = register_and_login(client)

    response = client.post(
        "/api/problems",
        headers={"Authorization": "Bearer " + token},
        json={
            "title": "Test Addition",
            "description": "Add two numbers",
            "input_data": "2 3",
            "expected_output": "5"
        }
    )

    assert response.status_code == 201
    assert response.json()["title"] == "Test Addition"


def test_list_problems_is_public(client):
    response = client.get("/api/problems")

    assert response.status_code == 200
