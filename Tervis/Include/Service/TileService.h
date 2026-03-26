#pragma once

#include <unordered_set>

#include <Core/gceServices.h>

#include "Common/Tile.h"

namespace tervis
{
    class TileService
    {
        public:
            TileService(gce::Services& services);
            ~TileService();

            void Initialize();
            void Shutdown();

            bool IsTileExist(const Tile& tile) const;
            bool IsTileExistInGPU(const Tile& tile) const;
            bool IsTileExistOnDisk(const Tile& tile) const;
            bool TryLoadTile(const Tile& tile);

        private:
            gce::PathService& m_PathService;
            gce::ResourceManagerService& m_ResourceManagerService;
            gce::GraphicsService& m_GraphicsService;
            gce::LoggerService& m_LoggerService;

            void CacheTileDirectory();
            Tile ParseTile(std::string_view fileName);
            bool LoadTile(const Tile& tile);

            std::unordered_set<Tile> m_DiskCache;
            std::unordered_set<Tile> m_GpuCache;
            VkSampler m_Sampler;
    };
}  // namespace tervis