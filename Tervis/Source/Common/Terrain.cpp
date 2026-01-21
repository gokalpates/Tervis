#include "Common/Terrain.h"

#include "Common/CoordinateConverter.h"

namespace tervis
{
    Terrain::Terrain(gce::LoggerService& loggerService,
                     gce::WindowService& windowService,
                     gce::DebugDrawService& debugDrawService,
                     SRTMService& srtmService)
        : m_LoggerService(loggerService),
          m_WindowService(windowService),
          m_DebugDrawService(debugDrawService),
          m_SRTMService(srtmService)
    {
    }

    Terrain::~Terrain()
    {
    }

    void Terrain::Traverse(gce::ICamera* camera)
    {
        m_VisibleChunks.clear();

        const Tile rootTile = Tile(0u, 0u, 0u);
        const glm::ivec2 framebufferSize = m_WindowService.GetFramebufferSize();

        TraverseRecursive(camera, rootTile, framebufferSize);
    }

    const std::unordered_map<Tile, TerrainChunk>& Terrain::GetAllChunks() const
    {
        return m_Chunks;
    }

    const std::vector<Tile>& Terrain::GetVisibleChunks() const
    {
        return m_VisibleChunks;
    }

    void Terrain::Draw() const
    {
        for (const auto& visibleChunk : m_VisibleChunks)
        {
            const auto& chunk = m_Chunks.at(visibleChunk);
            chunk.Draw(m_DebugDrawService);
        }
    }

    void Terrain::TraverseRecursive(gce::ICamera* camera, const Tile& tile, const glm::ivec2& framebufferSize)
    {
        if (!ContainingEachOther(camera, tile, framebufferSize))
        {
            return;
        }

        constexpr uint32_t kMaximumZoomLevel = 13u;
        constexpr double kScreenSpaceErrorThreshold = 3.0;

        double screenSpaceError = ComputeScreenSpaceError(camera, tile, framebufferSize, kMaximumZoomLevel);
        if ((tile.GetZoom() == kMaximumZoomLevel) || (screenSpaceError < kScreenSpaceErrorThreshold))
        {
            if (GenerateChunk(tile))
            {
                m_LoggerService.Info("Generated chunk. Z: {} X: {} Y: {}", tile.GetZoom(), tile.GetX(), tile.GetY());
            }

            if (m_Chunks.contains(tile))
            {
                m_VisibleChunks.push_back(tile);
            }

            return;
        }

        auto zoom = tile.GetZoom() + 1u;
        auto x = tile.GetX() * 2u;
        auto y = tile.GetY() * 2u;

        TraverseRecursive(camera, Tile(zoom, x, y), framebufferSize);
        TraverseRecursive(camera, Tile(zoom, x + 1u, y), framebufferSize);
        TraverseRecursive(camera, Tile(zoom, x, y + 1u), framebufferSize);
        TraverseRecursive(camera, Tile(zoom, x + 1u, y + 1u), framebufferSize);
    }

    double Terrain::ComputeScreenSpaceError(gce::ICamera* camera,
                                            const Tile& tile,
                                            const glm::ivec2& framebufferSize,
                                            uint32_t maxZoomLevel)
    {
        const auto tileBoundingBox = coordinateConverter::ToWGS84BoundingBox2D(tile);

        // Center
        const auto tileCenterLongitude =
            (tileBoundingBox.m_TopLeftCorner.m_LongitudeInDegrees + tileBoundingBox.m_BottomRightCorner.m_LongitudeInDegrees) *
            0.5;
        const auto tileCenterLatitude =
            (tileBoundingBox.m_TopLeftCorner.m_LatitudeInDegrees + tileBoundingBox.m_BottomRightCorner.m_LatitudeInDegrees) *
            0.5;

        const auto tileCenterWebMercator = coordinateConverter::ToWebMercator({tileCenterLongitude, tileCenterLatitude, 0.0});
        const auto tileCenterGL = coordinateConverter::ToGL(tileCenterWebMercator);

        // Top Left
        const auto tileTopLeftWebMercator = coordinateConverter::ToWebMercator(
            {tileBoundingBox.m_TopLeftCorner.m_LongitudeInDegrees, tileBoundingBox.m_TopLeftCorner.m_LatitudeInDegrees, 0.0});
        const auto tileTopLeftGL = coordinateConverter::ToGL(tileTopLeftWebMercator);

        // Formula
        const auto radius = glm::length(tileTopLeftGL - tileCenterGL);
        auto geometricError = (2.0 * radius) / (16u - 1u);

        if (tile.GetZoom() == maxZoomLevel)
        {
            geometricError = 0.0;
        }

        const auto screenHeight = static_cast<double>(framebufferSize.y);
        const auto viewPosition = camera->GetCameraPosition();
        const auto viewDirection = camera->GetCameraDirection();
        const auto viewFov = glm::radians(camera->GetCameraFov());

        const auto d = glm::max(glm::dot(tileCenterGL - viewPosition, viewDirection) - radius, 0.0001);
        const auto p = (geometricError * screenHeight) / (2.0 * d * glm::tan(viewFov * 0.5));

        return p;
    }

    bool Terrain::ContainingEachOther(gce::ICamera* camera, const Tile& tile, const glm::ivec2& framebufferSize)
    {
        auto tileBoundingBox = coordinateConverter::ToWGS84BoundingBox2D(tile);

        const auto& allData = m_SRTMService.GetAllData();
        for (const auto& srtmData : allData)
        {
            const auto& srtmBoundingBox = srtmData.GetBoundingBox();

            if (tileBoundingBox.Contains(srtmBoundingBox.m_TopLeftCorner) ||
                tileBoundingBox.Contains(srtmBoundingBox.m_BottomRightCorner))
            {
                return true;
            }

            if (srtmBoundingBox.Contains(tileBoundingBox.m_TopLeftCorner) ||
                srtmBoundingBox.Contains(tileBoundingBox.m_BottomRightCorner))
            {
                return true;
            }
        }

        return false;
    }

    bool Terrain::GenerateChunk(const Tile& tile)
    {
        if (m_Chunks.contains(tile))
        {
            return false;
        }

        TerrainChunkCreateSettings createSettings;
        createSettings.m_Tile = tile;
        createSettings.m_GridSize = 16u;

        TerrainChunk chunk;
        chunk.Generate(m_SRTMService, createSettings);
        m_Chunks.try_emplace(tile, std::move(chunk));

        return true;
    }
}  // namespace tervis