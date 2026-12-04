#include "Develop/Units/d3/d3_object_animation.h"
extern void __cdecl d3_WrapEulerAnglesPi(int *a, int *b, int *c, int *d);
extern void __cdecl d3_ComputeSplineTangents(int *a, int *b, int *c);

/* ADDRESS: GOLDTL 0x004337c0 */
/* ADDRESS: GOLDDE 0x0042cd80 */
void __cdecl d3_BuildAnimSplineTangents(D3_OBJECT_ANIMATION* state)
{
    int i;
    int j;

    if (state == 0)
        return;
    if ((state->f_2d & 4) == 0)
        return;
    if (state->f_0 <= 2) {
        i = 0;
        if (state->f_0 > 0) {
            for (; i < state->f_0; i++) {
                if ((state->f_34 & 1) != 0 &&
                    i < state->f_0 - 1) {
                    d3_WrapEulerAnglesPi((int *)(i * 0x58 + (char *)state->f_40.s32 + 0x6c),
                                 (int *)(i * 0x58 + (char *)state->f_40.s32 + 0x14),
                                 (int *)(i * 0x58 + (char *)state->f_40.s32 + 0x6c),
                                 (int *)(i * 0x58 + (char *)state->f_40.s32 + 0x14));
                }
                *(int *)(i * 0x58 + (char *)state->f_40.s32 + 0x20) = 0;
                *(int *)(i * 0x58 + (char *)state->f_40.s32 + 0x24) = 0;
                *(int *)(i * 0x58 + (char *)state->f_40.s32 + 0x28) = 0;
                *(int *)(i * 0x58 + (char *)state->f_40.s32 + 0x30) = 0;
                *(int *)(i * 0x58 + (char *)state->f_40.s32 + 0x34) = 0;
                *(int *)(i * 0x58 + (char *)state->f_40.s32 + 0x38) = 0;
                *(int *)(i * 0x58 + (char *)state->f_40.s32 + 0x40) = 0;
                *(int *)(i * 0x58 + (char *)state->f_40.s32 + 0x44) = 0;
                *(int *)(i * 0x58 + (char *)state->f_40.s32 + 0x48) = 0;
                *(int *)(i * 0x58 + (char *)state->f_40.s32 + 0x4c) = 0;
                *(int *)(i * 0x58 + (char *)state->f_40.s32 + 0x50) = 0;
                *(int *)(i * 0x58 + (char *)state->f_40.s32 + 0x54) = 0;
            }
        }
    } else {
        for (j = 0; j < state->f_0; j++) {
            if ((state->f_34 & 1) != 0 &&
                j < state->f_0 - 1) {
                d3_WrapEulerAnglesPi((int *)((char *)state->f_40.s32 + j * 0x58 + 0x6c),
                             (int *)((char *)state->f_40.s32 + j * 0x58 + 0x14),
                             (int *)((char *)state->f_40.s32 + j * 0x58 + 0x6c),
                             (int *)((char *)state->f_40.s32 + j * 0x58 + 0x14));
            }
            if (j == 0) {
                *(int *)((char *)state->f_40.s32 + 0x20) = 0;
                *(int *)((char *)state->f_40.s32 + 0x24) = 0;
                *(int *)((char *)state->f_40.s32 + 0x28) = 0;
                *(int *)((char *)state->f_40.s32 + 0x40) = 0;
                *(int *)((char *)state->f_40.s32 + 0x44) = 0;
                *(int *)((char *)state->f_40.s32 + 0x48) = 0;
            } else if (j < state->f_0 - 1) {
                if (j == state->f_0 - 2) {
                    if ((state->f_2d & 0x10) || (state->f_2d & 1)) {
                        *(int *)((char *)state->f_40.s32 + j * 0x58 + 0x30) = 0;
                        *(int *)((char *)state->f_40.s32 + j * 0x58 + 0x34) = 0;
                        *(int *)((char *)state->f_40.s32 + j * 0x58 + 0x38) = 0;
                        *(int *)((char *)state->f_40.s32 + j * 0x58 + 0x4c) = 0;
                        *(int *)((char *)state->f_40.s32 + j * 0x58 + 0x50) = 0;
                        *(int *)((char *)state->f_40.s32 + j * 0x58 + 0x54) = 0;
                    }
                }
                d3_ComputeSplineTangents(
                    (int *)((char *)state->f_40.s32 + j * 0x58 - 0x58),
                    (int *)((char *)state->f_40.s32 + j * 0x58),
                    (int *)((char *)state->f_40.s32 + (j + 1) * 0x58));
            } else {
                if ((state->f_2d & 0x10) == 0 && (state->f_2d & 1) == 0) {
                    d3_ComputeSplineTangents(
                        (int *)((char *)state->f_40.s32 + j * 0x58 - 0x58),
                        (int *)((char *)state->f_40.s32 + j * 0x58),
                        (int *)state->f_40.s32);
                } else {
                    *(int *)((char *)state->f_40.s32 + j * 0x58 + 0x20) = 0;
                    *(int *)((char *)state->f_40.s32 + j * 0x58 + 0x24) = 0;
                    *(int *)((char *)state->f_40.s32 + j * 0x58 + 0x28) = 0;
                    *(int *)((char *)state->f_40.s32 + j * 0x58 + 0x30) = 0;
                    *(int *)((char *)state->f_40.s32 + j * 0x58 + 0x34) = 0;
                    *(int *)((char *)state->f_40.s32 + j * 0x58 + 0x38) = 0;
                    *(int *)((char *)state->f_40.s32 + j * 0x58 + 0x40) = 0;
                    *(int *)((char *)state->f_40.s32 + j * 0x58 + 0x44) = 0;
                    *(int *)((char *)state->f_40.s32 + j * 0x58 + 0x48) = 0;
                    *(int *)((char *)state->f_40.s32 + j * 0x58 + 0x4c) = 0;
                    *(int *)((char *)state->f_40.s32 + j * 0x58 + 0x50) = 0;
                    *(int *)((char *)state->f_40.s32 + j * 0x58 + 0x54) = 0;
                }
            }
        }
    }
}
