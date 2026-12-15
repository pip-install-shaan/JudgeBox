#include "executor.hpp"

#include <iostream>

int main() {
    std::cout << "Running US-06 Input Delivery Tests..." << std::endl;

    Executor executor;

    bool success = executor.execute(
        "./tests/input_reader",
        "10 20\n"
    );

    if (success) {
        std::cout << "PASS: Input delivered successfully." << std::endl;
        return 0;
    }

    std::cout << "FAIL: Input delivery failed." << std::endl;
    return 1;
}
