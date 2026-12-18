
#ifndef OUTPUT_COMPARATOR_HPP
#define OUTPUT_COMPARATOR_HPP

#include "testcase.hpp"

#include <string>
#include <vector>
#include <iostream>

struct ComparisonResult {
    int testCaseId;
    std::string expectedOutput;
    std::string actualOutput;
    bool passed;
    bool actualOutputAvailable;
};

class OutputComparator {
public:
    ComparisonResult compare(
        const TestCase& testCase,
        const std::string& actualOutput
    ) const;

    std::vector<ComparisonResult> compareAll(
        const std::vector<TestCase>& testCases,
        const std::vector<std::string>& actualOutputs
    ) const;

    void printResults(
        const std::vector<ComparisonResult>& results,
        std::ostream& output = std::cout
    ) const;
};

#endif
