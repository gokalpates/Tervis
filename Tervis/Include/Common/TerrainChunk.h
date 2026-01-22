#pragma once

#include "Service/SRTMService.h"
#include "Common/BoundingBox.h"
#include "Common/Tile.h"

namespace tervis
{
    class TerrainChunk
    {
        public:
            TerrainChunk();
            ~TerrainChunk();

            void Generate(const SRTMService& srtmService, const Tile& tile, uint32_t gridSize);
            const std::vector<glm::dvec3>& GetMesh() const;
            const BoundingBox& GetBoundingBox() const;
            void Draw(gce::DebugDrawService& debugDrawService) const;

        private:
            BoundingBox m_BoundingBox;
            std::vector<glm::dvec3> m_TerrainChunkVertices;
    };
}  // namespace tervis