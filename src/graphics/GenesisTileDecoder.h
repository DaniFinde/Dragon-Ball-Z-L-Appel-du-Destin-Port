#pragma once

#include <cstdint>
#include <vector>

struct GenesisTile
{
    uint8_t pixels[64]{};
};

class GenesisTileDecoder
{
public:
    static std::vector<GenesisTile> decode(
        const std::vector<uint8_t>& data
    );
};