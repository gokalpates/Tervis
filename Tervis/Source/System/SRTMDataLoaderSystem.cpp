#include "System/SRTMDataLoaderSystem.h"

#include <filesystem>
#include <regex>

#include <imgui.h>

#include <Feature/Camera/EditorCamera.h>

#include "Common/CoordinateConverter.h"

namespace tervis
{
    SRTMDataLoaderSystem::SRTMDataLoaderSystem(gce::Services& services)
        : m_LoggerService(services.GetLoggerService()),
          m_PathService(services.GetPathService()),
          m_DebugDrawService(services.GetDebugDrawService()),
          m_CameraService(services.GetCameraService())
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
        DrawSRTMCameraNavigationPanel();
        DrawSRTMBoundingBoxes();
    }

    void SRTMDataLoaderSystem::Shutdown()
    {
    }

    void SRTMDataLoaderSystem::LoadSRTMData()
    {
        std::vector<std::filesystem::path> srtmDataPaths;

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
                srtmDataPaths.push_back(pathWithoutExtension);
            }
        }
    }

    void SRTMDataLoaderSystem::DrawSRTMBoundingBoxes()
    {
        m_SRTMData.DrawBoundingBox(m_DebugDrawService);
    }

    void SRTMDataLoaderSystem::DrawSRTMCameraNavigationPanel()
    {
        if (ImGui::Begin("SRTM Camera Navigation Panel"))
        {
            gce::ICamera* activeCamera = m_CameraService.GetActiveCamera();
            gce::EditorCamera* editorCamera = reinterpret_cast<gce::EditorCamera*>(activeCamera);

            if (ImGui::Button("Go to Data"))
            {
                auto srtmBoundingBox = m_SRTMData.GetBoundingBox();
                auto topLeftWebMercator =
                    coordinateConverter::ToWebMercator({srtmBoundingBox.m_TopLeftCorner.m_LongitudeInDegrees,
                                                        srtmBoundingBox.m_TopLeftCorner.m_LatitudeInDegrees, 0.0});
                auto topLeftGL = coordinateConverter::ToGL(topLeftWebMercator);

                editorCamera->SetCameraPosition(topLeftGL);
                editorCamera->SetCameraSpeed(50'000.0);
                editorCamera->SetCameraFar(1'000'000.0);
            }

            ImGui::End();
        }
    }
}  // namespace tervis