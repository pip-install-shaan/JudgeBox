
#include <iostream>
#include <string>

#include "executor.hpp"

int main() {
    Executor executor;

    std::string output;
    std::string errorOutput;

    bool result = executor.execute(
        "./tests/stderr_program",
        "",
        output,
        errorOutput
    );

    std::cout << "\nCaptured stdout:\n";
    std::cout << output;

    std::cout << "\nCaptured stderr:\n";
    std::cout << errorOutput;

    if (
        result &&
        output == "Normal output from program\n" &&
        errorOutput == "Error: something went wrong\n"
    ) {
        std::cout << "\nPASS: Stdout and stderr captured separately."
                  << std::endl;
        return 0;
    }

    std::cout << "\nFAIL: Output capture test failed."
              << std::endl;

    return 1;
}
