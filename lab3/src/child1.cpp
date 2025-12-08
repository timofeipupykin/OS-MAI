#include <string>
#include "solution.hpp"
#include <string>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <cstring>

int main() {
    const size_t SIZE = 4096;

    int fd = open("shared1.bin", O_RDWR, 0666);
    ftruncate(fd, SIZE);

    void* map = mmap(nullptr, SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    close(fd);

    char* line = (char*)map;
    
    std::string s(line);

    s = toLowerCase(s);

    memcpy(line, s.c_str(), s.size() + 1);

    msync(map, SIZE, MS_SYNC);
    munmap(map, SIZE);
    return 0;
}
