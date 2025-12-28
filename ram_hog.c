#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main()
{
    const char *mem_env = getenv("MEMORY_SIZE_GB");
    size_t size_gb = mem_env ? atoll(mem_env) : 5; // Default to 5GB
    size_t size = size_gb * 1024 * 1024 * 1024ULL;

    char *buf = malloc(size);
    if (!buf)
    {
        perror("malloc failed");
        return 1;
    }

    for (size_t i = 0; i < size; i += 4096)
    {
        buf[i] = (char)(i & 0xFF);
    }

    printf("Allocated %luGB, sleeping...\n", size_gb);
    while (1)
    {
        sleep(60);
    }

    return 0;
}
