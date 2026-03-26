#include "Service/TileService.h"

#include <filesystem>

namespace tervis
{
    TileService::TileService(gce::Services& services)
        : m_PathService(services.GetPathService()),
          m_ResourceManagerService(services.GetResourceManagerService()),
          m_GraphicsService(services.GetGraphicsService()),
          m_LoggerService(services.GetLoggerService()),
          m_Sampler(VK_NULL_HANDLE)
    {
    }

    TileService::~TileService()
    {
    }

    void TileService::Initialize()
    {
        m_Sampler = m_GraphicsService.CreateSampler(VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE, VK_FILTER_LINEAR, VK_FILTER_LINEAR,
                                                    0.f, VK_LOD_CLAMP_NONE, "Tile_Sampler");

        CacheTileDirectory();
    }

    void TileService::Shutdown()
    {
        m_GraphicsService.DestroySampler(m_Sampler);
    }

    bool TileService::IsTileExist(const Tile& tile) const
    {
        if (IsTileExistInGPU(tile) || IsTileExistOnDisk(tile))
        {
            return true;
        }
        return false;
    }

    bool TileService::IsTileExistInGPU(const Tile& tile) const
    {
        return m_GpuCache.contains(tile);
    }

    bool TileService::IsTileExistOnDisk(const Tile& tile) const
    {
        return m_DiskCache.contains(tile);
    }

    bool TileService::TryLoadTile(const Tile& tile)
    {
        if (IsTileExistInGPU(tile))
        {
            return true;
        }

        if (IsTileExistOnDisk(tile))
        {
            return LoadTile(tile);
        }

        return false;
    }

    void TileService::CacheTileDirectory()
    {
        m_LoggerService.Info("Caching tiles in tile directory.");

        const std::filesystem::path tileDirectory = m_PathService.Resolve("ClientAsset/Tile");

        for (const auto& file : std::filesystem::directory_iterator(tileDirectory))
        {
            auto fileName = file.path().filename().replace_extension().string();
            m_DiskCache.emplace(ParseTile(fileName));
        }

        m_LoggerService.Info("Caching tiles in tile directory completed. {} tiles found.", m_DiskCache.size());
    }

    Tile TileService::ParseTile(std::string_view fileName)
    {
        size_t position0 = fileName.find('_');
        size_t position1 = fileName.find('_', position0 + 1);

        auto zString = fileName.substr(0, position0);
        auto xString = fileName.substr(position0 + 1, position1 - position0 - 1);
        auto yString = fileName.substr(position1 + 1);

        uint32_t zoom = 0u;
        uint32_t x = 0u;
        uint32_t y = 0u;

        std::from_chars(zString.data(), zString.data() + zString.size(), zoom);
        std::from_chars(xString.data(), xString.data() + xString.size(), x);
        std::from_chars(yString.data(), yString.data() + yString.size(), y);

        return Tile(zoom, x, y);
    }

    bool TileService::LoadTile(const Tile& tile)
    {
        std::filesystem::path fileName = fmt::format("{}_{}_{}", tile.GetZoom(), tile.GetX(), tile.GetY());
        std::filesystem::path fullPath = m_PathService.Resolve("ClientAsset/Tile") / fileName;
        fullPath.replace_extension("png");

        gce::Resource<gce::CpuImage> cpuImage;
        if (!cpuImage->LoadFromDisk(fullPath, false, false))
        {
            return false;
        }

        auto& gpuImage = m_ResourceManagerService.CreateGpuImage(fileName.string(), cpuImage, true);
        m_GraphicsService.UpdateImageBindlessDescriptorSet(*gpuImage, m_Sampler);

        m_GpuCache.emplace(tile);
        return true;
    }
}  // namespace tervis