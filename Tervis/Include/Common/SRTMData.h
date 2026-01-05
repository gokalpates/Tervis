#pragma once

#include <filesystem>
#include <vector>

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
            uint32_t GetImageWidth() const;
            uint32_t GetImageHeight() const;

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
            uint32_t m_ImageWidth;
            uint32_t m_ImageHeight;
            std::vector<int16_t> m_ImageData;
    };
}  // namespace tervis