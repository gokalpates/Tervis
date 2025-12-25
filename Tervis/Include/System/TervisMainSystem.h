#include <Core/gceISystem.h>
#include <Core/gceServices.h>

namespace tervis
{
    class TervisMainSystem : public gce::ISystem
    {
        public:
            TervisMainSystem(gce::Services& services);
            ~TervisMainSystem() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            gce::LoggerService& m_LoggerService;
            gce::PathService& m_PathService;
            gce::DialogService& m_DialogService;
    };
}  // namespace tervis