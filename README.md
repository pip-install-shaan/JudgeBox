# JudgeBox – Online Coding Judge System

**Course:** CC323L – Operating Systems Lab
**Project:** P2 – Advanced

## About the Project

JudgeBox is an online coding judge system designed to allow users to submit C/C++ programs and evaluate them against predefined test cases.

The system focuses on Operating Systems concepts, particularly process creation, process execution, inter-process communication, process monitoring, and resource management.

## Problem Statement

Manual evaluation of programming submissions can be time-consuming and inconsistent. JudgeBox aims to automate code compilation, execution, and evaluation while demonstrating practical Operating Systems concepts.

## Key Features

- C/C++ code submission and compilation.
- Automated program execution.
- Child process management.
- Inter-process communication.
- Execution monitoring.
- CPU and memory resource limits.
- Test case management.
- Automated output comparison.
- Submission verdict generation.

## Operating Systems Concepts

The project demonstrates the following concepts:

| Concept | Purpose |
|---|---|
| `fork()` | Create child processes |
| `exec()` | Execute compiled programs |
| `waitpid()` | Monitor child processes |
| `pipe()` | Enable inter-process communication |
| `setrlimit()` | Apply resource limits |
| Signals | Handle process termination and errors |

## Proposed Technology Stack

- **Core:** C/C++
- **Operating System:** Linux
- **Build System:** GNU Make
- **Frontend:** React
- **Backend:** Node.js / Express
- **Database:** PostgreSQL
- **Version Control:** Git / GitHub

*Technology choices are subject to team confirmation.*

## Project Architecture

The proposed system consists of:

1. **Frontend:** User interface for code submission and results.
2. **Backend:** Handles requests and submission management.
3. **OS Core:** Compiles and executes submitted programs using Linux process-management mechanisms.
4. **Database:** Stores problems, test cases, and submission records.

## Team Members

| Name | Student ID |
|---|---|
| Muhammad Anas Tahir | F2024266985 |
| Muhammad Shan | F2024266410 |
| Muhammad Saad | F2024266312 |
| Sufiyan Ahmed | F2024266321 |

## Project Status

**Current Phase:** Planning and Sprint 1 preparation.

The project is being developed as part of the Operating Systems Lab semester project.

## Repository

[JudgeBox – GitHub Repository](https://github.com/pip-install-shaan/JudgeBox)
