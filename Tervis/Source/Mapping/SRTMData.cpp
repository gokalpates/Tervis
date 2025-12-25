#include "Mapping/SRTMData.h"

#include <tiffio.h>

#include <Core/gceTextFile.h>

namespace tervis
{
    SRTMData::SRTMData()
    {
    }

    SRTMData::~SRTMData()
    {
    }

    bool SRTMData::LoadSRTMDataFromDisk(const std::filesystem::path& folderPath)
    {
        if (!LoadWorldData(folderPath))
        {
            return false;
        }

        if (!LoadTiffData(folderPath))
        {
            return false;
        }

        return true;
    }

    bool SRTMData::LoadWorldData(const std::filesystem::path& folderPath)
    {
        return true;
    }

    bool SRTMData::LoadTiffData(const std::filesystem::path& folderPath)
    {
        return true;
    }

}  // namespace tervis