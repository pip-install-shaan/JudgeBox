#include <chrono>
#include <signal.h>

#include "executor.hpp"

#include <cerrno>
#include <cstring>
#include <iostream>
#include <poll.h>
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

bool Executor::execute(
    const std::string& executablePath,
    const std::string& input,
    std::string& output
) {
    std::string errorOutput;
    return execute(executablePath, input, output, errorOutput);
}

// Four-argument function (US-08)
bool Executor::execute(
    const std::string& executablePath,
    const std::string& input,
    std::string& output,
    std::string& errorOutput
) {
    return execute(
        executablePath,
        input,
        output,
        errorOutput,
        -1
    ) == ExecutionStatus::Success;
}

// Five-argument function (US-09)
ExecutionStatus Executor::execute(
    const std::string& executablePath,
    const std::string& input,
    std::string& output,
    std::string& errorOutput,
    int timeoutMs
) {
    int inputPipe[2];
    int outputPipe[2];
    int errorPipe[2];

    output.clear();
    errorOutput.clear();

    if (pipe(inputPipe) == -1) {
        std::cerr << "Error: Failed to create input pipe." << std::endl;
return ExecutionStatus::ExecutionError;
    }

    if (pipe(outputPipe) == -1) {
        close(inputPipe[0]);
        close(inputPipe[1]);
        std::cerr << "Error: Failed to create output pipe." << std::endl;
        return ExecutionStatus::ExecutionError;
    }

    if (pipe(errorPipe) == -1) {
        close(inputPipe[0]);
        close(inputPipe[1]);
        close(outputPipe[0]);
        close(outputPipe[1]);
        std::cerr << "Error: Failed to create error pipe." << std::endl;
        return ExecutionStatus::ExecutionError;
    }

    pid_t pid = fork();

    if (pid < 0) {
        std::cerr << "Error: Failed to create child process." << std::endl;
        close(inputPipe[0]);
        close(inputPipe[1]);
        close(outputPipe[0]);
        close(outputPipe[1]);
        close(errorPipe[0]);
        close(errorPipe[1]);
        return ExecutionStatus::ExecutionError;
    }

    if (pid == 0) {
        close(inputPipe[1]);
        close(outputPipe[0]);
        close(errorPipe[0]);

        if (dup2(inputPipe[0], STDIN_FILENO) == -1) {
            _exit(126);
        }

        if (dup2(outputPipe[1], STDOUT_FILENO) == -1) {
            _exit(126);
        }

        if (dup2(errorPipe[1], STDERR_FILENO) == -1) {
            _exit(126);
        }

        close(inputPipe[0]);
        close(outputPipe[1]);
        close(errorPipe[1]);

        char* const args[] = {
            const_cast<char*>(executablePath.c_str()),
            nullptr
        };

        execvp(args[0], args);

        const char message[] = "Error: Failed to execute program.\n";
        write(STDERR_FILENO, message, sizeof(message) - 1);
        _exit(127);
    }

    close(inputPipe[0]);
    close(outputPipe[1]);
    close(errorPipe[1]);

    size_t totalWritten = 0;
    bool inputOpen = true;
    bool outputOpen = true;
    bool errorOpen = true;
    bool success = true;

    char buffer[1024];
auto startTime = std::chrono::steady_clock::now();
bool timedOut = false;
    struct pollfd descriptors[3];

    while (inputOpen || outputOpen || errorOpen) {
        int count = 0;
        int inputIndex = -1;
        int outputIndex = -1;
        int errorIndex = -1;

        if (inputOpen) {
            inputIndex = count;
            descriptors[count].fd = inputPipe[1];
            descriptors[count].events = POLLOUT;
            descriptors[count].revents = 0;
            count++;
        }

        if (outputOpen) {
            outputIndex = count;
            descriptors[count].fd = outputPipe[0];
            descriptors[count].events = POLLIN;
            descriptors[count].revents = 0;
            count++;
        }

        if (errorOpen) {
            errorIndex = count;
            descriptors[count].fd = errorPipe[0];
            descriptors[count].events = POLLIN;
            descriptors[count].revents = 0;
            count++;
        }

        int pollTimeout = -1;

if (timeoutMs > 0) {
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - startTime
    ).count();

    int remaining = timeoutMs - static_cast<int>(elapsed);

    if (remaining <= 0) {
        timedOut = true;
        break;
    }

    pollTimeout = remaining;
}

int pollResult = poll(descriptors, count, pollTimeout);

if (pollResult == 0) {
    timedOut = true;
    break;
}
        if (pollResult < 0) {
            if (errno == EINTR) {
                continue;
            }

            success = false;
            break;
        }

        if (inputOpen) {
            short events = descriptors[inputIndex].revents;

            if (events & POLLOUT) {
                if (totalWritten < input.size()) {
                    ssize_t written = write(
                        inputPipe[1],
                        input.data() + totalWritten,
                        input.size() - totalWritten
                    );

                    if (written > 0) {
                        totalWritten += static_cast<size_t>(written);
                    } else if (written < 0 && errno != EINTR) {
                        success = false;
                        close(inputPipe[1]);
                        inputOpen = false;
                    }
                }

                if (totalWritten == input.size() && inputOpen) {
                    close(inputPipe[1]);
                    inputOpen = false;
                }
            }

            if (inputOpen && (events & (POLLERR | POLLHUP | POLLNVAL))) {
                close(inputPipe[1]);
                inputOpen = false;
                if (totalWritten < input.size()) {
                    success = false;
                }
            }
        }

        if (outputOpen) {
            short events = descriptors[outputIndex].revents;

            if (events & (POLLIN | POLLHUP)) {
                ssize_t bytesRead = read(
                    outputPipe[0], buffer, sizeof(buffer)
                );

                if (bytesRead > 0) {
                    output.append(buffer, static_cast<size_t>(bytesRead));
                } else if (bytesRead == 0) {
                    close(outputPipe[0]);
                    outputOpen = false;
                } else if (errno != EINTR) {
                    success = false;
                    close(outputPipe[0]);
                    outputOpen = false;
                }
            }

            if (outputOpen && (events & (POLLERR | POLLNVAL))) {
                success = false;
                close(outputPipe[0]);
                outputOpen = false;
            }
        }

        if (errorOpen) {
            short events = descriptors[errorIndex].revents;

            if (events & (POLLIN | POLLHUP)) {
                ssize_t bytesRead = read(
                    errorPipe[0], buffer, sizeof(buffer)
                );

                if (bytesRead > 0) {
                    errorOutput.append(
                        buffer, static_cast<size_t>(bytesRead)
                    );
                } else if (bytesRead == 0) {
                    close(errorPipe[0]);
                    errorOpen = false;
                } else if (errno != EINTR) {
                    success = false;
                    close(errorPipe[0]);
                    errorOpen = false;
                }
            }

            if (errorOpen && (events & (POLLERR | POLLNVAL))) {
                success = false;
                close(errorPipe[0]);
                errorOpen = false;
            }
        }
    }
