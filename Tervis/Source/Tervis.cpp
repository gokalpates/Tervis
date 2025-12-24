#include <Core/gceEntryPoint.h>

#include <Rendering/gceDefaultRenderer.h>

#include "System/TervisMainSystem.h"

namespace tervis
{
    class Tervis : public gce::Application
    {
        public:
            Tervis(gce::Services& services) : gce::Application(services)
            {
                SetRenderer(std::make_unique<gce::DefaultRenderer>(services));

                AddSystem(std::make_unique<TervisMainSystem>(services));
            }

            ~Tervis() override
            {
            }
    };
}  // namespace tervis

std::unique_ptr<gce::Application> CreateClientApplication(gce::Services& services)
{
    return std::make_unique<tervis::Tervis>(services);
}