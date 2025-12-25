namespace tervis
{
    struct WGS84Point
    {
            WGS84Point() : m_LatitudeInDegrees(0.0), m_LongitudeInDegrees(0.0), m_HeightInMeters(0.0)
            {
            }

            WGS84Point(double latitude, double longitude)
                : m_LatitudeInDegrees(latitude), m_LongitudeInDegrees(longitude), m_HeightInMeters(0.0)
            {
            }

            WGS84Point(double latitude, double longitude, double heightInMeters)
                : m_LatitudeInDegrees(latitude), m_LongitudeInDegrees(longitude), m_HeightInMeters(heightInMeters)
            {
            }

            double m_LatitudeInDegrees;
            double m_LongitudeInDegrees;
            double m_HeightInMeters;
    }
}  // namespace tervis