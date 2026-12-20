# JudgeBox Database Design

**User Story:** US-16 – Design Database Schema  
**Database:** PostgreSQL

## 1. Overview

The JudgeBox database contains three relational tables:

- `users`: Stores user account information.
- `problems`: Stores programming problem details.
- `submissions`: Stores submitted source code and judge results.

## 2. Table Relationships

1. One user can create multiple problems.
2. One user can make multiple submissions.
3. One problem can receive multiple submissions.
4. Every problem is associated with its creator through `created_by`.
5. Every submission is associated with a user and a problem.

## 3. Primary and Foreign Keys

| Table | Primary Key | Foreign Keys |
|---|---|---|
| users | user_id | None |
| problems | problem_id | created_by → users.user_id |
| submissions | submission_id | user_id → users.user_id; problem_id → problems.problem_id |

## 4. Constraints

- Usernames and email addresses must be unique.
- Required fields cannot be NULL.
- User roles are restricted to student, instructor, or admin.
- Problem difficulty is restricted to Easy, Medium, or Hard.
- Submission verdicts use the judge engine's codes:
  - AC: Accepted
  - WA: Wrong Answer
  - CE: Compilation Error
  - RE: Runtime Error
  - TLE: Time Limit Exceeded
- A NULL verdict represents a submission awaiting its final result.
- Foreign keys use ON DELETE RESTRICT to protect related records.
- Passwords are stored as password hashes, never as plaintext.

## 5. Indexes

- `idx_submissions_user_history`: Supports retrieving a user's submissions in newest-first order.
- `idx_submissions_problem_id`: Supports retrieving submissions associated with a problem.

## 6. Schema File

The SQL definitions are provided in `schema.sql`.

Run the schema against a PostgreSQL database using:

```bash
psql -U <username> -d <database_name> -f database/schema.sql

