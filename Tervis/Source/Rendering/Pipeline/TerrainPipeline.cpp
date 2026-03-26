#include "Rendering/Pipeline/TerrainPipeline.h"

#include <Core/gceBuildType.h>
#include <Graphics/gceGraphicsPipelineBuilder.h>

#include <Scene/Component/gceViewRelativeTransformComponent.h>
#include "Scene/Component/TerrainChunkComponent.h"

namespace tervis
{
    struct CameraUniformBuffer
    {
            glm::mat4 m_View;
            glm::mat4 m_Projection;
    };

    struct PushConstantData
    {
            glm::mat4 m_Model;
            uint32_t m_CameraUniformBufferIndex;
            uint32_t m_TileTextureIndex;
            float m_FallbackScale;
            float m_FallbackOffsetX;
            float m_FallbackOffsetY;
    };

    TerrainPipeline::TerrainPipeline(gce::Services& services)
        : m_SceneService(services.GetSceneService()),
          m_GraphicsService(services.GetGraphicsService()),
          m_PathService(services.GetPathService()),
          m_ShaderService(services.GetShaderService()),
          m_ResourceManagerService(services.GetResourceManagerService()),
          m_CameraService(services.GetCameraService()),
          m_PipelineLayout(VK_NULL_HANDLE),
          m_Pipeline(VK_NULL_HANDLE)
    {
    }

    TerrainPipeline::~TerrainPipeline()
    {
    }

    void TerrainPipeline::Initialize(uint32_t framesInFlightCount)
    {
        CreatePipelineLayout();
        CreatePipeline();
        CreateCameraUniformBuffers(framesInFlightCount);
    }

    void TerrainPipeline::Shutdown()
    {
        DestroyCameraUniformBuffers();
        DestroyPipeline();
        DestroyPipelineLayout();
    }

    void TerrainPipeline::Draw(const VkCommandBuffer& commandBuffer, uint32_t currentFrame)
    {
        auto& activeScene = m_SceneService.GetActiveScene();
        auto& registry = activeScene.GetRegistry();

        auto view = registry.view<gce::ViewRelativeTransformComponent, TerrainChunkComponent>();
        if (view.begin() == view.end())
        {
            return;
        }

        m_GraphicsService.BeginCommandLabel(commandBuffer, "Terrain Renderer Pipeline", glm::vec4(0.5f, 0.5f, 1.f, 1.f));

        vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, m_Pipeline);

        auto bindlessDescriptorSet = m_GraphicsService.GetBindlessDescriptorSet();
        vkCmdBindDescriptorSets(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, m_PipelineLayout, 0u, 1u,
                                &bindlessDescriptorSet, 0u, nullptr);

        UpdateCameraUniformBuffers(currentFrame);

        const VkDeviceSize offset = 0ull;
        auto& indexBuffer = m_ResourceManagerService.GetGpuBuffer("IndexBuffer_TerrainGrid").Get();
        vkCmdBindIndexBuffer(commandBuffer, indexBuffer.m_Buffer, offset, VK_INDEX_TYPE_UINT32);

        auto& textureCoordinateBuffer = m_ResourceManagerService.GetGpuBuffer("VertexBuffer_TerrainGridTextureCoords");
        vkCmdBindVertexBuffers(commandBuffer, 1u, 1u, &textureCoordinateBuffer->m_Buffer, &offset);

