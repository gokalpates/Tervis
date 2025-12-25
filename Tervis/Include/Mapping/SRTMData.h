#pragma once

#include <filesystem>

namespace tervis
{
    class SRTMData
    {
        public:
            SRTMData();
            ~SRTMData();

            bool LoadSRTMDataFromDisk(const std::filesystem::path& folderPath, const std::filesystem::path& fileName);

        private:
            bool LoadWorldData(const std::filesystem::path& folderPath);
            bool LoadTiffData(const std::filesystem::path& folderPath);
    };
}  // namespace tervis