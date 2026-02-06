#include "Rendering/Pipeline/TerrainPipeline.h"

#include <Core/gceBuildType.h>
#include <Graphics/gceGraphicsPipelineBuilder.h>

#include <Scene/Component/gceMeshComponent.h>
#include <Scene/Component/gceViewRelativeTransformComponent.h>
#include "Scene/Component/TerrainRendererTag.h"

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

        auto view = registry.view<gce::MeshComponent, gce::ViewRelativeTransformComponent, TerrainRendererTag>();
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
        auto& indexBufferMesh = m_ResourceManagerService.GetGpuMesh("TerrainGridIndexBufferMesh").Get();
        vkCmdBindIndexBuffer(commandBuffer, indexBufferMesh.m_IndexBuffer.m_Buffer, offset, VK_INDEX_TYPE_UINT32);

        for (const auto entity : view)
        {
            const auto& meshComponent = view.get<gce::MeshComponent>(entity);
            const auto& viewRelativeTransformComponent = view.get<gce::ViewRelativeTransformComponent>(entity);

            auto& vertexBufferMesh = m_ResourceManagerService.GetGpuMesh(meshComponent.m_Meshes[0u].m_Name).Get();

            vkCmdBindVertexBuffers(commandBuffer, 0u, 1u, &vertexBufferMesh.m_VertexBuffer.m_Buffer, &offset);

            PushConstantData pushConstantData{};
            pushConstantData.m_Model = viewRelativeTransformComponent.m_ViewRelativeTransform;
            pushConstantData.m_CameraUniformBufferIndex = static_cast<uint32_t>(m_CameraUniformBuffers[currentFrame].m_Handle);

            vkCmdPushConstants(commandBuffer, m_PipelineLayout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0u,
                               sizeof(PushConstantData), &pushConstantData);

            vkCmdDrawIndexed(commandBuffer, indexBufferMesh.m_IndexCount, 1u, 0u, 0, 0u);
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

        std::vector<VkVertexInputBindingDescription> bindings(1u);
        bindings[0u].binding = 0u;
        bindings[0u].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
        bindings[0u].stride = 12u;

        std::vector<VkVertexInputAttributeDescription> attributes(1u);
        attributes[0u].binding = 0u;
        attributes[0u].location = 0u;
        attributes[0u].offset = 0u;
        attributes[0u].format = VK_FORMAT_R32G32B32_SFLOAT;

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
        builder.SetPolygonMode(VK_POLYGON_MODE_LINE);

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