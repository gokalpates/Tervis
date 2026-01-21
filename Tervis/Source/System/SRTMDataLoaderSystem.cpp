#include "System/SRTMDataLoaderSystem.h"

#include <imgui.h>

#include <Core/gceMaterialKeys.h>
#include <Feature/Camera/EditorCamera.h>

#include "Common/CoordinateConverter.h"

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
        if (!m_SRTMData.LoadSRTMDataFromDisk(m_PathService.GetProjectDirectory() / "ClientAsset/SRTM/srtm_42_05"))
        {
            m_LoggerService.Info("Could not load SRTM data.");
        }
    }
}  // namespace tervis