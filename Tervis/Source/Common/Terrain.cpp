#include "Common/Terrain.h"

#include "Common/CoordinateConverter.h"

namespace tervis
{
    Terrain::Terrain() : m_SRTMData(nullptr)
    {
    }

    Terrain::~Terrain()
    {
    }

    void Terrain::Initialize(const SRTMData* srtmData)
    {
        m_SRTMData = srtmData;
    }

    const SRTMData* Terrain::GetSRTM() const
    {
        return m_SRTMData;
    }

    const std::unordered_map<Tile, TerrainChunk>& Terrain::GetAllChunks() const
    {
        return m_Chunks;
    }

    void Terrain::TryGenerateChunk(const Tile& tile)
    {
        if (m_Chunks.contains(tile))
        {
            return;
        }

        auto srtmDataBoundingBox = m_SRTMData->GetBoundingBox();
        auto tileBoundingBox = coordinateConverter::ToWGS84BoundingBox2D(tile);

        if (!srtmDataBoundingBox.Contains(tileBoundingBox.m_TopLeftCorner))
        {
            return;
        }

        if (!srtmDataBoundingBox.Contains(tileBoundingBox.m_BottomRightCorner))
        {
            return;
        }

        TerrainChunkCreateSettings createSettings;
        createSettings.m_Tile = tile;
        createSettings.m_GridSize = 16u;

        TerrainChunkProcessSettings processSettings;
        processSettings.m_MaximumHeight = 9000.0;
        processSettings.m_MinimumHeight = -4000.0;

        TerrainChunk chunk;
        chunk.Generate(createSettings, processSettings, m_SRTMData);

        m_Chunks.try_emplace(tile, std::move(chunk));
    }
}  // namespace tervis