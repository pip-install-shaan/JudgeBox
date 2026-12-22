
#include <iostream>
#include <vector>
#include "verdict_generator.hpp"

using namespace std;

int main()
{
    VerdictGenerator generator;

    vector<ComparisonResult> passingResults =
    {
        {1, "10\n", "10\n", true, true},
        {2, "20\n", "20\n", true, true}
    };

    vector<ComparisonResult> failingResults =
    {
        {1, "10\n", "10\n", true, true},
        {2, "20\n", "25\n", false, true}
    };

    cout << "Running US-20 Verdict Tests...\n" << endl;

    // Test 1: Accepted
    Verdict result = generator.generate(
        true, ExecutionStatus::Success, passingResults
    );

    if (result == Verdict::Accepted)
        cout << "PASS: Accepted verdict." << endl;
    else
        cout << "FAIL: Accepted verdict." << endl;

    // Test 2: Wrong Answer
    result = generator.generate(
        true, ExecutionStatus::Success, failingResults
    );

    if (result == Verdict::WrongAnswer)
        cout << "PASS: Wrong Answer verdict." << endl;
    else
        cout << "FAIL: Wrong Answer verdict." << endl;

    // Test 3: Compilation Error
    result = generator.generate(
        false, ExecutionStatus::Success, passingResults
    );

    if (result == Verdict::CompilationError)
        cout << "PASS: Compilation Error verdict." << endl;
    else
        cout << "FAIL: Compilation Error verdict." << endl;

    // Test 4: Runtime Error
    result = generator.generate(
        true, ExecutionStatus::RuntimeError, passingResults
    );

    if (result == Verdict::RuntimeError)
        cout << "PASS: Runtime Error verdict." << endl;
    else
        cout << "FAIL: Runtime Error verdict." << endl;

    // Test 5: Time Limit Exceeded
    result = generator.generate(
        true, ExecutionStatus::TimeLimitExceeded, passingResults
    );

    if (result == Verdict::TimeLimitExceeded)
        cout << "PASS: Time Limit Exceeded verdict." << endl;
    else
        cout << "FAIL: Time Limit Exceeded verdict." << endl;

    // Test 6: Memory Limit Exceeded
    result = generator.generate(
        true, ExecutionStatus::MemoryLimitExceeded, passingResults
    );

    if (result == Verdict::MemoryLimitExceeded)
        cout << "PASS: Memory Limit Exceeded verdict." << endl;
    else
        cout << "FAIL: Memory Limit Exceeded verdict." << endl;

    // Test 7: Empty test cases
    result = generator.generate(
        true, ExecutionStatus::Success, {}
    );

    if (result == Verdict::WrongAnswer)
        cout << "PASS: Empty test cases rejected." << endl;
    else
        cout << "FAIL: Empty test cases." << endl;

    // Test 8: Verdict string
    if (generator.verdictToString(Verdict::MemoryLimitExceeded)
        == "Memory Limit Exceeded (MLE)")
        cout << "PASS: MLE verdict string." << endl;
    else
        cout << "FAIL: MLE verdict string." << endl;

    return 0;
}
