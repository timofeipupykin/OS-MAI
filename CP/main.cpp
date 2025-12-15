#include "./src/BestFitAllocator.cpp"
#include "./src/BuddyAllocator.cpp"
#include "./src/STLAllocator.cpp"
#include <iostream>
#include <list>
#include <chrono>
#include <cstdlib>

int main() {
    constexpr size_t MEM_SIZE = 1024 * 1024 * 1024;

    void* bf_memory = std::malloc(MEM_SIZE);
    BestFitAllocator bf_alloc(bf_memory, MEM_SIZE);

    void* buddy_memory = std::malloc(MEM_SIZE);
    BuddyAllocator buddy_alloc(buddy_memory, MEM_SIZE);

    int N = 100000;

    auto start = std::chrono::high_resolution_clock::now();
    std::list<int> vec3;
    for (int i = 0; i < N; ++i) vec3.push_back(1);
    auto end = std::chrono::high_resolution_clock::now();

    std::cout << "Default time: "
              << std::chrono::duration<double, std::milli>(end - start).count()
              << " ms, usage factor: " << bf_alloc.usageFactor() << "\n";


    // Best-Fit
    start = std::chrono::high_resolution_clock::now();
    std::list<int, STLAllocator<int>> vec1{STLAllocator<int>(&bf_alloc)};
    for (int i = 0; i < N; ++i) {
        vec1.push_back(1);
    }
    end = std::chrono::high_resolution_clock::now();

    std::cout << "Best-Fit time: "
              << std::chrono::duration<double, std::milli>(end - start).count()
              << " ms, usage factor: " << bf_alloc.usageFactor() << "\n";

    // Buddy
    start = std::chrono::high_resolution_clock::now();
    std::list<int, STLAllocator<int>> vec2{STLAllocator<int>(&buddy_alloc)};
    for (int i = 0; i < N; ++i) vec2.push_back(1);
    end = std::chrono::high_resolution_clock::now();

    std::cout << "Buddy time: "
              << std::chrono::duration<double, std::milli>(end - start).count()
              << " ms, usage factor: " << buddy_alloc.usageFactor() << "\n";

    return 0;
}
