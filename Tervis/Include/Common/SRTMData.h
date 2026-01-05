#pragma once

#include <filesystem>
#include <vector>

#include "Common/WorldFileData.h"

namespace tervis
{
    class SRTMData
    {
        public:
            SRTMData();
            ~SRTMData();

            const WorldFileData& GetWorldFileData() const;
            uint32_t GetImageWidth() const;
            uint32_t GetImageHeight() const;

            bool IsWithinBounds(uint32_t x, uint32_t y) const;
            int16_t SampleHeight(uint32_t x, uint32_t y) const;

            bool LoadSRTMDataFromDisk(const std::filesystem::path& filePath);

        private:
            bool LoadWorldFileData(const std::filesystem::path& filePath);
            bool LoadTifImage(const std::filesystem::path& filePath);

            WorldFileData m_WorldFileData;
            uint32_t m_ImageWidth;
            uint32_t m_ImageHeight;
            std::vector<int16_t> m_HeightData;
    };
}  // namespace tervis