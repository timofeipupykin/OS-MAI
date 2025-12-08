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

    int fd1 = open("shared1.bin", O_RDONLY);
    void* map1 = mmap(nullptr, SIZE, PROT_READ, MAP_SHARED, fd1, 0);
    close(fd1);

    char* input = (char*)map1;

    int fd2 = open("shared2.bin", O_RDWR | O_CREAT, 0666);
    ftruncate(fd2, SIZE);
    void* map2 = mmap(nullptr, SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd2, 0);
    close(fd2);

    char* out = (char*)map2;

    std::string s(out);

    s = removeExtraSpaces(input);

    memcpy(map2, s.c_str(), s.size() + 1);

    msync(map2, SIZE, MS_SYNC);

    munmap(map1, SIZE);
    munmap(map2, SIZE);

    return 0;
}
