#ifndef COMPILER_HPP
#define COMPILER_HPP
using namespace std;
#include <string>

class Compiler {
public:
    bool compile(const string& sourceFile,
                 const string& outputFile);
};
#endif
