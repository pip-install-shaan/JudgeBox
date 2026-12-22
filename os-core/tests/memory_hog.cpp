
#include <cstdlib>
#include <cstddef>

int main()
{
    const std::size_t blockSize = 1024 * 1024;

    std::size_t count = 0;

    while (count < 256)
    {
        char* memory = static_cast<char*>(
            std::malloc(blockSize)
        );

        if (memory == nullptr)
        {
            return 2;
        }

        // Touch each memory page so physical memory is allocated.
        for (std::size_t i = 0; i < blockSize; i += 4096)
        {
            memory[i] = 1;
        }

        ++count;
    }

    return 0;
}
