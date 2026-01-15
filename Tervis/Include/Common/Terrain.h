#pragma once

#include <vector>

#include "Common/SRTMData.h"
#include "Common/TerrainChunk.h"

namespace tervis
{
    class Terrain
    {
        public:
            Terrain();
            ~Terrain();

            void Initialize(const SRTMData* srtmData);
            const SRTMData* GetSRTM() const;
            void GenerateChunk(const Tile& tile);
            const std::vector<TerrainChunk>& GetAllChunks() const;

        private:
            const SRTMData* m_SRTMData;
            std::vector<TerrainChunk> m_Chunks;
    };
}  // namespace tervis