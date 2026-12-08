
#include <SDL3/SDL.h>

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdint>
#include <map>
#include <algorithm>

std::vector<uint8_t> LoadBinary(const std::string& filename)
{
    std::ifstream file(filename, std::ios::binary);

    if (!file)
    {
        std::cerr << "Error al abrir: " << filename << '\n';
        return {};
    }

    return std::vector<uint8_t>(
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>()
    );
}

uint16_t ReadBE16(
    const std::vector<uint8_t>& data,
    size_t offset)
{
    if (offset + 1 >= data.size())
        return 0;

    return (uint16_t(data[offset]) << 8) |
           uint16_t(data[offset + 1]);
}

void AnalyzePlane(
    const std::vector<uint8_t>& plane,
    const std::string& name)
{
    std::map<int, int> tileCounts;
    int paletteCounts[4] = {};
    int priorityCount = 0;

    int firstTile = 9999;
    int lastTile = -1;

    std::cout << "\n====================================\n";
    std::cout << "ANALISIS " << name << '\n';
    std::cout << "====================================\n";

    for (int i = 0; i < 1024; ++i)
    {
        uint16_t entry = ReadBE16(plane, i * 2);

        int tile = entry & 0x07FF;
        int palette = (entry >> 13) & 3;
        int priority = (entry >> 15) & 1;

        if (tile != 0)
        {
            tileCounts[tile]++;
            firstTile = std::min(firstTile, tile);
            lastTile = std::max(lastTile, tile);
        }

        paletteCounts[palette]++;

        if (priority)
            priorityCount++;
    }

    std::cout << "Entradas: 1024\n";
    std::cout << "Tiles diferentes: "
              << tileCounts.size() << '\n';

    std::cout << "Primer tile distinto de cero: "
              << (firstTile == 9999 ? 0 : firstTile) << '\n';

    std::cout << "Ultimo tile: "
              << lastTile << '\n';

    std::cout << "\nPaletas:\n";

    for (int i = 0; i < 4; ++i)
    {
        std::cout << "Paleta " << i << ": "
                  << paletteCounts[i] << '\n';
    }

    std::cout << "Prioridad activada: "
              << priorityCount << '\n';

    std::cout << "\n40 entradas distribuidas:\n";

    for (int i = 0; i < 40; ++i)
    {
        int index = i * 25;
        uint16_t entry = ReadBE16(plane, index * 2);

        std::cout
            << "Posicion " << index
            << " (X=" << index % 32
            << ", Y=" << index / 32 << ")"
            << " | Valor: 0x"
            << std::hex << entry << std::dec
            << " | Tile: " << (entry & 0x07FF)
            << " | Paleta: " << ((entry >> 13) & 3)
            << '\n';
    }

    std::cout << "\nTiles mas utilizados:\n";

    std::vector<std::pair<int, int>> sorted(
        tileCounts.begin(), tileCounts.end());

    std::sort(
        sorted.begin(),
        sorted.end(),
        [](const auto& a, const auto& b)
        {
            return a.second > b.second;
        }
    );

    for (int i = 0; i < std::min(15, (int)sorted.size()); ++i)
    {
        std::cout
            << "Tile " << sorted[i].first
            << ": " << sorted[i].second
            << " veces\n";
    }
}

int main()
{
    auto art = LoadBinary(
        "research/dbzbr-disasm/build/extracted/"
        "sangoku_picture0_art.bin");

    auto planeA = LoadBinary(
        "research/dbzbr-disasm/build/extracted/"
        "sangoku_picture0_plane_a.bin");

    auto planeB = LoadBinary(
        "research/dbzbr-disasm/build/extracted/"
        "sangoku_picture0_plane_b.bin");

    if (art.empty() || planeA.empty() || planeB.empty())
    {
        std::cerr << "Error cargando archivos.\n";
        return 1;
    }

    std::cout << "GOKU - ANALISIS COMPLETO\n\n";

    std::cout << "Art: " << art.size() << " bytes\n";
    std::cout << "Tiles disponibles: " << art.size() / 32 << '\n';

    AnalyzePlane(planeA, "PLANE A");
    AnalyzePlane(planeB, "PLANE B");

    std::cout << "\nAnalisis terminado.\n";

    return 0;
}

