#pragma once

#include "Common/SRTMData.h"
#include "Common/WGS84BoundingBox2D.h"

namespace tervis
{
    class Terrain
    {
        public:
            Terrain();
            ~Terrain();

            void InitializeTerrain(const SRTMData* srtmData);

        private:
            void CalculateBoundingBox();

            const SRTMData* m_SRTMData;
            WGS84BoundingBox2D m_BoundingBox;
    };
}  // namespace tervis