#pragma once

#include <unordered_map>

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
            void TryGenerateChunk(const Tile& tile);
            const std::unordered_map<Tile, TerrainChunk>& GetAllChunks() const;

        private:
            const SRTMData* m_SRTMData;
            std::unordered_map<Tile, TerrainChunk> m_Chunks;
    };
}  // namespace tervis