
#include "output_comparator.hpp"

#include <iomanip>

ComparisonResult OutputComparator::compare(
    const TestCase& testCase,
    const std::string& actualOutput
) const {

    ComparisonResult result;

    result.testCaseId = testCase.id;
    result.expectedOutput = testCase.expectedOutput;
    result.actualOutput = actualOutput;
    result.actualOutputAvailable = true;

    result.passed =
        (testCase.expectedOutput == actualOutput);

    return result;
}

std::vector<ComparisonResult> OutputComparator::compareAll(
    const std::vector<TestCase>& testCases,
    const std::vector<std::string>& actualOutputs
) const {

    std::vector<ComparisonResult> results;

    for (size_t i = 0; i < testCases.size(); i++) {

        ComparisonResult result;

        if (i < actualOutputs.size()) {

            result = compare(testCases[i], actualOutputs[i]);

        } else {

            result.testCaseId = testCases[i].id;
            result.expectedOutput = testCases[i].expectedOutput;
            result.actualOutput = "";
            result.actualOutputAvailable = false;
            result.passed = false;
        }

        results.push_back(result);
    }

    return results;
}

void OutputComparator::printResults(
    const std::vector<ComparisonResult>& results,
    std::ostream& output
) const {

    int passedCount = 0;
    int failedCount = 0;

    output << "\n===== US-10 OUTPUT COMPARISON RESULTS =====\n";

    for (const ComparisonResult& result : results) {

        output << "\nTest Case " << result.testCaseId << ": ";

        if (result.passed) {

            output << "PASS\n";
            passedCount++;

        } else {

            output << "FAIL\n";
            failedCount++;

            output << "Expected Output: "
                   << std::quoted(result.expectedOutput) << "\n";

            if (result.actualOutputAvailable) {

                output << "Actual Output: "
                       << std::quoted(result.actualOutput) << "\n";

            } else {

                output << "Actual Output: Not available\n";
            }
        }
    }

    output << "\n===== SUMMARY =====\n";
    output << "Total Test Cases: " << results.size() << "\n";
    output << "Passed: " << passedCount << "\n";
    output << "Failed: " << failedCount << "\n";
}
