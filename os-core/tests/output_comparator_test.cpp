
#include "output_comparator.hpp"
#include "testcase_manager.hpp"

#include <iostream>
#include <vector>

using namespace std;

int main() {

    cout << "Running US-10 Output Comparison Tests...\n";

    TestCaseManager manager;

    TestCase test1 = {1, "5 10", "15\n"};
    TestCase test2 = {2, "20 30", "50\n"};
    TestCase test3 = {3, "hello", "Hello\n"};
    TestCase test4 = {4, "test", "OK\n"};

    if (!manager.addTestCase(test1) ||
        !manager.addTestCase(test2) ||
        !manager.addTestCase(test3) ||
        !manager.addTestCase(test4)) {

        cout << "FAIL: Could not add test cases.\n";
        return 1;
    }

    vector<TestCase> testCases = manager.getTestCases();

    vector<string> actualOutputs = {
        "15\n",
        "55\n",
        "Hello\n",
        "OK"
    };

    OutputComparator comparator;

    vector<ComparisonResult> results =
        comparator.compareAll(testCases, actualOutputs);

    comparator.printResults(results);

    if (results.size() != 4 ||
        !results[0].passed ||
        results[1].passed ||
        !results[2].passed ||
        results[3].passed) {

        cout << "\nFAIL: Output comparison tests failed.\n";
        return 1;
    }

    cout << "\nPASS: All US-10 comparison tests passed!\n";

    return 0;
}
