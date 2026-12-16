
#include <iostream>
#include <string>

#include "executor.hpp"

int main() {
    Executor executor;

    std::string output;
    std::string errorOutput;

    bool result = executor.execute(
        "./tests/large_output_program",
        "",
        output,
        errorOutput
    );

    if (
        result &&
        output.find("STDOUT line 9999") != std::string::npos &&
        errorOutput.find("STDERR line 9999") != std::string::npos
    ) {
        std::cout << "PASS: Large stdout and stderr captured."
                  << std::endl;
        std::cout << "Stdout bytes: " << output.size() << std::endl;
        std::cout << "Stderr bytes: " << errorOutput.size() << std::endl;
        return 0;
    }

    std::cout << "FAIL: Large output capture failed." << std::endl;
    return 1;
}
