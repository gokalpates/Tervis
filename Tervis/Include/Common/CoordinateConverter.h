#pragma once

#include <cmath>

#include <glm/glm.hpp>

#include "Common/WebMercatorPoint2D.h"
#include "Common/WebMercatorPoint3D.h"
#include "Common/WGS84Point2D.h"
#include "Common/WGS84Point3D.h"

namespace tervis
{
    namespace coordinateConverter
    {
        constexpr double EarthRadius = 6378137.0;
        constexpr double Pi = 3.14159265358979323846;
        constexpr double LatitudeLimit = 85.05112878;

        inline WebMercatorPoint2D ToWebMercator(const WGS84Point2D& wgs84)
        {
            double longitudeInDegrees = wgs84.m_LongitudeInDegrees;
            double latitudeInDegrees = wgs84.m_LatitudeInDegrees;

            if (latitudeInDegrees > LatitudeLimit)
                latitudeInDegrees = LatitudeLimit;

            if (latitudeInDegrees < -LatitudeLimit)
                latitudeInDegrees = -LatitudeLimit;

            double xInMeters = longitudeInDegrees * EarthRadius * Pi / 180.0;
            double latitudeInRadians = latitudeInDegrees * Pi / 180.0;
            double yInMeters = EarthRadius * std::log(std::tan(Pi / 4.0 + latitudeInRadians / 2.0));

            return WebMercatorPoint2D(xInMeters, yInMeters);
        }

        inline WebMercatorPoint3D ToWebMercator(const WGS84Point3D& wgs84)
        {
            double xInMeters = wgs84.m_LongitudeInDegrees * EarthRadius * Pi / 180.0;
            double latitudeInRadians = wgs84.m_LatitudeInDegrees * Pi / 180.0;
            double yInMeters = EarthRadius * std::log(std::tan(Pi / 4.0 + latitudeInRadians / 2.0));

            return WebMercatorPoint3D(xInMeters, yInMeters, wgs84.m_HeightInMeters);
        }

        inline WGS84Point2D ToWGS84(const WebMercatorPoint2D& webMercator)
        {
            double longitudeInDegrees = (webMercator.m_XInMeters / EarthRadius) * 180.0 / Pi;
            double latitudeInDegrees =
                (2.0 * std::atan(std::exp(webMercator.m_YInMeters / EarthRadius)) - Pi / 2.0) * 180.0 / Pi;

            return WGS84Point2D(longitudeInDegrees, latitudeInDegrees);
        }

        inline WGS84Point3D ToWGS84(const WebMercatorPoint3D& webMercator)
        {
            double longitudeInDegrees = (webMercator.m_XInMeters / EarthRadius) * 180.0 / Pi;
            double latitudeInDegrees =
                (2.0 * std::atan(std::exp(webMercator.m_YInMeters / EarthRadius)) - Pi / 2.0) * 180.0 / Pi;

            return WGS84Point3D(longitudeInDegrees, latitudeInDegrees, webMercator.m_HeightInMeters);
        }

        inline glm::dvec3 ToGL(const WebMercatorPoint3D& webMercator)
        {
            return glm::dvec3(webMercator.m_XInMeters, webMercator.m_HeightInMeters, -webMercator.m_YInMeters);
        }
    }  // namespace coordinateConverter
}  // namespace tervis