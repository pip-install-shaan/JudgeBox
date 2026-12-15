#include "testcase_manager.hpp"

#include <iostream>

using namespace std;

int main() {

    TestCaseManager manager;

    cout << "Running US-05 Test Case Management Tests..." << endl;

    // Test 1: Add a test case
    cout << "\nTest 1: Add test case" << endl;

    TestCase test1 = {1, "5 10", "15"};

    if (manager.addTestCase(test1)) {
        cout << "PASS: Test case added successfully." << endl;
    } else {
        cout << "FAIL: Could not add test case." << endl;
        return 1;
    }

    // Test 2: Add multiple test cases
    cout << "\nTest 2: Add multiple test cases" << endl;

    TestCase test2 = {2, "20 30", "50"};

    if (manager.addTestCase(test2) &&
        manager.getTestCaseCount() == 2) {
        cout << "PASS: Multiple test cases stored." << endl;
    } else {
        cout << "FAIL: Multiple test cases could not be stored." << endl;
        return 1;
    }

    // Test 3: Reject duplicate IDs
    cout << "\nTest 3: Reject duplicate IDs" << endl;

    TestCase duplicate = {1, "100 200", "300"};

    if (!manager.addTestCase(duplicate)) {
        cout << "PASS: Duplicate ID rejected." << endl;
    } else {
        cout << "FAIL: Duplicate ID was accepted." << endl;
        return 1;
    }

    // Test 4: Retrieve test case by ID
    cout << "\nTest 4: Retrieve test case by ID" << endl;

    TestCase retrieved;

    if (manager.getTestCaseById(2, retrieved) &&
        retrieved.input == "20 30" &&
        retrieved.expectedOutput == "50") {
        cout << "PASS: Test case retrieved correctly." << endl;
    } else {
        cout << "FAIL: Test case retrieval failed." << endl;
        return 1;
    }

    // Test 5: Reject invalid ID
    cout << "\nTest 5: Reject invalid ID" << endl;

    TestCase invalid = {0, "1 2", "3"};

    if (!manager.addTestCase(invalid)) {
        cout << "PASS: Invalid test case ID rejected." << endl;
    } else {
        cout << "FAIL: Invalid ID was accepted." << endl;
        return 1;
    }

    cout << "\nAll US-05 tests passed!" << endl;

    return 0;
}
