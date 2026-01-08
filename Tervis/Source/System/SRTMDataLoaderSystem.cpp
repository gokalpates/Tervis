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
        auto srtmDataFolderPath = m_PathService.GetProjectDirectory() / "ClientAsset/SRTM";
        m_LoggerService.Info("Loading SRTM data from {}.", srtmDataFolderPath.string());

        LoadSRTMData(srtmDataFolderPath);

        m_LoggerService.Info("SRTM data loading complete.");

        CreateQuadGpuMesh();
        CreateSRTMTexture();
    }

    void SRTMDataLoaderSystem::Update()
    {
    }

    void SRTMDataLoaderSystem::Shutdown()
    {
    }

    void SRTMDataLoaderSystem::LoadSRTMData(const std::filesystem::path& folderPath)
    {
        for (const auto& entry : std::filesystem::directory_iterator(folderPath))
        {
            if (!entry.is_regular_file())
            {
                continue;
            }

            auto entryPath = entry.path();
            auto extension = entryPath.extension();

            entryPath.replace_extension();

            if (extension == ".tif")
            {
                m_SRTMData.LoadSRTMDataFromDisk(entryPath);

                m_LoggerService.Info("Loaded {}.", entryPath.string());
            }
        }
    }

    void SRTMDataLoaderSystem::CreateQuadGpuMesh()
    {
        std::vector<float> vertices = {
            // position          // normal           // uv
            -0.5f, 0.5f,  0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,  // top-left
            0.5f,  0.5f,  0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f,  // top-right
            0.5f,  -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,  // bottom-right
            -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f   // bottom-left

        };

        std::vector<uint32_t> indices = {0, 2, 1, 2, 0, 3};

        gce::Resource<gce::CpuMesh> quadMesh;
        quadMesh->SetVertices(vertices);
        quadMesh->SetIndices(indices);
        quadMesh->SetVertexStrideInBytes(8 * sizeof(float));

        m_ResourceManagerService.CreateGpuMesh("QuadMesh", quadMesh);
    }

    void SRTMDataLoaderSystem::CreateSRTMTexture()
    {
        gce::Resource<gce::CpuImage> image;
        image->Create(m_SRTMData.GetSize(), gce::PixelFormat::R16_Snorm);
        image->SetData(m_SRTMData.GetData());

        constexpr auto kMaterialName = "SRTMMaterial";
        constexpr auto kSrtmTextureName = "SRTMTexture";

        auto& gpuImage = m_ResourceManagerService.CreateGpuImage(kSrtmTextureName, image, false);
        m_GraphicsService.UpdateImageBindlessDescriptorSet(*gpuImage);

        auto& material = m_ResourceManagerService.CreateMaterial(kMaterialName);
        material->SetTexture(gce::MaterialKeys::BaseColorMap, kSrtmTextureName);
    }
}  // namespace tervis