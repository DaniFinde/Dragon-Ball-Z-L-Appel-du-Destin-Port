
#include "GenesisTileDecoder.h"

std::vector<GenesisTile> GenesisTileDecoder::decode(
    const std::vector<uint8_t>& data)
{
    std::vector<GenesisTile> tiles;

    if (data.size() % 32 != 0)
        return tiles;

    const size_t count = data.size() / 32;

    tiles.resize(count);

    for (size_t t = 0; t < count; ++t)
    {
        const size_t base = t * 32;

        for (int y = 0; y < 8; ++y)
        {
            for (int x = 0; x < 8; ++x)
            {
                const int byteOffset =
                    base + y * 2 + x / 8;

                const int bit = 7 - (x % 8);

                uint8_t color = 0;

                for (int plane = 0; plane < 4; ++plane)
                {
                    const uint8_t value =
                        data[base + plane * 8 + y * 2 + x / 8];

                    color |= ((value >> bit) & 1)
                             << plane;
                }

                tiles[t].pixels[y * 8 + x] = color;
            }
        }
    }

    return tiles;
}
