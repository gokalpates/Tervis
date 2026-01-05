#include "System/SRTMDataLoaderSystem.h"

namespace tervis
{
    SRTMDataLoaderSystem::SRTMDataLoaderSystem(gce::Services& services)
        : m_LoggerService(services.GetLoggerService()), m_PathService(services.GetPathService())
    {
    }

    SRTMDataLoaderSystem::~SRTMDataLoaderSystem()
    {
    }

    void SRTMDataLoaderSystem::Initialize()
    {
        auto srtmDataFolderPath = m_PathService.GetProjectDirectory() / "ClientAsset/SRTM";
        m_LoggerService.Info("Loading SRTM data from {}.", srtmDataFolderPath.string());

        LoadSRTMData(srtmDataFolderPath);

        auto topLeft = m_SRTMData.GetTopLeftCorner();

        m_LoggerService.Info("SRTM data loading complete.");
    }

    void SRTMDataLoaderSystem::Update()
    {
    }

    void SRTMDataLoaderSystem::Shutdown()
    {
    }

    void SRTMDataLoaderSystem::LoadSRTMData(const std::filesystem::path& folderPath)
    {
        for (const auto& entry : std::filesystem::directory_iterator(folderPath))
        {
            if (!entry.is_regular_file())
            {
                continue;
            }

            auto entryPath = entry.path();
            auto extension = entryPath.extension();

            entryPath.replace_extension();

            if (extension == ".tif")
            {
                m_SRTMData.LoadSRTMDataFromDisk(entryPath);

                m_LoggerService.Info("Loaded {}.", entryPath.string());
            }
        }
    }
}  // namespace tervis