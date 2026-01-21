#pragma once

#include "Service/SRTMService.h"
#include "Common/TerrainChunkCreateSettings.h"
#include "Common/BoundingBox.h"

namespace tervis
{
    class TerrainChunk
    {
        public:
            TerrainChunk();
            ~TerrainChunk();

            void Generate(const SRTMService& srtmService, const TerrainChunkCreateSettings& createSettings);
            const std::vector<glm::dvec3>& GetMesh() const;
            const BoundingBox& GetBoundingBox() const;
            void Draw(gce::DebugDrawService& debugDrawService) const;

        private:
            BoundingBox m_BoundingBox;
            std::vector<glm::dvec3> m_TerrainChunkVertices;
    };
}  // namespace tervis