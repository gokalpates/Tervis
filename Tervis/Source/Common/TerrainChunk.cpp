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

    bool TerrainChunk::GenerateChunk(const TerrainChunkCreateSettings& settings, const SRTMData& srtmData)
    {
        if (!IsValidChunkRequest(settings, srtmData))
        {
            return false;
        }

        m_Settings = settings;

        if (!GenerateChunkMesh(srtmData))
        {
            return false;
        }

        CalculateBoundingBox();

        return true;
    }

    const std::vector<glm::dvec3>& TerrainChunk::GetChunkMesh() const
    {
        return m_TerrainChunkVertices;
    }

    TerrainChunk::BoundingBox TerrainChunk::GetBoundingBox() const
    {
        return m_BoundingBox;
    }

    bool TerrainChunk::IsValidChunkRequest(const TerrainChunkCreateSettings& settings, const SRTMData& srtmData) const
    {
        if (!srtmData.Contains(settings.m_TopLeftCorner) || !srtmData.Contains(settings.m_BottomRightCorner))
        {
            return false;
        }

        if (settings.m_SampleSize.x < 1u || settings.m_SampleSize.y < 1u)
        {
            return false;
        }

        return true;
    }

    void TerrainChunk::CalculateBoundingBox()
    {
        if (m_TerrainChunkVertices.empty())
        {
            return;
        }

        m_BoundingBox.m_Minimum = glm::dvec3(std::numeric_limits<double>::max());
        m_BoundingBox.m_Maximum = glm::dvec3(std::numeric_limits<double>::lowest());

        for (const auto& vertex : m_TerrainChunkVertices)
        {
            m_BoundingBox.m_Minimum = glm::min(m_BoundingBox.m_Minimum, vertex);
            m_BoundingBox.m_Maximum = glm::max(m_BoundingBox.m_Maximum, vertex);
        }
    }

    bool TerrainChunk::GenerateChunkMesh(const SRTMData& srtmData)
    {
        auto topLeftWebMercator = coordinateConverter::ToWebMercator(m_Settings.m_TopLeftCorner);
        auto topLeftGL = coordinateConverter::ToGL({topLeftWebMercator.m_XInMeters, topLeftWebMercator.m_YInMeters, 0.0});

        auto deltaWGS84Longitude =
            (m_Settings.m_BottomRightCorner.m_LongitudeInDegrees - m_Settings.m_TopLeftCorner.m_LongitudeInDegrees) /
            m_Settings.m_SampleSize.x;
        auto deltaWGS84Latitude =
            (m_Settings.m_BottomRightCorner.m_LatitudeInDegrees - m_Settings.m_TopLeftCorner.m_LatitudeInDegrees) /
            m_Settings.m_SampleSize.y;

        m_TerrainChunkVertices.resize(m_Settings.m_SampleSize.x * m_Settings.m_SampleSize.y);

        for (uint32_t sampleY = 0; sampleY < m_Settings.m_SampleSize.y; sampleY++)
        {
            for (uint32_t sampleX = 0; sampleX < m_Settings.m_SampleSize.x; sampleX++)
            {
                WGS84Point2D samplingPoint = m_Settings.m_TopLeftCorner;
                samplingPoint.m_LongitudeInDegrees += sampleX * deltaWGS84Longitude;
                samplingPoint.m_LatitudeInDegrees += sampleY * deltaWGS84Latitude;

                auto sample = srtmData.TrySample(samplingPoint, SRTMData::SampleMode::Bilinear);
                if (sample)
                {
                    auto webMercator = coordinateConverter::ToWebMercator(sample.value());
                    auto gl = coordinateConverter::ToGL(webMercator);

                    m_TerrainChunkVertices[sampleY * m_Settings.m_SampleSize.x + sampleX] = gl;
                }
                else
                {
                    return false;
                }
            }
        }

        return true;
    }
}  // namespace tervis