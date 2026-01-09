#pragma once

namespace tervis
{
    struct WebMercatorPoint3D
    {
            WebMercatorPoint3D() : m_XInMeters(0.0), m_YInMeters(0.0), m_HeightInMeters(0.0)
            {
            }

            WebMercatorPoint3D(double xInMeters, double yInMeters)
                : m_XInMeters(xInMeters), m_YInMeters(yInMeters), m_HeightInMeters(0.0)
            {
            }

            WebMercatorPoint3D(double xInMeters, double yInMeters, double heightInMeters)
                : m_XInMeters(xInMeters), m_YInMeters(yInMeters), m_HeightInMeters(heightInMeters)
            {
            }

            double m_XInMeters;
            double m_YInMeters;
            double m_HeightInMeters;
    };
}  // namespace tervis