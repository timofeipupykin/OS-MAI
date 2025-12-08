#include "solution.hpp"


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
