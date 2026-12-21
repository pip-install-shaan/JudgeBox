
#!/bin/bash

set -e

TEMP_DIR=$(mktemp -d)
trap 'rm -rf "$TEMP_DIR"' EXIT

VALID_DIR="$TEMP_DIR/valid"
INVALID_NAME_DIR="$TEMP_DIR/invalid_name"
MISSING_OUTPUT_DIR="$TEMP_DIR/missing_output"
EMPTY_DIR="$TEMP_DIR/empty"

mkdir -p "$VALID_DIR" "$INVALID_NAME_DIR" \
         "$MISSING_OUTPUT_DIR" "$EMPTY_DIR"

echo "Running US-19 Request Validation Tests..."

# Create valid source code
cat > "$TEMP_DIR/main.cpp" <<'EOF'
#include <iostream>
int main() {
    std::cout << "Hello JudgeBox";
    return 0;
}
EOF

# Test 1: Invalid test case filename
printf 'Hello JudgeBox' > "$INVALID_NAME_DIR/abc.in"
printf 'Hello JudgeBox' > "$INVALID_NAME_DIR/abc.out"

RESULT=""
STATUS=0
RESULT=$(./judgebox-core evaluate-json \
    "$TEMP_DIR/main.cpp" "$INVALID_NAME_DIR" 1000) || STATUS=$?

if [ "$STATUS" -ne 2 ]; then
    echo "FAIL: Invalid filename was not rejected."
    exit 1
fi

echo "$RESULT" | python3 -c '
import json, sys
data = json.load(sys.stdin)
assert data["verdict"] == "System Error"
assert "Invalid test case filename" in data["stderr"]
print("PASS: Invalid test case filename rejected.")
'

# Test 2: Missing expected output
printf 'Hello JudgeBox' > "$MISSING_OUTPUT_DIR/1.in"

STATUS=0
RESULT=$(./judgebox-core evaluate-json \
    "$TEMP_DIR/main.cpp" "$MISSING_OUTPUT_DIR" 1000) || STATUS=$?

if [ "$STATUS" -ne 2 ]; then
    echo "FAIL: Missing expected output was not rejected."
    exit 1
fi

echo "$RESULT" | python3 -c '
import json, sys
data = json.load(sys.stdin)
assert data["verdict"] == "System Error"
assert "Invalid or unreadable testcase" in data["stderr"]
print("PASS: Missing expected output rejected.")
'

# Test 3: Empty test case directory
STATUS=0
RESULT=$(./judgebox-core evaluate-json \
    "$TEMP_DIR/main.cpp" "$EMPTY_DIR" 1000) || STATUS=$?

if [ "$STATUS" -ne 2 ]; then
    echo "FAIL: Empty test directory was not rejected."
    exit 1
fi

echo "$RESULT" | python3 -c '
import json, sys
data = json.load(sys.stdin)
assert data["verdict"] == "System Error"
assert "No test cases found" in data["stderr"]
print("PASS: Empty test directory rejected.")
'

# Test 4: Missing source file
STATUS=0
RESULT=$(./judgebox-core evaluate-json \
    "$TEMP_DIR/missing.cpp" "$VALID_DIR" 1000) || STATUS=$?

if [ "$STATUS" -ne 2 ]; then
    echo "FAIL: Missing source file was not rejected."
    exit 1
fi

echo "$RESULT" | python3 -c '
import json, sys
data = json.load(sys.stdin)
assert data["verdict"] == "System Error"
print("PASS: Missing source file rejected.")
'

# Test 5: Zero timeout
STATUS=0
ERROR=$(./judgebox-core evaluate-json \
    "$TEMP_DIR/main.cpp" "$EMPTY_DIR" 0 2>&1) || STATUS=$?

if [ "$STATUS" -ne 1 ]; then
    echo "FAIL: Zero timeout was not rejected."
    exit 1
fi

echo "PASS: Zero timeout rejected."

# Test 6: Invalid timeout
STATUS=0
ERROR=$(./judgebox-core evaluate-json \
    "$TEMP_DIR/main.cpp" "$EMPTY_DIR" abc 2>&1) || STATUS=$?

if [ "$STATUS" -ne 1 ]; then
    echo "FAIL: Invalid timeout was not rejected."
    exit 1
fi

echo "PASS: Non-numeric timeout rejected."

echo "All US-19 Request Validation Tests Passed!"
