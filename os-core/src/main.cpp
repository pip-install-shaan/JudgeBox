
#include <chrono>
#include <sstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <cstdlib>
#include <iterator>

#include "compiler.hpp"
#include "executor.hpp"
#include "testcase_manager.hpp"
#include "output_comparator.hpp"
#include "verdict_generator.hpp"

using namespace std;
namespace fs = std::filesystem;


size_t getMemoryLimitMB()
{
    const char* value = getenv("JUDGE_MEMORY_LIMIT_MB");

    if (value == nullptr)
    {
        return 128;
    }

    try
    {
        size_t position = 0;
        unsigned long long limit = stoull(value, &position);

        if (position != string(value).length())
        {
            return 128;
        }

        return static_cast<size_t>(limit);
    }
    catch (...)
    {
        return 128;
    }
}


bool readFile(const string& filePath, string& content)
{
    ifstream file(filePath, ios::binary);

    if (!file)
    {
        return false;
    }

    content.assign(
        istreambuf_iterator<char>(file),
        istreambuf_iterator<char>()
    );

    return !file.bad();
}

bool parsePositiveInteger(const string& value, int& result)
{
    try
    {
        size_t position;
        int number = stoi(value, &position);

        if (position != value.length() || number <= 0)
        {
            return false;
        }

        result = number;
        return true;
    }
    catch (...)
    {
        return false;
    }
}

string jsonEscape(const string& value)
{
    ostringstream escaped;

    for (unsigned char ch : value)
    {
        switch (ch)
        {
            case '"':
                escaped << "\\\"";
                break;

            case '\\':
                escaped << "\\\\";
                break;

            case '\b':
                escaped << "\\b";
                break;

            case '\f':
                escaped << "\\f";
                break;

            case '\n':
                escaped << "\\n";
                break;

            case '\r':
                escaped << "\\r";
                break;

            case '\t':
                escaped << "\\t";
                break;

            default:
                if (ch < 0x20)
                {
                    escaped << "\\u"
                            << hex << setw(4) << setfill('0')
                            << static_cast<int>(ch)
                            << dec;
                }
                else
                {
                    escaped << static_cast<char>(ch);
                }
        }
    }

    return escaped.str();
}

