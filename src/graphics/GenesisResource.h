#pragma once

#include <cstdint>
#include <string>
#include <vector>

class GenesisResource
{
public:
    static std::vector<uint8_t> load(
        const std::string& path
    );
};