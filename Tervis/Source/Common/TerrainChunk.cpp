#include "Common/TerrainChunk.h"

namespace tervis
{
    TerrainChunk::TerrainChunk()
    {
    }

    TerrainChunk::~TerrainChunk()
    {
    }

    bool TerrainChunk::GenerateChunk(const TerrainChunkCreateSettings& settings, const SRTMData& srtmData)
    {
        if (!IsValidChunkRequest(settings, srtmData))
        {
            return false;
        }

        m_Settings = settings;

        // 1. Compute WGS84 step
        // 2. Loop sample grid
        // 3. srtmData.TrySample(...)
        // 4. Store heights

        return true;
    }

    bool TerrainChunk::IsValidChunkRequest(const TerrainChunkCreateSettings& settings, const SRTMData& srtmData) const
    {
        if (!srtmData.Contains(settings.m_TopLeftCorner) || !srtmData.Contains(settings.m_BottomRightCorner))
        {
            return false;
        }

        if (settings.m_SampleSize.x < 1u || settings.m_SampleSize.y < 1u)
        {
            return false;
        }

        return true;
    }
}  // namespace tervis