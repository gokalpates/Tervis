#pragma once

#include "Common/WGS84Point2D.h"

namespace tervis
{
    struct WGS84BoundingBox2D
    {
            WGS84Point2D m_TopLeftCorner;
            WGS84Point2D m_BottomRightCorner;

            bool Contains(const WGS84Point2D& point) const
            {
                constexpr double kEpsilon = 1e-9;  // ~0.1 mm world-scale

                const double minLon = m_TopLeftCorner.m_LongitudeInDegrees;
                const double maxLon = m_BottomRightCorner.m_LongitudeInDegrees;

                const double maxLat = m_TopLeftCorner.m_LatitudeInDegrees;
                const double minLat = m_BottomRightCorner.m_LatitudeInDegrees;

                return point.m_LongitudeInDegrees >= minLon - kEpsilon && point.m_LongitudeInDegrees <= maxLon + kEpsilon &&
                       point.m_LatitudeInDegrees <= maxLat + kEpsilon && point.m_LatitudeInDegrees >= minLat - kEpsilon;
            }
    };
}  // namespace tervis