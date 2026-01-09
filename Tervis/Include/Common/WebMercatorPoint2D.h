#pragma once

namespace tervis
{
    struct WebMercatorPoint2D
    {
            WebMercatorPoint2D() : m_XInMeters(0.0), m_YInMeters(0.0)
            {
            }

            WebMercatorPoint2D(double xInMeters, double yInMeters) : m_XInMeters(xInMeters), m_YInMeters(yInMeters)
            {
            }

            double m_XInMeters;
            double m_YInMeters;
    };
}  // namespace tervis