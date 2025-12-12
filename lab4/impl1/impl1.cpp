#include <cmath>

extern "C" {

float E(int x) {
    return pow(1.0f + 1.0f / x, x);
}

float Square(float A, float B) {
    return A * B;
}

}
