#pragma once

#include <filesystem>
#include <vector>
#include <optional>

#include <glm/glm.hpp>

#include <Graphics/gceDebugDrawService.h>

#include "Common/WorldFileData.h"
#include "Common/WGS84Point2D.h"
#include "Common/WGS84Point3D.h"
#include "Common/WGS84BoundingBox2D.h"

namespace tervis
{
    class SRTMData
    {
        public:
            enum class SampleMode
            {
                Nearest,
                Bilinear
            };

            SRTMData();
            ~SRTMData() = default;

            bool LoadSRTMDataFromDisk(const std::filesystem::path& filePath);

            const WorldFileData& GetWorldFileData() const;
            glm::uvec2 GetSize() const;
            const std::vector<int16_t>& GetHeights() const;
            const WGS84BoundingBox2D& GetBoundingBox() const;

            std::optional<WGS84Point3D> TrySample(const WGS84Point2D& point, SampleMode mode) const;
            void DrawBoundingBox(gce::DebugDrawService& debugDrawService) const;

        private:
            bool LoadWorldFileData(const std::filesystem::path& filePath);
            bool LoadTifImage(const std::filesystem::path& filePath);
            void CalculateBoundingBox();

            std::optional<WGS84Point3D> SampleNearest(const WGS84Point2D& point) const;
            std::optional<WGS84Point3D> SampleLinear(const WGS84Point2D& point) const;

            WorldFileData m_WorldFileData;
            glm::uvec2 m_Size;
            std::vector<int16_t> m_Data;
            WGS84BoundingBox2D m_BoundingBox;
    };
}  // namespace tervis