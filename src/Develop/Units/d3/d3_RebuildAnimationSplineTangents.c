extern void __cdecl d3_WrapEulerAnglesPi(float *a, float *b, float *c, float *d);
typedef struct { int i; float f[21]; } D3_SPLINE_KEY;
extern void __cdecl d3_ComputeSplineTangents(D3_SPLINE_KEY *a, D3_SPLINE_KEY *b, D3_SPLINE_KEY *c);

/* Inferred name: rebuilds per-frame animation spline tangents. */
void __cdecl d3_RebuildAnimationSplineTangents(int *state)
{
    int i;
    int j;

    if (state == 0)
        return;
    if ((*(unsigned char *)((int)state + 0x2d) & 4) == 0)
        return;
    if (*state <= 2) {
        i = 0;
        if (*state > 0) {
            for (; i < *state; i++) {
                if ((*(unsigned char *)((int)state + 0x34) & 1) != 0 &&
                    i < *state - 1) {
                    d3_WrapEulerAnglesPi((float *)(i * 0x58 + (char *)state[0x10] + 0x6c),
                                 (float *)(i * 0x58 + (char *)state[0x10] + 0x14),
                                 (float *)(i * 0x58 + (char *)state[0x10] + 0x6c),
                                 (float *)(i * 0x58 + (char *)state[0x10] + 0x14));
                }
                *(int *)(i * 0x58 + (char *)state[0x10] + 0x20) = 0;
                *(int *)(i * 0x58 + (char *)state[0x10] + 0x24) = 0;
                *(int *)(i * 0x58 + (char *)state[0x10] + 0x28) = 0;
                *(int *)(i * 0x58 + (char *)state[0x10] + 0x30) = 0;
                *(int *)(i * 0x58 + (char *)state[0x10] + 0x34) = 0;
                *(int *)(i * 0x58 + (char *)state[0x10] + 0x38) = 0;
                *(int *)(i * 0x58 + (char *)state[0x10] + 0x40) = 0;
                *(int *)(i * 0x58 + (char *)state[0x10] + 0x44) = 0;
                *(int *)(i * 0x58 + (char *)state[0x10] + 0x48) = 0;
                *(int *)(i * 0x58 + (char *)state[0x10] + 0x4c) = 0;
                *(int *)(i * 0x58 + (char *)state[0x10] + 0x50) = 0;
                *(int *)(i * 0x58 + (char *)state[0x10] + 0x54) = 0;
            }
        }
    } else {
        for (j = 0; j < *state; j++) {
            if ((*(unsigned char *)((int)state + 0x34) & 1) != 0 &&
                j < *state - 1) {
                d3_WrapEulerAnglesPi((float *)((char *)state[0x10] + j * 0x58 + 0x6c),
                             (float *)((char *)state[0x10] + j * 0x58 + 0x14),
                             (float *)((char *)state[0x10] + j * 0x58 + 0x6c),
                             (float *)((char *)state[0x10] + j * 0x58 + 0x14));
            }
            if (j == 0) {
                *(int *)((char *)state[0x10] + 0x20) = 0;
                *(int *)((char *)state[0x10] + 0x24) = 0;
                *(int *)((char *)state[0x10] + 0x28) = 0;
                *(int *)((char *)state[0x10] + 0x40) = 0;
                *(int *)((char *)state[0x10] + 0x44) = 0;
                *(int *)((char *)state[0x10] + 0x48) = 0;
            } else if (j < *state - 1) {
                if (j == *state - 2) {
                    if ((*(unsigned char *)((int)state + 0x2d) & 0x10) || (*(unsigned char *)((int)state + 0x2d) & 1)) {
                        *(int *)((char *)state[0x10] + j * 0x58 + 0x30) = 0;
                        *(int *)((char *)state[0x10] + j * 0x58 + 0x34) = 0;
                        *(int *)((char *)state[0x10] + j * 0x58 + 0x38) = 0;
                        *(int *)((char *)state[0x10] + j * 0x58 + 0x4c) = 0;
                        *(int *)((char *)state[0x10] + j * 0x58 + 0x50) = 0;
                        *(int *)((char *)state[0x10] + j * 0x58 + 0x54) = 0;
                    }
                }
                d3_ComputeSplineTangents(
                    (D3_SPLINE_KEY *)((char *)state[0x10] + j * 0x58 - 0x58),
                    (D3_SPLINE_KEY *)((char *)state[0x10] + j * 0x58),
                    (D3_SPLINE_KEY *)((char *)state[0x10] + (j + 1) * 0x58));
            } else {
                if ((*(unsigned char *)((int)state + 0x2d) & 0x10) == 0 && (*(unsigned char *)((int)state + 0x2d) & 1) == 0) {
                    d3_ComputeSplineTangents(
                        (D3_SPLINE_KEY *)((char *)state[0x10] + j * 0x58 - 0x58),
                        (D3_SPLINE_KEY *)((char *)state[0x10] + j * 0x58),
                        (D3_SPLINE_KEY *)state[0x10]);
                } else {
                    *(int *)((char *)state[0x10] + j * 0x58 + 0x20) = 0;
                    *(int *)((char *)state[0x10] + j * 0x58 + 0x24) = 0;
                    *(int *)((char *)state[0x10] + j * 0x58 + 0x28) = 0;
                    *(int *)((char *)state[0x10] + j * 0x58 + 0x30) = 0;
                    *(int *)((char *)state[0x10] + j * 0x58 + 0x34) = 0;
                    *(int *)((char *)state[0x10] + j * 0x58 + 0x38) = 0;
                    *(int *)((char *)state[0x10] + j * 0x58 + 0x40) = 0;
                    *(int *)((char *)state[0x10] + j * 0x58 + 0x44) = 0;
                    *(int *)((char *)state[0x10] + j * 0x58 + 0x48) = 0;
                    *(int *)((char *)state[0x10] + j * 0x58 + 0x4c) = 0;
                    *(int *)((char *)state[0x10] + j * 0x58 + 0x50) = 0;
                    *(int *)((char *)state[0x10] + j * 0x58 + 0x54) = 0;
                }
            }
        }
    }
}
