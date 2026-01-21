#pragma once

#include <Core/gceISystem.h>
#include <Core/gceServices.h>

#include "Common/Tile.h"

namespace tervis
{
    class QuadTreeSystem : public gce::ISystem
    {
        public:
            QuadTreeSystem(gce::Services& services);
            ~QuadTreeSystem() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            gce::CameraService& m_CameraService;
            gce::DebugDrawService& m_DebugDrawService;
            gce::WindowService& m_WindowService;

            std::vector<Tile> m_VisibleTiles;

            void DrawTiles() const;

            void Traverse();
            void TraverseRecursive(gce::ICamera* camera, const Tile& tile, const glm::ivec2& framebufferSize);
            double ComputeSSE(gce::ICamera* camera, const Tile& tile, const glm::ivec2& framebufferSize) const;
    };
}  // namespace tervis