#pragma once

#include <glm/glm.hpp>

#include "Common/Tile.h"

namespace tervis
{
    struct TerrainChunkCreateSettings
    {
            TerrainChunkCreateSettings() : m_GridSize(0u)
            {
            }

            Tile m_Tile;
            uint32_t m_GridSize;
    };
}  // namespace tervis