
from datetime import datetime, timedelta, timezone

import jwt

from app.config import settings


def register_test_user(client):
    return client.post(
        "/api/users",
        json={
            "username": "test_shan",
            "email": "test_shan@example.com",
            "password": "TestPassword123"
        }
    )


def test_user_registration(client):
    response = register_test_user(client)

    assert response.status_code == 201
    assert response.json()["username"] == "test_shan"
    assert "password_hash" not in response.json()


def test_successful_login(client):
    register_test_user(client)

    response = client.post(
        "/api/users/login",
        data={
            "username": "test_shan",
            "password": "TestPassword123"
        }
    )

    assert response.status_code == 200
    assert "access_token" in response.json()
    assert response.json()["token_type"] == "bearer"


def test_login_with_wrong_password(client):
    register_test_user(client)

    response = client.post(
        "/api/users/login",
        data={
            "username": "test_shan",
            "password": "WrongPassword123"
        }
    )

    assert response.status_code == 401


def test_users_endpoint_requires_authentication(client):
    response = client.get("/api/users")

    assert response.status_code == 401


def test_users_endpoint_with_valid_token(client):
    register_test_user(client)

    login_response = client.post(
        "/api/users/login",
        data={
            "username": "test_shan",
            "password": "TestPassword123"
        }
    )

    token = login_response.json()["access_token"]

    response = client.get(
        "/api/users",
        headers={"Authorization": "Bearer " + token}
    )

    assert response.status_code == 200
    assert len(response.json()) == 1


def test_invalid_jwt_token_rejected(client):
    response = client.get(
        "/api/users",
        headers={"Authorization": "Bearer invalid.token.value"}
    )

    assert response.status_code == 401
    assert response.json()["detail"] == (
        "Invalid or expired authentication token"
    )
    assert response.headers["www-authenticate"] == "Bearer"


def test_expired_jwt_token_rejected(client):
    expired_token = jwt.encode(
        {
            "sub": "1",
            "exp": datetime.now(timezone.utc) - timedelta(minutes=5)
        },
        settings.jwt_secret_key,
        algorithm=settings.jwt_algorithm
    )

    response = client.get(
        "/api/users",
        headers={"Authorization": "Bearer " + expired_token}
    )

    assert response.status_code == 401
    assert response.json()["detail"] == (
        "Invalid or expired authentication token"
    )
