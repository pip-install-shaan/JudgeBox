#!/bin/bash

set -e

TEMP_DIR=$(mktemp -d)
trap 'rm -rf "$TEMP_DIR"' EXIT

TEST_DIR="$TEMP_DIR/testcases"
mkdir -p "$TEST_DIR"

echo "Running US-15 JSON Integration Tests..."

# Test 1: Accepted
cat > "$TEMP_DIR/main.cpp" <<'EOF'
#include <iostream>
int main() {
    std::cout << "Hello JudgeBox";
    return 0;
}
EOF

printf 'Hello JudgeBox' > "$TEST_DIR/1.out"
printf 'test input' > "$TEST_DIR/1.in"

RESULT=$(./judgebox-core evaluate-json "$TEMP_DIR/main.cpp" "$TEST_DIR" 1000)

echo "$RESULT" | python3 -c '
import json, sys
data = json.load(sys.stdin)
assert data["verdict"] == "Accepted (AC)"
assert data["stdout"] == "Hello JudgeBox"
assert isinstance(data["execution_time_ms"], int)
print("PASS: Accepted verdict and valid JSON.")
'

# Test 2: Wrong Answer
printf 'Wrong Output' > "$TEST_DIR/1.out"

RESULT=$(./judgebox-core evaluate-json "$TEMP_DIR/main.cpp" "$TEST_DIR" 1000)

echo "$RESULT" | python3 -c '
import json, sys
data = json.load(sys.stdin)
assert data["verdict"] == "Wrong Answer (WA)"
print("PASS: Wrong Answer verdict.")
'

# Test 3: Compilation Error
cat > "$TEMP_DIR/invalid.cpp" <<'EOF'
int main() {
    this is invalid code;
    return 0;
}
EOF

RESULT=$(./judgebox-core evaluate-json "$TEMP_DIR/invalid.cpp" "$TEST_DIR" 1000)

echo "$RESULT" | python3 -c '
import json, sys
data = json.load(sys.stdin)
assert data["verdict"] == "Compilation Error"
print("PASS: Compilation Error verdict.")
'

echo "All US-15 JSON Integration Tests Passed!"
