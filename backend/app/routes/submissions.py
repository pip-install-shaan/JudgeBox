
from typing import List

from fastapi import APIRouter, Depends, HTTPException
from sqlalchemy.orm import Session

from app.config import settings
from app.database import get_db
from app.models import Problem, Submission, User
from app.schemas import SubmissionCreate, SubmissionOut
from app.services.judge_service import judge_cpp
from app.auth import get_current_user


router = APIRouter(prefix="/submissions", tags=["Submissions"])


# Create a submission
@router.post("", response_model=SubmissionOut, status_code=201)
def create_submission(
    payload: SubmissionCreate,
    db: Session = Depends(get_db),
    current_user: User = Depends(get_current_user)
):
    if len(payload.source_code.encode("utf-8")) > settings.max_source_bytes:
        raise HTTPException(
            status_code=413,
            detail="Source code is too large"
        )

    problem = db.get(Problem, payload.problem_id)

    if not problem:
        raise HTTPException(
            status_code=404,
            detail="Problem not found"
        )

    submission = Submission(
        user_id=current_user.id,
        problem_id=payload.problem_id,
        language="cpp",
        source_code=payload.source_code,
        verdict="Pending"
    )

    db.add(submission)
    db.commit()
    db.refresh(submission)

    result = judge_cpp(
        payload.source_code,
        problem.input_data,
        problem.expected_output
    )

    submission.verdict = result.verdict
    submission.stdout = result.stdout
    submission.stderr = result.stderr
    submission.execution_time_ms = result.execution_time_ms

    db.commit()
    db.refresh(submission)

    return submission


# View a user's own submission history
@router.get("/user/{user_id}/history", response_model=List[SubmissionOut])
def user_history(
    user_id: int,
    db: Session = Depends(get_db),
    current_user: User = Depends(get_current_user)
):
    if user_id != current_user.id:
        raise HTTPException(
            status_code=403,
            detail="You cannot access another user's submission history"
        )

    return (
        db.query(Submission)
        .filter_by(user_id=current_user.id)
        .order_by(Submission.created_at.desc())
        .all()
    )


# View a single submission
@router.get("/{submission_id}", response_model=SubmissionOut)
def get_submission(
    submission_id: int,
    db: Session = Depends(get_db),
    current_user: User = Depends(get_current_user)
):
    item = db.get(Submission, submission_id)

    if not item:
        raise HTTPException(
            status_code=404,
            detail="Submission not found"
        )

    if item.user_id != current_user.id:
        raise HTTPException(
            status_code=403,
            detail="You cannot access another user's submission"
        )

    return item
