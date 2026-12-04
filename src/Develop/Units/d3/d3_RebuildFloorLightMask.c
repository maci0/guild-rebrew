#include <math.h>
#include <float.h>
#include <string.h>
extern int d3_ActiveScene;
extern float d3_UnitAxisVectors[3];
extern float flt_0_0;
extern float flt_1;

void __cdecl d3_InvalidateFloorChunks(char* self);
void __cdecl d3_TransformDirection(char* node, float* input, float* output);
char __cdecl d3_CollectFloorLightCallback(char* node, void* context);
char __cdecl d3_VisitSceneObjectsUntilStopped(char* scene, char* node,
    unsigned int flags, char (__cdecl* callback)(char*, void*), void* context);

/* Inferred: Gold rebuilds the light mask and three levels of triangle flags. */
/* ADDRESS: GOLD 0x00441860 */
void __cdecl d3_RebuildFloorLightMask(char* self)
{
    char* context[2];
    char* light;
    unsigned char *heights, *mask, *output, *previous, *next, *corners;
    float direction[3];
    float strength, gradient, vertical, horizontal, vertical_squared;
    float slope_x, slope_y, inverse_length, normal_x, normal_y, dot, channel;
    double rounded, fraction;
    unsigned int value, rounding;
    int width, row, x, y, level, step, size, code, index;
    int steps[3];

    if ((self[0x1c70] & 2) != 0 || *(void**)(self + 0x1c) == 0) return;
    d3_InvalidateFloorChunks(self);
    width = *(int*)self;
    mask = *(unsigned char**)(self + 0x1c);
    memset(mask, 0, width * width);
    context[0] = self;
    context[1] = 0;
    d3_VisitSceneObjectsUntilStopped(*(char**) &d3_ActiveScene, 0, 0xe,
        d3_CollectFloorLightCallback, context);
    light = context[1];
    if (light != 0) {
        strength = *(float*)(light + 0x94) * *(float*)0x5eb7ac;
        *(float*)(self + 0xd0) = *(float*)(light + 0x5c) * *(float*)0x5eba6c;
        *(float*)(self + 0xd4) = *(float*)(light + 0x60) * *(float*)0x5eba6c;
        *(float*)(self + 0xd8) = *(float*)(light + 0x64) * *(float*)0x5eba6c;
        d3_TransformDirection(light, d3_UnitAxisVectors, direction);
        gradient = *(float*)(self + 0xb8) * *(float*)(self + 0xc4);
        gradient += gradient;
        heights = *(unsigned char**)(self + 0x10);
        vertical = *(float*)(self + 0xb8) * *(float*)(self + 0xa0) * *(float*)0x5ebae0;
        horizontal = *(float*)(self + 0xc4) * *(float*)(self + 0xa0);
        horizontal += horizontal;
        vertical_squared = vertical * vertical;
        row = 0;
        for (y = 1; y <= width; ++y) {
            previous = heights + ((y - 2) & (width - 1)) * width;
            next = heights + (y & (width - 1)) * width;
            for (x = 0; x < width; ++x) {
                slope_x = (float)(heights[row + ((x + 1) & (width - 1))] -
                    heights[row + ((x - 1) & (width - 1))]) * gradient;
                slope_y = (float)(next[x] - previous[x]) * horizontal;
                inverse_length = flt_1 /
                    sqrt(slope_y*slope_y + slope_x*slope_x + vertical_squared);
                normal_x = inverse_length * slope_x;
                normal_y = vertical * inverse_length;
                dot = direction[2]*(inverse_length*slope_y) +
                    direction[1]*normal_y + direction[0]*normal_x;
                if (dot < flt_0_0) {
                    index = (int)(dot * *(double*)0x5ebad8);
                    channel = strength * ((float*)0xfb9940)[index];
                    /* Native 441a7f FISTP uses the caller's rounding mode. */
                    rounding = _controlfp(0, 0) & _MCW_RC;
                    if (rounding == _RC_DOWN) index = (int)floor(channel);
                    else if (rounding == _RC_UP) index = (int)ceil(channel);
                    else if (rounding == _RC_CHOP) index = (int)channel;
                    else {
                        rounded = floor(channel);
                        index = (int)rounded;
                        fraction = (double)channel - rounded;
                        if (fraction > 0.5 || (fraction == 0.5 && (index & 1))) ++index;
                    }
                    value = (unsigned int)index;
                    if (value > 127) value = 127;
                    mask[row + x] |= (unsigned char)value;
                }
            }
            row += width;
        }
    } else {
        *(float*)(self + 0xd0) = 255.0f;
        *(float*)(self + 0xd4) = 255.0f;
        *(float*)(self + 0xd8) = 255.0f;
    }
    steps[0] = 1;
    steps[1] = 2;
    steps[2] = 4;
    for (level = 0; level < 3; ++level) {
        step = steps[level];
        size = *(int*)self / step;
        output = *(unsigned char**)(self + 0x24 + level * 4);
        for (y = 0; y < size - 1; ++y) {
            for (x = 0; x < size - 1; ++x) {
                corners = mask + (*(int*)self*y + x)*step;
                code = (corners[0] >> 7) << 3;
                code |= (corners[step] >> 7) << 2;
                code |= (corners[*(int*)self * step] >> 7) << 1;
                code |= corners[(*(int*)self + 1) * step] >> 7;
                /* All 16 cases checked against native 441b76..441c4e. */
                switch (code) {
                case 1: case 6: case 7: case 8: case 14:
                    output[y*size+x] |= 0x80;
                    break;
                case 2: case 4: case 9: case 11: case 13:
                    output[y*size+x] &= 0x7f;
                    break;
                }
            }
        }
    }
}
