from datetime import datetime, timezone

from sqlalchemy import (
    BigInteger,
    CheckConstraint,
    DateTime,
    ForeignKey,
    Integer,
    String,
    Text,
    func,
)
from sqlalchemy.orm import Mapped, mapped_column

from app.database import Base


# PostgreSQL uses BIGINT; SQLite uses INTEGER for autoincrementing IDs.
ID_TYPE = BigInteger().with_variant(Integer, "sqlite")


def utc_now():
    return datetime.now(timezone.utc)


class User(Base):
    __tablename__ = "users"

    id: Mapped[int] = mapped_column(
        "user_id", ID_TYPE, primary_key=True, autoincrement=True
    )
    username: Mapped[str] = mapped_column(String(50), unique=True, nullable=False)
    email: Mapped[str] = mapped_column(String(255), unique=True, nullable=False)
    password_hash: Mapped[str] = mapped_column(String(255), nullable=False)
    role: Mapped[str] = mapped_column(
        String(20), nullable=False, default="student", server_default="student"
    )
    created_at: Mapped[datetime] = mapped_column(
        DateTime(timezone=True), nullable=False, server_default=func.now()
    )


class Problem(Base):
    __tablename__ = "problems"

    id: Mapped[int] = mapped_column(
        "problem_id", ID_TYPE, primary_key=True, autoincrement=True
    )
    title: Mapped[str] = mapped_column(String(200), nullable=False)
    description: Mapped[str] = mapped_column(Text, nullable=False)
    difficulty: Mapped[str] = mapped_column(
        String(10), nullable=False, default="Easy", server_default="Easy"
    )
    created_by: Mapped[int] = mapped_column(
        ID_TYPE, ForeignKey("users.user_id"), nullable=False
    )
    created_at: Mapped[datetime] = mapped_column(
        DateTime(timezone=True), nullable=False, server_default=func.now()
    )


class TestCase(Base):
    __tablename__ = "test_cases"

    id: Mapped[int] = mapped_column(
        "test_case_id", ID_TYPE, primary_key=True, autoincrement=True
    )
    problem_id: Mapped[int] = mapped_column(
        ID_TYPE,
        ForeignKey("problems.problem_id", ondelete="CASCADE"),
        nullable=False,
        index=True,
    )
    input_data: Mapped[str] = mapped_column(Text, nullable=False)
    expected_output: Mapped[str] = mapped_column(Text, nullable=False)
    is_sample: Mapped[bool] = mapped_column(
        nullable=False, default=False, server_default="false"
    )
    created_at: Mapped[datetime] = mapped_column(
        DateTime(timezone=True), nullable=False, server_default=func.now()
    )


class Submission(Base):
    __tablename__ = "submissions"
    __table_args__ = (
        CheckConstraint(
            "verdict IS NULL OR verdict IN ('AC', 'WA', 'CE', 'RE', 'TLE')",
            name="submissions_verdict_check",
        ),
    )
    id: Mapped[int] = mapped_column(
        "submission_id", ID_TYPE, primary_key=True, autoincrement=True
    )
    user_id: Mapped[int] = mapped_column(
        ID_TYPE, ForeignKey("users.user_id", ondelete="RESTRICT"), nullable=False
    )
    problem_id: Mapped[int] = mapped_column(
        ID_TYPE, ForeignKey("problems.problem_id", ondelete="RESTRICT"), nullable=False
    )
    source_code: Mapped[str] = mapped_column(Text, nullable=False)
    language: Mapped[str] = mapped_column(String(20), nullable=False)
    verdict: Mapped[str | None] = mapped_column(String(3), nullable=True)
    created_at: Mapped[datetime] = mapped_column(
        "submitted_at",
        DateTime(timezone=True),
        nullable=False,
        server_default=func.now(),
    )
