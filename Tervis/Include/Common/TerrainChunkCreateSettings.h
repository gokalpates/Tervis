#pragma once

#include <glm/glm.hpp>

#include "Common/WGS84Point2D.h"

namespace tervis
{
    struct TerrainChunkCreateSettings
    {
            TerrainChunkCreateSettings()
                : m_SampleSize(0u)
            {
            }

            WGS84Point2D m_TopLeftCorner;
            WGS84Point2D m_BottomRightCorner;
            glm::uvec2 m_SampleSize;
    };
}  // namespace tervis