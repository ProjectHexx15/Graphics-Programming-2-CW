#version 450 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec2 aTexCoord;
layout(location = 2) in vec3 aNormal;

out vec2 TexCoord;
out vec3 WorldPos;
out vec3 WorldNormal;
out float Height;

uniform mat4 u_Model;
uniform mat4 u_View;
uniform mat4 u_Projection;

void main()
{
	vec4 worldPos = u_Model * vec4(aPosition, 1.0);

	WorldPos = worldPos.xyz;
	WorldNormal = mat3(transpose(inverse(u_Model))) * aNormal;
	TexCoord = aTexCoord;

	Height = worldPos.y;

	gl_Position = u_Projection * u_View * worldPos;
}