#pragma once
#include <cstdint>

namespace grandterrain {
struct TerrainSettings {
    double seaLevel = 63.0;
    double continentScale = 0.00024;
    double warpScale = 0.00058;
    double ridgeScale = 0.00115;
    double detailScale = 0.009;
    double oceanDepth = 112.0;
    double mountainAmplitude = 145.0;
    double plateauAmplitude = 48.0;
};
double sampleHeight(std::uint64_t seed, std::int64_t blockX,
                    std::int64_t blockZ, const TerrainSettings& settings = {});
}
