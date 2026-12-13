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
	unsigned char *heights, *mask, *output, *previous, *next, *corners;
	float direction[3];
	float strength, gradient, vertical, horizontal, vertical_squared;
	float slope_x, slope_y, inverse_length, normal_x, normal_y, dot, channel;
	int value, channel_int;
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
		gradient = self->f_b8 * self->f_c4.f32;
		gradient += gradient;
		heights = self->f_10.up;
		vertical = self->f_b8 * self->f_a0.f32 * *(float*) 0x5ebae0;
		horizontal = self->f_c4.f32 * self->f_a0.f32;
		horizontal += horizontal;
		vertical_squared = vertical * vertical;
		row = 0;
		for (y = 1; y <= width; ++y) {
			previous = heights + ((y - 2) & (width - 1)) * width;
			next = heights + (y & (width - 1)) * width;
			for (x = 0; x < width; ++x) {
				slope_x = (float) (heights[row + ((x + 1) & (width - 1))] - heights[row + ((x - 1) & (width - 1))]) *
						  gradient;
				slope_y = (float) (next[x] - previous[x]) * horizontal;
				inverse_length = flt_1 / sqrt(slope_y * slope_y + slope_x * slope_x + vertical_squared);
				normal_x = inverse_length * slope_x;
				normal_y = vertical * inverse_length;
				dot = direction[2] * (inverse_length * slope_y) + direction[1] * normal_y + direction[0] * normal_x;
				if (dot >= flt_0_0) {
					continue;
				}
				channel = strength * ((float*) 0xfb9940)[(int) (dot * *(double*) 0x5ebad8)];
				channel_int = (int) channel;
				if (channel_int >= 128) {
					channel_int = 127;
				}
				mask[row + x] |= (unsigned char) channel_int;
			}
			row += width;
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
		step = steps[level];
		size = self->f_0.s32 / step;
		output = *(unsigned char**) (((char*) self) + 0x24 + level * 4);
		for (y = 0; y < size - 1; ++y) {
			for (x = 0; x < size - 1; ++x) {
				corners = mask + (self->f_0.s32 * y + x) * step;
				if (corners[0] >= 128) {
					if (corners[step] >= 128) {
						if (corners[self->f_0.s32 * step] >= 128) {
							if (corners[(self->f_0.s32 + 1) * step] >= 128) {
								continue;
							}
							output[y * size + x] &= 0x7f;
							continue;
						}
						if (corners[(self->f_0.s32 + 1) * step] >= 128) {
							output[y * size + x] |= 0x80;
							continue;
						}
						output[y * size + x] &= 0x7f;
					}
					else {
						if (corners[self->f_0.s32 * step] >= 128) {
							if (corners[(self->f_0.s32 + 1) * step] >= 128) {
								output[y * size + x] |= 0x80;
								continue;
							}
							output[y * size + x] &= 0x7f;
							continue;
						}
						if (corners[(self->f_0.s32 + 1) * step] >= 128) {
							output[y * size + x] |= 0x80;
							continue;
						}
					}
				}
				else {
					if (corners[step] >= 128) {
						if (corners[self->f_0.s32 * step] >= 128) {
							if (corners[(self->f_0.s32 + 1) * step] >= 128) {
								output[y * size + x] &= 0x7f;
								continue;
							}
							output[y * size + x] |= 0x80;
							continue;
						}
						if (corners[(self->f_0.s32 + 1) * step] >= 128) {
							continue;
						}
						output[y * size + x] &= 0x7f;
					}
					else {
						if (corners[self->f_0.s32 * step] >= 128) {
							if (corners[(self->f_0.s32 + 1) * step] >= 128) {
								output[y * size + x] |= 0x80;
								continue;
							}
							output[y * size + x] &= 0x7f;
							continue;
						}
						if (corners[(self->f_0.s32 + 1) * step] >= 128) {
							output[y * size + x] |= 0x80;
						}
					}
				}
			}
		}
	}
}
