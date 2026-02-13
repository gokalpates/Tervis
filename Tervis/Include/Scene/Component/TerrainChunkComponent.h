#pragma once

#include "Common/Tile.h"

namespace tervis
{
    struct TerrainChunkComponent
    {
            TerrainChunkComponent(const Tile& tile, uint32_t terrainGridIndexCount)
                : m_Tile(tile), m_TileGridIndexCount(terrainGridIndexCount)
            {
            }

            Tile m_Tile;
            uint32_t m_TileGridIndexCount;
    };
}  // namespace tervis