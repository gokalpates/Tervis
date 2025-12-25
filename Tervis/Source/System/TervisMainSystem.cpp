#include "System/TervisMainSystem.h"

#include <imgui.h>

namespace tervis
{
    TervisMainSystem::TervisMainSystem(gce::Services& services)
        : m_LoggerService(services.GetLoggerService()),
          m_PathService(services.GetPathService()),
          m_DialogService(services.GetDialogService())
    {
    }

    TervisMainSystem::~TervisMainSystem()
    {
    }

    void TervisMainSystem::Initialize()
    {
        m_LoggerService.Info("Initialize tervis main system.");
    }

    void TervisMainSystem::Update()
    {
        if (ImGui::Begin("SRTM Data Loader"))
        {
            if (ImGui::Button("Load SRTM Data"))
            {
                auto folderPath = m_DialogService.SelectFolder("Load SRTM Data", m_PathService.GetProjectDirectory().string());
            }

            ImGui::End();
        }
    }

    void TervisMainSystem::Shutdown()
    {
        m_LoggerService.Info("Shutdown tervis main system.");
    }
}  // namespace tervis