
# JudgeBox – Online Coding Judge System

**Course:** CC323L – Operating Systems Lab
**Project:** P2 – Advanced
**University:** UMT Lahore

## About

JudgeBox is an online coding judge system that allows users to submit C++ programs and evaluate them against predefined test cases.

The system demonstrates operating-system concepts including process creation, execution, inter-process communication, process monitoring, and resource management.

## Technology Stack

| Component | Technology |
|---|---|
| Frontend | React, Vite |
| Web Server / Reverse Proxy | Nginx |
| Backend API | Python, FastAPI |
| OS Judging Core | C++17 |
| Database | SQLite |
| Containers | Docker, Docker Compose |
| Version Control | Git, GitHub |

## Architecture

- **Frontend:** React application served by Nginx.
- **Backend:** FastAPI handles authentication, problems, submissions, and results.
- **OS Core:** C++ program compiles and executes submitted programs against test cases.
- **Database:** SQLite stores application data in a persistent Docker volume.
- **Networking:** Nginx forwards `/api/` requests to the backend over the Docker Compose network.

## Features

- User registration and authentication.
- Problem listing and test-case management.
- C++ source-code submissions.
- Automated compilation and execution.
- Output comparison and verdict generation.
- Execution timeouts and process management.
- CPU and memory resource management.
- Persistent database storage.
- Dockerized frontend and backend.
- Backend API documentation through Swagger UI.

## Project Structure

```text
JudgeBox/
├── backend/
│   ├── app/
│   ├── tests/
│   ├── Dockerfile
│   ├── requirements.txt
│   └── .env.example
├── frontend/
│   ├── src/
│   ├── public/
│   ├── Dockerfile
│   └── nginx.conf
├── os-core/
│   ├── include/
│   ├── src/
│   ├── tests/
│   └── Makefile
├── database/
├── docs/
├── .dockerignore
├── docker-compose.yml
└── README.md
```

## Run with Docker Compose

### Requirements

- Docker Engine
- Docker Compose plugin
- Git
- OpenSSL

### 1. Clone the repository

```bash
git clone https://github.com/pip-install-shaan/JudgeBox.git
cd JudgeBox
```

### 2. Configure environment variables

Copy the example environment file:

```bash
cp backend/.env.example backend/.env
```

Generate a secure JWT secret:

```bash
openssl rand -hex 32
```

Open the environment file:

```bash
nano backend/.env
```

Replace the placeholder `JWT_SECRET_KEY` with the generated secret.

Save the file and exit.

**Important:** Never commit `backend/.env` or expose your JWT secret. Each developer should use their own secret.

### 3. Build and start the application

Run:

```bash
sudo docker compose up --build -d
```

Docker Compose builds the frontend and backend images and starts both services.

The backend container also builds and runs the C++ judging core.

### 4. Access the application

| Service | URL |
|---|---|
| Frontend | http://localhost |
| Backend API | http://localhost:8000 |
| API Documentation | http://localhost:8000/docs |
| OpenAPI Schema | http://localhost:8000/openapi.json |
| Backend Health | http://localhost:8000/health |
| Frontend Health | http://localhost/health |

### 5. Check container status

```bash
sudo docker compose ps
```

Both frontend and backend containers should report healthy status.

### 6. View application logs

View all services:

```bash
sudo docker compose logs -f
```

View backend logs:

```bash
sudo docker compose logs -f backend
```

View frontend logs:

```bash
sudo docker compose logs -f frontend
```

### 7. Stop the application

```bash
sudo docker compose down
```

The SQLite database is stored in the persistent `judgebox_data` Docker volume.

It remains available when containers are stopped or recreated.

**Warning:** Do not use `sudo docker compose down -v` unless you intentionally want to delete the database volume and its stored data.

## Docker Configuration

### Backend Container

The backend Docker image:

- Uses Python 3.13.
- Installs backend dependencies.
- Installs the required C++ build tools.
- Builds the JudgeBox OS Core executable.
- Runs the FastAPI application using Uvicorn.
- Uses a non-root application user.
- Exposes port 8000.
- Includes a health check.

### Frontend Container

The frontend Docker image:

- Uses Node.js 22 Alpine for building the React application.
- Installs dependencies using `npm ci`.
- Builds production frontend assets using Vite.
- Uses Nginx Alpine to serve the production build.
- Reverse proxies `/api/` requests to the backend.
- Supports React Router through Nginx fallback routing.
- Includes a health check.

### Docker Networking

The frontend and backend communicate over the Docker Compose network.

The browser accesses the frontend through Nginx. API requests are forwarded internally to the backend service.

The frontend uses `/api` as its production API base URL.

### Persistent Storage

The backend database is stored at:

```text
/data/judgebox.db
```

Docker Compose mounts the named volume:

```text
judgebox_data
```

This preserves database records across container restarts and recreation.

## Environment Variables

The backend configuration is documented in `backend/.env.example`.

| Variable | Purpose |
|---|---|
| `DATABASE_URL` | Database connection URL |
| `JWT_SECRET_KEY` | Secret used for authentication tokens |
| `JWT_ALGORITHM` | JWT signing algorithm |
| `ACCESS_TOKEN_EXPIRE_MINUTES` | Authentication token expiration |
| `CXX_COMPILER` | C++ compiler |
| `EXECUTION_TIMEOUT_SECONDS` | Program execution timeout |
| `COMPILE_TIMEOUT_SECONDS` | Compilation timeout |
| `MAX_SOURCE_BYTES` | Maximum submitted source-code size |

