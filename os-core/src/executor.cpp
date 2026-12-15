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
    int pipefd[2];

    // Create pipe for sending input to child process
    if (pipe(pipefd) == -1) {
        std::cerr << "Error: Failed to create input pipe." << std::endl;
        return false;
    }

    pid_t pid = fork();

    if (pid < 0) {
        std::cerr << "Error: Failed to create child process." << std::endl;
        close(pipefd[0]);
        close(pipefd[1]);
        return false;
    }

    // Child process
    if (pid == 0) {
        close(pipefd[1]);

        // Connect pipe input to standard input
        if (dup2(pipefd[0], STDIN_FILENO) == -1) {
            _exit(126);
        }

        close(pipefd[0]);

        char* const args[] = {
            const_cast<char*>(executablePath.c_str()),
            nullptr
        };

        execvp(args[0], args);

        std::cerr << "Error: Failed to execute program." << std::endl;
        _exit(127);
    }

    // Parent process
    close(pipefd[0]);

    // Send test-case input to child
    size_t totalWritten = 0;

    while (totalWritten < input.size()) {
        ssize_t bytesWritten = write(
            pipefd[1],
            input.data() + totalWritten,
            input.size() - totalWritten
        );

        if (bytesWritten < 0) {
            if (errno == EINTR) {
                continue;
            }

            std::cerr << "Error: Failed to send input." << std::endl;
            close(pipefd[1]);

            int status;
            while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {
            }

            return false;
        }

        totalWritten += static_cast<size_t>(bytesWritten);
    }

    close(pipefd[1]);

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
