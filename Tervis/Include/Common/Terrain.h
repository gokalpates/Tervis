#pragma once

#include <unordered_map>

#include <Core/gceICamera.h>
#include <Core/gceLoggerService.h>
#include <Core/gceWindowService.h>

#include "Common/SRTMData.h"
#include "Common/TerrainChunk.h"

namespace tervis
{
    class Terrain
    {
        public:
            Terrain(gce::LoggerService& loggerService, gce::WindowService& windowService);
            ~Terrain();

            void Initialize(const SRTMData* srtmData);
            void Traverse(gce::ICamera* camera);

            const SRTMData* GetSRTM() const;
            bool TryGenerateChunk(const Tile& tile);
            const std::unordered_map<Tile, TerrainChunk>& GetAllChunks() const;
            const std::vector<Tile>& GetVisibleChunks() const;

        private:
            void TraverseRecursive(gce::ICamera* camera, const Tile& tile, const glm::ivec2& framebufferSize);
            bool IsContainingEachOther(const Tile& tile);
            double ComputeScreenSpaceError(gce::ICamera* camera, const Tile& tile, const glm::ivec2& framebufferSize, uint32_t maxZoomLevel);
            bool IsInRange(gce::ICamera* camera, const Tile& tile, double rangeInMeters);

            gce::LoggerService& m_LoggerService;
            gce::WindowService& m_WindowService;

            const SRTMData* m_SRTMData;
            std::unordered_map<Tile, TerrainChunk> m_Chunks;

            // Debug
            std::vector<Tile> m_VisibleChunks;
    };
}  // namespace tervis