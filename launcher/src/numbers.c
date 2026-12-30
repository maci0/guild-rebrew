#include "numbers.h"

#include <math.h>

float toward(float v, float to, float step)
{
	return v < to ? (v + step > to ? to : v + step) : (v - step < to ? to : v - step);
}

float smooth(float t)
{
	t = clampf(t, 0, 1);
	return t * t * (3 - 2 * t);
}

float wrap(float v, float low, float high)
{
	float t = (float) fmod(v - low, high - low);

	return low + (t < 0 ? t + high - low : t);
}

/* ---- Randomness ---- */

u32 rnd(u32* state)
{
	u32 x = *state ? *state : 0x9e3779b9u;

	x ^= x << 13;
	x ^= x >> 17;
	x ^= x << 5;
	*state = x;
	return x;
}

float rnd_float(u32* state, float low, float high)
{
	return low + (high - low) * (float) (rnd(state) >> 8 & 0xffff) / 65535.0f;
}

static float lattice(int x, int y, int seed)
{
	u32 h = (u32) x * 374761393u + (u32) y * 668265263u + (u32) seed * 2147483647u;

	h = (h ^ h >> 13) * 1274126177u;
	return (float) ((h ^ h >> 16) & 0xffff) / 65535.0f;
}

float noise2(float x, float y, int seed)
{
	int ix = below(x);
	int iy = below(y);
	float fx = smooth(x - (float) ix);
	float fy = smooth(y - (float) iy);
	float a = lattice(ix, iy, seed);
	float b = lattice(ix + 1, iy, seed);
	float c = lattice(ix, iy + 1, seed);
	float d = lattice(ix + 1, iy + 1, seed);

	a += (b - a) * fx;
	c += (d - c) * fx;
	return a + (c - a) * fy;
}

float noise1(float x, int seed)
{
	return noise2(x, 0.5f, seed);
}
