#ifndef EXECUTOR_HPP
#define EXECUTOR_HPP

#include <string>

class Executor {
public:
    bool execute(
        const std::string& executablePath,
        const std::string& input
    );
};

#endif
