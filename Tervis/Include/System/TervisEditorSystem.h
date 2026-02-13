#pragma once

#include <Core/gceISystem.h>
#include <Core/gceServices.h>

#include <Service/ClientServices.h>

namespace tervis
{
    class TervisEditorSystem : public gce::ISystem
    {
        public:
            TervisEditorSystem(gce::Services& services, ClientServices& clientServices);
            ~TervisEditorSystem() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            gce::CameraService& m_CameraService;
            SRTMService& m_SRTMService;

            void DrawSRTMCameraNavigationPanel();
    };
}  // namespace tervis