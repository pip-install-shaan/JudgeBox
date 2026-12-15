#include "compiler.hpp"
#include <iostream>
#include <filesystem>
#include <vector>
#include <cerrno>
#include <cstring>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

bool Compiler::compile(const std::string& sourceFile,
                       const std::string& outputFile) {

    if (!std::filesystem::exists(sourceFile)) {
        std::cerr << "Error: Source file not found: "
                  << sourceFile << std::endl;
        return false;
    }

    std::string extension =
        std::filesystem::path(sourceFile).extension().string();

    std::string compiler;

    std::vector<std::string> arguments;

    if (extension == ".c") {
        compiler = "gcc";
        arguments = {
            compiler, "-Wall", "-Wextra", "-std=c17",
            sourceFile, "-o", outputFile
        };
    }
    else if (extension == ".cpp" ||
             extension == ".cc" ||
             extension == ".cxx") {
        compiler = "g++";
        arguments = {
            compiler, "-Wall", "-Wextra", "-std=c++17",
            sourceFile, "-o", outputFile
        };
    }
    else {
        std::cerr << "Error: Unsupported source file type."
                  << std::endl;
        return false;
    }

    int pipefd[2];

    if (pipe(pipefd) == -1) {
        std::cerr << "Error creating pipe: "
                  << strerror(errno) << std::endl;
        return false;
    }

    pid_t pid = fork();

    if (pid == -1) {
        std::cerr << "Error creating process: "
                  << strerror(errno) << std::endl;
        close(pipefd[0]);
        close(pipefd[1]);
        return false;
    }

    if (pid == 0) {
        close(pipefd[0]);

        dup2(pipefd[1], STDERR_FILENO);
        dup2(pipefd[1], STDOUT_FILENO);

        close(pipefd[1]);

        std::vector<char*> args;

        for (auto& arg : arguments) {
            args.push_back(arg.data());
        }

        args.push_back(nullptr);

        execvp(compiler.c_str(), args.data());

        perror("Compiler execution failed");
        _exit(127);
    }

    close(pipefd[1]);

    std::cout << "Compiling: " << sourceFile << std::endl;

    char buffer[1024];
    ssize_t bytesRead;

    while ((bytesRead = read(pipefd[0],
                             buffer,
                             sizeof(buffer))) > 0) {
        std::cerr.write(buffer, bytesRead);
    }

    close(pipefd[0]);

    int status;

    while (waitpid(pid, &status, 0) == -1) {
        if (errno != EINTR) {
            std::cerr << "Error waiting for compiler process."
                      << std::endl;
            return false;
        }
    }

    if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
        std::cout << "Compilation successful!" << std::endl;
        std::cout << "Executable created: "
                  << outputFile << std::endl;
        return true;
    }

    std::cerr << "Compilation failed!" << std::endl;
    return false;
}
