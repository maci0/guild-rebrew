/* Small arithmetic, and randomness that is the same on every machine. */
#ifndef LAUNCHER_NUMBERS_H
#define LAUNCHER_NUMBERS_H

#ifdef _MSC_VER
#pragma warning(disable : 4514) /* unused inline functions, also in the header of the SSE2 instructions */
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

__inline static float clampf(float v, float low, float high)
{
	return v < low ? low : v > high ? high : v;
}

/* floor() and ceil() as integers. The library functions reload the state of the FPU each time. */
__inline static int below(double v)
{
	int i = (int) v;

	return i - (i > v);
}

__inline static int above(double v)
{
	int i = (int) v;

	return i + (i < v);
}

/* A step toward a value that ends there. */
float toward(float v, float to, float step);
/* From 0 to 1, slow at both ends. */
float smooth(float t);
/* Repeats the range from `low` to `high` along all numbers. */
float wrap(float v, float low, float high);

u32 rnd(u32* state);
float rnd_float(u32* state, float low, float high);
/* Smooth random hills from 0 to 1, one unit apart. */
float noise1(float x, int seed);
float noise2(float x, float y, int seed);

#endif
