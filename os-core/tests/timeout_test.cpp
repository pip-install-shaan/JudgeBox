#include <iostream>
#include <chrono>
#include "executor.hpp"

using namespace std;

int main()
{
    Executor executor;

    string output;
    string errorOutput;

    auto start = chrono::steady_clock::now();

    ExecutionStatus status = executor.execute(
        "./tests/infinite_loop",
        "",
        output,
        errorOutput,
        1000
    );

    auto end = chrono::steady_clock::now();

    auto elapsed = chrono::duration_cast<chrono::milliseconds>(
        end - start
    ).count();

    cout << "Execution time: " << elapsed << " ms" << endl;

    if (status == ExecutionStatus::TimeLimitExceeded)
    {
        cout << "PASS: Time Limit Exceeded detected!" << endl;
        return 0;
    }

    cout << "FAIL: TLE was not detected!" << endl;
    return 1;
}
