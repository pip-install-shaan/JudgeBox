
#include "executor.hpp"

#include <cerrno>
#include <cstring>
#include <iostream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

bool Executor::execute(
    const std::string& executablePath,
    const std::string& input
) {
    std::string output;

    return execute(executablePath, input, output);
}

// Three-argument function (US-07 stdout capture)
bool Executor::execute(
    const std::string& executablePath,
    const std::string& input,
    std::string& output
) {
    int inputPipe[2];
    int outputPipe[2];

    output.clear();

    // Create input pipe
    if (pipe(inputPipe) == -1) {
        std::cerr << "Error: Failed to create input pipe." << std::endl;
        return false;
    }

    // Create output pipe
    if (pipe(outputPipe) == -1) {
        std::cerr << "Error: Failed to create output pipe." << std::endl;
        close(inputPipe[0]);
        close(inputPipe[1]);
        return false;
    }

    pid_t pid = fork();

    if (pid < 0) {
        std::cerr << "Error: Failed to create child process." << std::endl;
        close(inputPipe[0]);
        close(inputPipe[1]);
        close(outputPipe[0]);
        close(outputPipe[1]);
        return false;
    }

    // Child process
    if (pid == 0) {
        close(inputPipe[1]);
        close(outputPipe[0]);

        // Redirect input pipe to standard input
        if (dup2(inputPipe[0], STDIN_FILENO) == -1) {
            _exit(126);
        }

        // Redirect standard output to output pipe
        if (dup2(outputPipe[1], STDOUT_FILENO) == -1) {
            _exit(126);
        }

        close(inputPipe[0]);
        close(outputPipe[1]);

        char* const args[] = {
            const_cast<char*>(executablePath.c_str()),
            nullptr
        };

        execvp(args[0], args);

        std::cerr << "Error: Failed to execute program." << std::endl;
        _exit(127);
    }

    // Parent process
    close(inputPipe[0]);
    close(outputPipe[1]);

    // Send input to child
    size_t totalWritten = 0;

    while (totalWritten < input.size()) {
        ssize_t bytesWritten = write(
            inputPipe[1],
            input.data() + totalWritten,
            input.size() - totalWritten
        );

        if (bytesWritten < 0) {
            if (errno == EINTR) {
                continue;
            }

            std::cerr << "Error: Failed to send input." << std::endl;
            close(inputPipe[1]);
            close(outputPipe[0]);

            int status;
            while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {
            }

            return false;
        }

        if (bytesWritten == 0) {
            break;
        }

        totalWritten += static_cast<size_t>(bytesWritten);
    }

    close(inputPipe[1]);

    // Read output from child
    char buffer[1024];
    ssize_t bytesRead;

    while ((bytesRead = read(
        outputPipe[0], buffer, sizeof(buffer)
    )) > 0) {
        output.append(buffer, static_cast<size_t>(bytesRead));
    }

    close(outputPipe[0]);

    if (bytesRead < 0) {
        std::cerr << "Error: Failed to read child output." << std::endl;
    }

    // Wait for child process
    std::cout << "Parent: Waiting for child process..." << std::endl;

    int status;
    pid_t result;

    do {
        result = waitpid(pid, &status, 0);
    } while (result < 0 && errno == EINTR);

    if (result < 0) {
        std::cerr << "Error: Failed to wait for child process."
                  << std::endl;
        return false;
    }

    if (bytesRead < 0) {
        return false;
    }

    if (WIFEXITED(status)) {
        int exitCode = WEXITSTATUS(status);

        std::cout << "Child process exited with code: "
                  << exitCode << std::endl;

        return exitCode == 0;
    }

    if (WIFSIGNALED(status)) {
        std::cerr << "Child process terminated by signal: "
                  << WTERMSIG(status) << std::endl;
        return false;
    }

    return false;
}
