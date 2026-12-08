#include "Terrain.h"
#include "Mesh.h"
#include <glm/glm.hpp>

Terrain::Terrain(int gridX, int gridZ, float scale): _gridX(gridX), _gridZ(gridZ), _scale(scale)
{
	noiseOffsetX = (float)(rand() % 100);
	noiseOffsetZ = (float)(rand() % 100);
}

Terrain::~Terrain()
{
}

void Terrain::GenerateTerrain()
{
	IndexedModel model;

	model.positions.reserve(_vertexCount * _vertexCount);

	model.texCoords.reserve(_vertexCount * _vertexCount);

	model.normals.resize(_vertexCount * _vertexCount, glm::vec3(0.0f, 1.0f, 0.0f));

	for (int z = 0; z < _vertexCount; z++)
	{
		for (int x = 0; x < _vertexCount; x++)
		{
			float worldX =
				((float)x /
					((float)_vertexCount - 1)
					* _scale)
				- (_scale * 0.5f);

			float worldZ =
				((float)z /
					((float)_vertexCount - 1)
					* _scale)
				- (_scale * 0.5f);

			float height =
				_perlinNoise.noise(
					(worldX + noiseOffsetX) * 0.05f,
					(worldZ + noiseOffsetZ) * 0.05f)
				* 1.5f;

			model.positions.push_back(glm::vec3(worldX, height, worldZ));
			model.texCoords.push_back(glm::vec2((float)x / ((float)_vertexCount - 1), (float)z / ((float)_vertexCount - 1)));
		}
	}

	auto sampleHeight =
		[&](int x, int z)
		{
			x = glm::clamp(
				x,
				0,
				_vertexCount - 1);

			z = glm::clamp(
				z,
				0,
				_vertexCount - 1);

			return model.positions[
				z * _vertexCount + x
			].y;
		};

	for (int z = 0; z < _vertexCount - 1; z++)
	{
		for (int x = 0; x < _vertexCount - 1; x++)
		{
			int topLeft = (z * _vertexCount) + x;
			int topRight = topLeft + 1;
			int bottomLeft = ((z + 1) * _vertexCount) + x;
			int bottomRight = bottomLeft + 1;

			model.indices.push_back(topLeft);
			model.indices.push_back(bottomLeft);
			model.indices.push_back(topRight);
			model.indices.push_back(topRight);
			model.indices.push_back(bottomLeft);
			model.indices.push_back(bottomRight);

			glm::vec3 normal = glm::normalize(glm::cross(glm::vec3(1.0f, sampleHeight(x + 1, z) - sampleHeight(x, z), 0.0f), glm::vec3(0.0f, sampleHeight(x, z + 1) - sampleHeight(x, z), 1.0f)));

			model.normals[topLeft] += normal;
			model.normals[topRight] += normal;
			model.normals[bottomLeft] += normal;
			model.normals[bottomRight] += normal;
		}
	}

	for (int z = 0; z < _vertexCount; z++)
	{
		for (int x = 0; x < _vertexCount; x++)
		{
			model.normals[z * _vertexCount + x] = glm::normalize(model.normals[z * _vertexCount + x]);
		}
	}

	_heightMap = model.positions;

	_terrainMesh.InitModel(model);
}

void Terrain::Draw()
{
	_terrainMesh.Draw();
}

float Terrain::GetHeight(float worldX, float worldZ) const
{
	float localX =
		worldX + (_scale * 0.5f);

	float localZ =
		worldZ + (_scale * 0.5f);

	int gridX =
		(int)(localX /
			_scale *
			(_vertexCount - 1));

	int gridZ =
		(int)(localZ /
			_scale *
			(_vertexCount - 1));

	if (gridX < 0 || gridX >= _vertexCount - 1 || gridZ < 0 || gridZ >= _vertexCount - 1)
	{
		return 0.0f;
	}
	float xCoord =
		fmod(localX / _scale, 1.0f);

	float zCoord =
		fmod(localZ / _scale, 1.0f);

	float height;
	if (xCoord <= (1.0f - zCoord))
	{
		height = glm::mix(_heightMap[gridZ * _vertexCount + gridX].y,
			_heightMap[gridZ * _vertexCount + gridX + 1].y,
			xCoord);
		height = glm::mix(height,
			_heightMap[(gridZ + 1) * _vertexCount + gridX].y,
			zCoord);
	}
	else
	{
		height = glm::mix(_heightMap[(gridZ + 1) * _vertexCount + gridX].y,
			_heightMap[(gridZ + 1) * _vertexCount + gridX + 1].y,
			xCoord);
		height = glm::mix(height,
			_heightMap[gridZ * _vertexCount + gridX + 1].y,
			zCoord);
	}

	return height;
}

glm::vec3 Terrain::GetWorldPosition(float worldX, float worldZ) const
{
	float height = GetHeight(worldX, worldZ);
	return glm::vec3(worldX, height, worldZ);
}