if (timedOut) {
    kill(pid, SIGKILL);

    if (inputOpen) {
        close(inputPipe[1]);
        inputOpen = false;
    }

    if (outputOpen) {
        close(outputPipe[0]);
        outputOpen = false;
    }

    if (errorOpen) {
        close(errorPipe[0]);
        errorOpen = false;
    }

    int status;
    while (waitpid(pid, &status, 0) == -1 && errno == EINTR) {
    }

    return ExecutionStatus::TimeLimitExceeded;
}
    if (inputOpen) {
        close(inputPipe[1]);
    }

    if (outputOpen) {
        close(outputPipe[0]);
    }

    if (errorOpen) {
        close(errorPipe[0]);
    }

    std::cout << "Parent: Waiting for child process..." << std::endl;

    int status;
    pid_t result;

    do {
    result = waitpid(pid, &status, WNOHANG);

    if (result == 0) {
        if (timeoutMs > 0) {
            auto elapsed =
                std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::steady_clock::now() - startTime
                ).count();

            if (elapsed >= timeoutMs) {
                kill(pid, SIGKILL);

                do {
                    result = waitpid(pid, &status, 0);
                } while (result < 0 && errno == EINTR);

                return ExecutionStatus::TimeLimitExceeded;
            }
        }

        usleep(10000);
    }

} while (result == 0 || (result < 0 && errno == EINTR));
    if (result < 0) {
        std::cerr << "Error: Failed to wait for child process." << std::endl;
      return ExecutionStatus::ExecutionError;
    }

    if (!success) {
        return ExecutionStatus::ExecutionError;
    }

    if (WIFEXITED(status)) {
        int exitCode = WEXITSTATUS(status);

        std::cout << "Child process exited with code: "
                  << exitCode << std::endl;

        return exitCode == 0
    ? ExecutionStatus::Success
    : ExecutionStatus::RuntimeError;
    }

    if (WIFSIGNALED(status)) {
        std::cerr << "Child process terminated by signal: "
                  << WTERMSIG(status) << std::endl;
      return ExecutionStatus::RuntimeError;
    }

   return ExecutionStatus::RuntimeError;
}
