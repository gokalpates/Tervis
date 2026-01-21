#pragma once

#include <filesystem>
#include <vector>

#include <glm/glm.hpp>

#include <Graphics/gceDebugDrawService.h>

#include "Common/SRTMSampleMode.h"
#include "Common/WorldFileData.h"
#include "Common/WGS84Point2D.h"
#include "Common/WGS84Point3D.h"
#include "Common/WGS84BoundingBox2D.h"

namespace tervis
{
    class SRTMData
    {
        public:
            SRTMData();
            ~SRTMData() = default;

            bool LoadSRTMDataFromDisk(const std::filesystem::path& filePath);

            const WorldFileData& GetWorldFileData() const;
            glm::uvec2 GetSize() const;
            const std::vector<int16_t>& GetHeights() const;
            const WGS84BoundingBox2D& GetBoundingBox() const;

            WGS84Point3D Sample(const WGS84Point2D& point, SRTMSampleMode mode) const;
            void Draw(gce::DebugDrawService& debugDrawService) const;

        private:
            bool LoadWorldFileData(const std::filesystem::path& filePath);
            bool LoadTifImage(const std::filesystem::path& filePath);
            void CalculateBoundingBox();

            WGS84Point3D SampleNearest(const WGS84Point2D& point) const;
            WGS84Point3D SampleLinear(const WGS84Point2D& point) const;

            WorldFileData m_WorldFileData;
            glm::uvec2 m_Size;
            std::vector<int16_t> m_Data;
            WGS84BoundingBox2D m_BoundingBox;
    };
}  // namespace tervis