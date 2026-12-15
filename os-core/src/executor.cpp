#include "executor.hpp"
#include <cerrno>
#include <iostream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

bool Executor::execute(const std::string& executablePath) {

    pid_t pid = fork();

    // Check whether child process creation failed
    if (pid < 0) {
        std::cerr << "Error: Failed to create child process." << std::endl;
        return false;
    }

    // Child process
    if (pid == 0) {

        char* const args[] = {
            const_cast<char*>(executablePath.c_str()),
            nullptr
        };

        execvp(args[0], args);

        // This executes only if execvp fails
        std::cerr << "Error: Failed to execute program." << std::endl;
        _exit(127);
    }

    // Parent process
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
