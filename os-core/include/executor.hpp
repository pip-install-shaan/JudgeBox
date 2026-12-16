
#ifndef EXECUTOR_HPP
#define EXECUTOR_HPP

#include <string>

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
};

#endif
