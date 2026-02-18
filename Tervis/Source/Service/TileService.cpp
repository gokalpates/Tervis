#include "Service/TileService.h"

#include <filesystem>

namespace tervis
{
    TileService::TileService(gce::Services& services)
        : m_PathService(services.GetPathService()),
          m_ResourceManagerService(services.GetResourceManagerService()),
          m_GraphicsService(services.GetGraphicsService())
    {
    }

    TileService::~TileService()
    {
    }

    bool TileService::HasTile(const Tile& tile) const
    {
        return m_Tiles.contains(tile);
    }

    bool TileService::TryLoadTile(const Tile& tile)
    {
        if (m_Tiles.contains(tile))
        {
            return true;
        }

        if (IsExistOnDisk(tile))
        {
            return LoadTile(tile);
        }

        // go for network.

        return false;
    }

    bool TileService::IsExistOnDisk(const Tile& tile) const
    {
        std::filesystem::path fileName = fmt::format("{}_{}_{}.png", tile.GetZoom(), tile.GetX(), tile.GetY());
        const std::filesystem::path fullPath = m_PathService.Resolve("ClientAsset/Tile") / fileName;

        return std::filesystem::exists(fullPath);
    }

    bool TileService::LoadTile(const Tile& tile)
    {
        std::filesystem::path fileName = fmt::format("{}_{}_{}", tile.GetZoom(), tile.GetX(), tile.GetY());
        std::filesystem::path fullPath = m_PathService.Resolve("ClientAsset/Tile") / fileName;
        fullPath.replace_extension("png");

        gce::Resource<gce::CpuImage> cpuImage;
        if (!cpuImage->LoadFromDisk(fullPath, true, false))
        {
            return false;
        }

        auto& gpuImage = m_ResourceManagerService.CreateGpuImage(fileName.string(), cpuImage, true);
        m_GraphicsService.UpdateImageBindlessDescriptorSet(*gpuImage);

        m_Tiles.emplace(tile);

        return true;
    }
}  // namespace tervis