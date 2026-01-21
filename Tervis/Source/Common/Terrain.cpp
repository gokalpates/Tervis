#include "Common/Terrain.h"

#include "Common/CoordinateConverter.h"

namespace tervis
{
    Terrain::Terrain(gce::LoggerService& loggerService, gce::WindowService& windowService)
        : m_LoggerService(loggerService), m_WindowService(windowService), m_SRTMData(nullptr)
    {
    }

    Terrain::~Terrain()
    {
    }

    void Terrain::Initialize(const SRTMData* srtmData)
    {
        m_SRTMData = srtmData;
    }

    void Terrain::Traverse(gce::ICamera* camera)
    {
        m_VisibleChunks.clear();

        const Tile rootTile = Tile(0u, 0u, 0u);
        const glm::ivec2 framebufferSize = m_WindowService.GetFramebufferSize();

        TraverseRecursive(camera, rootTile, framebufferSize);
    }

    const SRTMData* Terrain::GetSRTM() const
    {
        return m_SRTMData;
    }

    const std::unordered_map<Tile, TerrainChunk>& Terrain::GetAllChunks() const
    {
        return m_Chunks;
    }

    const std::vector<Tile>& Terrain::GetVisibleChunks() const
    {
        return m_VisibleChunks;
    }

    void Terrain::TraverseRecursive(gce::ICamera* camera, const Tile& tile, const glm::ivec2& framebufferSize)
    {
        if (!IsContainingEachOther(tile))
        {
            return;
        }

        constexpr uint32_t kMaximumZoomLevel = 13u;
        constexpr double kScreenSpaceErrorThreshold = 90.0;

        double screenSpaceError = ComputeScreenSpaceError(camera, tile, framebufferSize, kMaximumZoomLevel);
        if ((tile.GetZoom() == kMaximumZoomLevel) || (screenSpaceError < kScreenSpaceErrorThreshold))
        {
            //if (!IsInRange(camera, tile, 100'000.0))
            //{
            //    return;
            //}

            if (TryGenerateChunk(tile))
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

    bool Terrain::IsContainingEachOther(const Tile& tile)
    {
        auto tileBoundingBox = coordinateConverter::ToWGS84BoundingBox2D(tile);
        const auto& srtmBoundingBox = m_SRTMData->GetBoundingBox();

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

        return false;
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

    bool Terrain::IsInRange(gce::ICamera* camera, const Tile& tile, double rangeInMeters)
    {
        const auto tileBoundingBox = coordinateConverter::ToWGS84BoundingBox2D(tile);

        const auto tileCenterLongitude =
            (tileBoundingBox.m_TopLeftCorner.m_LongitudeInDegrees + tileBoundingBox.m_BottomRightCorner.m_LongitudeInDegrees) *
            0.5;
        const auto tileCenterLatitude =
            (tileBoundingBox.m_TopLeftCorner.m_LatitudeInDegrees + tileBoundingBox.m_BottomRightCorner.m_LatitudeInDegrees) *
            0.5;

        const auto tileCenterWebMercator = coordinateConverter::ToWebMercator({tileCenterLongitude, tileCenterLatitude, 0.0});
        const auto tileCenterGL = coordinateConverter::ToGL(tileCenterWebMercator);

        auto cameraHeightlessPosition = camera->GetCameraPosition();
        cameraHeightlessPosition.y = 0.0;

        auto tileToCameraDistance = glm::length(cameraHeightlessPosition - tileCenterGL);

        if (tileToCameraDistance > rangeInMeters)
        {
            return false;
        }
        return true;
    }

    bool Terrain::TryGenerateChunk(const Tile& tile)
    {
        if (m_Chunks.contains(tile))
        {
            return false;
        }

        auto srtmDataBoundingBox = m_SRTMData->GetBoundingBox();
        auto tileBoundingBox = coordinateConverter::ToWGS84BoundingBox2D(tile);

        if (!srtmDataBoundingBox.Contains(tileBoundingBox.m_TopLeftCorner))
        {
            return false;
        }
        
        if (!srtmDataBoundingBox.Contains(tileBoundingBox.m_BottomRightCorner))
        {
            return false;
        }

        TerrainChunkCreateSettings createSettings;
        createSettings.m_Tile = tile;
        createSettings.m_GridSize = 16u;

        TerrainChunkProcessSettings processSettings;
        processSettings.m_MaximumHeight = 9000.0;
        processSettings.m_MinimumHeight = -4000.0;

        TerrainChunk chunk;
        bool generationResult = chunk.Generate(createSettings, processSettings, m_SRTMData);
        m_Chunks.try_emplace(tile, std::move(chunk));

        return generationResult;
    }
}  // namespace tervis