#include "noise.hpp"
#include "terrain.hpp"
#include <cassert>
#include <cmath>
#include <cstdint>

int main() {
    const auto a = grandterrain::sampleHeight(123456789ULL, 100, -250);
    const auto b = grandterrain::sampleHeight(123456789ULL, 100, -250);
    const auto c = grandterrain::sampleHeight(123456789ULL, 101, -250);
    assert(a == b);                 // same seed and coordinates => same result
    assert(std::isfinite(a));
    assert(a >= -64.0 && a <= 319.0);
    assert(std::isfinite(c));
    assert(grandterrain::fbm2D(1, 0.5, 0.5, 0, 2.0, 0.5) == 0.0);
}
