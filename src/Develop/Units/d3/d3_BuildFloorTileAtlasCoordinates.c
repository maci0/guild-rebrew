#include <stdlib.h>
extern char d3_TwoPi[];
extern float flt_1;
void __cdecl d3_BuildEulerRotationMatrix(float*, float*);

/* Inferred: one inset base record followed by 63 randomized coordinate records. */
/* ADDRESS: GOLD 0x0043f300 */
void __cdecl d3_BuildFloorTileAtlasCoordinates(float* output)
{
    float inset, extent, high, x, y, scale;
    float angle[3], matrix[16];
    float ux, uy, vx, vy, diagonal_x, diagonal_y;
    int record, triangle;
    inset = flt_1 / (float)*(unsigned int*)0x633748;
    extent = (flt_1 - inset) - inset;
    high = extent + inset;
    output[0] = inset; output[1] = high;
    output[2] = inset; output[3] = inset;
    output[4] = high; output[5] = inset;
    output[6] = high; output[7] = inset;
    output[8] = high; output[9] = high;
    output[10] = inset; output[11] = high;
    output[12] = inset; output[13] = inset;
    output[14] = high; output[15] = high;
    output[16] = inset; output[17] = high;
    output[18] = inset; output[19] = inset;
    output[20] = high; output[21] = inset;
    output[22] = high; output[23] = high;
    output += 24;
    for (record = 0; record < 63; ++record) {
        for (triangle = 0; triangle < 4; ++triangle) {
            x = (float)rand() * *(float*)0x5eb8f8;
            y = (float)rand() * *(float*)0x5eb8f8;
            scale = (float)rand() * *(float*)0x5ebad0 + *(float*)0x5ebacc;
            angle[0] = 0.0f;
            angle[1] = 0.0f;
            angle[2] = (float)rand() * *(float*) d3_TwoPi * *(float*)0x5eb8f8;
            d3_BuildEulerRotationMatrix(angle, matrix);
            ux = matrix[4] * 0.0f + matrix[8] * 0.0f + matrix[0];
            uy = matrix[5] * 0.0f + matrix[9] * 0.0f + matrix[1];
            vx = matrix[0] * 0.0f + matrix[8] * 0.0f + matrix[4];
            vy = matrix[1] * 0.0f + matrix[9] * 0.0f + matrix[5];
            diagonal_x = matrix[8] * 0.0f + matrix[4] + matrix[0];
            diagonal_y = matrix[9] * 0.0f + matrix[5] + matrix[1];
            if (triangle == 0) {
                output[0] = vx * scale + x; output[1] = vy * scale + y;
                output[2] = x; output[3] = y;
                output[4] = ux * scale + x; output[5] = uy * scale + y;
            } else if (triangle == 1) {
                output[0] = ux * scale + x; output[1] = uy * scale + y;
                output[2] = diagonal_x * scale + x; output[3] = diagonal_y * scale + y;
                output[4] = vx * scale + x; output[5] = vy * scale + y;
            } else if (triangle == 2) {
                output[0] = x; output[1] = y;
                output[2] = diagonal_x * scale + x; output[3] = diagonal_y * scale + y;
                output[4] = vx * scale + x; output[5] = vy * scale + y;
            } else {
                output[0] = x; output[1] = y;
                output[2] = ux * scale + x; output[3] = uy * scale + y;
                output[4] = diagonal_x * scale + x; output[5] = diagonal_y * scale + y;
            }
            output += 6;
        }
    }
}
