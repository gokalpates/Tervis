#include "System/SRTMDataLoaderSystem.h"

#include "Core/gceMaterialKeys.h"

namespace tervis
{
    SRTMDataLoaderSystem::SRTMDataLoaderSystem(gce::Services& services)
        : m_LoggerService(services.GetLoggerService()),
          m_PathService(services.GetPathService()),
          m_ResourceManagerService(services.GetResourceManagerService()),
          m_GraphicsService(services.GetGraphicsService())
    {
    }

    SRTMDataLoaderSystem::~SRTMDataLoaderSystem()
    {
    }

    void SRTMDataLoaderSystem::Initialize()
    {
        LoadSRTMData();
        CreateQuadMesh();
        CreateSRTMMaterial();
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

    void SRTMDataLoaderSystem::CreateQuadMesh()
    {
        std::vector<float> vertices = {
            -0.5f, 0.5f,  0.0f, 0.f, 0.f, 0.f, 0.f, 0.f,  // 0 top-left
            0.5f,  0.5f,  0.0f, 0.f, 0.f, 0.f, 1.f, 0.f,  // 1 top-right
            -0.5f, -0.5f, 0.0f, 0.f, 0.f, 0.f, 0.f, 1.f,  // 2 bottom-left
            0.5f,  -0.5f, 0.0f, 0.f, 0.f, 0.f, 1.f, 1.f,  // 3 bottom-right
        };

        std::vector<uint32_t> indices = {2, 1, 0, 2, 3, 1};

        gce::Resource<gce::CpuMesh> srtmCpuMesh;
        srtmCpuMesh->SetVertices(vertices);
        srtmCpuMesh->SetIndices(indices);
        srtmCpuMesh->SetVertexStrideInBytes(8 * sizeof(float));

        constexpr auto srtmGpuMeshName = "SRTM_GpuMesh";
        m_ResourceManagerService.CreateGpuMesh(srtmGpuMeshName, srtmCpuMesh);
    }

    void SRTMDataLoaderSystem::CreateSRTMMaterial()
    {
        gce::Resource<gce::CpuImage> srtmCpuImage;
        srtmCpuImage->Create(m_SRTMData.GetSize(), gce::PixelFormat::R16_Unorm);
        srtmCpuImage->SetData(m_SRTMData.GetHeights());

        constexpr auto srtmGpuImageName = "SRTM_GpuImage";
        auto& srtmGpuImage = m_ResourceManagerService.CreateGpuImage(srtmGpuImageName, srtmCpuImage, false);
        m_GraphicsService.UpdateImageBindlessDescriptorSet(*srtmGpuImage);

        constexpr auto srtmMaterialName = "SRTM_Material";
        auto& srtmMaterial = m_ResourceManagerService.CreateMaterial(srtmMaterialName);

        srtmMaterial->SetTexture(gce::MaterialKeys::BaseColorMap, srtmGpuImageName);
    }
}  // namespace tervis