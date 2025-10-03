#include <iostream>
#include <string>
#include "solution.hpp"
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int pipe1[2];
    int pipe_mid[2];
    int pipe2[2];

    if (pipe(pipe1) < 0) {
        perror("pipe1 failed");
        exit(1);
    }
    if (pipe(pipe_mid) < 0) {
        perror("pipe_mid failed");
        exit(1);
    }
    if (pipe(pipe2) < 0) {
        perror("pipe2 failed");
        exit(1);
    }

    pid_t pid1 = fork();
    if (pid1 < 0) {
        perror("fork child1 failed");
        exit(1);
    }
    if (pid1 == 0) {

        close(pipe1[1]);
        close(pipe_mid[0]);
        close(pipe2[0]);
        close(pipe2[1]);

        if (dup2(pipe1[0], STDIN_FILENO) < 0) {
            perror("dup2 pipe1 failed");
            exit(1);
        }
        if (dup2(pipe_mid[1], STDOUT_FILENO) < 0) {
            perror("dup2 pipe_mid failed");
            exit(1);
        }
        execl("./build/lab1/child1", "child1", nullptr);
        perror("execl child1");
        _exit(1);
    }

    pid_t pid2 = fork();
    if (pid2 < 0) {
        perror("fork child2 failed");
        exit(1);
    }
    if (pid2 == 0) {
        close(pipe1[0]);
        close(pipe1[1]);
        close(pipe_mid[1]);
        close(pipe2[0]);

        if (dup2(pipe_mid[0], STDIN_FILENO) < 0) {
            perror("dup2 pipe_mid failed");
            exit(1);
        }
        if (dup2(pipe2[1], STDOUT_FILENO) < 0) {
            perror("dup2 pipe2 failed");
            exit(1);
        }
        execl("./build/lab1/child2", "child2", nullptr);
        perror("execl child2");
        _exit(1);
    }

    close(pipe1[0]);
    close(pipe_mid[0]);
    close(pipe_mid[1]);
    close(pipe2[1]);

    std::string line;
    while (true) {
        std::cout << "Введите строку (или 'exit'): ";
        if (!std::getline(std::cin, line)) break;
        if (line == "exit") break;

        std::string send = line + "\n";
        ssize_t written = write(pipe1[1], send.c_str(), send.size());
        if (written < 0) {
            perror("write to child1 failed");
            break;
        }

        char buffer[1024];
        ssize_t n = read(pipe2[0], buffer, sizeof(buffer) - 1);
        if (n > 0) {
            buffer[n] = '\0';
            std::cout << "Результат: " << buffer;
        } else if (n == 0) {
            break;
        } else {
            perror("read from child2 failed");
            break;
        }
    }

    close(pipe1[1]);
    close(pipe2[0]);

    waitpid(pid1, nullptr, 0);
    waitpid(pid2, nullptr, 0);

    return 0;
}
