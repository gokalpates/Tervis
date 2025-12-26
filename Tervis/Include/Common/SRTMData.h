#pragma once

#include <filesystem>

namespace tervis
{
    class SRTMData
    {
        public:
            SRTMData();
            ~SRTMData();

            bool LoadSRTMDataFromDisk(const std::filesystem::path& filePath);

        private:
            bool LoadWorldData(const std::filesystem::path& filePath);
            bool LoadTifData(const std::filesystem::path& filePath);
    };
}  // namespace tervis