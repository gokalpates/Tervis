#pragma once

#include <unordered_map>

#include "Common/Tile.h"

namespace tervis
{
    class TileService
    {
        public:
            TileService();
            ~TileService();

            void TryGetOrLoadTile(const Tile& tile);

        private:
            std::unordered_map<Tile, std::string> m_Tiles;
    };
}  // namespace tervis