# JudgeBox Database Design

**User Story:** US-16 – Design Database Schema  
**Database:** PostgreSQL

## 1. Overview

The JudgeBox database contains four relational tables:

- `users`: Stores user account information.
- `problems`: Stores programming problem details.
- `submissions`: Stores submitted source code and judge results.
- `test_cases`: Stores sample and hidden test cases for problems.

## 2. Table Relationships

1. One user can create multiple problems.
2. One user can make multiple submissions.
3. One problem can receive multiple submissions.
4. Every problem is associated with its creator through `created_by`.
5. Every submission is associated with a user and a problem.
6. Every test case belongs to a programming problem.

## 3. Primary and Foreign Keys

| Table | Primary Key | Foreign Keys |
|---|---|---|
| users | user_id | None |
| problems | problem_id | created_by → users.user_id |
| submissions | submission_id | user_id → users.user_id; problem_id → problems.problem_id |
| test_cases | test_case_id | problem_id → problems.problem_id |

## 4. Constraints

- Usernames and email addresses must be unique.
- Required fields cannot be NULL.
- User roles are restricted to student, instructor, or admin.
- Problem difficulty is restricted to Easy, Medium, or Hard.
- Submission verdicts use AC, WA, CE, RE and TLE.
- A NULL verdict represents a submission awaiting its final result.
- Foreign keys protect related records.
- Passwords are stored as hashes, never plaintext.

## 5. Indexes

- `idx_submissions_user_history`
- `idx_submissions_problem_id`
- `idx_test_cases_problem_id`

## 6. Schema File

The original SQL schema is provided in `schema.sql`.

It can be executed using:

```bash
psql -U <username> -d <database_name> -f database/schema.sql
```

## 7. Database Migrations

Migrations are stored in `database/migrations/`.

| Migration | Description |
|---|---|
| 001_initial_schema.sql | Creates users, problems and submissions. |
| 002_create_test_cases.sql | Creates the test_cases table. |

Applied migrations are tracked in `schema_migrations`.

## 8. Sample Seed Data

The file `seeds/001_sample_data.sql` inserts:
- One demonstration admin user.
- One demonstration student user.
- Two programming problems.
- Four test cases.

**Note:** Demonstration password hashes are placeholders, not production credentials.

## 9. Initialize the Database

Requirements: PostgreSQL server, `psql`, `createdb` and Bash.

From the repository root:

    ./database/init.sh

The script creates the database if needed, applies pending migrations and inserts sample data.

Default database name: `judgebox`.

To use another name:

    DB_NAME=my_judgebox ./database/init.sh

## 10. Manual Verification

Connect:

    psql -d judgebox

Verify:

    SELECT * FROM users;
    SELECT * FROM problems;
    SELECT * FROM test_cases;
    SELECT * FROM schema_migrations;
