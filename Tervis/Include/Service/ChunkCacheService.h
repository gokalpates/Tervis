#pragma once

#include <vector>
#include <unordered_map>

#include <Core/gceServices.h>

#include "Service/SRTMService.h"
#include "Common/Tile.h"
#include "Common/TerrainChunk.h"

namespace tervis
{
    class ChunkCacheService
    {
        public:
            ChunkCacheService(gce::Services& services, SRTMService& srtmService);
            ~ChunkCacheService();

            const std::unordered_map<Tile, TerrainChunk>& GetChunks() const;
            void ClearChunks();
            void ReserveChunks(size_t size);
            void EvictCache();

            void TryGenerateOrTouchChunk(const Tile& tile, uint32_t gridSize);

        private:
            gce::LoggerService& m_LoggerService;
            gce::StatisticsService& m_StatisticsService;
            SRTMService& m_SRTMService;

            std::unordered_map<Tile, TerrainChunk> m_Chunks;
            std::unordered_map<Tile, uint64_t> m_ChunkLastTouchs;

            const uint64_t m_MaxNonTouchedFrameCount;
    };
}  // namespace tervis