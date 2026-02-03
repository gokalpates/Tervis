#pragma once

#include "Common/Tile.h"

namespace tervis
{
    struct TerrainChunkComponent
    {
            TerrainChunkComponent(const Tile& tile) : m_Tile(tile)
            {
            }

            Tile m_Tile;
    };
}  // namespace tervis