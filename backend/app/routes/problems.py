from typing import List

from fastapi import APIRouter, Depends, HTTPException
from sqlalchemy.orm import Session

from app.auth import get_current_user
from app.database import get_db
from app.models import Problem, TestCase, User
from app.schemas import ProblemCreate, ProblemOut

router = APIRouter(prefix="/problems", tags=["Problems"])


@router.post("", response_model=ProblemOut, status_code=201)
def create_problem(
    payload: ProblemCreate,
    db: Session = Depends(get_db),
    current_user: User = Depends(get_current_user),
):
    problem = Problem(
        title=payload.title,
        description=payload.description,
        difficulty=payload.difficulty,
        created_by=current_user.id,
    )

    try:
        db.add(problem)
        db.flush()

        # Preserve compatibility with the existing problem creation API.
        if payload.input_data or payload.expected_output:
            test_case = TestCase(
                problem_id=problem.id,
                input_data=payload.input_data,
                expected_output=payload.expected_output,
                is_sample=True,
            )
            db.add(test_case)

        db.commit()
        db.refresh(problem)

    except Exception:
        db.rollback()
        raise

    return problem


@router.get("", response_model=List[ProblemOut])
def list_problems(db: Session = Depends(get_db)):
    return db.query(Problem).order_by(Problem.id).all()


@router.get("/{problem_id}", response_model=ProblemOut)
def get_problem(problem_id: int, db: Session = Depends(get_db)):
    problem = db.get(Problem, problem_id)

    if not problem:
        raise HTTPException(status_code=404, detail="Problem not found")

    return problem
