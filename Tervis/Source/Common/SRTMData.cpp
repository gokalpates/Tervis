#include "Common/SRTMData.h"

#include <sstream>

#include <tiffio.h>
#include <glm/glm.hpp>

#include <Core/gceTextFile.h>

namespace tervis
{
    SRTMData::SRTMData() : m_Size(0u)
    {
    }

    const WorldFileData& SRTMData::GetWorldFileData() const
    {
        return m_WorldFileData;
    }

    glm::uvec2 SRTMData::GetSize() const
    {
        return m_Size;
    }

    const std::vector<int16_t>& SRTMData::GetData() const
    {
        return m_Data;
    }

    bool SRTMData::LoadSRTMDataFromDisk(const std::filesystem::path& filePath)
    {
        if (!LoadWorldFileData(filePath))
        {
            return false;
        }

        if (!LoadTifImage(filePath))
        {
            return false;
        }

        return true;
    }

    bool SRTMData::LoadWorldFileData(const std::filesystem::path& filePath)
    {
        auto worldFileDataPath = filePath;
        worldFileDataPath.replace_extension(".tfw");

        if (!std::filesystem::exists(worldFileDataPath))
        {
            return false;
        }

        gce::TextFile textFile;
        if (!textFile.LoadFromDisk(worldFileDataPath))
        {
            return false;
        }

        std::stringstream stream(textFile.GetText());
        std::string line;

        std::getline(stream, line);
        m_WorldFileData.PixelSizeXInDegrees = std::stod(line);
        std::getline(stream, line);
        m_WorldFileData.RotationX = std::stod(line);
        std::getline(stream, line);
        m_WorldFileData.RotationY = std::stod(line);
        std::getline(stream, line);
        m_WorldFileData.PixelSizeYInDegrees = std::stod(line);
        std::getline(stream, line);
        m_WorldFileData.TopLeftCenter.m_LongitudeInDegrees = std::stod(line);
        std::getline(stream, line);
        m_WorldFileData.TopLeftCenter.m_LatitudeInDegrees = std::stod(line);

        return true;
    }

    bool SRTMData::LoadTifImage(const std::filesystem::path& filePath)
    {
        auto tifImagePath = filePath;
        tifImagePath.replace_extension(".tif");

        TIFF* handle = TIFFOpen(tifImagePath.string().c_str(), "r");
        if (!handle)
        {
            return false;
        }

        uint16_t bitsPerSample = 0u;
        uint16_t orientation = ORIENTATION_TOPLEFT;
        uint16_t sampleFormat = SAMPLEFORMAT_INT;

        TIFFGetField(handle, TIFFTAG_IMAGEWIDTH, &m_Size.x);
        TIFFGetField(handle, TIFFTAG_IMAGELENGTH, &m_Size.y);
        TIFFGetField(handle, TIFFTAG_BITSPERSAMPLE, &bitsPerSample);
        TIFFGetField(handle, TIFFTAG_ORIENTATION, &orientation);
        TIFFGetField(handle, TIFFTAG_SAMPLEFORMAT, &sampleFormat);

        if (bitsPerSample != 16u || (sampleFormat != SAMPLEFORMAT_INT))
        {
            TIFFClose(handle);
            return false;
        }

        m_Data.resize(m_Size.x * m_Size.y);

        for (uint32_t row = 0; row < m_Size.x; row++)
        {
            uint32_t y = (orientation == ORIENTATION_TOPLEFT) ? row : (m_Size.y - row - 1u);
            TIFFReadScanline(handle, &m_Data[m_Size.x * row], y);
        }

        TIFFClose(handle);
        return true;
    }

}  // namespace tervis