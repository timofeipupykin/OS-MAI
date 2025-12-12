#include <cmath>

extern "C" {

static long factorial(int n) {
    long r = 1;
    for (int i = 1; i <= n; i++) r *= i;
    return r;
}

float E(int x) {
    float sum = 0;
    for (int i = 0; i <= x; i++)
        sum += 1.0f / factorial(i);
    return sum;
}

float Square(float A, float B) {
    return (A * B) / 2.0f;
}

}
