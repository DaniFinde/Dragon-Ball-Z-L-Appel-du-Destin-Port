
#include "GenesisResource.h"

#include <fstream>
#include <iterator>
#include <stdexcept>

std::vector<uint8_t> GenesisResource::load(
    const std::string& path)
{
    std::ifstream file(path, std::ios::binary);

    if (!file)
    {
        throw std::runtime_error(
            "No se pudo abrir el archivo: " + path
        );
    }

    return std::vector<uint8_t>(
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>()
    );
}

