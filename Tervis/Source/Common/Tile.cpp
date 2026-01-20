#include "Common/Tile.h"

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

    bool Tile::operator==(const Tile& other) const
    {
        return m_Zoom == other.m_Zoom && m_X == other.m_X && m_Y == other.m_Y;
    }
}  // namespace tervis