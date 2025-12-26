#pragma once

#include "Service/SRTMDataService.h"

namespace tervis
{
    class Services
    {
        public:
            Services();
            ~Services();

            void Initialize();
            void Shutdown();

            SRTMDataService& GetSRTMDataService();

        private:
            SRTMDataService m_SRTMDataService;
    };
}  // namespace tervis