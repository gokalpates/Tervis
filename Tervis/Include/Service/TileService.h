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

            bool HasTile(const Tile& tile) const;
            bool TryLoadTile(const Tile& tile);

        private:
            gce::PathService& m_PathService;
            gce::ResourceManagerService& m_ResourceManagerService;
            gce::GraphicsService& m_GraphicsService;

            bool IsExistOnDisk(const Tile& tile) const;
            bool LoadTile(const Tile& tile);

            std::unordered_set<Tile> m_Tiles;
            VkSampler m_Sampler;
    };
}  // namespace tervis