#pragma once

#include "Common/TerrainChunkCreateSettings.h"
#include "Common/SRTMData.h"

namespace tervis
{
    class TerrainChunk
    {
        public:
            TerrainChunk();
            ~TerrainChunk();

            bool GenerateChunk(const TerrainChunkCreateSettings& settings, const SRTMData& srtmData);

        private:
            bool IsValidChunkRequest(const TerrainChunkCreateSettings& settings, const SRTMData& srtmData) const;

            TerrainChunkCreateSettings m_Settings;
    };
}  // namespace tervis