#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <random>

std::mutex mtx;
int MAX_THREADS = 4;

void monteCarlo(long long points, double radius, long long &insideCount) {
    std::mt19937_64 rng(std::random_device{}());
    std::uniform_real_distribution<double> dist(-radius, radius);
    long long localInside = 0;

    for (long long i = 0; i < points; ++i) {
        double x = dist(rng);
        double y = dist(rng);
        if (x * x + y * y <= radius * radius)
            ++localInside;
    }

    std::lock_guard<std::mutex> lock(mtx);
    insideCount += localInside;
}

int main(int argc, char* argv[]) {
    if (argc > 1)
        MAX_THREADS = std::atoi(argv[1]);

    double radius;
    long long totalPoints;

    std::cout << "Enter circle radius: ";
    std::cin >> radius;
    std::cout << "Enter total number of points: ";
    std::cin >> totalPoints;

    std::vector<std::thread> threads;
    long long insideTotal = 0;

    long long pointsPerThread = totalPoints / MAX_THREADS;
    for (int i = 0; i < MAX_THREADS; ++i) {
        threads.emplace_back(monteCarlo, pointsPerThread, radius, std::ref(insideTotal));
    }

    for (auto &t : threads)
        t.join();

    double squareArea = (2 * radius) * (2 * radius);
    double estimatedArea = (double)insideTotal / (pointsPerThread * MAX_THREADS) * squareArea;


    std::cout << "Estimated circle area: " << estimatedArea << std::endl;
    std::cout << "Expected area (pi * R^2): " << 3.14 * radius * radius << std::endl;

    return 0;
}
