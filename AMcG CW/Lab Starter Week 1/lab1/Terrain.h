#pragma once

#include "PerlinNoise.h"
#include "Mesh.h"

#include "glm/glm.hpp"
#include <vector>

// Procedurally generates and renders terrain using Perlin Noise height values
class Terrain
{
public:
	Terrain(int gridX, int gridZ, float scale);
	~Terrain();
	void GenerateTerrain();
	void Draw();

	float GetHeight(float worldX, float worldZ) const;
	glm::vec3 GetWorldPosition(float worldX, float worldZ) const;

private:
	int _gridX;
	int _gridZ;

	float _scale;

	int _vertexCount = 64;

	float noiseOffsetX = 0.0f;
	float noiseOffsetZ = 0.0f;

	PerlinNoise _perlinNoise;

	Mesh _terrainMesh;

	std::vector<glm::vec3> _heightMap;
};
