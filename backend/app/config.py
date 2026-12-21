from typing import Optional
from pydantic_settings import BaseSettings, SettingsConfigDict


class Settings(BaseSettings):
    database_url: str = "sqlite:///./judgebox.db"

    cxx_compiler: str = "g++"
    os_core_executable: Optional[str] = None
    execution_timeout_seconds: int = 2
    compile_timeout_seconds: int = 10
    max_source_bytes: int = 50_000

    # JWT authentication settings
    jwt_secret_key: str
    jwt_algorithm: str = "HS256"
    access_token_expire_minutes: int = 30

    model_config = SettingsConfigDict(
        env_file=".env",
        extra="ignore"
    )


settings = Settings()
