#pragma once

#include <Core/gceServices.h>

#include "Service/SRTMService.h"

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

        private:
            SRTMService m_SRTMDataService;
    };
}  // namespace tervis