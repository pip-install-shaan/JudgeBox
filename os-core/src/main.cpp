#include <iostream>
#include "compiler.hpp"

using namespace std;

int main(int argc, char* argv[]) {

    if (argc < 3 || string(argv[1]) != "compile") {
        cout << "========== JudgeBox ==========" << endl;
        cout << "Usage: ./judgebox-core compile <source-file> [output-file]"
             << endl;
        return 0;
    }

    string sourceFile = argv[2];

    string outputFile = (argc >= 4) ? argv[3] : "program.out";

    Compiler compiler;

    bool success = compiler.compile(sourceFile, outputFile);

    return success ? 0 : 1;
}
