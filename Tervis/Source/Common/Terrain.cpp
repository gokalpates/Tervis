#include "Common/Terrain.h"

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

    const std::vector<TerrainChunk>& Terrain::GetAllChunks() const
    {
        return m_Chunks;
    }

    void Terrain::GenerateChunk(const Tile& tile)
    {
        TerrainChunkCreateSettings createSettings;
        createSettings.m_Tile = tile;
        createSettings.m_GridSize = 512u;

        TerrainChunkProcessSettings processSettings;
        processSettings.m_MaximumHeight = 9000.0;
        processSettings.m_MinimumHeight = -500.0;

        m_Chunks.emplace_back().Generate(createSettings, processSettings, m_SRTMData);
    }
}  // namespace tervis