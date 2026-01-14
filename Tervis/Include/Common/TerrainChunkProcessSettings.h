#pragma once

namespace tervis
{
    struct TerrainChunkProcessSettings
    {
            TerrainChunkProcessSettings() : m_MinimumHeight(-500.0), m_MaximumHeight(9000.0)
            {
            }

            double m_MinimumHeight;
            double m_MaximumHeight;
    };
}  // namespace tervis