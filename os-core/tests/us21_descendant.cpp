#include <unistd.h>
#include <cstdlib>

int main()
{
    pid_t child = fork();

    if (child < 0)
    {
        return 1;
    }

    if (child == 0)
    {
        // Keep the inherited output pipes open.
        sleep(30);
        _exit(0);
    }

    // Parent exits while its child is still running.
    return 0;
}
