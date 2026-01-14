#include "Common/Terrain.h"

namespace tervis
{
    Terrain::Terrain() : m_SRTMData(nullptr)
    {
    }

    Terrain::~Terrain()
    {
    }

    void Terrain::InitializeTerrain(const SRTMData* srtmData)
    {
        m_SRTMData = srtmData;

        CalculateBoundingBox();
    }

    void Terrain::CalculateBoundingBox()
    {
        m_BoundingBox = m_SRTMData->GetBoundingBox();
    }
}  // namespace tervis