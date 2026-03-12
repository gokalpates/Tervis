#include "Common/TerrainChunk.h"

#include "Common/CoordinateConverter.h"

namespace tervis
{
    TerrainChunk::TerrainChunk()
    {
    }

    TerrainChunk::~TerrainChunk()
    {
    }

    void TerrainChunk::Generate(const SRTMService& srtmService, const Tile& tile, uint32_t gridSize)
    {
        auto corners = coordinateConverter::ToWGS84BoundingBox2D(tile);

        auto topLeftWebMercator = coordinateConverter::ToWebMercator(corners.m_TopLeftCorner);
        auto topLeftGL = coordinateConverter::ToGL({topLeftWebMercator.m_XInMeters, topLeftWebMercator.m_YInMeters, 0.0});

        auto deltaWGS84Longitude =
            (corners.m_BottomRightCorner.m_LongitudeInDegrees - corners.m_TopLeftCorner.m_LongitudeInDegrees) / (gridSize - 1u);
        auto deltaWGS84Latitude =
            (corners.m_BottomRightCorner.m_LatitudeInDegrees - corners.m_TopLeftCorner.m_LatitudeInDegrees) / (gridSize - 1u);

        constexpr double skirtOffsetInMeters = 100.0;
        const uint32_t skirtGridSize = gridSize + 2;

        m_BoundingBox.m_Minimum = glm::dvec3(std::numeric_limits<double>::max());
        m_BoundingBox.m_Maximum = glm::dvec3(std::numeric_limits<double>::lowest());

        m_TerrainChunkVertices.resize(skirtGridSize * skirtGridSize);

        uint32_t vertexIndex = 0u;
        for (int32_t sampleY = -1; sampleY <= static_cast<int32_t>(gridSize); sampleY++)
        {
            for (int32_t sampleX = -1; sampleX <= static_cast<int32_t>(gridSize); sampleX++)
            {
                WGS84Point2D samplingPoint = corners.m_TopLeftCorner;
                samplingPoint.m_LongitudeInDegrees += sampleX * deltaWGS84Longitude;
                samplingPoint.m_LatitudeInDegrees += sampleY * deltaWGS84Latitude;

                auto sample = srtmService.Sample(samplingPoint);
                auto webMercator = coordinateConverter::ToWebMercator(sample);
                auto gl = coordinateConverter::ToGL(webMercator);

                if (sampleX < 0 || sampleX >= static_cast<int32_t>(gridSize) || sampleY < 0 ||
                    sampleY >= static_cast<int32_t>(gridSize))
                {
                    gl.y -= skirtOffsetInMeters;
                }

                m_BoundingBox.m_Minimum.x = std::min(m_BoundingBox.m_Minimum.x, gl.x);
                m_BoundingBox.m_Minimum.y = std::min(m_BoundingBox.m_Minimum.y, gl.y);
                m_BoundingBox.m_Minimum.z = std::min(m_BoundingBox.m_Minimum.z, gl.z);

                m_BoundingBox.m_Maximum.x = std::max(m_BoundingBox.m_Maximum.x, gl.x);
                m_BoundingBox.m_Maximum.y = std::max(m_BoundingBox.m_Maximum.y, gl.y);
                m_BoundingBox.m_Maximum.z = std::max(m_BoundingBox.m_Maximum.z, gl.z);

                m_TerrainChunkVertices[vertexIndex] = gl;

                vertexIndex += 1u;
            }
        }
    }

    const std::vector<glm::dvec3>& TerrainChunk::GetMesh() const
    {
        return m_TerrainChunkVertices;
    }

    const BoundingBox& TerrainChunk::GetBoundingBox() const
    {
        return m_BoundingBox;
    }
}  // namespace tervis