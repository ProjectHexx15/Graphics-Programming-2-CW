#version 450 core

// uses texture distortion and colour blending to recreate a watercolour paint effect + FOG!!!

layout(location = 0) in vec3 WorldPos;
layout(location = 1) in vec3 WorldNormal;
layout(location = 2) in vec2 TexCoords;

out vec4 FragColor;

uniform sampler2D u_Texture;
uniform vec3 u_CameraPos;
uniform float u_Time;

void main()
{
	vec3 N = normalize(WorldNormal);
	vec3 V = normalize(u_CameraPos - WorldPos);
	vec3 L = normalize(vec3(1.0, 1.0, 0.5));

	float lighting =max(dot(N, L), 0.0);
	lighting = smoothstep(0.0, 1.0, lighting);
	lighting = mix(0.70, 1.0, lighting);

	vec2 wobble = vec2(sin(WorldPos.x * 4.0 + u_Time * 0.5), cos(WorldPos.z * 4.0 + u_Time * 0.5)) * 0.01;

	vec3 colour = texture(u_Texture, TexCoords + wobble).rgb;
	colour = mix(colour, vec3(1.0, 0.93, 0.97), 0.18);

	colour *= lighting;

	float rim = 1.0 - max(dot(N, V), 0.0);
	rim = pow(rim, 2.5);

	vec3 rimColour = vec3(1.0, 0.95, 1.0);

	colour += rimColour * rim * 0.15;

	float pigment = 1.0 - max(dot(N, V), 0.0);

	colour *= 1.0 + pigment * 0.12;

	float distanceToCamera = length(u_CameraPos - WorldPos);
	float fogFactor = exp(-distanceToCamera * 0.04);

	fogFactor = clamp(fogFactor, 0.0, 1.0);

	vec3 fogColour = vec3(0.95, 0.90, 0.98);

	colour = mix(fogColour, colour, fogFactor);
	FragColor = vec4(colour, 1.0);

}