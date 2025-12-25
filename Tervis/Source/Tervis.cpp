#include <Core/gceEntryPoint.h>

#include "Rendering/TervisRenderer.h"
#include "System/SRTMDataLoaderSystem.h"

namespace tervis
{
    class Tervis : public gce::Application
    {
        public:
            Tervis(gce::Services& services) : gce::Application(services)
            {
                SetRenderer(std::make_unique<TervisRenderer>(services));

                AddSystem(std::make_unique<SRTMDataLoaderSystem>(services));
            }

            ~Tervis() override
            {
            }

        private:
    };
}  // namespace tervis

std::unique_ptr<gce::Application> CreateClientApplication(gce::Services& services)
{
    return std::make_unique<tervis::Tervis>(services);
}