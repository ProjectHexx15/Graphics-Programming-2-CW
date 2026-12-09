#version 450 core

in vec2 TexCoord;
in vec3 WorldPos;
in vec3 WorldNormal;
in float Height;

out vec4 FragColor;

uniform sampler2D u_Texture;

// Shades terrain using height-based colouring and uses simple directional lighting.

void main()
{
	vec3 grassColour = vec3(0.80, 0.96, 0.82);
	vec3 dirtColour = vec3(0.96, 0.88, 0.78);
	vec3 rockColour = vec3(0.88, 0.86, 0.96);
	vec3 terrainColour;

	if(Height < 0.5)
	{
		terrainColour = grassColour;
	}
	else if(Height < 1.2)
	{
		float blend = (Height - 0.5) / 0.7;
		terrainColour = mix(grassColour, dirtColour, blend);
	}
	else
	{	
		float blend = clamp((Height - 1.2) / 1.0, 0.0, 1.0);
		terrainColour = mix(dirtColour, rockColour, blend);
	}

	vec3 lightDir = normalize(vec3(1.0, 1.0, 0.5));
	vec3 normal = normalize(WorldNormal);
	float diffuse = max(dot(normal, lightDir), 0.25);

	FragColor = vec4(terrainColour, 1.0);
}