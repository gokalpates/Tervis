#pragma once

namespace tervis
{
    struct WGS84Point2D
    {
            WGS84Point2D() : m_LongitudeInDegrees(0.0), m_LatitudeInDegrees(0.0)
            {
            }

            WGS84Point2D(double longitudeInDegrees, double latitudeInDegrees)
                : m_LongitudeInDegrees(longitudeInDegrees), m_LatitudeInDegrees(latitudeInDegrees)
            {
            }

            double m_LongitudeInDegrees;
            double m_LatitudeInDegrees;
    };
}  // namespace tervis