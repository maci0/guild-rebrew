#include <math.h>
#include <float.h>
#include <string.h>
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
extern float d3_UnitAxisVectors[3];
extern float flt_0_0;
extern float flt_1;

void d3_TransformDirection(char* node, float* input, float* output);
char d3_CollectFloorLightCallback(char* node, void* context);
char d3_VisitSceneObjectsUntilStopped(char* scene, char* node,
    unsigned int flags, char (* callback)(char*, void*), void* context);

/* Inferred: Gold rebuilds the light mask and three levels of triangle flags. */
/* ADDRESS: GOLD 0x00441860 */
void d3_RebuildFloorLightMask(D3_FLOOR_GOLD* self)
{
	char* context[2];
	char* light;
	unsigned char *heights, *mask, *output, *previous, *next, *corners, *out_ptr;
	float direction[3];
	float strength, gradient, vertical, horizontal, vertical_squared;
	float slope_x, slope_y, inverse_length, dot, channel;
	volatile float normal_x, normal_y;
	int value, channel_int, diff_x, diff_y;
	int width, row, x, y, level, step, size;
	int steps[3];

	if ((self->f_1c70.c & 2) != 0 || self->f_1c.vp == 0) {
		return;
	}
	d3_InvalidateFloorChunks((char*) self);
	width = self->f_0.s32;
	mask = self->f_1c.up;
	memset(mask, 0, width * width);
	context[0] = (char*) self;
	context[1] = 0;
	d3_VisitSceneObjectsUntilStopped(*(char**) &d3_ActiveScene, 0, 0xe, d3_CollectFloorLightCallback, context);
	light = context[1];
	if (light != 0) {
		strength = *(float*) (light + 0x94) * *(float*) 0x5eb7ac;
		self->f_d0 = *(float*) (light + 0x5c) * *(float*) 0x5eba6c;
		self->f_d4 = *(float*) (light + 0x60) * *(float*) 0x5eba6c;
		self->f_d8 = *(float*) (light + 0x64) * *(float*) 0x5eba6c;
		d3_TransformDirection(light, d3_UnitAxisVectors, direction);
		gradient = self->f_b8;
		gradient *= self->f_c4.f32;
		gradient += gradient;
		heights = self->f_10.up;
		vertical = self->f_b8;
		vertical *= self->f_a0.f32;
		vertical *= *(float*) 0x5ebae0;
		horizontal = self->f_a0.f32 * self->f_c4.f32;
		horizontal += horizontal;
		vertical_squared = vertical * vertical;
		row = 0;
		y = 1;
		if (width > 0) {
			do {
				previous = heights + ((y - 2) & (width - 1)) * width;
				next = heights + (y & (width - 1)) * width;
				x = 0;
				do {
					step = x + 1;
					diff_x = heights[row + (step & (width - 1))] - heights[row + ((x - 1) & (width - 1))];
					diff_y = next[x] - previous[x];
					slope_x = (float) diff_x * gradient;
					slope_y = (float) diff_y * horizontal;
					inverse_length = 1.0f / sqrt(slope_y * slope_y + slope_x * slope_x + vertical_squared);
					normal_x = slope_x * inverse_length;
					normal_y = inverse_length * vertical;
					dot = direction[2] * (slope_y * inverse_length);
					dot += direction[1] * normal_y;
					dot += direction[0] * normal_x;
					if (dot < flt_0_0) {
						channel_int = (int) (dot * *(double*) 0x5ebad8);
						channel = strength * d3_FloorLightFalloffTable[-channel_int];
						value = (int) channel;
						if ((unsigned int) value > 127) {
							value = 127;
						}
						*(unsigned char*) (mask + row + x) |= (unsigned char) value;
					}
					x = step;
				} while (x < width);
				row += width;
				++y;
			} while (y - 1 < width);
		}
	}
	else {
		self->f_d0 = 255.0f;
		self->f_d4 = 255.0f;
		self->f_d8 = 255.0f;
	}
	steps[0] = 1;
	steps[1] = 2;
	steps[2] = 4;
	for (level = 0; level < 3; ++level) {
		unsigned char a;
		unsigned char b;
		unsigned char c;
		unsigned char d;
		step = steps[level];
		size = self->f_0.s32 / step;
		output = *(unsigned char**) (((char*) self) + 0x24 + level * 4);
		for (y = 0; y < size - 1; ++y) {
			out_ptr = output + y * size;
			for (x = 0; x < size - 1; ++x) {
				corners = mask + (self->f_0.s32 * y + x) * step;
				a = corners[0] >> 7;
				b = corners[step] >> 7;
				c = (corners[self->f_0.s32 * step] >> 7) & 1;
				d = (corners[(self->f_0.s32 + 1) * step] >> 7) & 1;
				if (a) {
					if (b) {
						if (c) {
							if (!d) {
								output[y * size + x] &= 0x7f;
							}
						}
						else {
							if (!d) {
								if (a) {
									output[y * size + x] &= 0x7f;
								}
							}
							else {
								output[y * size + x] &= 0x7f;
							}
						}
					}
					else {
						if (c) {
							if (!d) {
								output[y * size + x] &= 0x7f;
							}
							else {
								output[y * size + x] |= 0x80;
							}
						}
						else {
							if (d) {
								output[y * size + x] |= 0x80;
							}
						}
					}
				}
				else {
					if (b) {
						if (c) {
							if (!d) {
								output[y * size + x] &= 0x7f;
							}
						}
						else {
							if (d) {
								output[y * size + x] &= 0x7f;
							}
						}
					}
					else {
						if (c) {
							if (d) {
								output[y * size + x] |= 0x80;
							}
							else {
								output[y * size + x] |= 0x80;
							}
						}
						else {
							if (d) {
								output[y * size + x] |= 0x80;
							}
						}
					}
				}
			}
		}
	}
}
