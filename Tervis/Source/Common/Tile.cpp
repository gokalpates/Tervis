#include "Common/Tile.h"

#include <sstream>

namespace tervis
{
    Tile::Tile() : m_Zoom(0u), m_X(0u), m_Y(0u)
    {
    }

    Tile::Tile(uint32_t zoom, uint32_t x, uint32_t y) : m_Zoom(zoom), m_X(x), m_Y(y)
    {
    }

    uint32_t Tile::GetZoom() const
    {
        return m_Zoom;
    }

    uint32_t Tile::GetX() const
    {
        return m_X;
    }

    uint32_t Tile::GetY() const
    {
        return m_Y;
    }

    std::string Tile::GetTileString() const
    {
        return std::to_string(m_Zoom) + "-" + std::to_string(m_X) + "-" + std::to_string(m_Y);
    }

    Tile Tile::FromTileString(const std::string& string)
    {
        uint32_t zoom = 0u, x = 0u, y = 0u;
        char firstDash = '0', secondDash = '0';

        std::stringstream stringStream(string);
        stringStream >> zoom >> firstDash >> x >> secondDash >> y;

        return Tile(zoom, x, y);
    }

    bool Tile::operator==(const Tile& other) const
    {
        return m_Zoom == other.m_Zoom && m_X == other.m_X && m_Y == other.m_Y;
    }
}  // namespace tervis