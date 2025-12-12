#include <iostream>
#include <dlfcn.h>
#include <string>

typedef float (*EFunc)(int);
typedef float (*SquareFunc)(float, float);

int main() {
    std::string firstLib = "./build/lab4/impl1/libimpl1.so";
    std::string secondLib = "./build/lab4/impl2/libimpl2.so";
    std::string currentLib = firstLib;
    void* handle = dlopen(currentLib.c_str(), RTLD_LAZY);

    if (!handle) {
        std::cerr << dlerror() << std::endl;
        return 1;
    }

    auto load = [&](EFunc& E, SquareFunc& S) {
        E = (EFunc)dlsym(handle, "E");
        S = (SquareFunc)dlsym(handle, "Square");
    };

    EFunc E;
    SquareFunc Square;
    load(E, Square);

    while (true) {
        int cmd;
        std::cin >> cmd;

        if (cmd == 0) {
            dlclose(handle);
            if (currentLib == firstLib)
                currentLib = secondLib;
            else
                currentLib = firstLib;

            handle = dlopen(currentLib.c_str(), RTLD_LAZY);
            load(E, Square);

            std::cout << "Switched" << std::endl;
        }
        else if (cmd == 1) {
            std::cout << "Write x for E(x): ";
            int x;
            std::cin >> x;
            std::cout << E(x) << std::endl;
        }
        else if (cmd == 2) {
            std::cout << "Write a, b for Square(a, b): ";
            float a, b;
            std::cin >> a >> b;
            std::cout << Square(a, b) << std::endl;
        }
        else if (cmd == 3) {
           break;
        }
    }
}
