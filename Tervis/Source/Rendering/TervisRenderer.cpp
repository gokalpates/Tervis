#include "Rendering/TervisRenderer.h"

#include <Core/gceException.h>

namespace tervis
{
    TervisRenderer::TervisRenderer(gce::Services& services)
        : m_GraphicsService(services.GetGraphicsService()),
          m_LoggerService(services.GetLoggerService()),
          m_GUIService(services.GetGUIService()),
          m_DebugDrawService(services.GetDebugDrawService()),
          m_StateService(services.GetStateService()),
          m_Device(m_GraphicsService.GetLogicalDevice()),
          m_Swapchain(m_GraphicsService.GetSwapchain()),
          m_GraphicsQueue(m_GraphicsService.GetGraphicsQueue()),
          m_PresentationQueue(m_GraphicsService.GetPresentationQueue()),
          m_MaxWaitTime(std::numeric_limits<uint64_t>::max()),
          m_AcquiredImage(std::numeric_limits<uint32_t>::max()),
          m_FramesInFlightCount(3u),
          m_CurrentFrame(0u),
          m_MainCommandBuffers({}),
          m_IsFrameDoneFences({}),
          m_IsImageAcquiredSemaphores({}),
          m_IsRenderingDoneSemaphores({}),
          m_MousePickingPipeline(services),
          m_UnlitTexturedPipeline(services),
          m_UnlitColoredPipeline(services),
          m_TerrainPipeline(services)

    {
    }

    void TervisRenderer::Initialize()
    {
        m_GraphicsService.SetDeletionDelayAmountInFrames(2u * m_FramesInFlightCount);

        CreateRenderingPrimitives();
        CreateMousePickingPassAttachments();
        CreateForwardPassAttachments();

        m_MousePickingPipeline.Initialize(m_FramesInFlightCount);
        m_UnlitTexturedPipeline.Initialize(m_FramesInFlightCount);
        m_UnlitColoredPipeline.Initialize(m_FramesInFlightCount);
        m_TerrainPipeline.Initialize(m_FramesInFlightCount);
        m_DebugDrawService.Initialize(VK_FORMAT_R8G8B8A8_UNORM, VK_FORMAT_D32_SFLOAT, m_FramesInFlightCount);
    }

    void TervisRenderer::Render()
    {
        vkWaitForFences(m_Device, 1u, &m_IsFrameDoneFences[m_CurrentFrame], VK_TRUE, m_MaxWaitTime);

        VkResult result = vkAcquireNextImageKHR(m_Device, m_Swapchain, m_MaxWaitTime,
                                                m_IsImageAcquiredSemaphores[m_CurrentFrame], VK_NULL_HANDLE, &m_AcquiredImage);
        if (result == VK_ERROR_OUT_OF_DATE_KHR)
        {
            RecreateSwapchain();
            return;
        }

        vkResetFences(m_Device, 1u, &m_IsFrameDoneFences[m_CurrentFrame]);

        vkResetCommandBuffer(m_MainCommandBuffers[m_CurrentFrame], 0u);
        RecordCommandBuffer();

        VkPipelineStageFlags waitStages[] = {VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};

        VkSubmitInfo submitInfo = {};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.pNext = nullptr;
        submitInfo.commandBufferCount = 1u;
        submitInfo.pCommandBuffers = &m_MainCommandBuffers[m_CurrentFrame];
        submitInfo.waitSemaphoreCount = 1u;
        submitInfo.pWaitSemaphores = &m_IsImageAcquiredSemaphores[m_CurrentFrame];
        submitInfo.pWaitDstStageMask = waitStages;
        submitInfo.signalSemaphoreCount = 1u;
        submitInfo.pSignalSemaphores = &m_IsRenderingDoneSemaphores[m_CurrentFrame];

        m_GraphicsService.BeginQueueLabel(m_GraphicsQueue, "GraphicsQueueSubmition", glm::vec4(0.f, 0.f, 1.f, 1.f));
        vkQueueSubmit(m_GraphicsQueue, 1u, &submitInfo, m_IsFrameDoneFences[m_CurrentFrame]);
        m_GraphicsService.EndQueueLabel(m_GraphicsQueue);

        VkPresentInfoKHR presentInfo = {};
        presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
        presentInfo.pNext = nullptr;
        presentInfo.swapchainCount = 1u;
        presentInfo.pSwapchains = &m_Swapchain;
        presentInfo.pImageIndices = &m_AcquiredImage;
        presentInfo.waitSemaphoreCount = 1u;
        presentInfo.pWaitSemaphores = &m_IsRenderingDoneSemaphores[m_CurrentFrame];

        m_GraphicsService.BeginQueueLabel(m_PresentationQueue, "PresentationQueueSubmition", glm::vec4(0.f, 1.f, 0.f, 1.f));
        result = vkQueuePresentKHR(m_PresentationQueue, &presentInfo);
        m_GraphicsService.EndQueueLabel(m_PresentationQueue);

        if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR)
        {
            RecreateSwapchain();
        }

