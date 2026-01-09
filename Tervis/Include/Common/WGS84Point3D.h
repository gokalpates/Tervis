#pragma once

namespace tervis
{
    struct WGS84Point3D
    {
            WGS84Point3D() : m_LongitudeInDegrees(0.0), m_LatitudeInDegrees(0.0), m_HeightInMeters(0.0)
            {
            }

            WGS84Point3D(double longitudeInDegrees, double latitudeInDegrees)
                : m_LongitudeInDegrees(longitudeInDegrees), m_LatitudeInDegrees(latitudeInDegrees), m_HeightInMeters(0.0)
            {
            }

            WGS84Point3D(double longitudeInDegrees, double latitudeInDegrees, double heightInMeters)
                : m_LongitudeInDegrees(longitudeInDegrees),
                  m_LatitudeInDegrees(latitudeInDegrees),
                  m_HeightInMeters(heightInMeters)
            {
            }

            double m_LongitudeInDegrees;
            double m_LatitudeInDegrees;
            double m_HeightInMeters;
    };
}  // namespace tervis