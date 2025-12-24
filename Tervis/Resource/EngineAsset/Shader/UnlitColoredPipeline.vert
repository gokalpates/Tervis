#version 460

#extension GL_EXT_nonuniform_qualifier : enable

layout (location = 0) in vec3 Position;
layout (location = 1) in vec3 Normal;
layout (location = 2) in vec2 TextureCoords;

layout(push_constant) uniform MeshRendererPushConstant {
	mat4 Model;
	vec4 Color;
	uint CameraBufferIndex;
} PushConstant;

layout(set = 0, binding = 1) uniform BindlessCameraBuffer { 
	mat4 View;
	mat4 Projection;
} BindlessUniformBuffers[];

void main()
{
	gl_Position = BindlessUniformBuffers[PushConstant.CameraBufferIndex].Projection *
	              BindlessUniformBuffers[PushConstant.CameraBufferIndex].View *
				  PushConstant.Model *
	              vec4(Position, 1.0);
}