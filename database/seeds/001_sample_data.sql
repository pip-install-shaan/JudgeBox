-- =====================================================
-- JudgeBox Sample Seed Data
-- Users, programming problems and test cases
-- =====================================================

-- 1. SAMPLE USERS
INSERT INTO users (username, email, password_hash, role)
VALUES
(
    'admin_demo',
    'admin@judgebox.dev',
    'DEMO_HASH_REPLACE_BEFORE_PRODUCTION',
    'admin'
),
(
    'student_demo',
    'student@judgebox.dev',
    'DEMO_HASH_REPLACE_BEFORE_PRODUCTION',
    'student'
)
ON CONFLICT (username) DO NOTHING;


-- 2. SAMPLE PROBLEMS
INSERT INTO problems (title, description, difficulty, created_by)
SELECT
    'Add Two Numbers',
    'Read two integers and print their sum.',
    'Easy',
    user_id
FROM users
WHERE username = 'admin_demo'
AND NOT EXISTS (
    SELECT 1 FROM problems
    WHERE title = 'Add Two Numbers'
);


INSERT INTO problems (title, description, difficulty, created_by)
SELECT
    'Even or Odd',
    'Read an integer and determine whether it is even or odd.',
    'Easy',
    user_id
FROM users
WHERE username = 'admin_demo'
AND NOT EXISTS (
    SELECT 1 FROM problems
    WHERE title = 'Even or Odd'
);


-- 3. TEST CASES FOR ADD TWO NUMBERS
INSERT INTO test_cases
    (problem_id, input_data, expected_output, is_sample)
SELECT
    problem_id, '2 3', '5', TRUE
FROM problems
WHERE title = 'Add Two Numbers'
AND NOT EXISTS (
    SELECT 1 FROM test_cases
    WHERE problem_id = problems.problem_id
      AND input_data = '2 3'
);

INSERT INTO test_cases
    (problem_id, input_data, expected_output, is_sample)
SELECT
    problem_id, '10 20', '30', FALSE
FROM problems
WHERE title = 'Add Two Numbers'
AND NOT EXISTS (
    SELECT 1 FROM test_cases
    WHERE problem_id = problems.problem_id
      AND input_data = '10 20'
);


-- 4. TEST CASES FOR EVEN OR ODD
INSERT INTO test_cases
    (problem_id, input_data, expected_output, is_sample)
SELECT
    problem_id, '4', 'Even', TRUE
FROM problems
WHERE title = 'Even or Odd'
AND NOT EXISTS (
    SELECT 1 FROM test_cases
    WHERE problem_id = problems.problem_id
      AND input_data = '4'
);

INSERT INTO test_cases
    (problem_id, input_data, expected_output, is_sample)
SELECT
    problem_id, '7', 'Odd', FALSE
FROM problems
WHERE title = 'Even or Odd'
AND NOT EXISTS (
    SELECT 1 FROM test_cases
    WHERE problem_id = problems.problem_id
      AND input_data = '7'
);
