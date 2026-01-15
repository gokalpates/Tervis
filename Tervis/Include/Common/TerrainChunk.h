#pragma once

#include "Common/Tile.h"
#include "Common/TerrainChunkCreateSettings.h"
#include "Common/TerrainChunkProcessSettings.h"
#include "Common/SRTMData.h"
#include "Common/BoundingBox.h"

namespace tervis
{
    class TerrainChunk
    {
        public:
            TerrainChunk();
            ~TerrainChunk();

            bool Generate(const TerrainChunkCreateSettings& createSettings,
                          const TerrainChunkProcessSettings& processSettings,
                          const SRTMData* srtmData);
            const std::vector<glm::dvec3>& GetMesh() const;
            const Tile& GetTile() const;
            const BoundingBox& GetBoundingBox() const;

        private:
            void ProcessSample(const TerrainChunkProcessSettings& processSettings, WGS84Point3D& sample);

            Tile m_Tile;
            BoundingBox m_BoundingBox;
            std::vector<glm::dvec3> m_TerrainChunkVertices;
    };
}  // namespace tervis