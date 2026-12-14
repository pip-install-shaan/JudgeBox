# Proposal – JudgeBox (P2)

**Course:** CC323L – Operating Systems Lab  
**Project:** P2 – JudgeBox (Advanced)  
**Team Members:**

1. Muhammad Anas Tahir — F2024266985
2. Muhammad Shan — F2024266410
3. Muhammad Saad — F2024266312
4. Sufyan Ahmed — F2024266321

## 1. Problem and Users

Students learning programming need a platform where they can submit code and receive automatic feedback about its correctness and execution. Manually checking multiple submissions is time-consuming for instructors and does not provide immediate feedback to students.

JudgeBox is an online programming judge that allows students to submit C/C++ solutions to programming problems. The system compiles and executes submissions against predefined test cases and generates verdicts. Its primary users are students, instructors, and system administrators.

## 2. What Makes JudgeBox Different

JudgeBox focuses on demonstrating Operating Systems concepts through a practical online judging environment. Unlike a simple code-submission platform, its execution engine will use process creation, inter-process communication, resource limits, and worker processes to execute submitted programs in a controlled environment.

The system will provide clear verdicts, submission history, and problem-management functionality.

## 3. OS Core Design

The OS core will be implemented in C/C++ on Linux.

**System calls and OS concepts:**
- `fork()` – creates a child process for executing a submitted program.
- `exec()` – executes the compiled submission in the child process.
- `pipe()` – transfers input to the program and captures its output.
- `waitpid()` – collects child-process status and prevents zombie processes.
- `setrlimit()` – applies CPU-time and memory limits.
- Signals – terminate programs that exceed execution limits.

**Algorithms and data structures:**
- A fixed-size worker pool will process submission jobs.
- A queue will hold pending jobs.
- Test-case comparison will determine whether output is correct.
- Execution monitoring will detect time and resource-limit violations.

**Communication with the backend:**

The backend will send a structured JSON request to the OS core through standard input. The core will return a structured JSON result through standard output. This provides a simple communication interface between the backend and execution engine.

## 4. System Architecture

The system will consist of five layers:

1. **Frontend Layer:** Provides the user interface for problems, code submission, submission history, and verdicts.
2. **Backend/API Layer:** Handles authentication, submissions, problem management, and communication with the OS core.
3. **OS Core Layer:** Compiles and executes submitted programs using Linux system calls and resource limits.
4. **Database Layer:** Stores users, problems, test cases, submissions, and execution results.
5. **Infrastructure/Hosting Layer:** Uses Linux and Docker to provide a consistent deployment and execution environment.

**Execution flow:**

Student → Frontend → Backend/API → OS Core → Execution Result → Database → Frontend

## 5. Stack and Hosting

- **C/C++:** Implements the OS execution engine and demonstrates operating-system concepts.
- **Linux:** Provides POSIX system calls and process-management functionality.
- **GNU Make:** Builds the OS core from the terminal.
- **React:** Proposed frontend framework for building the user interface.
- **Node.js and Express:** Proposed backend for APIs and communication with the OS core.
- **PostgreSQL:** Proposed database for persistent application data.
- **Docker:** Provides a consistent Linux environment for development and deployment.
- **GitHub and GitHub Actions:** Used for version control, collaboration, and automated builds.

*The frontend, backend, database, and deployment choices are proposed and will be finalized with the team.*

## 6. Risks and Fallbacks

**Risk 1: Unsafe or resource-intensive user programs.**  
Fallback: Apply CPU and memory limits, monitor execution time, and terminate programs that exceed their limits before exposing the system publicly.

**Risk 2: Integration problems between the backend and OS core.**  
Fallback: Develop and test the OS core independently using terminal input first, then integrate it through the defined standard-input/standard-output interface.

## 7. Sprint 1 Plan

The first sprint will focus on developing the standalone OS execution core.

Planned work:
- Establish the C/C++ project structure and Makefile.
- Implement process creation and execution using `fork()` and `exec()`.
- Implement input/output communication using pipes.
- Apply CPU and memory limits.
- Collect child-process status using `waitpid()`.
- Test sample submissions and basic error cases.
- Configure GitHub Actions to build the OS core.

**Sprint 1 target:** A standalone OS core that builds with `make` and executes sample submissions from the terminal.

**GitHub Repository:** https://github.com/pip-install-shaan/JudgeBox  
**Sprint 1 Milestone:** To be linked after creation on the team's GitHub Projects board.
