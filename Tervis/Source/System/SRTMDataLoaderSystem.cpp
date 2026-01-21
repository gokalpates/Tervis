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
          m_SimulationStateService(services.GetSimulationStateService()),
          m_Terrain(services.GetLoggerService(), services.GetWindowService())
    {
    }

    SRTMDataLoaderSystem::~SRTMDataLoaderSystem()
    {
    }

    void SRTMDataLoaderSystem::Initialize()
    {
        LoadSRTMData();
        CreateTerrainChunks();
    }

    void SRTMDataLoaderSystem::Update()
    {
        auto* activeCamera = m_CameraService.GetActiveCamera();
        m_Terrain.Traverse(activeCamera);

        DrawTerrain();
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

        m_Terrain.Initialize(&m_SRTMData);
    }

    void SRTMDataLoaderSystem::CreateTerrainChunks()
    {
        uint32_t zoom = 13;
        std::pair<uint32_t, uint32_t> rangeX;
        std::pair<uint32_t, uint32_t> rangeY;

        WGS84BoundingBox2D area;
        area.m_TopLeftCorner = WGS84Point2D(26.182043, 38.552688);
        area.m_BottomRightCorner = WGS84Point2D(26.309666, 38.468870);

        coordinateConverter::GetTilesAtZoom(area, zoom, rangeX, rangeY);

        for (uint32_t y = rangeY.first; y <= rangeY.second; y++)
        {
            for (uint32_t x = rangeX.first; x <= rangeX.second; x++)
            {
                m_Terrain.TryGenerateChunk(Tile(zoom, x, y));
            }
        }
    }

    void SRTMDataLoaderSystem::DrawTerrain()
    {
        constexpr float vertexSize = 10.f;
        constexpr glm::vec4 vertexColor = glm::vec4(0.f, 1.f, 0.f, 1.f);
        constexpr glm::vec4 lineColor = glm::vec4(1.f, 0.f, 0.f, 1.f);

        const auto& allChunks = m_Terrain.GetAllChunks();
        const auto& visibleChunks = m_Terrain.GetVisibleChunks();

        for (auto& visibleChunk : visibleChunks)
        {
            const auto& chunk = allChunks.at(visibleChunk);

            m_DebugDrawService.BeginPoints();

            const auto& mesh = chunk.GetMesh();
            for (auto& vertex : mesh)
            {
                m_DebugDrawService.Vertex(vertex, vertexSize, vertexColor);
            }

            m_DebugDrawService.End();

            const auto& boundingBox = chunk.GetBoundingBox();
            m_DebugDrawService.SetColor(lineColor);
            m_DebugDrawService.DrawAlignedBox(boundingBox.m_Minimum, boundingBox.m_Maximum);
        }

        auto srtmBoundingBox = m_SRTMData.GetBoundingBox();
        auto srtmTopLeftWebMercator = coordinateConverter::ToWebMercator({srtmBoundingBox.m_TopLeftCorner.m_LongitudeInDegrees, srtmBoundingBox.m_TopLeftCorner.m_LatitudeInDegrees, 0.0});
        auto srtmBottomRightWebmercator =
            coordinateConverter::ToWebMercator({srtmBoundingBox.m_BottomRightCorner.m_LongitudeInDegrees,
                                                srtmBoundingBox.m_BottomRightCorner.m_LatitudeInDegrees, 0.0});

        auto srtmTopLeftGL = coordinateConverter::ToGL(srtmTopLeftWebMercator);
        auto srtmBottomRightGL = coordinateConverter::ToGL(srtmBottomRightWebmercator);
        m_DebugDrawService.SetColor(glm::vec4(1.0, 1.0, 0.0, 1.0));
        m_DebugDrawService.SetSize(10.f);
        m_DebugDrawService.DrawAlignedBox(srtmTopLeftGL, srtmBottomRightGL);
        m_DebugDrawService.SetSize(1.f);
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
                const auto& chunks = m_Terrain.GetAllChunks();

                auto boundingBoxWgs84 = coordinateConverter::ToWGS84BoundingBox2D(chunks.begin()->first);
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