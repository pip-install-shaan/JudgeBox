
#include "executor.hpp"

#include <iostream>
#include <string>

int main()
{
    Executor executor;

    std::string output;
    std::string errorOutput;

    std::cout << "Running US-20 Memory Limit Test...\n";

    ExecutionStatus status = executor.execute(
        "./tests/memory_hog",
        "",
        output,
        errorOutput,
        5000,
        32
    );

    if (status == ExecutionStatus::MemoryLimitExceeded)
    {
        std::cout << "PASS: Memory Limit Exceeded detected!\n";
        return 0;
    }

    std::cout << "FAIL: Expected Memory Limit Exceeded.\n";
    std::cout << "Received status: "
              << static_cast<int>(status) << '\n';

    if (!errorOutput.empty())
    {
        std::cout << "Error output: " << errorOutput << '\n';
    }

    return 1;
}
