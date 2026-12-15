#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_object.h"

#include <float.h>
#include <math.h>
#include <string.h>
extern float d3_UnitAxisVectors[3];
extern float flt_0_0;
extern float flt_1;

void d3_TransformDirection(char* node, float* input, float* output);
char d3_CollectFloorLightCallback(char* node, void* context);
char d3_VisitSceneObjectsUntilStopped(
	char* scene,
	char* node,
	unsigned int flags,
	char (*callback)(char*, void*),
	void* context
);

/* Inferred: Gold rebuilds the light mask and three levels of triangle flags. */
/* ADDRESS: GOLD 0x00441860 */
void d3_RebuildFloorLightMask(D3_FLOOR_GOLD* self)
{
	char* context[2];
	char* light;
	unsigned char *heights, *mask, *output, *previous, *next, *corners;
	float direction[3];
	float strength, gradient, vertical, horizontal, vertical_squared;
	float slope_x, slope_y, inverse_length, dot, channel;
	volatile float normal_x, normal_y;
	int slope_x_int, slope_y_int, x_next;
	volatile int channel_int;
	volatile int* volatile channel_ptr;
	unsigned int channel_u;
	int channel_index;
	unsigned char corner0, corner2, corner3;
	volatile unsigned char corner1;
	unsigned char* out_cell;
	int width, row, x, y, level, size;
	volatile int step;
	volatile int steps[3];

	if ((self->renderFlags.c & 2) != 0 || self->lightMask.vp == 0) {
		return;
	}
	d3_InvalidateFloorChunks((char*) self);
	width = self->heightGridSide.s32;
	mask = self->lightMask.up;
	memset(mask, 0, width * width);
	context[0] = (char*) self;
	context[1] = 0;
	d3_VisitSceneObjectsUntilStopped(*(char**) &d3_ActiveScene, 0, 0xe, d3_CollectFloorLightCallback, context);
	light = context[1];
	if (light != 0) {
		strength = *(float*) (light + 0x94) * *(float*) 0x5eb7ac;
		self->lightRed = *(float*) (light + 0x5c) * *(float*) 0x5eba6c;
		self->lightGreen = *(float*) (light + 0x60) * *(float*) 0x5eba6c;
		self->lightBlue = *(float*) (light + 0x64) * *(float*) 0x5eba6c;
		d3_TransformDirection(light, d3_UnitAxisVectors, direction);
		gradient = self->negativeCellStep;
		gradient *= self->heightUnitScale.f32;
		gradient += gradient;
		mask = self->lightMask.up;
		heights = self->heightMap.up;
		vertical = self->negativeCellStep;
		vertical *= self->horizontalCellSize.f32;
		vertical *= *(float*) 0x5ebae0;
		horizontal = self->heightUnitScale.f32;
		horizontal *= self->horizontalCellSize.f32;
		horizontal += horizontal;
		vertical_squared = vertical * vertical;
		row = 0;
		for (y = 1; y <= width; ++y) {
			previous = heights + ((y - 2) & (width - 1)) * width;
			next = heights + (y & (width - 1)) * width;
			for (x = 1; x <= width; ++x) {
				slope_x_int = heights[row + (x & (width - 1))];
				slope_x_int -= heights[row + ((x - 2) & (width - 1))];
				slope_x = (float) slope_x_int * gradient;
				slope_y_int = next[x - 1];
				slope_y_int -= previous[x - 1];
				slope_y = (float) slope_y_int * horizontal;
				inverse_length = 1.0f / (float) sqrt(slope_y * slope_y + slope_x * slope_x + vertical_squared);
				normal_x = inverse_length * slope_x;
				normal_y = vertical * inverse_length;
				dot = (direction[2] * (inverse_length * slope_y) + direction[1] * normal_y) + direction[0] * normal_x;
				if (dot < 0.0f) {
					channel_ptr = &channel_int;
					channel_index = (int) (dot * *(double*) 0x5ebad8);
					channel = strength * d3_FloorLightFalloffTable[-channel_index];
					*channel_ptr = (int) channel;
					channel_u = *channel_ptr;
					if (channel_u > 127) {
						channel_u = 127;
					}
					mask[row + x - 1] |= (unsigned char) channel_u;
				}
			}
			row += width;
		}
	}
	else {
		self->lightRed = 255.0f;
		self->lightGreen = 255.0f;
		self->lightBlue = 255.0f;
	}
	steps[0] = 1;
	steps[1] = 2;
	steps[2] = 4;
	for (level = 0; level < 3; ++level) {
		step = steps[level];
		size = self->heightGridSide.s32 / step;
		output = ((unsigned char**) &self->fullResolutionSubdivision)[level];
		for (y = 0; y < size - 1; ++y) {
			out_cell = output;
			for (x = 0; x < size - 1; ++x) {
				corners = self->lightMask.up + (self->heightGridSide.s32 * y + x) * step;
				corner0 = corners[0] >> 7;
				corner1 = corners[step] >> 7;
				corner2 = corners[self->heightGridSide.s32 * step] >> 7;
				corner3 = corners[(self->heightGridSide.s32 + 1) * step] >> 7;
				if ((corner0 && corner1 && corner2 && !corner3) || (corner0 && !corner1 && !corner2 && !corner3) ||
					(!corner0 && !corner1 && !corner2 && corner3)) {
					*out_cell |= 0x80;
				}
				else if (
					(corner0 && corner1 && !corner2 && corner3) || (corner0 && !corner1 && corner2 && corner3) ||
					(!corner0 && corner1 && corner2 && !corner3) || (!corner0 && corner1 && !corner2 && !corner3) ||
					(!corner0 && !corner1 && corner2 && !corner3)
				) {
					*out_cell &= 0x7f;
				}
				++out_cell;
			}
			output += size;
		}
	}
}
