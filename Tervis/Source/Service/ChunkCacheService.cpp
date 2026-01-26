#include "Service/ChunkCacheService.h"

namespace tervis
{
    ChunkCacheService::ChunkCacheService(gce::Services& services, SRTMService& srtmService)
        : m_LoggerService(services.GetLoggerService()), m_SRTMService(srtmService)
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
    }

    void ChunkCacheService::ReserveChunks(size_t size)
    {
        m_Chunks.reserve(size);
    }

    void ChunkCacheService::TryGenerateChunk(const Tile& tile, uint32_t gridSize)
    {
        auto [it, inserted] = m_Chunks.try_emplace(tile);

        if (inserted)
        {
            it->second.Generate(m_SRTMService, tile, gridSize);
            m_LoggerService.Info("Chunk generated at: Z:{} X:{} Y:{}", tile.GetZoom(), tile.GetX(), tile.GetY());
        }
    }
}  // namespace tervis