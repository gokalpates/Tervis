#pragma once

#include <Core/gceISystem.h>
#include <Core/gceServices.h>

#include "Service/ClientServices.h"
#include "Common/Tile.h"
#include "Common/FallbackTransform.h"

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
            void Traverse();
            void TraverseRecursive(gce::ICamera* camera,
                                   const Tile& tile,
                                   const glm::ivec2& framebufferSize,
                                   Tile fallbackTile);
            bool IsTileInFrontOfCamera(gce::ICamera* camera, const Tile& tile) const;
            double ComputeSSE(gce::ICamera* camera,
                              const Tile& tile,
                              const glm::ivec2& framebufferSize,
                              const BoundingBox& currentBoundingBox) const;

            void CreateTerrainGridIndexBuffer();
            void CreateTerrainGridTextureCoordinateBuffer();
            void CreateTerrainSampleTexture();
            void CreateTerrainChunkEntity(const Tile& tile,
                                          const Tile& fallbackTile,
                                          const FallbackTransform& fallbackTransform) const;
            glm::dvec3 GetTerrainChunkCenter(const Tile& tile) const;
            void CreateTerrainChunkComponent(entt::registry& registry,
                                             entt::entity entity,
                                             const Tile& tile,
                                             const Tile& fallbackTile,
                                             const FallbackTransform& fallbackTransform,
                                             const glm::dvec3& center) const;
            void ClearTerrainChunkEntities() const;
            FallbackTransform ComputeFallbackTransform(const Tile& tile, const Tile& fallbackTile) const;

            gce::CameraService& m_CameraService;
            gce::DebugDrawService& m_DebugDrawService;
            gce::WindowService& m_WindowService;
            gce::SceneService& m_SceneService;
            gce::ResourceManagerService& m_ResourceManagerService;
            gce::GraphicsService& m_GraphicsService;
            gce::PathService& m_PathService;
            SRTMService& m_SRTMService;
            ChunkCacheService& m_ChunkCacheService;
            TileService& m_TileService;
            uint32_t m_TerrainGridIndexCount;
            const uint32_t m_MinZoomLevel;
            const uint32_t m_MaxZoomLevel;
            const double m_SSEThreshold;
            const uint32_t m_GridSize;
    };
}  // namespace tervis