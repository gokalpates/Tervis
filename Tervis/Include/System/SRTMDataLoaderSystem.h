#include <Core/gceISystem.h>
#include <Core/gceServices.h>

#include "Common/SRTMData.h"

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
            void DrawSRTMBoundingBoxes();
            void DrawSRTMCameraNavigationPanel();

            gce::LoggerService& m_LoggerService;
            gce::PathService& m_PathService;
            gce::DebugDrawService& m_DebugDrawService;
            gce::CameraService& m_CameraService;

            SRTMData m_SRTMData;
    };
}  // namespace tervis