int evaluateJson(
    const string& sourceFile,
    const string& testcaseDirectory,
    int timeoutMs
)
{
    auto startTime = chrono::steady_clock::now();

    ostringstream logs;
    ostringstream programErrors;

    streambuf* originalCout = cout.rdbuf(logs.rdbuf());
    streambuf* originalCerr = cerr.rdbuf(logs.rdbuf());

    string verdict = "System Error";
    string actualOutput;
    string errorOutput;

    bool infrastructureError = false;

    try
    {
        if (!fs::exists(sourceFile) ||
            !fs::exists(testcaseDirectory) ||
            !fs::is_directory(testcaseDirectory))
        {
            infrastructureError = true;
            logs << "Invalid source file or testcase directory.";
        }
        else
        {
            string executablePath = "./submission.out";

            Compiler compiler;

            if (!compiler.compile(sourceFile, executablePath))
            {
                verdict = "Compilation Error";
            }
            else
            {
                TestCaseManager manager;
                vector<fs::path> inputFiles;

                for (const auto& entry :
                     fs::directory_iterator(testcaseDirectory))
                {
                    if (entry.is_regular_file() &&
                        entry.path().extension() == ".in")
                    {
                        inputFiles.push_back(entry.path());
                    }
                }

                sort(inputFiles.begin(), inputFiles.end());

                if (inputFiles.empty())
                {
                    infrastructureError = true;
                    logs << "No test cases found.";
                }
                else
                {
                    for (const auto& inputPath : inputFiles)
                    {
                        int id;

                        if (!parsePositiveInteger(
                                inputPath.stem().string(), id))
                        {
                            infrastructureError = true;

                            logs << "Invalid test case filename: "
                                 << inputPath.filename();

                            break;
                        }

                        fs::path outputPath =
                            inputPath.parent_path() /
                            (inputPath.stem().string() + ".out");

                        TestCase testCase;
                        testCase.id = id;

                        if (!fs::exists(outputPath) ||
                            !readFile(inputPath.string(), testCase.input) ||
                            !readFile(outputPath.string(),
                                      testCase.expectedOutput) ||
                            !manager.addTestCase(testCase))
                        {
                            infrastructureError = true;
                            logs << "Invalid or unreadable testcase.";
                            break;
                        }
                    }

                    if (!infrastructureError)
                    {
                        Executor executor;
                        OutputComparator comparator;
                        VerdictGenerator generator;

                        vector<TestCase> completed;
                        vector<string> outputs;

                        ExecutionStatus status =
                            ExecutionStatus::Success;

                        for (const auto& testCase :
                             manager.getTestCases())
                        {
                            string currentOutput;
                            string currentError;

                            status = executor.execute(
                                executablePath,
                                testCase.input,
                                currentOutput,
                                currentError,
                                timeoutMs,
                                getMemoryLimitMB()
                            );

                            actualOutput += currentOutput;
                            errorOutput += currentError;

                            if (status != ExecutionStatus::Success)
                            {
                                break;
                            }

                            completed.push_back(testCase);
                            outputs.push_back(currentOutput);
                        }

                        auto results =
                            comparator.compareAll(completed, outputs);

                        Verdict finalVerdict = generator.generate(
                            true,
                            status,
                            results
                        );

                        verdict =
                            generator.verdictToString(finalVerdict);

                        if (status == ExecutionStatus::RuntimeError ||
                            status == ExecutionStatus::ExecutionError ||
                            status == ExecutionStatus::MemoryLimitExceeded)
                        {
                            programErrors << errorOutput;
                        }
                    }
                }
            }

            if (fs::exists(executablePath))
            {
                fs::remove(executablePath);
            }
        }
    }
    catch (const exception& ex)
    {
        infrastructureError = true;
        logs << ex.what();
    }

    cout.rdbuf(originalCout);
    cerr.rdbuf(originalCerr);

    auto endTime = chrono::steady_clock::now();

    long long elapsed = chrono::duration_cast<chrono::milliseconds>(
        endTime - startTime
    ).count();

    if (infrastructureError)
    {
        verdict = "System Error";
    }

    string finalError = logs.str() + programErrors.str();

    if (infrastructureError)
    {
        finalError = logs.str();
    }

    cout << "{"
         << "\"verdict\":\"" << jsonEscape(verdict) << "\","
         << "\"stdout\":\"" << jsonEscape(actualOutput) << "\","
         << "\"stderr\":\"" << jsonEscape(finalError) << "\","
         << "\"execution_time_ms\":" << elapsed
         << "}" << endl;

    return infrastructureError ? 2 : 0;
}

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        cout << "========== JudgeBox ==========" << endl;
        cout << "Usage:" << endl;
        cout << "./judgebox-core compile <source-file> [output-file]" << endl;
        cout << "./judgebox-core execute <executable-file> [input]" << endl;
        cout << "./judgebox-core evaluate <source-file> <testcase-directory> [timeout-ms]" << endl;
        cout << "./judgebox-core evaluate-json <source-file> <testcase-directory> [timeout-ms]" << endl;

        return 1;
    }

    string command = argv[1];

    if (command == "compile")
    {
        if (argc < 3)
        {
            cerr << "Error: Source file is required." << endl;
            return 1;
        }

        string sourceFile = argv[2];
        string outputFile = (argc >= 4) ? argv[3] : "program.out";

        Compiler compiler;
        bool success = compiler.compile(sourceFile, outputFile);

        return success ? 0 : 1;
    }

    if (command == "evaluate-json")
    {
        if (argc < 4)
        {
            cerr << "Usage: ./judgebox-core evaluate-json "
                 << "<source-file> <testcase-directory> [timeout-ms]"
                 << endl;

            return 1;
        }

        int timeoutMs = 1000;

        if (argc >= 5)
        {
            if (!parsePositiveInteger(argv[4], timeoutMs))
            {
                cerr << "Error: Invalid timeout value." << endl;
                return 1;
            }
        }

        return evaluateJson(argv[2], argv[3], timeoutMs);
    }

    if (command == "execute")
    {
        if (argc < 3)
        {
            cerr << "Error: Executable file is required." << endl;
            return 1;
        }

        string executablePath = argv[2];
        string input = (argc >= 4) ? argv[3] : "";

        Executor executor;
        bool success = executor.execute(executablePath, input);

        return success ? 0 : 1;
    }

    if (command == "evaluate")
    {
        if (argc < 4)
        {
            cerr << "Usage: ./judgebox-core evaluate "
                 << "<source-file> <testcase-directory> [timeout-ms]"
                 << endl;

            return 1;
        }

        string sourceFile = argv[2];
        string testcaseDirectory = argv[3];

        int timeoutMs = 1000;

        if (argc >= 5)
        {
            if (!parsePositiveInteger(argv[4], timeoutMs))
            {
                cerr << "Error: Invalid timeout value." << endl;
                return 1;
            }
        }

        if (!fs::exists(testcaseDirectory) ||
            !fs::is_directory(testcaseDirectory))
        {
            cerr << "Error: Test case directory not found." << endl;
            return 1;
        }

        string executablePath = "./submission.out";

        Compiler compiler;

        cout << "\n========== COMPILATION ==========" << endl;

        if (!compiler.compile(sourceFile, executablePath))
        {
            VerdictGenerator verdictGenerator;

            cout << "\nFinal Verdict: "
                 << verdictGenerator.verdictToString(
                        Verdict::CompilationError
                    )
                 << endl;

            return 0;
        }

        TestCaseManager testCaseManager;

        vector<fs::path> inputFiles;

        for (const auto& entry : fs::directory_iterator(testcaseDirectory))
        {
            if (entry.is_regular_file() &&
                entry.path().extension() == ".in")
            {
                inputFiles.push_back(entry.path());
            }
        }

        sort(inputFiles.begin(), inputFiles.end());

        for (const fs::path& inputPath : inputFiles)
        {
            int testCaseId;

            if (!parsePositiveInteger(
                    inputPath.stem().string(), testCaseId))
            {
                cerr << "Error: Invalid test case filename: "
                     << inputPath.filename() << endl;

                fs::remove(executablePath);
                return 1;
            }

            fs::path outputPath =
                inputPath.parent_path() /
                (inputPath.stem().string() + ".out");

            if (!fs::exists(outputPath))
            {
                cerr << "Error: Missing expected output file: "
                     << outputPath << endl;

                fs::remove(executablePath);
                return 1;
            }

            TestCase testCase;
            testCase.id = testCaseId;

            if (!readFile(inputPath.string(), testCase.input) ||
                !readFile(outputPath.string(), testCase.expectedOutput))
            {
                cerr << "Error: Could not read test case files."
                     << endl;

                fs::remove(executablePath);
                return 1;
            }

            if (!testCaseManager.addTestCase(testCase))
            {
                cerr << "Error: Invalid or duplicate test case ID: "
                     << testCaseId << endl;

                fs::remove(executablePath);
                return 1;
            }
        }

        vector<TestCase> testCases = testCaseManager.getTestCases();

        if (testCases.empty())
        {
            cerr << "Error: No test cases found." << endl;

            fs::remove(executablePath);
            return 1;
        }

        cout << "\n========== TEST CASE EXECUTION =========="
             << endl;

        Executor executor;
        OutputComparator comparator;
        VerdictGenerator verdictGenerator;

        vector<TestCase> completedTestCases;
        vector<string> actualOutputs;

        ExecutionStatus executionStatus =
            ExecutionStatus::Success;

        int failedExecutionTestCase = -1;

        for (const TestCase& testCase : testCases)
        {
            string actualOutput;
            string errorOutput;

            cout << "\nRunning Test Case "
                 << testCase.id << "..." << endl;

            executionStatus = executor.execute(
                executablePath,
                testCase.input,
                actualOutput,
                errorOutput,
                timeoutMs,
                getMemoryLimitMB()
            );

            if (executionStatus != ExecutionStatus::Success)
            {
                failedExecutionTestCase = testCase.id;

                if (executionStatus == ExecutionStatus::TimeLimitExceeded)
                {
                    cout << "Test Case " << testCase.id
                         << ": TIME LIMIT EXCEEDED" << endl;
                }
                else if (executionStatus ==
                         ExecutionStatus::MemoryLimitExceeded)
                {
                    cout << "Test Case " << testCase.id
                         << ": MEMORY LIMIT EXCEEDED" << endl;
                }
                else if (executionStatus == ExecutionStatus::RuntimeError)
                {
                    cout << "Test Case " << testCase.id
                         << ": RUNTIME ERROR" << endl;

                    if (!errorOutput.empty())
                    {
                        cerr << "Program Error Output:\n"
                             << errorOutput << endl;
                    }
                }
                else
                {
                    cout << "Test Case " << testCase.id
                         << ": EXECUTION ERROR" << endl;
                }

                break;
            }

            completedTestCases.push_back(testCase);
            actualOutputs.push_back(actualOutput);
        }

        vector<ComparisonResult> results =
            comparator.compareAll(completedTestCases, actualOutputs);

        comparator.printResults(results, cout);

        Verdict finalVerdict = verdictGenerator.generate(
            true,
            executionStatus,
            results
        );

        if (failedExecutionTestCase != -1)
        {
            cout << "\nExecution stopped at Test Case "
                 << failedExecutionTestCase << "." << endl;
        }

        cout << "\n========== FINAL SUBMISSION VERDICT =========="
             << endl;

        cout << verdictGenerator.verdictToString(finalVerdict)
             << endl;

        fs::remove(executablePath);

        return 0;
    }

    cerr << "Error: Unknown command." << endl;

    return 1;
}
