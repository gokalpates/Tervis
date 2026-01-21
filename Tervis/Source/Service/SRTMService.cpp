#include "Service/SRTMService.h"

namespace tervis
{
    SRTMService::SRTMService(gce::Services& services) : m_DebugDrawService(services.GetDebugDrawService())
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

    WGS84Point3D SRTMService::Sample(const WGS84Point2D& point, SRTMSampleMode mode) const
    {
        for (const auto& srtmData : m_SRTMData)
        {
            const auto& boundingBox = srtmData.GetBoundingBox();

            if (boundingBox.Contains(point))
            {
                return srtmData.Sample(point, mode);
            }
        }

        return WGS84Point3D(point.m_LongitudeInDegrees, point.m_LatitudeInDegrees);
    }

    const std::vector<SRTMData>& SRTMService::GetAllData() const
    {
        return m_SRTMData;
    }

    void SRTMService::Draw() const
    {
        for (auto& srtmData : m_SRTMData)
        {
            srtmData.Draw(m_DebugDrawService);
        }
    }
}  // namespace tervis
