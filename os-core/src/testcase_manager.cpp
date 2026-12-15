#include "testcase_manager.hpp"

bool TestCaseManager::addTestCase(const TestCase& testCase) {

    // Validate test case ID
    if (testCase.id <= 0) {
        return false;
    }

    // Prevent duplicate test case IDs
    for (const TestCase& existing : testCases) {
        if (existing.id == testCase.id) {
            return false;
        }
    }

    testCases.push_back(testCase);
    return true;
}

// Retrieve all test cases
std::vector<TestCase> TestCaseManager::getTestCases() const {
    return testCases;
}

// Retrieve a test case using its ID
bool TestCaseManager::getTestCaseById(int id, TestCase& result) const {

    for (const TestCase& testCase : testCases) {
        if (testCase.id == id) {
            result = testCase;
            return true;
        }
    }

    return false;
}

// Return total number of test cases
int TestCaseManager::getTestCaseCount() const {
    return static_cast<int>(testCases.size());
}
