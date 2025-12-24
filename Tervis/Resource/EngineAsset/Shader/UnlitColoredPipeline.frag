#version 460 core

layout(push_constant) uniform MeshRendererPushConstant {
	mat4 Model;
	vec4 Color;
	uint CameraBufferIndex;
} PushConstant;

layout (location = 0) out vec4 fragColor;

void main()
{
	fragColor = PushConstant.Color;
}