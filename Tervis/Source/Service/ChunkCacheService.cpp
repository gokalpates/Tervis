#include "Service/ChunkCacheService.h"

namespace tervis
{
    ChunkCacheService::ChunkCacheService(gce::Services& services, SRTMService& srtmService)
        : m_LoggerService(services.GetLoggerService()),
          m_StatisticsService(services.GetStatisticsService()),
          m_SRTMService(srtmService),
          m_MaxNonTouchedFrameCount(120u)
    {
    }

    ChunkCacheService::~ChunkCacheService()
    {
    }

    const std::unordered_map<Tile, TerrainChunk>& ChunkCacheService::GetChunks() const
    {
        return m_Chunks;
    }

    void ChunkCacheService::ClearChunks()
    {
        m_Chunks.clear();
        m_ChunkLastTouchs.clear();
    }

    void ChunkCacheService::ReserveChunks(size_t size)
    {
        m_Chunks.reserve(size);
        m_Chunks.reserve(size);
    }

    void ChunkCacheService::EvictCache()
    {
        uint64_t currentFrame = m_StatisticsService.GetFrameCount();

        std::vector<Tile> evictionatees;

        for (const auto& chunkLastTouch : m_ChunkLastTouchs)
        {
            if (currentFrame - chunkLastTouch.second > m_MaxNonTouchedFrameCount)
            {
                evictionatees.emplace_back(chunkLastTouch.first);
            }
        }

        for (const auto& evictionatee : evictionatees)
        {
            m_Chunks.erase(evictionatee);
            m_ChunkLastTouchs.erase(evictionatee);
            m_LoggerService.Info("Chunk evictioned at: Z:{} X:{} Y:{}", evictionatee.GetZoom(), evictionatee.GetX(),
                                 evictionatee.GetY());
        }
    }

    void ChunkCacheService::TryGenerateOrTouchChunk(const Tile& tile, uint32_t gridSize)
    {
        auto [it, inserted] = m_Chunks.try_emplace(tile);

        if (inserted)
        {
            it->second.Generate(m_SRTMService, tile, gridSize);
            m_LoggerService.Info("Chunk generated at: Z:{} X:{} Y:{}", tile.GetZoom(), tile.GetX(), tile.GetY());
        }

        m_ChunkLastTouchs[tile] = m_StatisticsService.GetFrameCount();
    }
}  // namespace tervis