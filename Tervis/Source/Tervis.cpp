#include <Core/gceEntryPoint.h>

#include "Service/Services.h"
#include "Rendering/TervisRenderer.h"
#include "System/SRTMDataLoaderSystem.h"

namespace tervis
{
    class Tervis : public gce::Application
    {
        public:
            Tervis(gce::Services& services) : gce::Application(services)
            {
                m_Services.Initialize();

                SetRenderer(std::make_unique<TervisRenderer>(services));
                AddSystem(std::make_unique<SRTMDataLoaderSystem>(services));
            }

            ~Tervis() override
            {
                m_Services.Shutdown();
            }

        private:
            Services m_Services;
    };
}  // namespace tervis

std::unique_ptr<gce::Application> CreateClientApplication(gce::Services& services)
{
    return std::make_unique<tervis::Tervis>(services);
}