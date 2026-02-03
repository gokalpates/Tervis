#include "System/TervisEditorSystem.h"

#include <imgui.h>

#include <Feature/Camera/EditorCamera.h>

#include "Common/CoordinateConverter.h"

namespace tervis
{
    TervisEditorSystem::TervisEditorSystem(gce::Services& services, ClientServices& clientServices)
        : m_CameraService(services.GetCameraService()),
          m_SRTMService(clientServices.GetSRTMService())
    {
    }

    TervisEditorSystem::~TervisEditorSystem()
    {
    }

    void TervisEditorSystem::Initialize()
    {
    }

    void TervisEditorSystem::Update()
    {
        DrawSRTMCameraNavigationPanel();
    }

    void TervisEditorSystem::Shutdown()
    {
    }

    void TervisEditorSystem::DrawSRTMCameraNavigationPanel()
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