
#include "GenesisPlaneDecoder.h"

std::vector<GenesisPlaneEntry> GenesisPlaneDecoder::decode(
    const std::vector<uint8_t>& data)
{
    std::vector<GenesisPlaneEntry> entries;

    if (data.size() % 2 != 0)
        return entries;

    entries.reserve(data.size() / 2);

    for (size_t i = 0; i < data.size(); i += 2)
    {
        uint16_t value =
            (static_cast<uint16_t>(data[i]) << 8) |
            data[i + 1];

        GenesisPlaneEntry entry{};

        entry.priority =
            (value & 0x8000) != 0;

        entry.palette =
            (value >> 13) & 0x03;

        entry.verticalFlip =
            (value & 0x1000) != 0;

        entry.horizontalFlip =
            (value & 0x0800) != 0;

        entry.tileIndex =
            value & 0x07FF;

        entries.push_back(entry);
    }

    return entries;
}
