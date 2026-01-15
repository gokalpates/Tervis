#pragma once

#include <cstdint>

namespace tervis
{
    class Tile
    {
        public:
            Tile();
            Tile(uint32_t zoom, uint32_t x, uint32_t y);

            uint32_t GetZoom() const;
            uint32_t GetX() const;
            uint32_t GetY() const;

        private:
            uint32_t m_Zoom;
            uint32_t m_X;
            uint32_t m_Y;
    };
}  // namespace tervis