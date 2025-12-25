#include "System/SRTMDataLoaderSystem.h"

#include <imgui.h>

namespace tervis
{
    SRTMDataLoaderSystem::SRTMDataLoaderSystem(gce::Services& services)
        : m_LoggerService(services.GetLoggerService()),
          m_PathService(services.GetPathService()),
          m_DialogService(services.GetDialogService())
    {
    }

    SRTMDataLoaderSystem::~SRTMDataLoaderSystem()
    {
    }

    void SRTMDataLoaderSystem::Initialize()
    {
        m_LoggerService.Info("Initialize tervis main system.");
    }

    void SRTMDataLoaderSystem::Update()
    {
        if (ImGui::Begin("SRTM Data Loader"))
        {
            DrawSRTMDataFolderPathText();

            ImGui::Separator();

            if (ImGui::Button("Select SRTM data folder"))
            {
                SelectSRTMDataFolderPath();
            }

            ImGui::End();
        }
    }

    void SRTMDataLoaderSystem::Shutdown()
    {
        m_LoggerService.Info("Shutdown tervis main system.");
    }

    void SRTMDataLoaderSystem::DrawSRTMDataFolderPathText()
    {
        if (m_SRTMDataFolderPath.empty())
        {
            ImGui::TextDisabled("No SRTM data folder specified.");
        }
        else
        {
            ImGui::TextDisabled("SRTM data folder is: %s", m_SRTMDataFolderPath.string().c_str());
        }
    }

    void SRTMDataLoaderSystem::SelectSRTMDataFolderPath()
    {
        auto projectDirectory = m_PathService.GetProjectDirectory().string();

        auto selectFolder = m_DialogService.SelectFolder("Load SRTM Data", m_PathService.GetProjectDirectory().string());
        if (!selectFolder)
        {
            return;
        }

        auto selectedFolderPath = selectFolder.value();
        if (!m_PathService.IsInsideProjectDirectory(selectedFolderPath))
        {
            m_DialogService.Message("GCE", "Selected folder path is not under project path.");
            return;
        }

        m_SRTMDataFolderPath = selectedFolderPath;
    }
}  // namespace tervis