        for (const auto entity : view)
        {
            uint32_t textureIndex = 0u;

            const auto& viewRelativeTransformComponent = view.get<gce::ViewRelativeTransformComponent>(entity);
            const auto& terrainChunkComponent = view.get<TerrainChunkComponent>(entity);

            if (terrainChunkComponent.m_HasTileTexture)
            {
                const auto& tile = terrainChunkComponent.m_Tile;
                const auto& tileName = fmt::format("{}_{}_{}", tile.GetZoom(), tile.GetX(), tile.GetY());

                textureIndex = static_cast<uint32_t>(m_ResourceManagerService.GetGpuImage(tileName)->m_Handle);
            }
            else
            {
                const auto& fallbackTile = terrainChunkComponent.m_FallbackTile;
                const auto& fallbackTileName =
                    fmt::format("{}_{}_{}", fallbackTile.GetZoom(), fallbackTile.GetX(), fallbackTile.GetY());

                textureIndex = static_cast<uint32_t>(m_ResourceManagerService.GetGpuImage(fallbackTileName)->m_Handle);
            }

            auto vertexBuffer = m_ResourceManagerService.GetGpuBuffer(terrainChunkComponent.m_Tile.GetTileString()).Get();

            vkCmdBindVertexBuffers(commandBuffer, 0u, 1u, &vertexBuffer.m_Buffer, &offset);

            PushConstantData pushConstantData{};
            pushConstantData.m_Model = viewRelativeTransformComponent.m_ViewRelativeTransform;
            pushConstantData.m_CameraUniformBufferIndex = static_cast<uint32_t>(m_CameraUniformBuffers[currentFrame].m_Handle);
            pushConstantData.m_TileTextureIndex = textureIndex;
            pushConstantData.m_FallbackScale = terrainChunkComponent.m_FallbackTransform.m_Scale;
            pushConstantData.m_FallbackOffsetX = terrainChunkComponent.m_FallbackTransform.m_Offset.x;
            pushConstantData.m_FallbackOffsetY = terrainChunkComponent.m_FallbackTransform.m_Offset.y;

            vkCmdPushConstants(commandBuffer, m_PipelineLayout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0u,
                               sizeof(PushConstantData), &pushConstantData);

            vkCmdDrawIndexed(commandBuffer, terrainChunkComponent.m_TileGridIndexCount, 1u, 0u, 0, 0u);
        }

