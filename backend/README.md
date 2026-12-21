# JudgeBox Backend (Sprint 2 starter)

FastAPI + SQLAlchemy + SQLite development backend. Includes user/problem creation,
C++ submission endpoint, verdict persistence, and Swagger documentation.

## 1. Requirements
- Python 3.10+
- g++ (for C++17 submissions)
- VS Code (recommended)

## 2. Setup on Ubuntu
From the `backend` directory:

```bash
sudo apt update
sudo apt install python3 python3-venv python3-pip g++ -y
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
cp .env.example .env
```

## 3. Run API
```bash
uvicorn app.main:app --reload
```
Open:
- http://127.0.0.1:8000
- http://127.0.0.1:8000/docs (Swagger UI)

## 4. Test workflow in Swagger
1. `POST /api/users`:
```json
{"username":"shan","email":"shan@example.com"}
```
2. `POST /api/problems`:
```json
{
  "title":"Add Two Numbers",
  "description":"Read two integers and print their sum.",
  "input_data":"2 3\n",
  "expected_output":"5\n"
}
```
3. `POST /api/submissions`:
```json
{
  "user_id":1,
  "problem_id":1,
  "language":"cpp",
  "source_code":"#include <iostream>\nusing namespace std;\nint main(){int a,b;cin>>a>>b;cout<<a+b<<endl;}"
}
```
The response includes the verdict and stored submission ID.

## 5. Database
SQLite database file `judgebox.db` is created automatically in the backend directory.
Tables: `users`, `problems`, `submissions`.

## 6. Important security limitation
The included C++ runner is for local coursework demonstrations only. A timeout is not
a security sandbox. It does not reliably enforce memory, process-count, filesystem,
network, or syscall restrictions. Do not expose this API to the internet or run
untrusted code on a shared/production machine. Before real deployment, run every
submission inside a properly isolated container or VM with non-root execution,
network disabled, read-only base filesystem, strict CPU/memory/PID limits, syscall
filtering, and per-submission cleanup.

## 7. Sprint 1 core integration
This starter uses a local `g++` subprocess runner. If Sprint 1 already has a daemon,
IPC protocol, or C++ judge executable, replace `judge_cpp()` in
`app/services/judge_service.py` with an adapter for that existing interface.
Agree with the core team on request/response format before integration.
