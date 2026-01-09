#include "System/SRTMDataLoaderSystem.h"

#include <im3d.h>

#include <Core/gceMaterialKeys.h>
#include <Core/gceCoreUtilities.h>

#include "Common/CoordinateConverter.h"

namespace tervis
{
    SRTMDataLoaderSystem::SRTMDataLoaderSystem(gce::Services& services)
        : m_LoggerService(services.GetLoggerService()),
          m_PathService(services.GetPathService()),
          m_ResourceManagerService(services.GetResourceManagerService()),
          m_GraphicsService(services.GetGraphicsService()),
          m_CameraService(services.GetCameraService())
    {
    }

    SRTMDataLoaderSystem::~SRTMDataLoaderSystem()
    {
    }

    void SRTMDataLoaderSystem::Initialize()
    {
        LoadSRTMData();
        CreateDebugTerrainMesh();
    }

    void SRTMDataLoaderSystem::Update()
    {
        auto cameraPosition = m_CameraService.GetCameraPosition();

        for (auto& debugTerrainVertex : m_DebugTerrainMesh)
        {
            glm::vec3 drawPosition = debugTerrainVertex - cameraPosition;
            Im3d::DrawPoint(Im3d::Vec3(drawPosition.x, drawPosition.y, drawPosition.z), 10.f, Im3d::Color_Red);
        }
    }

    void SRTMDataLoaderSystem::Shutdown()
    {
    }

    void SRTMDataLoaderSystem::LoadSRTMData()
    {
        if (!m_SRTMData.LoadSRTMDataFromDisk(m_PathService.GetProjectDirectory() / "ClientAsset/SRTM/srtm_42_05"))
        {
            m_LoggerService.Info("Could not load SRTM data.");
        }
    }

    void SRTMDataLoaderSystem::CreateDebugTerrainMesh()
    {
        auto topLeftWGS84 = WGS84Point2D(26.182043, 38.552688);
        auto bottomRightWGS84 = WGS84Point2D(26.309666, 38.468870);

        auto topLeftWebMercator = coordinateConverter::ToWebMercator(topLeftWGS84);
        auto topLeftGL = coordinateConverter::ToGL({topLeftWebMercator.m_XInMeters, topLeftWebMercator.m_YInMeters, 0.0});
        m_LoggerService.Info("Go to: {} | {} | {}", topLeftGL.x, topLeftGL.y, topLeftGL.z);

        glm::uvec2 sampleCount(1000u, 1000u);
        auto deltaWGS84Longitude = (bottomRightWGS84.m_LongitudeInDegrees - topLeftWGS84.m_LongitudeInDegrees) / sampleCount.x;
        auto deltaWGS84Latitude = (bottomRightWGS84.m_LatitudeInDegrees - topLeftWGS84.m_LatitudeInDegrees) / sampleCount.y;

        m_DebugTerrainMesh.resize(sampleCount.x * sampleCount.y);

        for (uint32_t sampleY = 0; sampleY < sampleCount.y; sampleY++)
        {
            for (uint32_t sampleX = 0; sampleX < sampleCount.x; sampleX++)
            {
                WGS84Point2D samplingPoint = topLeftWGS84;
                samplingPoint.m_LongitudeInDegrees += sampleX * deltaWGS84Longitude;
                samplingPoint.m_LatitudeInDegrees += sampleY * deltaWGS84Latitude;

                auto sample = m_SRTMData.TrySample(samplingPoint, SRTMData::SampleMode::Bilinear);
                if (sample)
                {
                    auto webMercator = coordinateConverter::ToWebMercator(sample.value());
                    auto gl = coordinateConverter::ToGL(webMercator);

                    m_DebugTerrainMesh[sampleY * sampleCount.x + sampleX] = gl;
                }
                else
                {
                    m_DebugTerrainMesh[sampleY * sampleCount.x + sampleX] = glm::dvec3(0.0);

                    m_LoggerService.Info("Sampling failed at WGS84 longitude: {}, latitude {}",
                                         samplingPoint.m_LongitudeInDegrees, samplingPoint.m_LatitudeInDegrees);
                }
            }
        }
    }
}  // namespace tervis