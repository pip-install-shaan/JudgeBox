#ifndef TESTCASE_MANAGER_HPP
#define TESTCASE_MANAGER_HPP

#include "testcase.hpp"

#include <vector>

class TestCaseManager {
private:
    std::vector<TestCase> testCases;

public:
    bool addTestCase(const TestCase& testCase);

    std::vector<TestCase> getTestCases() const;

    bool getTestCaseById(int id, TestCase& result) const;

    int getTestCaseCount() const;
};

#endif
