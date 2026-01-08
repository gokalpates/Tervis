#pragma once

#include <filesystem>
#include <vector>

#include <glm/glm.hpp>

#include "Common/WorldFileData.h"
#include "Common/WGS84Point2D.h"

namespace tervis
{
    class SRTMData
    {
        public:
            SRTMData();
            ~SRTMData() = default;

            const WorldFileData& GetWorldFileData() const;
            glm::uvec2 GetSize() const;
            const std::vector<int16_t>& GetData() const;

            bool IsInsideImageBounds(uint32_t x, uint32_t y) const;

            int16_t SampleImageData(uint32_t x, uint32_t y) const;
            double SampleWGS84(const WGS84Point2D& point) const;

            WGS84Point2D GetTopLeftCorner() const;
            WGS84Point2D GetBottomRightCorner() const;

            bool LoadSRTMDataFromDisk(const std::filesystem::path& filePath);

        private:
            bool LoadWorldFileData(const std::filesystem::path& filePath);
            bool LoadTifImage(const std::filesystem::path& filePath);

            WorldFileData m_WorldFileData;
            glm::uvec2 m_Size;
            std::vector<int16_t> m_Data;
    };
}  // namespace tervis