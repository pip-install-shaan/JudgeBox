#include "executor.hpp"
#include <cerrno>
#include <iostream>
#include <sys/wait.h>
#include <unistd.h>

using namespace std;

int main() {

    Executor executor;

    cout << "Running US-04 Process Monitoring Tests..." << endl;

    // Test 1: Successful child execution
    cout << "\nTest 1: Successful child execution" << endl;

    bool success = executor.execute("/bin/true", "");

    if (success) {
        cout << "PASS: Child completed successfully." << endl;
    } else {
        cout << "FAIL: Successful child execution was not detected." << endl;
        return 1;
    }

    // Test 2: Non-zero exit status
    cout << "\nTest 2: Non-zero exit status" << endl;

    bool failure = executor.execute("/bin/false", "");

    if (!failure) {
        cout << "PASS: Non-zero exit status detected." << endl;
    } else {
        cout << "FAIL: Non-zero exit status was not detected." << endl;
        return 1;
    }

    // Test 3: Abnormal termination
    cout << "\nTest 3: Abnormal child termination" << endl;

    bool abnormal = executor.execute("./tests/terminate_child", "");

    if (!abnormal) {
         cout << "PASS: Abnormal child termination detected." << endl;
    } else {
         cout << "FAIL: Abnormal termination was not detected." << endl;
         return 1;
    }
    // Test 4: Verify no zombie child processes remain
    cout << "\nTest 4: Zombie process prevention" << endl;

    int status;
    pid_t result = waitpid(-1, &status, WNOHANG);

     if (result == -1 && errno == ECHILD) {
         cout << "PASS: No unreaped child processes remain." << endl;
     } else {
         cout << "FAIL: An unreaped child process may remain." << endl;
         return 1;
     }
    cout << "\nUS-04 basic tests completed." << endl;

    return 0;
}
