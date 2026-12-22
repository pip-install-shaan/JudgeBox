#include "executor.hpp"

#include <iostream>
#include <string>

int main()
{
    Executor executor;

    std::string output;
    std::string errorOutput;

    std::cout << "Running US-21 Process Management Tests..."
              << std::endl;

    // Test 1: Program closes stdin before all input is delivered.
    std::cout << "\nTest 1: Early stdin closure" << std::endl;

    std::string largeInput(1024 * 1024, 'A');

    ExecutionStatus status = executor.execute(
        "./tests/us21_close_stdin",
        largeInput,
        output,
        errorOutput,
        3000,
        0
    );

    if (status == ExecutionStatus::Success &&
        output.find("Input closed successfully.") != std::string::npos)
    {
        std::cout << "PASS: JudgeBox survived early stdin closure."
                  << std::endl;
    }
    else
    {
        std::cout << "FAIL: Early stdin closure was not handled."
                  << std::endl;

        std::cout << "Output: " << output << std::endl;
        std::cout << "Error: " << errorOutput << std::endl;

        return 1;
    }

    // Test 2: Child process outlives its parent.
    std::cout << "\nTest 2: Descendant process termination"
              << std::endl;

    output.clear();
    errorOutput.clear();

    status = executor.execute(
        "./tests/us21_descendant",
        "",
        output,
        errorOutput,
        500,
        0
    );

    if (status == ExecutionStatus::TimeLimitExceeded)
    {
        std::cout << "PASS: Remaining process group was terminated."
                  << std::endl;
    }
    else
    {
        std::cout << "FAIL: Expected TimeLimitExceeded."
                  << std::endl;

        return 1;
    }

    // Test 3: JudgeBox continues working after failed execution.
    std::cout << "\nTest 3: Execution recovery" << std::endl;

    output.clear();
    errorOutput.clear();

    status = executor.execute(
        "/bin/true",
        "",
        output,
        errorOutput,
        3000,
        0
    );

    if (status == ExecutionStatus::Success)
    {
        std::cout << "PASS: JudgeBox executed another program successfully."
                  << std::endl;
    }
    else
    {
        std::cout << "FAIL: JudgeBox did not recover after execution."
                  << std::endl;

        return 1;
    }

    std::cout << "\nAll US-21 tests passed!" << std::endl;

    return 0;
}
