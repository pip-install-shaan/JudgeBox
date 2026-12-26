from fastapi import FastAPI
from fastapi.middleware.cors import CORSMiddleware

from app.database import Base, engine
from app.routes import users, problems, submissions

Base.metadata.create_all(bind=engine)

app = FastAPI(
    title="JudgeBox API",
    version="0.2.0",
    description="Backend API for the JudgeBox programming judge semester project."
)

app.add_middleware(
    CORSMiddleware,
    allow_origins=[
        "http://localhost:5173",
        "http://127.0.0.1:5173",
    ],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

app.include_router(users.router, prefix="/api")
app.include_router(problems.router, prefix="/api")
app.include_router(submissions.router, prefix="/api")


@app.get("/")
def root():
    return {"message": "JudgeBox API is running", "docs": "/docs"}


@app.get("/health")
def health():
    return {"status": "ok"}
