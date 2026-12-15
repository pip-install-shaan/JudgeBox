#include <iostream>
#include <string>

#include "compiler.hpp"
#include "executor.hpp"

using namespace std;

int main(int argc, char* argv[]) {

    if (argc < 2) {
        cout << "========== JudgeBox ==========" << endl;
        cout << "Usage:" << endl;
        cout << "./judgebox-core compile <source-file> [output-file]" << endl;
        cout << "./judgebox-core execute <executable-file> [input]" << endl;
        return 1;
    }

    string command = argv[1];

    if (command == "compile") {

        if (argc < 3) {
            cerr << "Error: Source file is required." << endl;
            return 1;
        }

        string sourceFile = argv[2];
        string outputFile = (argc >= 4) ? argv[3] : "program.out";

        Compiler compiler;
        bool success = compiler.compile(sourceFile, outputFile);

        return success ? 0 : 1;
    }

    if (command == "execute") {

        if (argc < 3) {
            cerr << "Error: Executable file is required." << endl;
            return 1;
        }

        string executablePath = argv[2];
        string input = (argc >= 4) ? argv[3] : "";

        Executor executor;
        bool success = executor.execute(executablePath, input);

        return success ? 0 : 1;
    }

    cerr << "Error: Unknown command." << endl;
    return 1;
}
