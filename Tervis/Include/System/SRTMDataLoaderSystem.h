#include <Core/gceISystem.h>
#include <Core/gceServices.h>

#include "Common/SRTMData.h"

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
            void LoadSRTMData(const std::filesystem::path& folderPath);
            void CreateQuadGpuMesh();
            void CreateSRTMTexture();

            gce::LoggerService& m_LoggerService;
            gce::PathService& m_PathService;
            gce::ResourceManagerService& m_ResourceManagerService;
            gce::GraphicsService& m_GraphicsService;

            SRTMData m_SRTMData;
    };
}  // namespace tervis