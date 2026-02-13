#include <Core/gceISystem.h>
#include <Core/gceServices.h>

#include "Service/ClientServices.h"

namespace tervis
{
    class SRTMDataLoaderSystem : public gce::ISystem
    {
        public:
            SRTMDataLoaderSystem(gce::Services& services, ClientServices& clientServices);
            ~SRTMDataLoaderSystem() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            void LoadSRTMData();

            gce::LoggerService& m_LoggerService;
            gce::PathService& m_PathService;
            SRTMService& m_SRTMService;
    };
}  // namespace tervis