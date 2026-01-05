#pragma once

namespace tervis
{
    struct WGS84Point2D
    {
            WGS84Point2D() : m_LatitudeInDegrees(0.0), m_LongitudeInDegrees(0.0)
            {
            }

            WGS84Point2D(double latitudeInDegrees, double longitudeInDegrees)
                : m_LatitudeInDegrees(latitudeInDegrees), m_LongitudeInDegrees(longitudeInDegrees)
            {
            }

            double m_LatitudeInDegrees;
            double m_LongitudeInDegrees;
    };
}  // namespace tervis