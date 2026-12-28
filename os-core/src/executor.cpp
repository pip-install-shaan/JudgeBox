
#include <chrono>
#include <signal.h>

#include "executor.hpp"

#include <cerrno>
#include <cstring>
#include <fstream>
#include <iostream>
#include <poll.h>
#include <sstream>
#include <string>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstdlib>
#include <ctime>

namespace
{
    const std::string CGROUP_MOUNT = "/sys/fs/cgroup";

    // Write to a pipe without allowing SIGPIPE to terminate the judge.
    ssize_t writeWithoutSigpipe(
        int fd,
        const void* data,
        size_t size
    )
    {
        sigset_t blockedSignals;
        sigset_t previousSignals;
        sigset_t pendingSignals;

        sigemptyset(&blockedSignals);
        sigaddset(&blockedSignals, SIGPIPE);

        if (sigprocmask(
                SIG_BLOCK,
                &blockedSignals,
                &previousSignals
            ) == -1)
        {
            return -1;
        }

        bool alreadyPending = false;

        if (sigpending(&pendingSignals) == 0)
        {
            alreadyPending =
                sigismember(&pendingSignals, SIGPIPE) == 1;
        }

        ssize_t result = write(fd, data, size);
        int writeError = errno;

        // Consume a newly generated SIGPIPE, including after partial writes.
        if (!alreadyPending &&
            sigpending(&pendingSignals) == 0 &&
            sigismember(&pendingSignals, SIGPIPE) == 1)
        {
            struct timespec waitTime = {0, 0};

            while (sigtimedwait(
                       &blockedSignals,
                       nullptr,
                       &waitTime
                   ) == -1 &&
                   errno == EINTR)
            {
            }
        }

        if (sigprocmask(
                SIG_SETMASK,
                &previousSignals,
                nullptr
            ) == -1)
        {
            return -1;
        }

        errno = writeError;
        return result;
    }

    void killProcessGroup(pid_t pid)
    {
        if (pid <= 0)
        {
            return;
        }

        if (kill(-pid, SIGKILL) == -1 &&
            errno != ESRCH)
        {
            kill(pid, SIGKILL);
        }
    }

    bool writeFile(
        const std::string& path,
        const std::string& value
    )
    {
        int fd = open(path.c_str(), O_WRONLY);

        if (fd == -1)
        {
            return false;
        }

        ssize_t written = write(
            fd,
            value.c_str(),
            value.size()
        );

        int savedError = errno;
        close(fd);
        errno = savedError;

        return written == static_cast<ssize_t>(value.size());
    }

    bool readFile(
        const std::string& path,
        std::string& content
    )
    {
        std::ifstream file(path);

        if (!file)
        {
            return false;
        }

        std::ostringstream buffer;
        buffer << file.rdbuf();

        content = buffer.str();

        return !file.bad();
    }

