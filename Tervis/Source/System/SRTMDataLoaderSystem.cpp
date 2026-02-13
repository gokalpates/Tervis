#include "System/SRTMDataLoaderSystem.h"

#include <filesystem>
#include <regex>

namespace tervis
{
    SRTMDataLoaderSystem::SRTMDataLoaderSystem(gce::Services& services, ClientServices& clientServices)
        : m_LoggerService(services.GetLoggerService()),
          m_PathService(services.GetPathService()),
          m_SRTMService(clientServices.GetSRTMService())
    {
    }

    SRTMDataLoaderSystem::~SRTMDataLoaderSystem()
    {
    }

    void SRTMDataLoaderSystem::Initialize()
    {
        LoadSRTMData();
    }

    void SRTMDataLoaderSystem::Update()
    {

    }

    void SRTMDataLoaderSystem::Shutdown()
    {
    }

    void SRTMDataLoaderSystem::LoadSRTMData()
    {
        std::regex pattern(R"(srtm_\d+_\d+\.tif)");
        auto directory = m_PathService.GetProjectDirectory() / "ClientAsset" / "SRTM";

        for (const auto& entry : std::filesystem::directory_iterator(directory))
        {
            if (!entry.is_regular_file())
            {
                continue;
            }

            const std::string filename = entry.path().filename().string();

            if (std::regex_match(filename, pattern))
            {
                auto pathWithoutExtension = entry.path();
                pathWithoutExtension.replace_extension();

                m_LoggerService.Info("Found {}", pathWithoutExtension.string());

                m_SRTMService.LoadSRTMDataFromDisk(pathWithoutExtension);
            }
        }
    }
}  // namespace tervis