Docker Compose configures the database path as `/data/judgebox.db` and the OS Core executable path inside the backend container.

## Development and Testing

### Backend Setup

From the repository root:

```bash
cd backend
python -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
```

Configure the backend `.env` file before running the application.

### Run Backend Tests

From the `backend` directory:

```bash
python -m pytest -v
```

### Run Backend Development Server

```bash
uvicorn app.main:app --reload
```

The backend API will be available at:

```text
http://127.0.0.1:8000
```

### Build OS Core

From the repository root:

```bash
make -C os-core
```

### Run OS Core Tests

```bash
make -C os-core test
```

### Frontend Development

From the repository root:

```bash
cd frontend
npm install
VITE_API_BASE_URL=http://127.0.0.1:8000/api npm run dev
```

The backend should be running separately when using the frontend development server.

The Vite development server will display the frontend URL in the terminal.

## Continuous Integration

JudgeBox uses GitHub Actions to validate the project automatically. The CI workflow runs on pull requests and configured pushes and includes:

- **Frontend Build:** Installs frontend dependencies and builds the React application.
- **Backend Tests:** Installs backend dependencies, builds the OS-core integration and runs the backend test suite.
- **OS Core Tests:** Builds the C++ judging core and runs its Makefile test target.

All required CI checks must pass before a pull request is accepted.

## Screenshots

The following screenshots provide visual evidence of the JudgeBox application, its API, authentication, and OS-core testing.

### Application Screenshots

**Home Screen**

![JudgeBox Home Screen](docs/screenshots/home_screen.png)

**Registration Screen**

![JudgeBox Registration](docs/screenshots/register_screen.png)

**Problem Screen**

![JudgeBox Problem Screen](docs/screenshots/Problem_screen.png)

### Backend and API Screenshots

**API Documentation**

![JudgeBox API](docs/screenshots/api_screen.png)

**Backend Health Status**

![Backend Health Status](docs/screenshots/health_status.png)

**JWT Authentication Testing**

![JWT Authentication Testing](docs/screenshots/jwt_testing.png)

### OS Core Testing

**OS Core Test Results**

![OS Core Tests](docs/screenshots/os_core_tests.png)

All screenshots are included as evidence of the implemented application and project testing.
## Team Members and Ownership

The following ownership summary is based on the assigned JudgeBox GitHub user stories across all three development sprints. US-35 is a shared team responsibility.

### Sprint 1 — OS Core (US-01 to US-12)

| Team Member | Assigned User Stories | Main Contribution |
|---|---|---|
| Muhammad Anas Tahir | US-01, US-02, US-03 | OS-core project structure, C/C++ compilation, child-process execution |
| Muhammad Shan | US-04, US-05, US-06 | Process monitoring, test-case management, program input delivery |
| Muhammad Sufiyan Ahmed | US-07, US-08, US-09 | Standard output capture, runtime error capture, execution time limits |
| Muhammad Saad | US-10, US-11, US-12 | Output comparison, verdict generation, compilation and execution failure handling |

### Sprint 2 — Backend and Database (US-13 to US-24)

| Team Member | Assigned User Stories | Main Contribution |
|---|---|---|
| Muhammad Shan | US-13, US-14, US-15 | FastAPI foundation, submission validation, OS-core integration |
| Muhammad Anas Tahir | US-16, US-17, US-18 | Database schema, migrations and seed data, submission storage and history |
| Muhammad Sufiyan Ahmed | US-19, US-20, US-21 | Judge-core request interface, verdict handling, execution and child-process failure management |
| Muhammad Saad | US-22, US-23, US-24 | API documentation, backend API testing, end-to-end integration testing |

### Sprint 3 — Frontend, Docker and CI (US-25 to US-35)

| Team Member | Assigned User Stories | Main Contribution |
|---|---|---|
| Muhammad Shan | US-25, US-26, US-34 | React application layout, registration and login, GitHub Actions CI |
| Muhammad Anas Tahir | US-27, US-28 | Problem catalogue and details, problem creation |
| Muhammad Sufiyan Ahmed | US-29, US-30, US-31 | Code submission editor, submission API and verdict display, submission history |
| Muhammad Saad | US-32, US-33 | Backend Docker image and judge-core build, frontend Docker image and Docker Compose |
| Entire Team | US-35 | Full-stack integration, mobile QA, final testing, documentation and v0.3 release |

## Release Information

**Target release:** v0.3  
**Sprint:** Sprint 3

The v0.3 release represents the integrated JudgeBox application, including the React frontend, FastAPI backend, C++ OS judging core, Docker configuration, automated tests and project documentation.

The `v0.3` Git tag should be created on the accepted Sprint 3 commit after the final release changes have been merged into `main`.

## Operating Systems Concepts

| Concept | Purpose |
|---|---|
| `fork()` | Create child processes |
| `exec()` | Execute compiled programs |
| `waitpid()` | Monitor child processes |
| `pipe()` | Enable inter-process communication |
| `setrlimit()` | Apply resource limits |
| Signals | Handle process termination and errors |

## Team Members

| Name | Student ID |
|---|---|
| Muhammad Anas Tahir | F2024266985 |
| Muhammad Shan | F2024266410 |
| Muhammad Saad | F2024266312 |
| Sufiyan Ahmed | F2024266321 |

## Repository

[JudgeBox – GitHub Repository](https://github.com/pip-install-shaan/JudgeBox)
