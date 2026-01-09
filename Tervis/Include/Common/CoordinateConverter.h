#pragma once

#include <cmath>

#include "Common/WebMercatorPoint2D.h"
#include "Common/WebMercatorPoint3D.h"
#include "Common/WGS84Point2D.h"
#include "Common/WGS84Point3D.h"

namespace tervis
{
    namespace coordinateConverter
    {
        constexpr double EARTH_RADIUS = 6378137.0;
        constexpr double PI = 3.14159265358979323846;
        constexpr double LATITUDE_LIMIT = 85.05112878;

        inline WebMercatorPoint2D ToWebMercator(const WGS84Point2D& wgs84)
        {
            double longitudeInDegrees = wgs84.m_LongitudeInDegrees;
            double latitudeInDegrees = wgs84.m_LatitudeInDegrees;

            if (latitudeInDegrees > LATITUDE_LIMIT)
                latitudeInDegrees = LATITUDE_LIMIT;

            if (latitudeInDegrees < -LATITUDE_LIMIT)
                latitudeInDegrees = -LATITUDE_LIMIT;

            double xInMeters = longitudeInDegrees * EARTH_RADIUS * PI / 180.0;
            double latitudeInRadians = latitudeInDegrees * PI / 180.0;
            double yInMeters = EARTH_RADIUS * std::log(std::tan(PI / 4.0 + latitudeInRadians / 2.0));

            return WebMercatorPoint2D(xInMeters, yInMeters);
        }

        inline WebMercatorPoint3D ToWebMercator(const WGS84Point3D& wgs84)
        {
            double xInMeters = wgs84.m_LongitudeInDegrees * EARTH_RADIUS * PI / 180.0;
            double latitudeInRadians = wgs84.m_LatitudeInDegrees * PI / 180.0;
            double yInMeters = EARTH_RADIUS * std::log(std::tan(PI / 4.0 + latitudeInRadians / 2.0));

            return WebMercatorPoint3D(xInMeters, yInMeters, wgs84.m_HeightInMeters);
        }

        inline WGS84Point2D ToWGS84(const WebMercatorPoint2D& webMercator)
        {
            double longitudeInDegrees = (webMercator.m_XInMeters / EARTH_RADIUS) * 180.0 / PI;
            double latitudeInDegrees =
                (2.0 * std::atan(std::exp(webMercator.m_YInMeters / EARTH_RADIUS)) - PI / 2.0) * 180.0 / PI;

            return WGS84Point2D(longitudeInDegrees, latitudeInDegrees);
        }

        inline WGS84Point3D ToWGS84(const WebMercatorPoint3D& webMercator)
        {
            double longitudeInDegrees = (webMercator.m_XInMeters / EARTH_RADIUS) * 180.0 / PI;
            double latitudeInDegrees =
                (2.0 * std::atan(std::exp(webMercator.m_YInMeters / EARTH_RADIUS)) - PI / 2.0) * 180.0 / PI;

            return WGS84Point3D(longitudeInDegrees, latitudeInDegrees, webMercator.m_HeightInMeters);
        }
    }  // namespace coordinateConverter
}  // namespace tervis