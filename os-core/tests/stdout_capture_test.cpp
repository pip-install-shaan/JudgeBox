
#include "executor.hpp"

#include <iostream>
#include <string>

int main() {
    std::cout << "Running US-07 Stdout Capture Tests..."
              << std::endl;

    Executor executor;

    std::string output;

    bool success = executor.execute(
        "./tests/stdout_program",
        "",
        output
    );

    std::string expectedOutput =
        "Hello from child process!\n";

    if (success && output == expectedOutput) {
        std::cout << "PASS: Standard output captured successfully."
                  << std::endl;

        std::cout << "Captured Output: " << output;

        return 0;
    }

    std::cout << "FAIL: Standard output capture failed."
              << std::endl;

    std::cout << "Actual Output: " << output << std::endl;

    return 1;
}
