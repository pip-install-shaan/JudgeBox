
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <iterator>

#include "compiler.hpp"
#include "executor.hpp"
#include "testcase_manager.hpp"
#include "output_comparator.hpp"
#include "verdict_generator.hpp"

using namespace std;
namespace fs = std::filesystem;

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

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        cout << "========== JudgeBox ==========" << endl;
        cout << "Usage:" << endl;
        cout << "./judgebox-core compile <source-file> [output-file]" << endl;
        cout << "./judgebox-core execute <executable-file> [input]" << endl;
        cout << "./judgebox-core evaluate <source-file> <testcase-directory> [timeout-ms]" << endl;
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
            cerr << "Usage: ./judgebox-core evaluate <source-file> <testcase-directory> [timeout-ms]" << endl;
            return 1;
        }

        string sourceFile = argv[2];
        string testcaseDirectory = argv[3];

        int timeoutMs = 1000;

        if (argc >= 5)
        {
            try
            {
                timeoutMs = stoi(argv[4]);

                if (timeoutMs <= 0)
                {
                    cerr << "Error: Timeout must be greater than zero." << endl;
                    return 1;
                }
            }
            catch (...)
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

        sort(
            inputFiles.begin(),
            inputFiles.end(),
            [](const fs::path& a, const fs::path& b)
            {
                return a.stem().string() < b.stem().string();
            }
        );

        for (const fs::path& inputPath : inputFiles)
        {
            int testCaseId;

            try
            {
                testCaseId = stoi(inputPath.stem().string());
            }
            catch (...)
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
                cerr << "Error: Could not read test case files." << endl;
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

        cout << "\n========== TEST CASE EXECUTION ==========" << endl;

        Executor executor;
        OutputComparator comparator;
        VerdictGenerator verdictGenerator;

        vector<TestCase> completedTestCases;
        vector<string> actualOutputs;

        ExecutionStatus executionStatus = ExecutionStatus::Success;
        int failedExecutionTestCase = -1;

        for (const TestCase& testCase : testCases)
        {
            string actualOutput;
            string errorOutput;

            cout << "\nRunning Test Case " << testCase.id << "..." << endl;

            executionStatus = executor.execute(
                executablePath,
                testCase.input,
                actualOutput,
                errorOutput,
                timeoutMs
            );

            if (executionStatus != ExecutionStatus::Success)
            {
                failedExecutionTestCase = testCase.id;

                if (executionStatus == ExecutionStatus::TimeLimitExceeded)
                {
                    cout << "Test Case " << testCase.id
                         << ": TIME LIMIT EXCEEDED" << endl;
                }
                else
                {
                    cout << "Test Case " << testCase.id
                         << ": RUNTIME ERROR" << endl;

                    if (!errorOutput.empty())
                    {
                        cerr << "Program Error Output:\n"
                             << errorOutput << endl;
                    }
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

        cout << "\n========== FINAL SUBMISSION VERDICT ==========" << endl;
        cout << verdictGenerator.verdictToString(finalVerdict) << endl;

        fs::remove(executablePath);

        return 0;
    }

    cerr << "Error: Unknown command." << endl;
    return 1;
}

