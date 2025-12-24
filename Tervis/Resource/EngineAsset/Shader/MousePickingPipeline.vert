#version 460

#extension GL_EXT_nonuniform_qualifier : enable

layout (location = 0) in vec3 Position;

layout(push_constant) uniform MousePickingPushConstant
{
    mat4 Model;
    uint Identifier;
    uint PickingUniformBufferIndex;
} PushConstant;

layout (set = 0, binding = 1) uniform BindlessPickingBuffer
{
    mat4 Pick;
} BindlessUniformBuffers[];

void main()
{
    gl_Position = BindlessUniformBuffers[PushConstant.PickingUniformBufferIndex].Pick *
                  PushConstant.Model *
                  vec4(Position, 1.0);
}