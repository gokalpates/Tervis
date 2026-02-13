#include <Core/gceEntryPoint.h>

#include "Rendering/TervisRenderer.h"
#include "Service/ClientServices.h"

#include "System/SRTMDataLoaderSystem.h"
#include "System/QuadTreeSystem.h"
#include "System/TervisEditorSystem.h"

namespace tervis
{
    class Tervis : public gce::Application
    {
        public:
            Tervis(gce::Services& engineServices) : gce::Application(engineServices), m_ClientServices(engineServices)
            {
                m_ClientServices.Initialize();

                SetRenderer(std::make_unique<TervisRenderer>(engineServices));
            }

            ~Tervis() override
            {
                m_ClientServices.Shutdown();
            }

            void RegisterClientSystems(gce::Services& engineServices) override
            {
                constexpr auto runInBoth = gce::SimulationState::Idle | gce::SimulationState::Running;
                AddSystem(std::make_unique<SRTMDataLoaderSystem>(engineServices, m_ClientServices), runInBoth);
                AddSystem(std::make_unique<QuadTreeSystem>(engineServices, m_ClientServices), runInBoth);
                AddSystem(std::make_unique<TervisEditorSystem>(engineServices, m_ClientServices), runInBoth);
            }

        private:
            ClientServices m_ClientServices;
    };
}  // namespace tervis

std::unique_ptr<gce::Application> CreateClientApplication(gce::Services& engineServices)
{
    return std::make_unique<tervis::Tervis>(engineServices);
}