    bool containsWord(
        const std::string& content,
        const std::string& word
    )
    {
        std::istringstream stream(content);
        std::string current;

        while (stream >> current)
        {
            if (current == word)
            {
                return true;
            }
        }

        return false;
    }


bool findCgroupParent(
    std::string& parent,
    std::string& diagnostic
)
{
    std::ifstream file("/proc/self/cgroup");

    if (!file)
    {
        diagnostic = "Cannot read /proc/self/cgroup";
        return false;
    }

    std::string line;
    std::string relativePath;

    while (std::getline(file, line))
    {
        if (line.rfind("0::", 0) == 0)
        {
            relativePath = line.substr(3);
            break;
        }
    }

    if (relativePath.empty())
    {
        diagnostic = "Could not find cgroup v2 path";
        return false;
    }

    while (true)
    {
        std::string candidate = CGROUP_MOUNT + relativePath;
        std::string controllers;

        if (access(candidate.c_str(), W_OK | X_OK) == 0 &&
            readFile(candidate + "/cgroup.subtree_control",
                     controllers) &&
            containsWord(controllers, "memory"))
        {
            parent = candidate;
            return true;
        }

        if (relativePath == "/")
            break;

        size_t position = relativePath.find_last_of('/');

        if (position == std::string::npos || position == 0)
            relativePath = "/";
        else
            relativePath = relativePath.substr(0, position);
    }

    diagnostic =
        "No writable cgroup parent with memory controller enabled";

    return false;
}



bool createMemoryCgroup(
    size_t memoryLimitMB,
    std::string& cgroupPath,
    unsigned long long& initialOomKills,
    std::string& diagnostic
)
{
    if (memoryLimitMB == 0)
    {
        return true;
    }

    std::string parent;

    if (!findCgroupParent(parent, diagnostic))
    {
        return false;
    }

    for (int attempt = 0; attempt < 10; attempt++)
    {
        cgroupPath =
            parent + "/judgebox-" +
            std::to_string(getpid()) + "-" +
            std::to_string(attempt);

        if (mkdir(cgroupPath.c_str(), 0755) == -1)
        {
            if (errno == EEXIST)
            {
                continue;
            }

            diagnostic =
                "mkdir failed: " + std::string(strerror(errno));

            return false;
        }

        unsigned long long memoryBytes =
            static_cast<unsigned long long>(memoryLimitMB)
            * 1024ULL * 1024ULL;

        if (!writeFile(
                cgroupPath + "/memory.max",
                std::to_string(memoryBytes)))
        {
            diagnostic =
                "Writing memory.max failed: " +
                std::string(strerror(errno));

            rmdir(cgroupPath.c_str());
            cgroupPath.clear();

            return false;
        }

        if (access(
                (cgroupPath + "/memory.swap.max").c_str(),
                F_OK) == 0)
        {
            if (!writeFile(
                    cgroupPath + "/memory.swap.max",
                    "0"))
            {
                diagnostic =
                    "Writing memory.swap.max failed: " +
                    std::string(strerror(errno));

                rmdir(cgroupPath.c_str());
                cgroupPath.clear();

                return false;
            }
        }

        if (access(
                (cgroupPath + "/memory.oom.group").c_str(),
                F_OK) == 0)
        {
            if (!writeFile(
                    cgroupPath + "/memory.oom.group",
                    "1"))
            {
                diagnostic =
                    "Writing memory.oom.group failed: " +
                    std::string(strerror(errno));

                rmdir(cgroupPath.c_str());
                cgroupPath.clear();

                return false;
            }
        }

        std::string events;

        if (!readFile(
                cgroupPath + "/memory.events",
                events))
        {
            diagnostic = "Cannot read memory.events";

            rmdir(cgroupPath.c_str());
            cgroupPath.clear();

            return false;
        }

        std::istringstream stream(events);
        std::string key;
        unsigned long long value;

        initialOomKills = 0;

        while (stream >> key >> value)
        {
            if (key == "oom_kill")
            {
                initialOomKills = value;
            }
        }

        return true;
    }

    diagnostic = "Could not create a unique memory cgroup";

    return false;
}


    bool wasOomKilled(
        const std::string& cgroupPath,
        unsigned long long initialOomKills
    )
    {
        if (cgroupPath.empty())
        {
            return false;
        }

        std::string events;

        if (!readFile(
                cgroupPath + "/memory.events",
                events))
        {
            return false;
        }

        std::istringstream stream(events);
        std::string key;
        unsigned long long value;

        while (stream >> key >> value)
        {
            if (key == "oom_kill")
            {
                return value > initialOomKills;
            }
        }

        return false;
    }

    void killCgroup(const std::string& cgroupPath)
    {
        if (cgroupPath.empty())
        {
            return;
        }

        writeFile(cgroupPath + "/cgroup.kill", "1");
    }

    void cleanupCgroup(const std::string& cgroupPath)
    {
        if (cgroupPath.empty())
        {
            return;
        }

        killCgroup(cgroupPath);

        for (int attempt = 0; attempt < 100; attempt++)
        {
            std::string events;

            if (!readFile(
                    cgroupPath + "/cgroup.events",
                    events))
            {
                break;
            }

            std::istringstream stream(events);
            std::string key;
            int populated;

            bool empty = false;

            while (stream >> key >> populated)
            {
                if (key == "populated")
                {
                    empty = (populated == 0);
                    break;
                }
            }

            if (empty)
            {
                rmdir(cgroupPath.c_str());
                return;
            }

            usleep(10000);
        }
    }

