#pragma once

#include "Common/Tile.h"
#include "Common/FallbackTransform.h"

namespace tervis
{
    struct TerrainChunkComponent
    {
            TerrainChunkComponent(const Tile& tile,
                                  uint32_t terrainGridIndexCount,
                                  bool hasTileTexture,
                                  const Tile& fallbackTile,
                                  const FallbackTransform& fallbackTransform)
                : m_Tile(tile),
                  m_TileGridIndexCount(terrainGridIndexCount),
                  m_HasTileTexture(hasTileTexture),
                  m_FallbackTile(fallbackTile),
                  m_FallbackTransform(fallbackTransform)
            {
            }

            Tile m_Tile;
            uint32_t m_TileGridIndexCount;
            bool m_HasTileTexture;
            Tile m_FallbackTile;
            FallbackTransform m_FallbackTransform;
    };
}  // namespace tervis