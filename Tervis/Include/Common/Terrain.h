#pragma once

#include <unordered_map>

#include <Core/gceICamera.h>
#include <Core/gceLoggerService.h>
#include <Core/gceWindowService.h>

#include "Service/ClientServices.h"
#include "Common/TerrainChunk.h"

namespace tervis
{
    class Terrain
    {
        public:
            Terrain(gce::LoggerService& loggerService,
                    gce::WindowService& windowService,
                    gce::DebugDrawService& debugDrawService,
                    SRTMService& srtmService);
            ~Terrain();

            void Traverse(gce::ICamera* camera);

            bool GenerateChunk(const Tile& tile);
            const std::unordered_map<Tile, TerrainChunk>& GetAllChunks() const;
            const std::vector<Tile>& GetVisibleChunks() const;
            void Draw() const;

        private:
            void TraverseRecursive(gce::ICamera* camera, const Tile& tile, const glm::ivec2& framebufferSize);
            double ComputeScreenSpaceError(gce::ICamera* camera,
                                           const Tile& tile,
                                           const glm::ivec2& framebufferSize,
                                           uint32_t maxZoomLevel);
            bool ContainingEachOther(gce::ICamera* camera, const Tile& tile, const glm::ivec2& framebufferSize);

            gce::LoggerService& m_LoggerService;
            gce::WindowService& m_WindowService;
            gce::DebugDrawService& m_DebugDrawService;
            SRTMService& m_SRTMService;

            std::unordered_map<Tile, TerrainChunk> m_Chunks;

            // Debug
            std::vector<Tile> m_VisibleChunks;
    };
}  // namespace tervis