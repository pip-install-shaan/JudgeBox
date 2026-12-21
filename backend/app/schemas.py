
from typing import Optional
from datetime import datetime

from pydantic import BaseModel, ConfigDict, Field


# User registration
class UserCreate(BaseModel):
    username: str = Field(min_length=2, max_length=80)
    email: str = Field(min_length=5, max_length=255)
    password: str = Field(min_length=8, max_length=128)


# User information returned by the API
class UserOut(BaseModel):
    id: int
    username: str
    email: str
    created_at: datetime

    model_config = ConfigDict(from_attributes=True)


# JWT login response
class Token(BaseModel):
    access_token: str
    token_type: str = "bearer"


# Problem creation
class ProblemCreate(BaseModel):
    title: str = Field(min_length=1, max_length=200)
    description: str = ""
    input_data: str = ""
    expected_output: str


class ProblemOut(BaseModel):
    id: int
    title: str
    description: str
    input_data: str
    expected_output: str
    created_at: datetime

    model_config = ConfigDict(from_attributes=True)


# Submission creation
class SubmissionCreate(BaseModel):
    problem_id: int = Field(gt=0)
    language: str = Field(pattern="^(cpp|c\\+\\+)$")
    source_code: str = Field(min_length=1)


class SubmissionOut(BaseModel):
    id: int
    user_id: int
    problem_id: int
    language: str
    verdict: str
    stdout: str
    stderr: str
    execution_time_ms: Optional[int]
    created_at: datetime

    model_config = ConfigDict(from_attributes=True)
