#pragma once

#include <cstdint>
#include <vector>

struct GenesisPlaneEntry
{
    uint16_t tileIndex;
    uint8_t palette;
    bool horizontalFlip;
    bool verticalFlip;
    bool priority;
};

class GenesisPlaneDecoder
{
public:
    static std::vector<GenesisPlaneEntry> decode(
        const std::vector<uint8_t>& data
    );
};
