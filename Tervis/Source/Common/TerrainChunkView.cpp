#include "Common/TerrainChunkView.h"

#include "Common/CoordinateConverter.h"

namespace tervis
{
    BoundingBox TerrainChunkView::Generate(const SRTMService& srtmService, const Tile& tile, uint32_t gridSize) const
    {
        BoundingBox boundingBox;

        auto corners = coordinateConverter::ToWGS84BoundingBox2D(tile);

        auto topLeftWebMercator = coordinateConverter::ToWebMercator(corners.m_TopLeftCorner);
        auto topLeftGL = coordinateConverter::ToGL({topLeftWebMercator.m_XInMeters, topLeftWebMercator.m_YInMeters, 0.0});

        auto deltaWGS84Longitude =
            (corners.m_BottomRightCorner.m_LongitudeInDegrees - corners.m_TopLeftCorner.m_LongitudeInDegrees) / gridSize;
        auto deltaWGS84Latitude =
            (corners.m_BottomRightCorner.m_LatitudeInDegrees - corners.m_TopLeftCorner.m_LatitudeInDegrees) / gridSize;

        boundingBox.m_Minimum = glm::dvec3(std::numeric_limits<double>::max());
        boundingBox.m_Maximum = glm::dvec3(std::numeric_limits<double>::lowest());

        for (uint32_t sampleY = 0; sampleY < gridSize; sampleY++)
        {
            for (uint32_t sampleX = 0; sampleX < gridSize; sampleX++)
            {
                WGS84Point2D samplingPoint = corners.m_TopLeftCorner;
                samplingPoint.m_LongitudeInDegrees += sampleX * deltaWGS84Longitude;
                samplingPoint.m_LatitudeInDegrees += sampleY * deltaWGS84Latitude;

                auto sample = srtmService.Sample(samplingPoint);
                auto webMercator = coordinateConverter::ToWebMercator(sample);
                auto gl = coordinateConverter::ToGL(webMercator);

                boundingBox.m_Minimum.x = std::min(boundingBox.m_Minimum.x, gl.x);
                boundingBox.m_Minimum.y = std::min(boundingBox.m_Minimum.y, gl.y);
                boundingBox.m_Minimum.z = std::min(boundingBox.m_Minimum.z, gl.z);

                boundingBox.m_Maximum.x = std::max(boundingBox.m_Maximum.x, gl.x);
                boundingBox.m_Maximum.y = std::max(boundingBox.m_Maximum.y, gl.y);
                boundingBox.m_Maximum.z = std::max(boundingBox.m_Maximum.z, gl.z);
            }
        }

        return boundingBox;
    }
}  // namespace tervis