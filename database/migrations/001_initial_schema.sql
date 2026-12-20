-- =====================================================
-- JudgeBox Database Schema
-- User Story: US-16 - Design Database Schema
-- Database: PostgreSQL
-- =====================================================

-- 1. USERS TABLE
CREATE TABLE users (
    user_id BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,

    username VARCHAR(50) NOT NULL UNIQUE,
    email VARCHAR(255) NOT NULL UNIQUE,
    password_hash VARCHAR(255) NOT NULL,

    role VARCHAR(20) NOT NULL DEFAULT 'student'
        CHECK (role IN ('student', 'instructor', 'admin')),

    created_at TIMESTAMPTZ NOT NULL DEFAULT CURRENT_TIMESTAMP,

    CONSTRAINT users_username_not_empty
        CHECK (LENGTH(TRIM(username)) > 0),

    CONSTRAINT users_email_not_empty
        CHECK (LENGTH(TRIM(email)) > 0),

    CONSTRAINT users_password_hash_not_empty
        CHECK (LENGTH(TRIM(password_hash)) > 0)
);


-- 2. PROBLEMS TABLE
CREATE TABLE problems (
    problem_id BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,

    title VARCHAR(200) NOT NULL,
    description TEXT NOT NULL,

    difficulty VARCHAR(10) NOT NULL
        CHECK (difficulty IN ('Easy', 'Medium', 'Hard')),

    created_by BIGINT NOT NULL,

    created_at TIMESTAMPTZ NOT NULL DEFAULT CURRENT_TIMESTAMP,

    CONSTRAINT problems_creator_fk
        FOREIGN KEY (created_by)
        REFERENCES users(user_id)
        ON DELETE RESTRICT,

    CONSTRAINT problems_title_not_empty
        CHECK (LENGTH(TRIM(title)) > 0),

    CONSTRAINT problems_description_not_empty
        CHECK (LENGTH(TRIM(description)) > 0)
);


-- 3. SUBMISSIONS TABLE
CREATE TABLE submissions (
    submission_id BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,

    user_id BIGINT NOT NULL,
    problem_id BIGINT NOT NULL,

    source_code TEXT NOT NULL,
    language VARCHAR(20) NOT NULL,

    -- NULL means the submission has not received
    -- its final verdict yet.
    verdict VARCHAR(3),

    submitted_at TIMESTAMPTZ NOT NULL DEFAULT CURRENT_TIMESTAMP,

    CONSTRAINT submissions_user_fk
        FOREIGN KEY (user_id)
        REFERENCES users(user_id)
        ON DELETE RESTRICT,

    CONSTRAINT submissions_problem_fk
        FOREIGN KEY (problem_id)
        REFERENCES problems(problem_id)
        ON DELETE RESTRICT,

    CONSTRAINT submissions_verdict_check
        CHECK (
            verdict IS NULL OR
            verdict IN ('AC', 'WA', 'CE', 'RE', 'TLE')
        ),

    CONSTRAINT submissions_source_not_empty
        CHECK (LENGTH(TRIM(source_code)) > 0),

    CONSTRAINT submissions_language_not_empty
        CHECK (LENGTH(TRIM(language)) > 0)
);


-- 4. INDEXES
-- Improve user submission-history queries, newest first.
CREATE INDEX idx_submissions_user_history
    ON submissions(user_id, submitted_at DESC);

-- Improve problem submission-history queries.
CREATE INDEX idx_submissions_problem_id
    ON submissions(problem_id);


-- =====================================================
-- END OF JUDGEBOX DATABASE SCHEMA
-- =====================================================
