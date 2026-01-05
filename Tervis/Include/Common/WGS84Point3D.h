namespace tervis
{
    struct WGS84Point3D
    {
            WGS84Point3D() : m_LatitudeInDegrees(0.0), m_LongitudeInDegrees(0.0), m_HeightInMeters(0.0)
            {
            }

            WGS84Point3D(double latitudeInDegrees, double longitudeInDegrees)
                : m_LatitudeInDegrees(latitudeInDegrees), m_LongitudeInDegrees(longitudeInDegrees), m_HeightInMeters(0.0)
            {
            }

            WGS84Point3D(double latitudeInDegrees, double longitudeInDegrees, double heightInMeters)
                : m_LatitudeInDegrees(latitudeInDegrees),
                  m_LongitudeInDegrees(longitudeInDegrees),
                  m_HeightInMeters(heightInMeters)
            {
            }

            double m_LatitudeInDegrees;
            double m_LongitudeInDegrees;
            double m_HeightInMeters;
    };
}  // namespace tervis