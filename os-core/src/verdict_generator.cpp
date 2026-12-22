#include "verdict_generator.hpp"

Verdict VerdictGenerator::generate(
    bool compilationSucceeded,
    ExecutionStatus executionStatus,
    const std::vector<ComparisonResult>& results
) const
{
    if (!compilationSucceeded)
    {
        return Verdict::CompilationError;
    }

    if (executionStatus == ExecutionStatus::TimeLimitExceeded)
    {
        return Verdict::TimeLimitExceeded;
    }

    if (executionStatus == ExecutionStatus::MemoryLimitExceeded)
    {
        return Verdict::MemoryLimitExceeded;
    }

    if (executionStatus != ExecutionStatus::Success)
    {
        return Verdict::RuntimeError;
    }

    if (results.empty())
    {
        return Verdict::WrongAnswer;
    }

    for (const ComparisonResult& result : results)
    {
        if (!result.passed)
        {
            return Verdict::WrongAnswer;
        }
    }

    return Verdict::Accepted;
}

std::string VerdictGenerator::verdictToString(Verdict verdict) const
{
    switch (verdict)
    {
        case Verdict::Accepted:
            return "Accepted (AC)";

        case Verdict::WrongAnswer:
            return "Wrong Answer (WA)";

        case Verdict::CompilationError:
            return "Compilation Error (CE)";

        case Verdict::RuntimeError:
            return "Runtime Error (RE)";

        case Verdict::TimeLimitExceeded:
            return "Time Limit Exceeded (TLE)";

        case Verdict::MemoryLimitExceeded:
            return "Memory Limit Exceeded (MLE)";
    }

    return "Unknown Verdict";
}
