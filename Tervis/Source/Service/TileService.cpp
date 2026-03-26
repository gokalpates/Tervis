#include "Service/TileService.h"

#include <filesystem>

namespace tervis
{
    TileService::TileService(gce::Services& services)
        : m_PathService(services.GetPathService()),
          m_ResourceManagerService(services.GetResourceManagerService()),
          m_GraphicsService(services.GetGraphicsService()),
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
    }

    void TileService::Shutdown()
    {
        m_GraphicsService.DestroySampler(m_Sampler);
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
        if (!cpuImage->LoadFromDisk(fullPath, false, false))
        {
            return false;
        }

        auto& gpuImage = m_ResourceManagerService.CreateGpuImage(fileName.string(), cpuImage, true);
        m_GraphicsService.UpdateImageBindlessDescriptorSet(*gpuImage, m_Sampler);

        m_Tiles.emplace(tile);

        return true;
    }
}  // namespace tervis