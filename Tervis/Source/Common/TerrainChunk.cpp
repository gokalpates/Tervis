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

    void TerrainChunk::Generate(const SRTMService& srtmService, const TerrainChunkCreateSettings& createSettings)
    {
        auto corners = coordinateConverter::ToWGS84BoundingBox2D(createSettings.m_Tile);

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

                auto sample = srtmService.Sample(samplingPoint, SRTMSampleMode::Bilinear);
                auto webMercator = coordinateConverter::ToWebMercator(sample);
                auto gl = coordinateConverter::ToGL(webMercator);
                m_TerrainChunkVertices[sampleY * createSettings.m_GridSize + sampleX] = gl;

                m_BoundingBox.m_Minimum.x = std::min(m_BoundingBox.m_Minimum.x, gl.x);
                m_BoundingBox.m_Minimum.y = std::min(m_BoundingBox.m_Minimum.y, gl.y);
                m_BoundingBox.m_Minimum.z = std::min(m_BoundingBox.m_Minimum.z, gl.z);

                m_BoundingBox.m_Maximum.x = std::max(m_BoundingBox.m_Maximum.x, gl.x);
                m_BoundingBox.m_Maximum.y = std::max(m_BoundingBox.m_Maximum.y, gl.y);
                m_BoundingBox.m_Maximum.z = std::max(m_BoundingBox.m_Maximum.z, gl.z);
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

    void TerrainChunk::Draw(gce::DebugDrawService& debugDrawService) const
    {
        constexpr auto red = glm::vec4(1.f, 0.f, 0.f, 1.f);
        constexpr auto green = glm::vec4(0.f, 1.f, 0.f, 1.f);
        constexpr auto white = glm::vec4(1.f);

        debugDrawService.BeginPoints();
        for (auto& vertex : m_TerrainChunkVertices)
        {
            if (vertex.y > 0.f)
            {
                debugDrawService.Vertex(vertex, 10.f, green);
            }
        }
        debugDrawService.End();

        debugDrawService.SetColor(red);
        debugDrawService.DrawAlignedBox(m_BoundingBox.m_Minimum, m_BoundingBox.m_Maximum);
        debugDrawService.SetColor(white);
    }
}  // namespace tervis