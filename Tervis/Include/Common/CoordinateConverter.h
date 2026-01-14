#pragma once

#include <cmath>

#include <glm/glm.hpp>

#include "Common/WebMercatorPoint2D.h"
#include "Common/WebMercatorPoint3D.h"
#include "Common/WGS84Point2D.h"
#include "Common/WGS84Point3D.h"
#include "Common/WGS84BoundingBox2D.h"
#include "Common/Tile.h"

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

        inline glm::dvec3 ToGL(const WebMercatorPoint3D& webMercator)
        {
            return glm::dvec3(webMercator.m_XInMeters, webMercator.m_HeightInMeters, -webMercator.m_YInMeters);
        }

        inline WGS84BoundingBox2D ToWGS84BoundingBox2D(const Tile& tile)
        {
            const double z = static_cast<double>(1LL << tile.GetZoom());
            const double x = static_cast<double>(tile.GetX());
            const double y = static_cast<double>(tile.GetY());

            const double longitudeLeft = x / z * 360.0 - 180.0;
            const double longitudeRight = (x + 1.0) / z * 360.0 - 180.0;

            const double latitudeTopInRadians = std::atan(std::sinh(Pi * (1.0 - 2.0 * y / z)));
            const double latitudeBottomInRadians = std::atan(std::sinh(Pi * (1.0 - 2.0 * (y + 1.0) / z)));

            const double latitudeTop = latitudeTopInRadians * 180.0 / Pi;
            const double latitudeBottom = latitudeBottomInRadians * 180.0 / Pi;

            WGS84BoundingBox2D boundingBox;
            boundingBox.m_TopLeftCorner = WGS84Point2D(longitudeLeft, latitudeTop);
            boundingBox.m_BottomRightCorner = WGS84Point2D(longitudeRight, latitudeBottom);
            return boundingBox;
        }
    }  // namespace coordinateConverter
}  // namespace tervis