        m_GraphicsService.EndCommandLabel(commandBuffer);
    }

    void TerrainPipeline::CreatePipelineLayout()
    {
        auto bindlessSetLayout = m_GraphicsService.GetBindlessDescriptorSetLayout();

        VkPushConstantRange pushConstantRange = {};
        pushConstantRange.offset = 0u;
        pushConstantRange.size = sizeof(PushConstantData);
        pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;

        VkPipelineLayoutCreateInfo pipelineLayoutCreateInfo = {};
        pipelineLayoutCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        pipelineLayoutCreateInfo.pNext = nullptr;
        pipelineLayoutCreateInfo.flags = 0u;
        pipelineLayoutCreateInfo.pushConstantRangeCount = 1u;
        pipelineLayoutCreateInfo.pPushConstantRanges = &pushConstantRange;
        pipelineLayoutCreateInfo.setLayoutCount = 1u;
        pipelineLayoutCreateInfo.pSetLayouts = &bindlessSetLayout;

        m_PipelineLayout = m_GraphicsService.CreatePipelineLayout(pipelineLayoutCreateInfo, "PipelineLayout_TerrainPipeline");
    }

    void TerrainPipeline::DestroyPipelineLayout()
    {
        m_GraphicsService.DestroyPipelineLayout(m_PipelineLayout);
    }

    void TerrainPipeline::CreatePipeline()
    {
        VkFormat colorAttachmentFormat = VK_FORMAT_R8G8B8A8_UNORM;

        VkPipelineRenderingCreateInfo renderingInfo = {};
        renderingInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO;
        renderingInfo.pNext = nullptr;
        renderingInfo.colorAttachmentCount = 1u;
        renderingInfo.pColorAttachmentFormats = &colorAttachmentFormat;
        renderingInfo.depthAttachmentFormat = VK_FORMAT_D32_SFLOAT;
        renderingInfo.stencilAttachmentFormat = VK_FORMAT_UNDEFINED;
        renderingInfo.viewMask = 0u;

        gce::TextFile vertexShaderFile;
        gce::TextFile fragmentShaderFile;

        vertexShaderFile.LoadFromDisk(m_PathService.Resolve("ClientAsset/Shader/TerrainPipeline.vert"));
        fragmentShaderFile.LoadFromDisk(m_PathService.Resolve("ClientAsset/Shader/TerrainPipeline.frag"));

        std::vector<uint32_t> compiledVertexShader;
        std::vector<uint32_t> compiledFragmentShader;

        m_ShaderService.CompileShader(vertexShaderFile.GetText(), compiledVertexShader,
                                      {gce::ShaderLanguage::Glsl, gce::ShaderStage::Vertex, gce::BuildType::IsRelease});

        m_ShaderService.CompileShader(fragmentShaderFile.GetText(), compiledFragmentShader,
                                      {gce::ShaderLanguage::Glsl, gce::ShaderStage::Fragment, gce::BuildType::IsRelease});

        auto vertexShaderModule =
            m_GraphicsService.CreateShaderModule(compiledVertexShader, "ShaderModule_TerrainPipelineVertex");
        auto fragmentShaderModule =
            m_GraphicsService.CreateShaderModule(compiledFragmentShader, "ShaderModule_TerrainPipelineFragment");

        std::vector<VkPipelineShaderStageCreateInfo> shaderStages;
        m_GraphicsService.CreateShaderStages(vertexShaderModule, fragmentShaderModule, shaderStages);

        std::vector<VkVertexInputBindingDescription> bindings(2u);
        bindings[0u].binding = 0u;
        bindings[0u].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
        bindings[0u].stride = 12u;

        bindings[1u].binding = 1u;
        bindings[1u].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
        bindings[1].stride = 8u;

        std::vector<VkVertexInputAttributeDescription> attributes(2u);
        attributes[0u].binding = 0u;
        attributes[0u].location = 0u;
        attributes[0u].offset = 0u;
        attributes[0u].format = VK_FORMAT_R32G32B32_SFLOAT;

        attributes[1u].binding = 1u;
        attributes[1u].location = 1u;
        attributes[1u].offset = 0u;
        attributes[1u].format = VK_FORMAT_R32G32_SFLOAT;

        VkPipelineColorBlendAttachmentState colorBlendState = {};
        colorBlendState.colorWriteMask =
            VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
        colorBlendState.blendEnable = VK_FALSE;

        std::vector<VkDynamicState> dynamicStates = {VK_DYNAMIC_STATE_VIEWPORT_WITH_COUNT, VK_DYNAMIC_STATE_SCISSOR_WITH_COUNT};

        gce::GraphicsPipelineBuilder builder;
        builder.SetRenderingInfo(renderingInfo);
        builder.SetShaderStages(shaderStages);
        builder.SetVertexInputState(bindings, attributes);
        builder.SetDepthStencilState(true, true, false);
        builder.SetColorBlendAttachment(colorBlendState);
        builder.SetDynamicState(dynamicStates);
        builder.SetPipelineLayout(m_PipelineLayout);

        m_Pipeline = m_GraphicsService.CreateGraphicsPipeline(builder.Build(), "GraphicsPipeline_TerrainPipeline");

        m_GraphicsService.DestroyShaderModule(fragmentShaderModule);
        m_GraphicsService.DestroyShaderModule(vertexShaderModule);
    }

    void TerrainPipeline::DestroyPipeline()
    {
        m_GraphicsService.DestroyGraphicsPipeline(m_Pipeline);
    }

    void TerrainPipeline::CreateCameraUniformBuffers(uint32_t framesInFlightCount)
    {
        m_CameraUniformBuffers = m_GraphicsService.CreateNUniformBuffer(framesInFlightCount, sizeof(CameraUniformBuffer),
                                                                        "UniformBuffer_TerrainPipelineCamera");

        for (uint32_t i = 0; i < m_CameraUniformBuffers.Size(); i++)
        {
            m_GraphicsService.UpdateUniformBufferBindlessDescriptorSet(m_CameraUniformBuffers[i]);
        }
    };

    void tervis::TerrainPipeline::DestroyCameraUniformBuffers()
    {
        m_GraphicsService.QueueNBufferDeletion(m_CameraUniformBuffers);
    }

    void TerrainPipeline::UpdateCameraUniformBuffers(uint32_t currentFrame)
    {
        auto* activeCamera = m_CameraService.GetActiveCamera();

        CameraUniformBuffer cameraUniformBuffer{};
        cameraUniformBuffer.m_View = activeCamera->GetRotationOnlyViewMatrix();
        cameraUniformBuffer.m_Projection = activeCamera->GetProjectionMatrix();

        auto& currentCameraUniformBuffer = m_CameraUniformBuffers[currentFrame];
        std::memcpy(currentCameraUniformBuffer.m_AllocationInfo.pMappedData, &cameraUniformBuffer, sizeof(CameraUniformBuffer));
    }
}  // namespace tervis