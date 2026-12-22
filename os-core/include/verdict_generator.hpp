#ifndef VERDICT_GENERATOR_HPP
#define VERDICT_GENERATOR_HPP

#include "executor.hpp"
#include "output_comparator.hpp"

#include <vector>
#include <string>

enum class Verdict
{
    Accepted,
    WrongAnswer,
    CompilationError,
    RuntimeError,
    TimeLimitExceeded,
    MemoryLimitExceeded
};

class VerdictGenerator
{
public:
    Verdict generate(
        bool compilationSucceeded,
        ExecutionStatus executionStatus,
        const std::vector<ComparisonResult>& results
    ) const;

    std::string verdictToString(Verdict verdict) const;
};

#endif
