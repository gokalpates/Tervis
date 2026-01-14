#pragma once

#include "Common/TerrainChunkCreateSettings.h"
#include "Common/TerrainChunkProcessSettings.h"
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

            bool GenerateChunk(const TerrainChunkCreateSettings& createSettings,
                               const TerrainChunkProcessSettings& processSettings,
                               const SRTMData* srtmData);
            const std::vector<glm::dvec3>& GetChunkMesh() const;
            const BoundingBox& GetBoundingBox() const;

        private:
            bool IsValidChunkRequest(const TerrainChunkCreateSettings& createSettings,
                                     const TerrainChunkProcessSettings& processSettings,
                                     const SRTMData* srtmData) const;
            void CalculateBoundingBox();
            bool GenerateChunkMesh(const SRTMData* srtmData);
            void ProcessSample(WGS84Point3D& sample);

            TerrainChunkCreateSettings m_CreateSettings;
            TerrainChunkProcessSettings m_ProcessSettings;
            std::vector<glm::dvec3> m_TerrainChunkVertices;
            BoundingBox m_BoundingBox;
    };
}  // namespace tervis