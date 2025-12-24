#include <Core/gceEntryPoint.h>

#include <Rendering/gceDefaultRenderer.h>

namespace tervis
{
    class Tervis : public gce::Application
    {
        public:
            Tervis(gce::Services& services) : gce::Application(services)
            {
                SetRenderer(std::make_unique<gce::DefaultRenderer>(services));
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