    void closeIfOpen(int& fd)
    {
        if (fd != -1)
        {
            close(fd);
            fd = -1;
        }
    }

    bool waitForChild(pid_t pid, int& status)
    {
        pid_t result;

        do
        {
            result = waitpid(pid, &status, 0);
        }
        while (result == -1 && errno == EINTR);

        return result == pid;
    }
}

bool Executor::execute(
    const std::string& executablePath,
    const std::string& input
)
{
    std::string output;
    return execute(executablePath, input, output);
}

bool Executor::execute(
    const std::string& executablePath,
    const std::string& input,
    std::string& output
)
{
    std::string errorOutput;

    return execute(
        executablePath,
        input,
        output,
        errorOutput
    );
}

bool Executor::execute(
    const std::string& executablePath,
    const std::string& input,
    std::string& output,
    std::string& errorOutput
)
{
    return execute(
        executablePath,
        input,
        output,
        errorOutput,
        -1
    ) == ExecutionStatus::Success;
}

ExecutionStatus Executor::execute(
    const std::string& executablePath,
    const std::string& input,
    std::string& output,
    std::string& errorOutput,
    int timeoutMs
)
{
    // No memory limit is applied unless explicitly requested.
    return execute(
        executablePath,
        input,
        output,
        errorOutput,
        timeoutMs,
        0
    );
}
ExecutionStatus Executor::execute(
    const std::string& executablePath,
    const std::string& input,
    std::string& output,
    std::string& errorOutput,
    int timeoutMs,
    size_t memoryLimitMB
)
{
    output.clear();
    errorOutput.clear();

    int inputPipe[2] = {-1, -1};
    int outputPipe[2] = {-1, -1};
    int errorPipe[2] = {-1, -1};
    int gatePipe[2] = {-1, -1};

    std::string cgroupPath;
    unsigned long long initialOomKills = 0;

    if (memoryLimitMB > 0)
    {
        if (!createMemoryCgroup(
                memoryLimitMB,
                cgroupPath,
                initialOomKills,
                errorOutput ))
        {
            return ExecutionStatus::ExecutionError;
        }
    }

    auto closeAllPipes = [&]()
    {
        closeIfOpen(inputPipe[0]);
        closeIfOpen(inputPipe[1]);
        closeIfOpen(outputPipe[0]);
        closeIfOpen(outputPipe[1]);
        closeIfOpen(errorPipe[0]);
        closeIfOpen(errorPipe[1]);
        closeIfOpen(gatePipe[0]);
        closeIfOpen(gatePipe[1]);
    };

    if (pipe(inputPipe) == -1 ||
        pipe(outputPipe) == -1 ||
        pipe(errorPipe) == -1 ||
        pipe(gatePipe) == -1)
    {
        closeAllPipes();
        cleanupCgroup(cgroupPath);
        return ExecutionStatus::ExecutionError;
    }

    pid_t pid = fork();

    if (pid < 0)
    {
        closeAllPipes();
        cleanupCgroup(cgroupPath);
        return ExecutionStatus::ExecutionError;
    }

    if (pid == 0)
    {
        setpgid(0, 0);

        struct sigaction defaultAction {};
        defaultAction.sa_handler = SIG_DFL;
        sigemptyset(&defaultAction.sa_mask);
        sigaction(SIGPIPE, &defaultAction, nullptr);

        close(inputPipe[1]);
        close(outputPipe[0]);
        close(errorPipe[0]);
        close(gatePipe[1]);

        char ready;

        ssize_t received;

        do
        {
            received = read(gatePipe[0], &ready, 1);
        }
        while (received == -1 && errno == EINTR);

        close(gatePipe[0]);

        if (received != 1 || ready != '1')
        {
            _exit(126);
        }

        if (dup2(inputPipe[0], STDIN_FILENO) == -1 ||
            dup2(outputPipe[1], STDOUT_FILENO) == -1 ||
            dup2(errorPipe[1], STDERR_FILENO) == -1)
        {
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

        const char message[] =
            "Error: Failed to execute program.\n";

        write(STDERR_FILENO, message, sizeof(message) - 1);

        _exit(127);
    }

    if (setpgid(pid, pid) == -1 &&
        errno != EACCES &&
        errno != ESRCH)
    {
        kill(pid, SIGKILL);

        int status;
        waitForChild(pid, status);

        closeAllPipes();
        cleanupCgroup(cgroupPath);

        return ExecutionStatus::ExecutionError;
    }

    close(inputPipe[0]);
    inputPipe[0] = -1;

    close(outputPipe[1]);
    outputPipe[1] = -1;

    close(errorPipe[1]);
    errorPipe[1] = -1;

    close(gatePipe[0]);
    gatePipe[0] = -1;

    if (!cgroupPath.empty())
    {
        if (!writeFile(
                cgroupPath + "/cgroup.procs",
                std::to_string(pid)))
        {
            errorOutput =
                "Writing cgroup.procs failed: " +
                 std::string(strerror(errno));
            killProcessGroup(pid);

            close(gatePipe[1]);
            gatePipe[1] = -1;

            int status;
            waitForChild(pid, status);

            closeAllPipes();
            cleanupCgroup(cgroupPath);

            return ExecutionStatus::ExecutionError;
        }
    }

    char ready = '1';

    ssize_t released;

    do
    {
        released = write(gatePipe[1], &ready, 1);
    }
    while (released == -1 && errno == EINTR);

    close(gatePipe[1]);
    gatePipe[1] = -1;

    if (released != 1)
    {
        killCgroup(cgroupPath);
        killProcessGroup(pid);

        int status;
        waitForChild(pid, status);

        closeAllPipes();
        cleanupCgroup(cgroupPath);

        return ExecutionStatus::ExecutionError;
    }

    size_t totalWritten = 0;

    bool inputOpen = true;
    bool outputOpen = true;
    bool errorOpen = true;

    bool success = true;
    bool timedOut = false;

    char buffer[1024];

    auto startTime = std::chrono::steady_clock::now();

    struct pollfd descriptors[3];

    while (inputOpen || outputOpen || errorOpen)
    {
        int count = 0;

        int inputIndex = -1;
        int outputIndex = -1;
        int errorIndex = -1;

        if (inputOpen)
        {
            inputIndex = count;
            descriptors[count].fd = inputPipe[1];
            descriptors[count].events = POLLOUT;
            descriptors[count].revents = 0;
            count++;
        }

        if (outputOpen)
        {
            outputIndex = count;
            descriptors[count].fd = outputPipe[0];
            descriptors[count].events = POLLIN;
            descriptors[count].revents = 0;
            count++;
        }

        if (errorOpen)
        {
            errorIndex = count;
            descriptors[count].fd = errorPipe[0];
            descriptors[count].events = POLLIN;
            descriptors[count].revents = 0;
            count++;
        }

        int pollTimeout = -1;

        if (timeoutMs > 0)
        {
            auto elapsed =
                std::chrono::duration_cast<
                    std::chrono::milliseconds
                >(
                    std::chrono::steady_clock::now() - startTime
                ).count();

            int remaining =
                timeoutMs - static_cast<int>(elapsed);

            if (remaining <= 0)
            {
                timedOut = true;
                break;
            }

            pollTimeout = remaining;
        }

        int pollResult = poll(
            descriptors,
            count,
            pollTimeout
        );

        if (pollResult == 0)
        {
            timedOut = true;
            break;
        }

        if (pollResult < 0)
        {
            if (errno == EINTR)
            {
                continue;
            }

            success = false;
            break;
        }

        if (inputOpen)
        {
            short events = descriptors[inputIndex].revents;

            if (events & POLLOUT)
            {
                if (totalWritten < input.size())
                {
                    ssize_t written = writeWithoutSigpipe(
                        inputPipe[1],
                        input.data() + totalWritten,
                        input.size() - totalWritten
                    );

                    if (written > 0)
                    {
                        totalWritten +=
                            static_cast<size_t>(written);
                    }
                    else if (written < 0 && errno == EINTR)
                    {
                        // Retry on the next poll iteration.
                    }
                    else if (written < 0 && errno == EPIPE)
                    {
                        closeIfOpen(inputPipe[1]);
                        inputOpen = false;
                    }
                    else if (written < 0)
                    {
                        success = false;
                        closeIfOpen(inputPipe[1]);
                        inputOpen = false;
                    }
                }

                if (totalWritten == input.size() && inputOpen)
                {
                    closeIfOpen(inputPipe[1]);
                    inputOpen = false;
                }
            }

            if (inputOpen &&
                (events & (POLLERR | POLLHUP | POLLNVAL)))
            {
                closeIfOpen(inputPipe[1]);
                inputOpen = false;
            }
        }

        if (outputOpen)
        {
            short events = descriptors[outputIndex].revents;

            if (events & (POLLIN | POLLHUP))
            {
                ssize_t bytesRead = read(
                    outputPipe[0],
                    buffer,
                    sizeof(buffer)
                );

                if (bytesRead > 0)
                {
                    output.append(
                        buffer,
                        static_cast<size_t>(bytesRead)
                    );
                }
                else if (bytesRead == 0)
                {
                    closeIfOpen(outputPipe[0]);
                    outputOpen = false;
                }
                else if (errno != EINTR)
                {
                    success = false;
                    closeIfOpen(outputPipe[0]);
                    outputOpen = false;
                }
            }

            if (outputOpen &&
                (events & (POLLERR | POLLNVAL)))
            {
                success = false;
                closeIfOpen(outputPipe[0]);
                outputOpen = false;
            }
        }

        if (errorOpen)
        {
            short events = descriptors[errorIndex].revents;

            if (events & (POLLIN | POLLHUP))
            {
                ssize_t bytesRead = read(
                    errorPipe[0],
                    buffer,
                    sizeof(buffer)
                );

                if (bytesRead > 0)
                {
                    errorOutput.append(
                        buffer,
                        static_cast<size_t>(bytesRead)
                    );
                }
                else if (bytesRead == 0)
                {
                    closeIfOpen(errorPipe[0]);
                    errorOpen = false;
                }
                else if (errno != EINTR)
                {
                    success = false;
                    closeIfOpen(errorPipe[0]);
                    errorOpen = false;
                }
            }

            if (errorOpen &&
                (events & (POLLERR | POLLNVAL)))
            {
                success = false;
                closeIfOpen(errorPipe[0]);
                errorOpen = false;
            }
        }
    }

    if (timedOut || !success)
    {
        killCgroup(cgroupPath);
        killProcessGroup(pid);

        closeAllPipes();

        int status;
        waitForChild(pid, status);

        bool oomKilled = wasOomKilled(
            cgroupPath,
            initialOomKills
        );

        cleanupCgroup(cgroupPath);

        if (oomKilled)
        {
            return ExecutionStatus::MemoryLimitExceeded;
        }

        if (timedOut)
        {
            return ExecutionStatus::TimeLimitExceeded;
        }

        return ExecutionStatus::ExecutionError;
    }

    closeAllPipes();

    int status = 0;
    pid_t result;

    do
    {
        result = waitpid(pid, &status, WNOHANG);

        if (result == 0)
        {
            if (timeoutMs > 0)
            {
                auto elapsed =
                    std::chrono::duration_cast<
                        std::chrono::milliseconds
                    >(
                        std::chrono::steady_clock::now() - startTime
                    ).count();

                if (elapsed >= timeoutMs)
                {
                    timedOut = true;
                    break;
                }
            }

            usleep(10000);
        }
    }
    while (result == 0 || (result < 0 && errno == EINTR));

    if (timedOut)
    {
        killCgroup(cgroupPath);
        killProcessGroup(pid);

        waitForChild(pid, status);
    }

    killProcessGroup(pid);

    bool oomKilled = wasOomKilled(
        cgroupPath,
        initialOomKills
    );

    cleanupCgroup(cgroupPath);

    if (oomKilled)
    {
        return ExecutionStatus::MemoryLimitExceeded;
    }

    if (timedOut)
    {
        return ExecutionStatus::TimeLimitExceeded;
    }

    if (result < 0)
    {
        return ExecutionStatus::ExecutionError;
    }

    if (WIFEXITED(status))
    {
        if (WEXITSTATUS(status) == 0)
        {
            return ExecutionStatus::Success;
        }

        return ExecutionStatus::RuntimeError;
    }

    if (WIFSIGNALED(status))
    {
        return ExecutionStatus::RuntimeError;
    }

    return ExecutionStatus::ExecutionError;
}
