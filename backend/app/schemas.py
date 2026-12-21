from typing import Optional
from datetime import datetime

from pydantic import (
    BaseModel,
    ConfigDict,
    Field,
    field_validator,
)


class UserCreate(BaseModel):
    username: str = Field(min_length=2, max_length=50)
    email: str = Field(min_length=5, max_length=255)
    password: str = Field(min_length=8, max_length=128)


class UserOut(BaseModel):
    id: int
    username: str
    email: str
    role: str
    created_at: datetime

    model_config = ConfigDict(from_attributes=True)


class Token(BaseModel):
    access_token: str
    token_type: str = "bearer"


class ProblemCreate(BaseModel):
    title: str = Field(min_length=1, max_length=200)
    description: str = Field(min_length=1)
    difficulty: str = "Easy"
    input_data: str = ""
    expected_output: str = ""


class ProblemOut(BaseModel):
    id: int
    title: str
    description: str
    difficulty: str
    created_by: int
    created_at: datetime

    model_config = ConfigDict(from_attributes=True)


class SubmissionCreate(BaseModel):
    problem_id: int = Field(gt=0, strict=True)
    language: str
    source_code: str

    @field_validator("language")
    @classmethod
    def validate_language(cls, value):
        normalized = value.strip().lower()

        if normalized not in ("cpp", "c++"):
            raise ValueError(
                "Unsupported language. Currently supported: cpp, c++."
            )

        return "cpp"

    @field_validator("source_code")
    @classmethod
    def validate_source_code(cls, value):
        if not value.strip():
            raise ValueError("Source code cannot be empty or whitespace.")

        return value


class SubmissionOut(BaseModel):
    id: int
    user_id: int
    problem_id: int
    language: str
    verdict: str
    stdout: str = ""
    stderr: str = ""
    execution_time_ms: Optional[int] = None
    created_at: datetime

    @field_validator("verdict", mode="before")
    @classmethod
    def normalize_verdict(cls, value):
        verdicts = {
            "AC": "Accepted",
            "WA": "Wrong Answer",
            "CE": "Compilation Error",
            "RE": "Runtime Error",
            "TLE": "Time Limit Exceeded",
        }
        return verdicts.get(value, value)

    model_config = ConfigDict(from_attributes=True)
