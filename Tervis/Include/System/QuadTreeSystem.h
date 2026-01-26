#pragma once

#include <Core/gceISystem.h>
#include <Core/gceServices.h>

#include "Service/ClientServices.h"
#include "Common/Tile.h"

namespace tervis
{
    class QuadTreeSystem : public gce::ISystem
    {
        public:
            QuadTreeSystem(gce::Services& services, ClientServices& clientServices);
            ~QuadTreeSystem() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            void Draw() const;

            void Traverse();
            void TraverseRecursive(gce::ICamera* camera,
                                   const Tile& tile,
                                   const glm::ivec2& framebufferSize,
                                   const BoundingBox& parentBoundingBox);
            bool IsTileInFrontOfCamera(gce::ICamera* camera, const Tile& tile) const;
            double ComputeSSE(gce::ICamera* camera,
                              const Tile& tile,
                              const glm::ivec2& framebufferSize,
                              const BoundingBox& parentBoundingBox,
                              const BoundingBox& currentBoundingBox) const;

            gce::CameraService& m_CameraService;
            gce::DebugDrawService& m_DebugDrawService;
            gce::WindowService& m_WindowService;
            SRTMService& m_SRTMService;
            ChunkCacheService& m_ChunkCacheService;

            std::vector<Tile> m_VisibleTiles;
            const uint32_t m_MaxZoomLevel;
            const double m_SSEThreshold;
            const uint32_t m_GridSize;
    };
}  // namespace tervis