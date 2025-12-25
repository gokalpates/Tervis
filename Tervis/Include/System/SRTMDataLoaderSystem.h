#include <Core/gceISystem.h>
#include <Core/gceServices.h>

namespace tervis
{
    class SRTMDataLoaderSystem : public gce::ISystem
    {
        public:
            SRTMDataLoaderSystem(gce::Services& services);
            ~SRTMDataLoaderSystem() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            void DrawSRTMDataFolderPathText();
            void SelectSRTMDataFolderPath();

            gce::LoggerService& m_LoggerService;
            gce::PathService& m_PathService;
            gce::DialogService& m_DialogService;

            std::filesystem::path m_SRTMDataFolderPath;
    };
}  // namespace tervis