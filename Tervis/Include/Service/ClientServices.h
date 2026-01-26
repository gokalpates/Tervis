#pragma once

#include <Core/gceServices.h>

#include "Service/SRTMService.h"
#include "Service/ChunkCacheService.h"

namespace tervis
{
    class ClientServices
    {
        public:
            ClientServices(gce::Services& services);
            ~ClientServices();

            void Initialize();
            void Shutdown();

            SRTMService& GetSRTMService();
            ChunkCacheService& GetChunkCacheService();

        private:
            SRTMService m_SRTMDataService;
            ChunkCacheService m_ChunkCacheService;
    };
}  // namespace tervis