#pragma once

#include <Core/gceServices.h>

namespace tervis
{
    class TerrainPipeline
    {
        public:
            TerrainPipeline(gce::Services& services);
            ~TerrainPipeline();

            void Initialize(uint32_t framesInFlightCount);
            void Shutdown();

            void Draw(const VkCommandBuffer& commandBuffer, uint32_t currentFrame);

        private:
            void CreatePipelineLayout();
            void DestroyPipelineLayout();
            void CreatePipeline();
            void DestroyPipeline();
            void CreateCameraUniformBuffers(uint32_t framesInFlightCount);
            void DestroyCameraUniformBuffers();
            void UpdateCameraUniformBuffers(uint32_t currentFrame);

            gce::SceneService& m_SceneService;
            gce::GraphicsService& m_GraphicsService;
            gce::PathService& m_PathService;
            gce::ShaderService& m_ShaderService;
            gce::ResourceManagerService& m_ResourceManagerService;
            gce::CameraService& m_CameraService;

            VkPipelineLayout m_PipelineLayout;
            VkPipeline m_Pipeline;

            gce::NGpuBuffer m_CameraUniformBuffers;
    };
}  // namespace tervis