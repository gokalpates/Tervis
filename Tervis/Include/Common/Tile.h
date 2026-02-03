#pragma once

#include <cstdint>
#include <functional>
#include <string>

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

            std::string GetTileString() const;
            static Tile FromTileString(const std::string& string);

            bool operator==(const Tile& other) const;

        private:
            uint32_t m_Zoom;
            uint32_t m_X;
            uint32_t m_Y;
    };
}  // namespace tervis

namespace std
{
    template <>
    struct hash<tervis::Tile>
    {
            std::size_t operator()(const tervis::Tile& tile) const noexcept
            {
                std::size_t h1 = std::hash<uint32_t>{}(tile.GetZoom());
                std::size_t h2 = std::hash<uint32_t>{}(tile.GetX());
                std::size_t h3 = std::hash<uint32_t>{}(tile.GetY());

                // Combine hashes
                return h1 ^ (h2 << 1) ^ (h3 << 2);
            }
    };
}  // namespace std