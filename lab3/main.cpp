#include <iostream>
#include <string>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <cstring>

int main() {

    std::string line;
    while (true) {
        std::cout << "Введите строку (или 'exit'): ";
        if (!std::getline(std::cin, line)) break;
        if (line == "exit") break;

        std::string send = line + "\n";
        
        const char* filename1 = "shared1.bin";
        const size_t SIZE = 4096;

        int fd1 = open(filename1, O_RDWR | O_CREAT, 0666);
        ftruncate(fd1, SIZE);

        void* map1 = mmap(nullptr, SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd1, 0);
        close(fd1);

        memcpy(map1, send.c_str(), send.size() + 1);
        msync(map1, SIZE, MS_SYNC);
        munmap(map1, SIZE);


        pid_t pid1 = fork();
        if (pid1 < 0) {
            perror("fork child1 failed");
            exit(1);
        }
        if (pid1 == 0) {

            execl("./build/lab3/child1", "child1", nullptr);
            perror("execl child1");
            _exit(1);
        }

        waitpid(pid1, nullptr, 0);

        pid_t pid2 = fork();
        if (pid2 < 0) {
            perror("fork child2 failed");
            exit(1);
        }
        if (pid2 == 0) {

            execl("./build/lab3/child2", "child2", nullptr);
            perror("execl child2");
            _exit(1);
        }

        waitpid(pid2, nullptr, 0);

        const char* filename2 = "shared2.bin";
        int fd2 = open(filename2, O_RDONLY);
        if (fd2 < 0) {
            perror("open shared2.bin failed");
            continue;
        }

        void* map2 = mmap(nullptr, SIZE, PROT_READ, MAP_SHARED, fd2, 0);
        close(fd2);

        std::cout << "Результат: " << (char*)map2 << std::endl;

        munmap(map2, SIZE);
    }

    return 0;
}
