
#include <iostream>

int main() {
    for (int i = 0; i < 10000; i++) {
        std::cout << "STDOUT line " << i << std::endl;
        std::cerr << "STDERR line " << i << std::endl;
    }

    return 0;
}
