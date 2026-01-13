#include "System/SRTMDataLoaderSystem.h"

#include <imgui.h>

#include <Core/gceMaterialKeys.h>

#include "Common/CoordinateConverter.h"

namespace tervis
{
    SRTMDataLoaderSystem::SRTMDataLoaderSystem(gce::Services& services)
        : m_LoggerService(services.GetLoggerService()),
          m_PathService(services.GetPathService()),
          m_ResourceManagerService(services.GetResourceManagerService()),
          m_GraphicsService(services.GetGraphicsService()),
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
        CreateTerrainChunk();
    }

    void SRTMDataLoaderSystem::Update()
    {
        const auto& chunkMesh = m_TerrainChunk.GetChunkMesh();
        for (const auto& debugTerrainVertex : chunkMesh)
        {
            m_DebugDrawService.DrawPoint(debugTerrainVertex, 5.f, glm::vec4(1.f, 0.f, 1.f, 1.f));
        }

        DrawMoveToTerrainChunkPanel();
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
        TerrainChunkCreateSettings settings;
        settings.m_TopLeftCorner = WGS84Point2D(26.182043, 38.552688);
        settings.m_BottomRightCorner = WGS84Point2D(26.309666, 38.468870);
        settings.m_SampleSize = glm::uvec2(128u, 128u);

        if (m_TerrainChunk.GenerateChunk(settings, m_SRTMData))
        {
            m_LoggerService.Info("Could not create terrain chunk.");
        }
    }

    void SRTMDataLoaderSystem::DrawMoveToTerrainChunkPanel()
    {
        if (ImGui::Begin("Move to terrain chunk."))
        {
            if (ImGui::Button("Go"))
            {
                auto location = m_TerrainChunk.GetBoundingBox().m_Minimum;

                auto* activeCamera = m_CameraService.GetActiveCamera();
                activeCamera->SetCameraPosition(location);
            }

            ImGui::End();
        }
    }
}  // namespace tervis