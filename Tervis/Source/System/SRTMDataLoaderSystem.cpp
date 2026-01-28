#include "System/SRTMDataLoaderSystem.h"

#include <filesystem>
#include <regex>

#include <imgui.h>

#include <Feature/Camera/EditorCamera.h>

#include "Common/CoordinateConverter.h"

namespace tervis
{
    SRTMDataLoaderSystem::SRTMDataLoaderSystem(gce::Services& services, ClientServices& clientServices)
        : m_LoggerService(services.GetLoggerService()),
          m_PathService(services.GetPathService()),
          m_DebugDrawService(services.GetDebugDrawService()),
          m_CameraService(services.GetCameraService()),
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
        DrawSRTMCameraNavigationPanel();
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

    void SRTMDataLoaderSystem::DrawSRTMCameraNavigationPanel()
    {
        if (ImGui::Begin("SRTM Camera Navigation Panel"))
        {
            gce::ICamera* activeCamera = m_CameraService.GetActiveCamera();
            gce::EditorCamera* editorCamera = reinterpret_cast<gce::EditorCamera*>(activeCamera);

            if (ImGui::Button("Go to Data"))
            {
                auto srtmBoundingBox = m_SRTMService.GetAllData().front().GetBoundingBox();
                auto topLeftWebMercator =
                    coordinateConverter::ToWebMercator({srtmBoundingBox.m_TopLeftCorner.m_LongitudeInDegrees,
                                                        srtmBoundingBox.m_TopLeftCorner.m_LatitudeInDegrees, 0.0});
                auto topLeftGL = coordinateConverter::ToGL(topLeftWebMercator);

                editorCamera->SetCameraPosition(topLeftGL);
                editorCamera->SetCameraSpeed(50'000.0);
                editorCamera->SetCameraFar(1'000'000.0);
            }

            if (ImGui::Button("Go to Bug Area"))
            {
                constexpr glm::dvec3 bugArea = glm::dvec3(3339500.841063, 200.0, -4329868.716513);
                constexpr glm::dvec3 direction = glm::dvec3(0.0, 0.0, -1.0);

                editorCamera->SetCameraPosition(bugArea);
                editorCamera->SetCameraDirection(direction);
                editorCamera->SetCameraSpeed(50'000.0);
                editorCamera->SetCameraFar(1'000'000.0);
            }

            ImGui::End();
        }
    }
}  // namespace tervis