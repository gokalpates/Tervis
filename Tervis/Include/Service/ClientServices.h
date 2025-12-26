#pragma once

#include "Service/SRTMDataService.h"

namespace tervis
{
    class ClientServices
    {
        public:
            ClientServices();
            ~ClientServices();

            void Initialize();
            void Shutdown();

            SRTMDataService& GetSRTMDataService();

        private:
            SRTMDataService m_SRTMDataService;
    };
}  // namespace tervis