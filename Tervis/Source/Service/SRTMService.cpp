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

    const std::vector<SRTMData>& SRTMService::GetAllData() const
    {
        return m_SRTMData;
    }

    void SRTMService::DrawSRTMBoundingBoxes()
    {
        for (auto& srtmData : m_SRTMData)
        {
            srtmData.DrawBoundingBox(m_DebugDrawService);
        }
    }
}  // namespace tervis
