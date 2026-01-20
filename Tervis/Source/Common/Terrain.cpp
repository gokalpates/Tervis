#include "Common/Terrain.h"

#include "Common/CoordinateConverter.h"

namespace tervis
{
    Terrain::Terrain(gce::LoggerService& loggerService) : m_LoggerService(loggerService), m_SRTMData(nullptr)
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
        TraverseRecursive(camera, rootTile);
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

    void Terrain::TraverseRecursive(gce::ICamera* camera, const Tile& tile)
    {
        if (!IsContainingEachOther(tile))
        {
            return;
        }

        constexpr uint32_t maximumZoomLevel = 13u;
        if (tile.GetZoom() == maximumZoomLevel)
        {
            if (!IsInRange(camera, tile, 40'000.0))
            {
                return;
            }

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

        TraverseRecursive(camera, Tile(zoom, x, y));
        TraverseRecursive(camera, Tile(zoom, x + 1u, y));
        TraverseRecursive(camera, Tile(zoom, x, y + 1u));
        TraverseRecursive(camera, Tile(zoom, x + 1u, y + 1u));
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