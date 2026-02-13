#include <Core/gceServices.h>
#include <Rendering/gceIRenderer.h>
#include <Rendering/Pipeline/gceUnlitTexturedPipeline.h>
#include <Rendering/Pipeline/gceUnlitColoredPipeline.h>
#include <Rendering/Pipeline/gceMousePickingPipeline.h>

#include "Rendering/Pipeline/TerrainPipeline.h"

namespace tervis
{
    class TervisRenderer : public gce::IRenderer
    {
        public:
            TervisRenderer(gce::Services& services);
            ~TervisRenderer() override = default;

            void Initialize() override;
            void Render() override;
            void Shutdown() override;

        private:
            void CreateRenderingPrimitives();
            void DestroyRenderingPrimitives();

            void CreateForwardPassAttachments();
            void DestroyForwardPassAttachments();
            void CreateMousePickingPassAttachments();
            void DestroyMousePickingPassAttachments();

            void RecreateSwapchain();

            // Command buffer recoding methods.
            void RecordCommandBuffer();

            void BarrierBeforeMousePickingDrawPass();
            void BeginMousePickingDrawPass();
            void EndMousePickingDrawPass();
            void BarrierBeforeMousePickingReadbackCopyPass();

            void BarrierBeforeForwardPass();
            void BeginForwardPass();
            void EndForwardPass();

            void BarrierBeforeSwapchainCopyPass();
            void BarrierAfterSwapchainCopyPass();

            gce::GraphicsService& m_GraphicsService;
            gce::LoggerService& m_LoggerService;
            gce::GUIService& m_GUIService;
            gce::DebugDrawService& m_DebugDrawService;
            gce::StateService& m_StateService;

            VkDevice m_Device;
            VkSwapchainKHR m_Swapchain;
            VkQueue m_GraphicsQueue;
            VkQueue m_PresentationQueue;

            uint64_t m_MaxWaitTime;
            uint32_t m_AcquiredImage;
            const uint32_t m_FramesInFlightCount;
            uint32_t m_CurrentFrame;

            std::vector<VkCommandBuffer> m_MainCommandBuffers;
            std::vector<VkFence> m_IsFrameDoneFences;
            std::vector<VkSemaphore> m_IsImageAcquiredSemaphores;
            std::vector<VkSemaphore> m_IsRenderingDoneSemaphores;

            gce::NGpuImage m_MousePickingPassIDAttachments;
            gce::NGpuImage m_MousePickingPassDepthAttachments;
            gce::NGpuImage m_ForwardPassColorAttachments;
            gce::NGpuImage m_ForwardPassDepthAttachments;

            gce::MousePickingPipeline m_MousePickingPipeline;
            gce::UnlitTexturedPipeline m_UnlitTexturedPipeline;
            gce::UnlitColoredPipeline m_UnlitColoredPipeline;
            TerrainPipeline m_TerrainPipeline;
    };
}  // namespace tervis