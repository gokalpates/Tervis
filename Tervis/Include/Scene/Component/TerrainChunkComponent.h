#pragma once

#include "Common/Tile.h"

namespace tervis
{
    struct TerrainChunkComponent
    {
            TerrainChunkComponent(const Tile& tile, uint32_t terrainGridIndexCount, bool hasTileTexture)
                : m_Tile(tile), m_TileGridIndexCount(terrainGridIndexCount), m_HasTileTexture(hasTileTexture)
            {
            }

            Tile m_Tile;
            uint32_t m_TileGridIndexCount;
            bool m_HasTileTexture;
    };
}  // namespace tervis