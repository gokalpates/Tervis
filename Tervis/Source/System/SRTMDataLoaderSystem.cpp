#include "System/SRTMDataLoaderSystem.h"

#include <imgui.h>

#include <Core/gceMaterialKeys.h>
#include <Feature/Camera/EditorCamera.h>

#include "Common/CoordinateConverter.h"

namespace tervis
{
    SRTMDataLoaderSystem::SRTMDataLoaderSystem(gce::Services& services)
        : m_LoggerService(services.GetLoggerService()),
          m_PathService(services.GetPathService()),
          m_ResourceManagerService(services.GetResourceManagerService()),
          m_GraphicsService(services.GetGraphicsService()),
          m_DebugDrawService(services.GetDebugDrawService()),
          m_CameraService(services.GetCameraService()),
          m_SimulationStateService(services.GetSimulationStateService())
    {
    }

    SRTMDataLoaderSystem::~SRTMDataLoaderSystem()
    {
    }

    void SRTMDataLoaderSystem::Initialize()
    {
        LoadSRTMData();
        CreateTerrainChunk();
    }

    void SRTMDataLoaderSystem::Update()
    {
        DrawTerrainChunkVertices();
        DrawCameraCheatPanel();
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

    void SRTMDataLoaderSystem::CreateTerrainChunk()
    {
        TerrainChunkCreateSettings createSettings;
        createSettings.m_TopLeftCorner = WGS84Point2D(26.182043, 38.552688);
        createSettings.m_BottomRightCorner = WGS84Point2D(26.309666, 38.468870);
        createSettings.m_SampleSize = glm::uvec2(128u, 128u);

        TerrainChunkProcessSettings processSettings;

        if (!m_TerrainChunk.GenerateChunk(createSettings, processSettings, &m_SRTMData))
        {
            m_LoggerService.Info("Could not create terrain chunk.");
        }
    }

    void SRTMDataLoaderSystem::DrawTerrainChunkVertices()
    {
        const auto& chunkMesh = m_TerrainChunk.GetChunkMesh();
        for (const auto& debugTerrainVertex : chunkMesh)
        {
            m_DebugDrawService.DrawPoint(debugTerrainVertex, 5.f, glm::vec4(1.f, 0.f, 1.f, 1.f));
        }

        m_DebugDrawService.SetColor(glm::vec4(1.0, 0.0, 0.0, 1.f));

        const auto& boundingBox = m_TerrainChunk.GetBoundingBox();
        m_DebugDrawService.DrawAlignedBox(boundingBox.m_Minimum, boundingBox.m_Maximum);
    }

    void SRTMDataLoaderSystem::DrawCameraCheatPanel()
    {
        if (ImGui::Begin("Camera Cheat Panel"))
        {
            auto* activeCamera = m_CameraService.GetActiveCamera();

            bool isEditor = m_SimulationStateService.GetCurrentState() == gce::SimulationState::Idle;

            if (ImGui::Button("Set Camera Properties"))
            {
                if (!isEditor)
                {
                    m_LoggerService.Info("Could not set editor camera. Are u sure you are in idle mode?");
                }

                auto* editorCamera = reinterpret_cast<gce::EditorCamera*>(activeCamera);
                editorCamera->SetCameraFar(22'000.0);
                editorCamera->SetCameraSpeed(1000.0);
            }

            if (ImGui::Button("Go to Terrain Chunk"))
            {
                auto location = m_TerrainChunk.GetBoundingBox().m_Minimum;
                activeCamera->SetCameraPosition(location);
            }

            ImGui::End();
        }
    }
}  // namespace tervis