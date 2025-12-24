#version 460 core

#extension GL_EXT_nonuniform_qualifier : enable

layout (location = 0) in VS_FS
{
	vec2 TextureCoords;
} fsIn;

layout(push_constant) uniform MeshRendererPushConstant {
	mat4 Model;
	uint CameraBufferIndex;
	uint DiffuseTextureIndex;
} PushConstant;

layout(set = 0, binding = 2) uniform sampler2D BindlessTextures[];

layout (location = 0) out vec4 fragColor;

void main()
{
	vec4 textureColor = texture(BindlessTextures[PushConstant.DiffuseTextureIndex], fsIn.TextureCoords);
	textureColor.rgb = pow(textureColor.rgb, vec3(1.f / 2.2f));

	fragColor = textureColor;
}