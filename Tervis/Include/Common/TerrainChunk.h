#pragma once

#include "Common/TerrainChunkCreateSettings.h"
#include "Common/SRTMData.h"

namespace tervis
{
    class TerrainChunk
    {
        public:
            struct BoundingBox
            {
                    BoundingBox() : m_Minimum(0.0), m_Maximum(0.0)
                    {
                    }

                    glm::dvec3 m_Minimum;
                    glm::dvec3 m_Maximum;
            };

            TerrainChunk();
            ~TerrainChunk();

            bool GenerateChunk(const TerrainChunkCreateSettings& settings, const SRTMData& srtmData);
            const std::vector<glm::dvec3>& GetChunkMesh() const;
            BoundingBox GetBoundingBox() const;

        private:
            bool IsValidChunkRequest(const TerrainChunkCreateSettings& settings, const SRTMData& srtmData) const;
            void CalculateBoundingBox();
            bool GenerateChunkMesh(const SRTMData& srtmData);

            TerrainChunkCreateSettings m_Settings;
            std::vector<glm::dvec3> m_TerrainChunkVertices;
            BoundingBox m_BoundingBox;
    };
}  // namespace tervis