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

    bool SRTMData::IsInsideImageBounds(uint32_t x, uint32_t y) const
    {
        return x < m_ImageWidth && y < m_ImageHeight;
    }

    int16_t SRTMData::SampleImageData(uint32_t x, uint32_t y) const
    {
        return m_ImageData[y * m_ImageWidth + x];
    }

    WGS84Point2D SRTMData::GetTopLeftCorner() const
    {
        WGS84Point2D topLeftCorner;

        topLeftCorner.m_LongitudeInDegrees =
            m_WorldFileData.TopLeftCenter.m_LongitudeInDegrees - m_WorldFileData.PixelSizeXInDegrees * 0.5;
        topLeftCorner.m_LatitudeInDegrees =
            m_WorldFileData.TopLeftCenter.m_LatitudeInDegrees - m_WorldFileData.PixelSizeYInDegrees * 0.5;

        return topLeftCorner;
    }

    WGS84Point2D SRTMData::GetBottomRightCorner() const
    {
        WGS84Point2D bottomRightCorner;

        bottomRightCorner.m_LongitudeInDegrees =
            m_WorldFileData.TopLeftCenter.m_LongitudeInDegrees +
            (static_cast<double>(m_ImageWidth) - 0.5) * m_WorldFileData.PixelSizeXInDegrees;
        bottomRightCorner.m_LatitudeInDegrees =
            m_WorldFileData.TopLeftCenter.m_LatitudeInDegrees +
            (static_cast<double>(m_ImageHeight) - 0.5) * m_WorldFileData.PixelSizeYInDegrees;

        return bottomRightCorner;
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
        uint16_t orientation = 0u;
        uint16_t sampleFormat = 0u;

        TIFFGetField(handle, TIFFTAG_IMAGEWIDTH, &m_ImageWidth);
        TIFFGetField(handle, TIFFTAG_IMAGELENGTH, &m_ImageHeight);
        TIFFGetField(handle, TIFFTAG_BITSPERSAMPLE, &bitsPerSample);
        TIFFGetField(handle, TIFFTAG_ORIENTATION, &orientation);
        TIFFGetField(handle, TIFFTAG_SAMPLEFORMAT, &sampleFormat);

        if (bitsPerSample != 16u || (sampleFormat != SAMPLEFORMAT_INT))
        {
            TIFFClose(handle);
            return false;
        }

        m_ImageData.resize(m_ImageWidth * m_ImageHeight);

        for (uint32_t row = 0; row < m_ImageHeight; row++)
        {
            uint32_t y = (orientation == ORIENTATION_TOPLEFT) ? row : (m_ImageHeight - row - 1u);
            TIFFReadScanline(handle, &m_ImageData[m_ImageWidth * row], y);
        }

        TIFFClose(handle);
        return true;
    }

}  // namespace tervis