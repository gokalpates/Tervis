#include "Common/SRTMData.h"

#include <sstream>

#include <tiffio.h>

#include <Core/gceTextFile.h>

namespace tervis
{
    SRTMData::SRTMData() : m_ImageWidth(0u), m_ImageHeight(0u)
    {
    }

    SRTMData::~SRTMData()
    {
    }

    const WorldFileData& SRTMData::GetWorldFileData() const
    {
        return m_WorldFileData;
    }

    uint32_t SRTMData::GetImageWidth() const
    {
        return m_ImageWidth;
    }

    uint32_t SRTMData::GetImageHeight() const
    {
        return m_ImageHeight;
    }

    bool SRTMData::IsWithinBounds(uint32_t x, uint32_t y) const
    {
        return x < m_ImageWidth && y < m_ImageHeight;
    }

    int16_t SRTMData::SampleHeight(uint32_t x, uint32_t y) const
    {
        return m_HeightData[y * m_ImageWidth + x];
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
        m_WorldFileData.PixelSizeX = std::stod(line);
        std::getline(stream, line);
        m_WorldFileData.RotationX = std::stod(line);
        std::getline(stream, line);
        m_WorldFileData.RotationY = std::stod(line);
        std::getline(stream, line);
        m_WorldFileData.PixelSizeY = std::stod(line);
        std::getline(stream, line);
        m_WorldFileData.TopLeftCenterX = std::stod(line);
        std::getline(stream, line);
        m_WorldFileData.TopLeftCenterY = std::stod(line);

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
        uint16_t samplesPerPixel = 0u;
        uint16_t orientation = 0u;
        uint16_t sampleFormat = 0u;

        TIFFGetField(handle, TIFFTAG_IMAGEWIDTH, &m_ImageWidth);
        TIFFGetField(handle, TIFFTAG_IMAGELENGTH, &m_ImageHeight);
        TIFFGetField(handle, TIFFTAG_BITSPERSAMPLE, &bitsPerSample);
        TIFFGetField(handle, TIFFTAG_SAMPLESPERPIXEL, &samplesPerPixel);
        TIFFGetField(handle, TIFFTAG_ORIENTATION, &orientation);
        TIFFGetField(handle, TIFFTAG_SAMPLEFORMAT, &sampleFormat);

        if (bitsPerSample != 16u || (sampleFormat != SAMPLEFORMAT_INT))
        {
            TIFFClose(handle);
            return false;
        }

        m_HeightData.resize(m_ImageWidth * m_ImageHeight);

        for (uint32_t row = 0; row < m_ImageHeight; row++)
        {
            uint32_t y = (orientation == ORIENTATION_TOPLEFT) ? row : (m_ImageHeight - row - 1u);
            TIFFReadScanline(handle, &m_HeightData[m_ImageWidth * row], y);
        }

        TIFFClose(handle);
        return true;
    }

}  // namespace tervis