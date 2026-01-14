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

    bool TerrainChunk::GenerateChunk(const TerrainChunkCreateSettings& createSettings,
                                     const TerrainChunkProcessSettings& processSettings,
                                     const SRTMData* srtmData)
    {
        if (!IsValidChunkRequest(createSettings, processSettings, srtmData))
        {
            return false;
        }

        m_CreateSettings = createSettings;
        m_ProcessSettings = processSettings;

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

    const TerrainChunk::BoundingBox& TerrainChunk::GetBoundingBox() const
    {
        return m_BoundingBox;
    }

    bool TerrainChunk::IsValidChunkRequest(const TerrainChunkCreateSettings& createSettings,
                                           const TerrainChunkProcessSettings& processSettings,
                                           const SRTMData* srtmData) const
    {
        const auto& srtmDataBoundingBox = srtmData->GetBoundingBox();

        if (!srtmDataBoundingBox.Contains(createSettings.m_TopLeftCorner) ||
            !srtmDataBoundingBox.Contains(createSettings.m_BottomRightCorner))
        {
            return false;
        }

        if (createSettings.m_SampleSize.x < 1u || createSettings.m_SampleSize.y < 1u)
        {
            return false;
        }

        if (processSettings.m_MaximumHeight < processSettings.m_MinimumHeight)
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

    bool TerrainChunk::GenerateChunkMesh(const SRTMData* srtmData)
    {
        auto topLeftWebMercator = coordinateConverter::ToWebMercator(m_CreateSettings.m_TopLeftCorner);
        auto topLeftGL = coordinateConverter::ToGL({topLeftWebMercator.m_XInMeters, topLeftWebMercator.m_YInMeters, 0.0});

        auto deltaWGS84Longitude = (m_CreateSettings.m_BottomRightCorner.m_LongitudeInDegrees -
                                    m_CreateSettings.m_TopLeftCorner.m_LongitudeInDegrees) /
                                   m_CreateSettings.m_SampleSize.x;
        auto deltaWGS84Latitude =
            (m_CreateSettings.m_BottomRightCorner.m_LatitudeInDegrees - m_CreateSettings.m_TopLeftCorner.m_LatitudeInDegrees) /
            m_CreateSettings.m_SampleSize.y;

        m_TerrainChunkVertices.resize(m_CreateSettings.m_SampleSize.x * m_CreateSettings.m_SampleSize.y);

        for (uint32_t sampleY = 0; sampleY < m_CreateSettings.m_SampleSize.y; sampleY++)
        {
            for (uint32_t sampleX = 0; sampleX < m_CreateSettings.m_SampleSize.x; sampleX++)
            {
                WGS84Point2D samplingPoint = m_CreateSettings.m_TopLeftCorner;
                samplingPoint.m_LongitudeInDegrees += sampleX * deltaWGS84Longitude;
                samplingPoint.m_LatitudeInDegrees += sampleY * deltaWGS84Latitude;

                auto sample = srtmData->TrySample(samplingPoint, SRTMData::SampleMode::Bilinear);
                if (sample)
                {
                    auto& sampleValue = sample.value();

                    ProcessSample(sampleValue);

                    auto webMercator = coordinateConverter::ToWebMercator(sampleValue);
                    auto gl = coordinateConverter::ToGL(webMercator);

                    m_TerrainChunkVertices[sampleY * m_CreateSettings.m_SampleSize.x + sampleX] = gl;
                }
                else
                {
                    return false;
                }
            }
        }

        return true;
    }

    void TerrainChunk::ProcessSample(WGS84Point3D& sample)
    {
        sample.m_HeightInMeters =
            std::clamp(sample.m_HeightInMeters, m_ProcessSettings.m_MinimumHeight, m_ProcessSettings.m_MaximumHeight);
    }
}  // namespace tervis