        m_GraphicsService.ExecuteQueuedDeletionOperations();
        m_CurrentFrame = (m_CurrentFrame + 1u) % m_FramesInFlightCount;
    }

    void TervisRenderer::Shutdown()
    {
        vkDeviceWaitIdle(m_Device);

        m_DebugDrawService.Shutdown();
        m_TerrainPipeline.Shutdown();
        m_UnlitColoredPipeline.Shutdown();
        m_UnlitTexturedPipeline.Shutdown();
        m_MousePickingPipeline.Shutdown();

        DestroyForwardPassAttachments();
        DestroyMousePickingPassAttachments();

        DestroyRenderingPrimitives();
    }

    void TervisRenderer::CreateRenderingPrimitives()
    {
        m_MainCommandBuffers.resize(m_FramesInFlightCount);
        m_IsFrameDoneFences.resize(m_FramesInFlightCount);
        m_IsImageAcquiredSemaphores.resize(m_FramesInFlightCount);
        m_IsRenderingDoneSemaphores.resize(m_FramesInFlightCount);

        for (size_t i = 0; i < m_FramesInFlightCount; i++)
        {
            std::string indexString = std::to_string(i);

            m_MainCommandBuffers[i] = m_GraphicsService.AllocateCommandBuffer("CommandBuffer_MainCommandBuffer" + indexString);
            m_IsFrameDoneFences[i] = m_GraphicsService.CreateFence(true, "Fence_IsFrameDone" + indexString);
            m_IsImageAcquiredSemaphores[i] = m_GraphicsService.CreateSemaphore("Semaphore_IsImageAcquired" + indexString);
            m_IsRenderingDoneSemaphores[i] = m_GraphicsService.CreateSemaphore("Semaphore_IsRenderingDone" + indexString);
        }
    }

    void TervisRenderer::DestroyRenderingPrimitives()
    {
        for (size_t i = 0; i < m_FramesInFlightCount; i++)
        {
            m_GraphicsService.DestroySemaphore(m_IsRenderingDoneSemaphores[i]);
            m_GraphicsService.DestroySemaphore(m_IsImageAcquiredSemaphores[i]);
            m_GraphicsService.DestroyFence(m_IsFrameDoneFences[i]);
            m_GraphicsService.FreeCommandBuffer(m_MainCommandBuffers[i]);
        }

        m_IsRenderingDoneSemaphores.clear();
        m_IsImageAcquiredSemaphores.clear();
        m_IsFrameDoneFences.clear();
        m_MainCommandBuffers.clear();
    }

    void TervisRenderer::CreateForwardPassAttachments()
    {
        if (!m_GraphicsService.IsFormatSupported(VK_FORMAT_R8G8B8A8_UNORM, VK_IMAGE_TILING_OPTIMAL,
                                                 VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT))
        {
            m_LoggerService.Error("Selected GPU does not support required forward pass color attachment format.");
            GCE_THROW_EXCEPTION;
        }

        if (!m_GraphicsService.IsFormatSupported(VK_FORMAT_D32_SFLOAT, VK_IMAGE_TILING_OPTIMAL,
                                                 VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT))
        {
            m_LoggerService.Error("Selected GPU does not support required forward pass depth attachment format.");
            GCE_THROW_EXCEPTION;
        }

        auto extent = m_GraphicsService.GetSwapchainExtent();

        m_ForwardPassColorAttachments = m_GraphicsService.CreateNGpuImage(
            m_FramesInFlightCount, extent.width, extent.height, VK_FORMAT_R8G8B8A8_UNORM, 1u,
            VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT, VK_IMAGE_ASPECT_COLOR_BIT,
            "Image_ForwardPassColorAttachment", "ImageView_ForwardPassColorAttachment");

        m_ForwardPassDepthAttachments =
            m_GraphicsService.CreateNGpuImage(m_FramesInFlightCount, extent.width, extent.height, VK_FORMAT_D32_SFLOAT, 1u,
                                              VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT, VK_IMAGE_ASPECT_DEPTH_BIT,
                                              "Image_ForwardPassDepthAttachment", "ImageView_ForwardPassDepthAttachment");
    }

    void TervisRenderer::DestroyForwardPassAttachments()
    {
        m_GraphicsService.QueueNImageDeletion(m_ForwardPassDepthAttachments);
        m_GraphicsService.QueueNImageDeletion(m_ForwardPassColorAttachments);
    }

    void TervisRenderer::CreateMousePickingPassAttachments()
    {
        if (!m_GraphicsService.IsFormatSupported(VK_FORMAT_R32_UINT, VK_IMAGE_TILING_OPTIMAL,
                                                 VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT))
        {
            m_LoggerService.Error("Selected GPU does not support required mouse picking pass identifier attachment format.");
            GCE_THROW_EXCEPTION;
        }

        if (!m_GraphicsService.IsFormatSupported(VK_FORMAT_D32_SFLOAT, VK_IMAGE_TILING_OPTIMAL,
                                                 VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT))
        {
            m_LoggerService.Error("Selected GPU does not support required mouse picking pass depth attachment format.");
            GCE_THROW_EXCEPTION;
        }

        m_MousePickingPassIDAttachments = m_GraphicsService.CreateNGpuImage(
            m_FramesInFlightCount, 1u, 1u, VK_FORMAT_R32_UINT, 1u,
            VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT, VK_IMAGE_ASPECT_COLOR_BIT,
            "Image_MousePickingPassIDAttachment", "ImageView_MousePickingPassIDAttachment");

        m_MousePickingPassDepthAttachments = m_GraphicsService.CreateNGpuImage(
            m_FramesInFlightCount, 1u, 1u, VK_FORMAT_D32_SFLOAT, 1U, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
            VK_IMAGE_ASPECT_DEPTH_BIT, "Image_MousePickingPassDepthAttachment", "ImageView_MousePickingPassDepthAttachment");
    }

    void TervisRenderer::DestroyMousePickingPassAttachments()
    {
        m_GraphicsService.QueueNImageDeletion(m_MousePickingPassDepthAttachments);
        m_GraphicsService.QueueNImageDeletion(m_MousePickingPassIDAttachments);
    }

    void TervisRenderer::RecreateSwapchain()
    {
        auto onDestroyResources = [this]() { DestroyForwardPassAttachments(); };
        auto onCreateResources = [this]() { CreateForwardPassAttachments(); };

        m_Swapchain = m_GraphicsService.RecreateSwapchain(onDestroyResources, onCreateResources);
    }

    void TervisRenderer::RecordCommandBuffer()
    {
        auto& commandBuffer = m_MainCommandBuffers[m_CurrentFrame];
        auto extent = m_GraphicsService.GetSwapchainExtent();

        // Begin command buffer.
        VkCommandBufferBeginInfo commandBufferBeginInfo = {};
        commandBufferBeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        commandBufferBeginInfo.pNext = nullptr;
        commandBufferBeginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        commandBufferBeginInfo.pInheritanceInfo = nullptr;

        vkBeginCommandBuffer(commandBuffer, &commandBufferBeginInfo);

        // Mouse picking pass.
        {
            m_GraphicsService.BeginCommandLabel(commandBuffer, "Mouse Picking Draw Pass", glm::vec4(1.f, 0.5f, 1.f, 1.f));

            BarrierBeforeMousePickingDrawPass();
            BeginMousePickingDrawPass();

            {
                m_MousePickingPipeline.Draw(commandBuffer, m_CurrentFrame);
            }

            EndMousePickingDrawPass();

            m_GraphicsService.EndCommandLabel(commandBuffer);
            m_GraphicsService.BeginCommandLabel(commandBuffer, "Mouse Picking Readback Copy Pass",
                                                glm::vec4(0.f, 1.f, 0.f, 1.f));

            BarrierBeforeMousePickingReadbackCopyPass();

            {
                m_MousePickingPipeline.Readback(commandBuffer, m_MousePickingPassIDAttachments[m_CurrentFrame], m_CurrentFrame);
            }

            m_GraphicsService.EndCommandLabel(commandBuffer);
        }

        // Forward pass.
        {
            m_GraphicsService.BeginCommandLabel(commandBuffer, "Forward Pass", glm::vec4(0.f, 1.f, 1.f, 1.f));

            BarrierBeforeForwardPass();
            BeginForwardPass();

            {
                m_UnlitTexturedPipeline.Draw(commandBuffer, m_CurrentFrame);
                m_UnlitColoredPipeline.Draw(commandBuffer, m_CurrentFrame);
                m_TerrainPipeline.Draw(commandBuffer, m_CurrentFrame);
                m_DebugDrawService.Draw(commandBuffer, m_CurrentFrame);
            }

            EndForwardPass();

            m_GraphicsService.EndCommandLabel(commandBuffer);
        }

        // GUI pass.
        {
            m_GraphicsService.BeginCommandLabel(commandBuffer, "GUI Pass", glm::vec4(1.f, 0.f, 0.f, 1.f));

            VkRect2D renderArea = {};
            renderArea.offset = {0, 0};
            renderArea.extent = extent;

            m_GUIService.BeginGUIPass(commandBuffer, m_ForwardPassColorAttachments[m_CurrentFrame], renderArea);

            {
                m_GUIService.Draw(commandBuffer);
            }

            m_GUIService.EndGUIPass(commandBuffer);

            m_GraphicsService.EndCommandLabel(commandBuffer);
        }

        // Swapchain copy pass.
        {
            m_GraphicsService.BeginCommandLabel(commandBuffer, "Swapchain Copy Pass", glm::vec4(0.f, 0.f, 0.7f, 1.f));

            BarrierBeforeSwapchainCopyPass();

            m_GraphicsService.CopyGpuImageToGpuImage(commandBuffer, m_ForwardPassColorAttachments[m_CurrentFrame],
                                                     m_GraphicsService.GetSwapchainGpuImage(m_AcquiredImage));

            BarrierAfterSwapchainCopyPass();

            m_GraphicsService.EndCommandLabel(commandBuffer);
        }

        vkEndCommandBuffer(commandBuffer);
    }

    void TervisRenderer::BarrierBeforeMousePickingDrawPass()
    {
        auto& commandBuffer = m_MainCommandBuffers[m_CurrentFrame];

        m_GraphicsService.InsertImageMemoryBarrier(
            commandBuffer, m_MousePickingPassIDAttachments[m_CurrentFrame].m_Image, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
            VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_IMAGE_LAYOUT_UNDEFINED,
            VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, 0u, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT);

        m_GraphicsService.InsertImageMemoryBarrier(
            commandBuffer, m_MousePickingPassDepthAttachments[m_CurrentFrame].m_Image, VK_IMAGE_ASPECT_DEPTH_BIT, 0u, 1u,
            VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT, VK_IMAGE_LAYOUT_UNDEFINED,
            VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL, 0u,
            VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT);
    }

    void TervisRenderer::BeginMousePickingDrawPass()
    {
        auto& commandBuffer = m_MainCommandBuffers[m_CurrentFrame];

        VkRenderingAttachmentInfo colorAttachment = {};
        colorAttachment.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
        colorAttachment.pNext = nullptr;
        colorAttachment.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        colorAttachment.imageView = m_MousePickingPassIDAttachments[m_CurrentFrame].m_FullImageView;
        colorAttachment.resolveMode = VK_RESOLVE_MODE_NONE;
        colorAttachment.resolveImageLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        colorAttachment.resolveImageView = nullptr;
        colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        colorAttachment.clearValue.color.uint32[0] = entt::null;

        VkRenderingAttachmentInfo depthAttachment = {};
        depthAttachment.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
        depthAttachment.pNext = nullptr;
        depthAttachment.imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL;
        depthAttachment.imageView = m_MousePickingPassDepthAttachments[m_CurrentFrame].m_FullImageView;
        depthAttachment.resolveMode = VK_RESOLVE_MODE_NONE;
        depthAttachment.resolveImageLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        depthAttachment.resolveImageView = nullptr;
        depthAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        depthAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        depthAttachment.clearValue.depthStencil = {1.f, 0u};

        VkRenderingInfo renderingInfo = {};
        renderingInfo.sType = VK_STRUCTURE_TYPE_RENDERING_INFO;
        renderingInfo.pNext = nullptr;
        renderingInfo.flags = 0u;
        renderingInfo.layerCount = 1u;
        renderingInfo.colorAttachmentCount = 1u;
        renderingInfo.pColorAttachments = &colorAttachment;
        renderingInfo.pDepthAttachment = &depthAttachment;
        renderingInfo.pStencilAttachment = nullptr;
        renderingInfo.renderArea.offset = {0, 0};
        renderingInfo.renderArea.extent = {1, 1};

        vkCmdBeginRendering(commandBuffer, &renderingInfo);

        VkViewport viewport = {};
        viewport.x = 0.f;
        viewport.y = 1.f;
        viewport.width = 1.f;
        viewport.height = -1.f;
        viewport.minDepth = 0.f;
        viewport.maxDepth = 1.f;

        vkCmdSetViewportWithCount(commandBuffer, 1u, &viewport);

        VkRect2D scissor = {};
        scissor.offset = {0, 0};
        scissor.extent = {1, 1};

        vkCmdSetScissorWithCount(commandBuffer, 1u, &scissor);
    }

    void TervisRenderer::EndMousePickingDrawPass()
    {
        vkCmdEndRendering(m_MainCommandBuffers[m_CurrentFrame]);
    }

    void TervisRenderer::BarrierBeforeMousePickingReadbackCopyPass()
    {
        m_GraphicsService.InsertImageMemoryBarrier(
            m_MainCommandBuffers[m_CurrentFrame], m_MousePickingPassIDAttachments[m_CurrentFrame].m_Image,
            VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
            VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
            VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT, VK_ACCESS_TRANSFER_READ_BIT);
    }

    void TervisRenderer::BarrierBeforeForwardPass()
    {
        m_GraphicsService.InsertImageMemoryBarrier(
            m_MainCommandBuffers[m_CurrentFrame], m_ForwardPassColorAttachments[m_CurrentFrame].m_Image,
            VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
            VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, 0u, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT);

        m_GraphicsService.InsertImageMemoryBarrier(
            m_MainCommandBuffers[m_CurrentFrame], m_ForwardPassDepthAttachments[m_CurrentFrame].m_Image,
            VK_IMAGE_ASPECT_DEPTH_BIT, 0u, 1u, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT,
            VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL, 0u,
            VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT);
    }

    void TervisRenderer::BeginForwardPass()
    {
        auto& commandBuffer = m_MainCommandBuffers[m_CurrentFrame];
        auto extent = m_GraphicsService.GetSwapchainExtent();

        VkRenderingAttachmentInfo colorAttachment = {};
        colorAttachment.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
        colorAttachment.pNext = nullptr;
        colorAttachment.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        colorAttachment.imageView = m_ForwardPassColorAttachments[m_CurrentFrame].m_FullImageView;
        colorAttachment.resolveMode = VK_RESOLVE_MODE_NONE;
        colorAttachment.resolveImageLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        colorAttachment.resolveImageView = nullptr;
        colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        colorAttachment.clearValue.color = {0.f, 0.f, 0.f, 1.f};

        VkRenderingAttachmentInfo depthAttachment = {};
        depthAttachment.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
        depthAttachment.pNext = nullptr;
        depthAttachment.imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL;
        depthAttachment.imageView = m_ForwardPassDepthAttachments[m_CurrentFrame].m_FullImageView;
        depthAttachment.resolveMode = VK_RESOLVE_MODE_NONE;
        depthAttachment.resolveImageLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        depthAttachment.resolveImageView = nullptr;
        depthAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        depthAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        depthAttachment.clearValue.depthStencil = {1.f, 0u};

        VkRenderingInfo renderingInfo = {};
        renderingInfo.sType = VK_STRUCTURE_TYPE_RENDERING_INFO;
        renderingInfo.pNext = nullptr;
        renderingInfo.flags = 0u;
        renderingInfo.layerCount = 1u;
        renderingInfo.colorAttachmentCount = 1u;
        renderingInfo.pColorAttachments = &colorAttachment;
        renderingInfo.pDepthAttachment = &depthAttachment;
        renderingInfo.pStencilAttachment = nullptr;
        renderingInfo.renderArea.offset = {0, 0};
        renderingInfo.renderArea.extent = extent;

        vkCmdBeginRendering(commandBuffer, &renderingInfo);

        VkViewport viewport = {};
        viewport.x = 0.f;
        viewport.y = static_cast<float>(extent.height);
        viewport.width = static_cast<float>(extent.width);
        viewport.height = -static_cast<float>(extent.height);
        viewport.minDepth = 0.f;
        viewport.maxDepth = 1.f;

        vkCmdSetViewportWithCount(commandBuffer, 1u, &viewport);

        VkRect2D scissor = {};
        scissor.offset = {0, 0};
        scissor.extent = extent;

        vkCmdSetScissorWithCount(commandBuffer, 1u, &scissor);
    }

    void TervisRenderer::EndForwardPass()
    {
        vkCmdEndRendering(m_MainCommandBuffers[m_CurrentFrame]);
    }

    void TervisRenderer::BarrierBeforeSwapchainCopyPass()
    {
        m_GraphicsService.InsertImageMemoryBarrier(
            m_MainCommandBuffers[m_CurrentFrame], m_ForwardPassColorAttachments[m_CurrentFrame].m_Image,
            VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
            VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
            VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT, VK_ACCESS_TRANSFER_READ_BIT);

        m_GraphicsService.InsertImageMemoryBarrier(
            m_MainCommandBuffers[m_CurrentFrame], m_GraphicsService.GetSwapchainGpuImage(m_AcquiredImage).m_Image,
            VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
            VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 0u, VK_ACCESS_TRANSFER_WRITE_BIT);
    }

    void TervisRenderer::BarrierAfterSwapchainCopyPass()
    {
        m_GraphicsService.InsertImageMemoryBarrier(
            m_MainCommandBuffers[m_CurrentFrame], m_GraphicsService.GetSwapchainGpuImage(m_AcquiredImage).m_Image,
            VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, VK_ACCESS_TRANSFER_WRITE_BIT, 0u);
    }
}  // namespace tervis