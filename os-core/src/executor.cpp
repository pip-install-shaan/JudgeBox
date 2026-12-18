if (pipe(execErrorPipe) == -1) {
    std::cerr << "Error: Failed to create execution error pipe: "
              << strerror(errno) << std::endl;

    close(inputPipe[0]);
    close(inputPipe[1]);
    close(outputPipe[0]);
    close(outputPipe[1]);
    close(errorPipe[0]);
    close(errorPipe[1]);

    return ExecutionStatus::ExecutionError;
}

int flags = fcntl(execErrorPipe[1], F_GETFD);

if (flags == -1 ||
    fcntl(execErrorPipe[1], F_SETFD, flags | FD_CLOEXEC) == -1) {

    int savedError = errno;

    std::cerr << "Error: Failed to configure execution error pipe: "
              << strerror(savedError) << std::endl;

    close(inputPipe[0]);
    close(inputPipe[1]);
    close(outputPipe[0]);
    close(outputPipe[1]);
    close(errorPipe[0]);
    close(errorPipe[1]);
    close(execErrorPipe[0]);
    close(execErrorPipe[1]);

    return ExecutionStatus::ExecutionError;
}
