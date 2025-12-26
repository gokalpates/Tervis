#include "Common/SRTMData.h"

#include <tiffio.h>

namespace tervis
{
    SRTMData::SRTMData()
    {
    }

    SRTMData::~SRTMData()
    {
    }

    bool SRTMData::LoadSRTMDataFromDisk(const std::filesystem::path& filePath)
    {
        if (!LoadWorldData(filePath))
        {
            return false;
        }

        if (!LoadTifData(filePath))
        {
            return false;
        }

        return true;
    }

    bool SRTMData::LoadWorldData(const std::filesystem::path& filePath)
    {
        auto worldDataPath = filePath / ".tfw";

        return true;
    }

    bool SRTMData::LoadTifData(const std::filesystem::path& filePath)
    {
        auto tifImagePath = filePath / ".tif";

        return true;
    }

}  // namespace tervis