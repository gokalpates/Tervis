#pragma once

#include "Service/SRTMService.h"
#include "Common/BoundingBox.h"
#include "Common/Tile.h"

namespace tervis
{
    class TerrainChunkView
    {
        public:
            BoundingBox Generate(const SRTMService& srtmService, const Tile& tile, uint32_t gridSize) const;
    };
}  // namespace tervis