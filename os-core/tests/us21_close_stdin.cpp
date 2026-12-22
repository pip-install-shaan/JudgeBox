#include <iostream>
#include <unistd.h>

int main()
{
    close(STDIN_FILENO);

    std::cout << "Input closed successfully." << std::endl;

    return 0;
}
