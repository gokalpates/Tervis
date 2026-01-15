#include <Core/gceISystem.h>
#include <Core/gceServices.h>

#include "Common/SRTMData.h"
#include "Common/Terrain.h"

namespace tervis
{
    class SRTMDataLoaderSystem : public gce::ISystem
    {
        public:
            SRTMDataLoaderSystem(gce::Services& services);
            ~SRTMDataLoaderSystem() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            void LoadSRTMData();
            void CreateTerrainChunks();
            void DrawTerrain();
            void DrawCameraCheatPanel();

            gce::LoggerService& m_LoggerService;
            gce::PathService& m_PathService;
            gce::ResourceManagerService& m_ResourceManagerService;
            gce::GraphicsService& m_GraphicsService;
            gce::DebugDrawService& m_DebugDrawService;
            gce::CameraService& m_CameraService;
            gce::SimulationStateService& m_SimulationStateService;

            SRTMData m_SRTMData;
            Terrain m_Terrain;
    };
}  // namespace tervis