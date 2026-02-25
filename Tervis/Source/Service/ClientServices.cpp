#include "Service/ClientServices.h"

namespace tervis
{
    ClientServices::ClientServices(gce::Services& services)
        : m_SRTMDataService(services), m_ChunkCacheService(services, m_SRTMDataService), m_TileService(services)
    {
    }

    ClientServices::~ClientServices()
    {
    }

    void ClientServices::Initialize()
    {
        m_TileService.Initialize();
    }

    void ClientServices::Shutdown()
    {
        m_TileService.Shutdown();
    }

    SRTMService& ClientServices::GetSRTMService()
    {
        return m_SRTMDataService;
    }

    ChunkCacheService& ClientServices::GetChunkCacheService()
    {
        return m_ChunkCacheService;
    }

    TileService& ClientServices::GetTileService()
    {
        return m_TileService;
    }
}  // namespace tervis