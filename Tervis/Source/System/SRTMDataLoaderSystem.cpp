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
        Uint32 zoom = 14;

        std::pair<uint32_t, uint32_t> rangeX;
        std::pair<uint32_t, uint32_t> rangeY;

        WGS84BoundingBox2D area;
        area.m_TopLeftCorner = WGS84Point2D(26.182043, 38.552688);
        area.m_BottomRightCorner = WGS84Point2D(26.309666, 38.468870);

        coordinateConverter::GetTilesAtZoom(area, zoom, rangeX, rangeY);

        TerrainChunkCreateSettings createSettings;
        createSettings.m_Tile = Tile(zoom, rangeX.first, rangeY.first);
        createSettings.m_GridSize = 128u;

        TerrainChunkProcessSettings processSettings;

        if (!m_TerrainChunk.Generate(createSettings, processSettings, &m_SRTMData))
        {
            m_LoggerService.Info("Could not create terrain chunk.");
        }
    }

    void SRTMDataLoaderSystem::DrawTerrainChunkVertices()
    {
        const auto& chunkMesh = m_TerrainChunk.GetMesh();
        for (const auto& debugTerrainVertex : chunkMesh)
        {
            m_DebugDrawService.DrawPoint(debugTerrainVertex, 5.f, glm::vec4(1.f, 0.f, 1.f, 1.f));
        }

        m_DebugDrawService.SetColor(glm::vec4(1.f, 0.f, 0.f, 1.f));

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
                auto boundingBoxWgs84 = coordinateConverter::ToWGS84BoundingBox2D(m_TerrainChunk.GetTile());
                auto sample = m_SRTMData.TrySample(boundingBoxWgs84.m_TopLeftCorner, SRTMData::SampleMode::Bilinear);
                auto topLeftWebMercator = coordinateConverter::ToWebMercator(sample.value());
                auto topLeftGL = coordinateConverter::ToGL(topLeftWebMercator);
                topLeftGL.y = -500.0;

                activeCamera->SetCameraPosition(topLeftGL);
            }

            ImGui::End();
        }
    }
}  // namespace tervis