#pragma once

#include <vector>
#include <filesystem>

#include <Core/gceServices.h>

#include "Common/SRTMData.h"

namespace tervis
{
    class SRTMService
    {
        public:
            SRTMService(gce::Services& services);
            ~SRTMService() = default;

            bool LoadSRTMDataFromDisk(const std::filesystem::path& filePath);
            WGS84Point3D Sample(const WGS84Point2D& point) const;
            const std::vector<SRTMData>& GetAllData() const;

        private:
            gce::DebugDrawService& m_DebugDrawService;

            std::vector<SRTMData> m_SRTMData;
    };
}  // namespace tervis