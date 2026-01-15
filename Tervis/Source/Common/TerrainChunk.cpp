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

    bool TerrainChunk::Generate(const TerrainChunkCreateSettings& createSettings,
                                const TerrainChunkProcessSettings& processSettings,
                                const SRTMData* srtmData)
    {
        m_Tile = createSettings.m_Tile;
        auto corners = coordinateConverter::ToWGS84BoundingBox2D(m_Tile);

        auto topLeftWebMercator = coordinateConverter::ToWebMercator(corners.m_TopLeftCorner);
        auto topLeftGL = coordinateConverter::ToGL({topLeftWebMercator.m_XInMeters, topLeftWebMercator.m_YInMeters, 0.0});

        auto deltaWGS84Longitude =
            (corners.m_BottomRightCorner.m_LongitudeInDegrees - corners.m_TopLeftCorner.m_LongitudeInDegrees) /
            createSettings.m_GridSize;
        auto deltaWGS84Latitude =
            (corners.m_BottomRightCorner.m_LatitudeInDegrees - corners.m_TopLeftCorner.m_LatitudeInDegrees) /
            createSettings.m_GridSize;

        m_BoundingBox.m_Minimum = glm::dvec3(std::numeric_limits<double>::max());
        m_BoundingBox.m_Maximum = glm::dvec3(std::numeric_limits<double>::lowest());

        m_TerrainChunkVertices.resize(createSettings.m_GridSize * createSettings.m_GridSize);

        for (uint32_t sampleY = 0; sampleY < createSettings.m_GridSize; sampleY++)
        {
            for (uint32_t sampleX = 0; sampleX < createSettings.m_GridSize; sampleX++)
            {
                WGS84Point2D samplingPoint = corners.m_TopLeftCorner;
                samplingPoint.m_LongitudeInDegrees += sampleX * deltaWGS84Longitude;
                samplingPoint.m_LatitudeInDegrees += sampleY * deltaWGS84Latitude;

                auto sample = srtmData->TrySample(samplingPoint, SRTMData::SampleMode::Bilinear);
                if (sample)
                {
                    auto& sampleValue = sample.value();

                    ProcessSample(processSettings, sampleValue);

                    auto webMercator = coordinateConverter::ToWebMercator(sampleValue);
                    auto gl = coordinateConverter::ToGL(webMercator);
                    m_TerrainChunkVertices[sampleY * createSettings.m_GridSize + sampleX] = gl;

                    m_BoundingBox.m_Minimum.x = std::min(m_BoundingBox.m_Minimum.x, gl.x);
                    m_BoundingBox.m_Minimum.y = std::min(m_BoundingBox.m_Minimum.y, gl.y);
                    m_BoundingBox.m_Minimum.z = std::min(m_BoundingBox.m_Minimum.z, gl.z);

                    m_BoundingBox.m_Maximum.x = std::max(m_BoundingBox.m_Maximum.x, gl.x);
                    m_BoundingBox.m_Maximum.y = std::max(m_BoundingBox.m_Maximum.y, gl.y);
                    m_BoundingBox.m_Maximum.z = std::max(m_BoundingBox.m_Maximum.z, gl.z);
                }
                else
                {
                    return false;
                }
            }
        }

        return true;
    }

    const std::vector<glm::dvec3>& TerrainChunk::GetMesh() const
    {
        return m_TerrainChunkVertices;
    }

    void TerrainChunk::ProcessSample(const TerrainChunkProcessSettings& processSettings, WGS84Point3D& sample)
    {
        sample.m_HeightInMeters =
            std::clamp(sample.m_HeightInMeters, processSettings.m_MinimumHeight, processSettings.m_MaximumHeight);
    }

    const Tile& TerrainChunk::GetTile() const
    {
        return m_Tile;
    }

    const BoundingBox& TerrainChunk::GetBoundingBox() const
    {
        return m_BoundingBox;
    }
}  // namespace tervis