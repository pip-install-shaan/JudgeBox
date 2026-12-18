#include "compiler.hpp"

#include <iostream>
#include <filesystem>
#include <vector>
#include <cerrno>
#include <cstring>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

bool Compiler::compile(
    const std::string& sourceFile,
    const std::string& outputFile
) {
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
    int errorPipe[2];

    if (pipe(pipefd) == -1) {
        std::cerr << "Error: Cannot create compiler output pipe: "
                  << strerror(errno) << std::endl;
        return false;
    }

    if (pipe(errorPipe) == -1) {
        std::cerr << "Error: Cannot create error pipe: "
                  << strerror(errno) << std::endl;

        close(pipefd[0]);
        close(pipefd[1]);
        return false;
    }

    int flags = fcntl(errorPipe[1], F_GETFD);

    if (flags == -1 ||
        fcntl(errorPipe[1], F_SETFD, flags | FD_CLOEXEC) == -1) {
        std::cerr << "Error: Cannot configure error pipe: "
                  << strerror(errno) << std::endl;

        close(pipefd[0]);
        close(pipefd[1]);
        close(errorPipe[0]);
        close(errorPipe[1]);
        return false;
    }

    pid_t pid = fork();

    if (pid == -1) {
        std::cerr << "Error: Cannot create compiler process: "
                  << strerror(errno) << std::endl;

        close(pipefd[0]);
        close(pipefd[1]);
        close(errorPipe[0]);
        close(errorPipe[1]);
        return false;
    }

    if (pid == 0) {
        close(pipefd[0]);
        close(errorPipe[0]);

        if (dup2(pipefd[1], STDOUT_FILENO) == -1 ||
            dup2(pipefd[1], STDERR_FILENO) == -1) {
            int error = errno;
            write(errorPipe[1], &error, sizeof(error));
            _exit(126);
        }

        close(pipefd[1]);

        std::vector<char*> args;

        for (auto& arg : arguments) {
            args.push_back(arg.data());
        }

        args.push_back(nullptr);

        execvp(compiler.c_str(), args.data());

        int error = errno;
        write(errorPipe[1], &error, sizeof(error));
        _exit(127);
    }

    close(pipefd[1]);
    close(errorPipe[1]);

    std::cout << "Compiling: " << sourceFile << std::endl;

    char buffer[1024];
    ssize_t bytesRead;

    while (true) {
        bytesRead = read(pipefd[0], buffer, sizeof(buffer));

        if (bytesRead > 0) {
            std::cerr.write(buffer, bytesRead);
        }
        else if (bytesRead == -1 && errno == EINTR) {
            continue;
        }
        else {
            break;
        }
    }

    close(pipefd[0]);

    int status;
    pid_t waitResult;

    do {
        waitResult = waitpid(pid, &status, 0);
    } while (waitResult == -1 && errno == EINTR);

    if (waitResult == -1) {
        std::cerr << "Error: Cannot wait for compiler process: "
                  << strerror(errno) << std::endl;

        close(errorPipe[0]);
        return false;
    }

    int executionError = 0;

    ssize_t errorBytes;

    do {
        errorBytes = read(
            errorPipe[0],
            &executionError,
            sizeof(executionError)
        );
    } while (errorBytes == -1 && errno == EINTR);

    close(errorPipe[0]);

    if (errorBytes > 0) {
        std::cerr << "Error: Compiler could not be started: "
                  << strerror(executionError) << std::endl;
        return false;
    }

    if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
        std::cout << "Compilation successful!" << std::endl;
        std::cout << "Executable created: "
                  << outputFile << std::endl;
        return true;
    }

    if (WIFSIGNALED(status)) {
        std::cerr << "Error: Compiler terminated by signal: "
                  << WTERMSIG(status) << std::endl;
        return false;
    }

    std::cerr << "Compilation failed!" << std::endl;
    return false;
}
