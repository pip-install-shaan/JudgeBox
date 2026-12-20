-- =====================================================
-- JudgeBox Migration 002
-- Create test_cases table
-- =====================================================

CREATE TABLE test_cases (
    test_case_id BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,

    problem_id BIGINT NOT NULL,

    input_data TEXT NOT NULL,
    expected_output TEXT NOT NULL,

    is_sample BOOLEAN NOT NULL DEFAULT FALSE,

    created_at TIMESTAMPTZ NOT NULL DEFAULT CURRENT_TIMESTAMP,

    CONSTRAINT test_cases_problem_fk
        FOREIGN KEY (problem_id)
        REFERENCES problems(problem_id)
        ON DELETE CASCADE,

    CONSTRAINT test_cases_input_not_empty
        CHECK (LENGTH(TRIM(input_data)) > 0),

    CONSTRAINT test_cases_expected_output_not_empty
        CHECK (LENGTH(TRIM(expected_output)) > 0)
);

CREATE INDEX idx_test_cases_problem_id
    ON test_cases(problem_id);
