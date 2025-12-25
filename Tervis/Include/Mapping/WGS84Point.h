namespace tervis
{
    struct WGS84Point
    {
            WGS84Point() : m_Latitude(0.0), m_Longitude(0.0), m_HeightInMeters(0.0)
            {
            }

            WGS84Point(double latitude, double longitude) : m_Latitude(latitude), m_Longitude(longitude), m_HeightInMeters(0.0)
            {
            }

            WGS84Point(double latitude, double longitude, double heightInMeters)
                : m_Latitude(latitude), m_Longitude(longitude), m_HeightInMeters(heightInMeters)
            {
            }

            double m_Latitude;
            double m_Longitude;
            double m_HeightInMeters;
    }
}  // namespace tervis