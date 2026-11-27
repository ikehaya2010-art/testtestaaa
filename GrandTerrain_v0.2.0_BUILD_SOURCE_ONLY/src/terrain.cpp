#include "terrain.hpp"
#include "noise.hpp"
#include <algorithm>
#include <cmath>

namespace grandterrain {
namespace {
double smoothstep(double low, double high, double value) {
    const double t = std::clamp((value - low) / (high - low), 0.0, 1.0);
    return t * t * (3.0 - 2.0 * t);
}
}

double sampleHeight(std::uint64_t seed, std::int64_t blockX,
                    std::int64_t blockZ, const TerrainSettings& s) {
    const double x = static_cast<double>(blockX);
    const double z = static_cast<double>(blockZ);

    // Broad coordinate warping bends continents and mountain chains so they do
    // not form a regular checkerboard of rounded noise hills.
    const double warpX = fbm2D(seed ^ 0x4752414E44574152ULL,
        x * s.warpScale, z * s.warpScale, 3, 2.0, 0.52);
    const double warpZ = fbm2D(seed ^ 0x5445525241494E57ULL,
        (x + 1731.0) * s.warpScale, (z - 947.0) * s.warpScale,
        3, 2.0, 0.52);
    const double warpedX = x + warpX * 620.0;
    const double warpedZ = z + warpZ * 620.0;

    const double continentalness = fbm2D(seed ^ 0x434F4E54494E454EULL,
        warpedX * s.continentScale, warpedZ * s.continentScale, 5, 2.0, 0.53);
    const double land = smoothstep(-0.12, 0.18, continentalness);
    const double shelf = smoothstep(-0.62, -0.08, continentalness);

    // Deep basins sit far below sea level; the shelf rises toward the coast.
    const double oceanFloor = s.seaLevel - 10.0 - s.oceanDepth * (1.0 - shelf);

    const double upland = smoothstep(-0.08, 0.66, continentalness);
    const double broadElevation = 9.0 + 54.0 * upland
        + 34.0 * std::max(0.0, continentalness);

    // A second warped field creates long, broken mountain belts. A separate
    // mask leaves wide valleys and lowlands between the belts.
    const double ridgeNoise = fbm2D(seed ^ 0x524944474542454CULL,
        (warpedX + warpZ * 210.0) * s.ridgeScale,
        (warpedZ - warpX * 210.0) * s.ridgeScale, 4, 2.05, 0.5);
    const double ridgeShape = std::pow(std::max(0.0, 1.0 - std::abs(ridgeNoise)), 2.7);
    const double beltField = fbm2D(seed ^ 0x4D4F554E5441494EULL,
        warpedX * (s.continentScale * 2.8),
        warpedZ * (s.continentScale * 2.8), 3, 2.0, 0.5);
    const double mountainBelts = smoothstep(-0.04, 0.52, beltField);
    const double mountains = ridgeShape * mountainBelts * s.mountainAmplitude;

    const double plateauField = fbm2D(seed ^ 0x504C415445415553ULL,
        warpedX * (s.continentScale * 1.7),
        warpedZ * (s.continentScale * 1.7), 4, 2.0, 0.52);
    const double plateauMask = smoothstep(0.20, 0.66, plateauField) * upland;
    const double plateau = plateauMask * s.plateauAmplitude;

    const double detail = fbm2D(seed ^ 0x44455441494C4649ULL,
        x * s.detailScale, z * s.detailScale, 3, 2.1, 0.48) * 8.0;
    const double landSurface = s.seaLevel + broadElevation
        + mountains + plateau + detail;

    return std::clamp(oceanFloor * (1.0 - land) + landSurface * land,
                      -64.0, 319.0);
}
}
