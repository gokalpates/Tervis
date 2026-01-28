#include "Service/SRTMService.h"

namespace tervis
{
    SRTMService::SRTMService(gce::Services& services)
        : m_DebugDrawService(services.GetDebugDrawService()), m_MinimumHeight(-16.0), m_MaximumHeight(9000.0)
    {
    }

    bool SRTMService::LoadSRTMDataFromDisk(const std::filesystem::path& filePath)
    {
        SRTMData data;

        if (!data.LoadSRTMDataFromDisk(filePath))
        {
            return false;
        }

        m_SRTMData.emplace_back(std::move(data));
        return true;
    }

    WGS84Point3D SRTMService::Sample(const WGS84Point2D& point) const
    {
        for (const auto& srtmData : m_SRTMData)
        {
            const auto& boundingBox = srtmData.GetBoundingBox();

            if (boundingBox.Contains(point))
            {
                return srtmData.Sample(point, m_MinimumHeight, m_MaximumHeight);
            }
        }

        return WGS84Point3D(point.m_LongitudeInDegrees, point.m_LatitudeInDegrees, m_MinimumHeight);
    }

    const std::vector<SRTMData>& SRTMService::GetAllData() const
    {
        return m_SRTMData;
    }
}  // namespace tervis
