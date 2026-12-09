#include "PerlinNoise.h"
#include <cmath>
#include <numeric>
#include <algorithm>
#include <random>

PerlinNoise::PerlinNoise()
{
	p.resize(256);
	std::iota(p.begin(), p.end(), 0);

	std::default_random_engine engine(std::random_device{}());
	std::shuffle(p.begin(), p.end(), engine);

	p.insert(p.end(), p.begin(), p.end());
}

float PerlinNoise::fade(float t) const
{
	return t * t * t * (t * (t * 6 - 15) + 10);
}

float PerlinNoise::lerp(float a, float b, float t) const
{
	return a + t * (b - a);
}

float PerlinNoise::gradient(int hash, float x, float y) const
{
	int h = hash & 3;

	float u = h < 2 ? x : y;
	float v = h < 2 ? y : x;

	return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
}

float PerlinNoise::noise(float x, float y) const
{
	int X = (int)std::floor(x) & 255;
	int Y = (int)std::floor(y) & 255;

	x -= std::floor(x);
	y -= std::floor(y);

	float u = fade(x);
	float v = fade(y);

	int aa = p[p[X] + Y];
	int ab = p[p[X] + Y + 1];
	int ba = p[p[X + 1] + Y];
	int bb = p[p[X + 1] + Y + 1];

	float res = lerp(v, lerp(u, gradient(aa, x, y), gradient(ba, x - 1, y)), lerp(u, gradient(ab, x, y - 1), gradient(bb, x - 1, y - 1)));

	return (res + 1.0f) / 2.0f; 
}