#include "System/TerrainUpdateSystem.h"

namespace tervis
{
    TerrainUpdateSystem::TerrainUpdateSystem(gce::Services& services, ClientServices& clientServices)
        : m_CameraService(services.GetCameraService()),
          m_Terrain(services.GetLoggerService(),
                    services.GetWindowService(),
                    services.GetDebugDrawService(),
                    clientServices.GetSRTMService())
    {
    }

    TerrainUpdateSystem::~TerrainUpdateSystem()
    {
    }

    void TerrainUpdateSystem::Initialize()
    {
    }

    void TerrainUpdateSystem::Update()
    {
        gce::ICamera* camera = m_CameraService.GetActiveCamera();
        m_Terrain.Traverse(camera);
        m_Terrain.Draw();
    }

    void TerrainUpdateSystem::Shutdown()
    {
    }
}  // namespace tervis