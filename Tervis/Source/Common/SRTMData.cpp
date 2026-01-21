#include "Common/SRTMData.h"

#include <sstream>

#include <tiffio.h>
#include <glm/glm.hpp>

#include <Core/gceTextFile.h>

#include "Common/CoordinateConverter.h"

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

    const std::vector<int16_t>& SRTMData::GetHeights() const
    {
        return m_Data;
    }

    const WGS84BoundingBox2D& SRTMData::GetBoundingBox() const
    {
        return m_BoundingBox;
    }

    std::optional<WGS84Point3D> SRTMData::TrySample(const WGS84Point2D& point, SampleMode mode) const
    {
        switch (mode)
        {
            case tervis::SRTMData::SampleMode::Nearest:
                return SampleNearest(point);
            case tervis::SRTMData::SampleMode::Bilinear:
            default:
                return SampleLinear(point);
        }
    }

    void SRTMData::DrawBoundingBox(gce::DebugDrawService& debugDrawService) const
    {
        const auto& topLeftCornerWgs84 = m_BoundingBox.m_TopLeftCorner;
        const auto& bottomRightCornerWgs84 = m_BoundingBox.m_BottomRightCorner;

        auto topLeftWebMercator = coordinateConverter::ToWebMercator(
            {topLeftCornerWgs84.m_LongitudeInDegrees, topLeftCornerWgs84.m_LatitudeInDegrees, 0.0});
        auto bottomRightWebMercator = coordinateConverter::ToWebMercator(
            {bottomRightCornerWgs84.m_LongitudeInDegrees, bottomRightCornerWgs84.m_LatitudeInDegrees, 0.0});

        auto topLeftGL = coordinateConverter::ToGL(topLeftWebMercator);
        auto bottomRightGL = coordinateConverter::ToGL(bottomRightWebMercator);

        constexpr glm::vec4 yellow = glm::vec4(1.f, 1.f, 0.f, 1.f);

        debugDrawService.SetSize(10.f);
        debugDrawService.SetColor(yellow);
        debugDrawService.DrawAlignedBox(topLeftGL, bottomRightGL);
        debugDrawService.SetSize(1.f);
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

        CalculateBoundingBox();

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

        for (uint32_t row = 0; row < m_Size.y; row++)
        {
            uint32_t y = (orientation == ORIENTATION_TOPLEFT) ? row : (m_Size.y - row - 1u);
            TIFFReadScanline(handle, &m_Data[m_Size.x * row], y);
        }

        TIFFClose(handle);
        return true;
    }

    void SRTMData::CalculateBoundingBox()
    {
        const double halfX = m_WorldFileData.PixelSizeXInDegrees * 0.5;
        const double halfY = m_WorldFileData.PixelSizeYInDegrees * 0.5;

        m_BoundingBox.m_TopLeftCorner.m_LongitudeInDegrees = m_WorldFileData.TopLeftCenter.m_LongitudeInDegrees - halfX;

        m_BoundingBox.m_TopLeftCorner.m_LatitudeInDegrees = m_WorldFileData.TopLeftCenter.m_LatitudeInDegrees - halfY;

        m_BoundingBox.m_BottomRightCorner.m_LongitudeInDegrees =
            m_WorldFileData.TopLeftCenter.m_LongitudeInDegrees + m_WorldFileData.PixelSizeXInDegrees * m_Size.x - halfX;

        m_BoundingBox.m_BottomRightCorner.m_LatitudeInDegrees =
            m_WorldFileData.TopLeftCenter.m_LatitudeInDegrees + m_WorldFileData.PixelSizeYInDegrees * m_Size.y - halfY;
    }

    std::optional<WGS84Point3D> SRTMData::SampleNearest(const WGS84Point2D& point) const
    {
        double pixelX = (point.m_LongitudeInDegrees - m_BoundingBox.m_TopLeftCorner.m_LongitudeInDegrees) /
                        m_WorldFileData.PixelSizeXInDegrees;
        double pixelY = (point.m_LatitudeInDegrees - m_BoundingBox.m_TopLeftCorner.m_LatitudeInDegrees) /
                        m_WorldFileData.PixelSizeYInDegrees;

        int32_t x = static_cast<int32_t>(std::round(pixelX));
        int32_t y = static_cast<int32_t>(std::round(pixelY));

        if (x < 0 || x >= static_cast<int32_t>(m_Size.x) || y < 0 || y >= static_cast<int32_t>(m_Size.y))
        {
            return std::nullopt;
        }

        int16_t height = m_Data[y * m_Size.x + x];

        WGS84Point3D result;
        result.m_LongitudeInDegrees = point.m_LongitudeInDegrees;
        result.m_LatitudeInDegrees = point.m_LatitudeInDegrees;
        result.m_HeightInMeters = static_cast<double>(height);

        return result;
    }

    std::optional<WGS84Point3D> SRTMData::SampleLinear(const WGS84Point2D& point) const
    {
        double pixelX = (point.m_LongitudeInDegrees - m_BoundingBox.m_TopLeftCorner.m_LongitudeInDegrees) /
                        m_WorldFileData.PixelSizeXInDegrees;
        double pixelY = (point.m_LatitudeInDegrees - m_BoundingBox.m_TopLeftCorner.m_LatitudeInDegrees) /
                        m_WorldFileData.PixelSizeYInDegrees;

        int32_t x0 = static_cast<int32_t>(std::floor(pixelX));
        int32_t y0 = static_cast<int32_t>(std::floor(pixelY));
        int32_t x1 = x0 + 1;
        int32_t y1 = y0 + 1;

        if (x0 < 0 || x1 >= static_cast<int32_t>(m_Size.x) || y0 < 0 || y1 >= static_cast<int32_t>(m_Size.y))
        {
            return std::nullopt;
        }

        double fx = pixelX - x0;
        double fy = pixelY - y0;

        int16_t h00 = m_Data[y0 * m_Size.x + x0];
        int16_t h10 = m_Data[y0 * m_Size.x + x1];
        int16_t h01 = m_Data[y1 * m_Size.x + x0];
        int16_t h11 = m_Data[y1 * m_Size.x + x1];

        double h0 = h00 * (1.0 - fx) + h10 * fx;
        double h1 = h01 * (1.0 - fx) + h11 * fx;
        double height = h0 * (1.0 - fy) + h1 * fy;

        WGS84Point3D result;
        result.m_LongitudeInDegrees = point.m_LongitudeInDegrees;
        result.m_LatitudeInDegrees = point.m_LatitudeInDegrees;
        result.m_HeightInMeters = height;

        return result;
    }

}  // namespace tervis