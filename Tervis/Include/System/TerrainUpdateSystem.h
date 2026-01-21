#pragma once

#include <Core/gceISystem.h>
#include <Core/gceServices.h>

#include "Service/ClientServices.h"
#include "Common/Terrain.h"

namespace tervis
{
    class TerrainUpdateSystem : public gce::ISystem
    {
        public:
            TerrainUpdateSystem(gce::Services& services, ClientServices& clientServices);
            ~TerrainUpdateSystem();

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            gce::CameraService& m_CameraService;

            Terrain m_Terrain;
    };
}  // namespace tervis