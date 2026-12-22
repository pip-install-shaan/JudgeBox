#ifndef EXECUTOR_HPP
#define EXECUTOR_HPP

#include <string>

// Execution status for US-09 and US-20
enum class ExecutionStatus {
    Success,
    RuntimeError,
    TimeLimitExceeded,
    MemoryLimitExceeded,
    ExecutionError
};

class Executor {
public:
    // Original interface for US-04
    bool execute(
        const std::string& executablePath,
        const std::string& input
    );

    // Interface for US-06 and US-07
    bool execute(
        const std::string& executablePath,
        const std::string& input,
        std::string& output
    );

    // Extended interface for US-08
    bool execute(
        const std::string& executablePath,
        const std::string& input,
        std::string& output,
        std::string& errorOutput
    );

    // Extended interface for US-09
    ExecutionStatus execute(
        const std::string& executablePath,
        const std::string& input,
        std::string& output,
        std::string& errorOutput,
        int timeoutMs
    );

    // Extended interface for US-20
    ExecutionStatus execute(
        const std::string& executablePath,
        const std::string& input,
        std::string& output,
        std::string& errorOutput,
        int timeoutMs,
        size_t memoryLimitMB
    );
};

#endif
