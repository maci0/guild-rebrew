#include "Develop/Units/d3/d3_object.h"
#include <math.h>
#include <stdlib.h>


/* Native Gold emitter count/color precede the add-on fields by eight bytes. */
#if defined(REBREW_GOLD)
#define D3_PARTICLE_COUNT_OFFSET 0xd0
#define D3_PARTICLE_COLOR_OFFSET 0xc8
#else
#define D3_PARTICLE_COUNT_OFFSET 0xd8
#define D3_PARTICLE_COLOR_OFFSET 0xd0
#endif

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* Particle-system update: advances, reflects, recolors or respawns each of
 * P->count particles (stride 0x54) from E = P->particles. Returns 1 when the
 * update ran; P+0x20 bit 1 is set when no active particle was updated. */
/* ADDRESS: GOLDTL 0x00416d50 */
/* ADDRESS: GOLDDE 0x00415150 */
char d3_UpdateParticleSystem(unsigned char *P, int pos)
{
    float normal[4];    /* 16-byte slot: d3_NormalizeVector normalizes v3[0..2] */
    unsigned char *E;
    int spawned;
    int killed;
    int i;
    unsigned int d;
    float ratio;
    float f, vx, vy, vz, nlen;

    spawned = 0;
    killed = 0;
    *(unsigned *)(P + 0x20) &= ~2u;
    ratio = *(float *)(P + 0x10) /
            (2.0f * *(float *)(P + 0xc) + *(float *)(P + 4));
    E = *(unsigned char **)(P + 0x28);

    for (i = 0; i < *(int *)(P + D3_PARTICLE_COUNT_OFFSET); i++, E += 0x54) {
        if ((*(unsigned *)(P + 0x20) & 1u) == 0 &&
            ((E[0x51] & 1u) != 0 ||
             (unsigned)spawned >= *(unsigned *)(P + 0x24))) {
            if ((E[0x51] & 1u) == 0)
                continue;

            d = (unsigned int)pos - *(unsigned int *)(E + 0x30);
            *(int *)(E + 0x30) = pos;
            f = (float)d * 0.33333334f;
            *(float *)(E + 0x38) = vx = f * *(float *)E + *(float *)(E + 0x38);
            *(float *)(E + 0x3c) = vy = f * *(float *)(E + 4) + *(float *)(E + 0x3c);
            *(float *)(E + 0x40) = vz = f * *(float *)(E + 8) + *(float *)(E + 0x40);
            nlen = sqrt(*(float *)E * *(float *)E +
                               *(float *)(E + 4) * *(float *)(E + 4) +
                               *(float *)(E + 8) * *(float *)(E + 8));
            if (!((float)sqrt(vz * vz + vy * vy + vx * vx) <=
                  *(float *)(P + 0xc)) ||
                !(nlen > *(float *)(P + 0x14))) {
                *(float *)(E + 4) =
                    *(float *)(E + 4) - f * *(float *)(P + 0x1c);
            } else {
                normal[0] = vx;
                normal[1] = vy;
                normal[2] = vz;
                d3_NormalizeVector(normal);
                if (normal[1] < 0.0f)
                    E[0x51] &= ~1u;
                else {
                    *(float *)(E + 0x38) = *(float *)(P + 0xc) * normal[0];
                    *(float *)(E + 0x3c) = *(float *)(P + 0xc) * normal[1];
                    *(float *)(E + 0x40) = *(float *)(P + 0xc) * normal[2];
                    f = (normal[2] * *(float *)(E + 8) + (normal[1] * *(float *)(E + 4) +
                         normal[0] * *(float *)E)) *
                        -2.0f;
                    vx = normal[0] * f + *(float *)E;
                    *(float *)E = vx;
                    vy = normal[1] * f + *(float *)(E + 4);
                    *(float *)(E + 4) = vy;
                    vz = normal[2] * f + *(float *)(E + 8);
                    *(float *)(E + 8) = vz;
                    if (nlen > *(float *)(P + 0x14)) {
                        {
                            float damping = *(float *)(P + 0x18);
                            *(float *)E = damping * vx;
                        }
                        {
                            float damping = *(float *)(P + 0x18);
                            *(float *)(E + 4) = damping * vy;
                        }
                        *(float *)(E + 8) = *(float *)(P + 0x18) * vz;
                    }
                }
            }

            f = MIN(1.0f, 0.2f + MAX(0.0f, *(float *)(E + 0x3c) /
                                              *(float *)(P + 4))) *
                255.0f;
            *(float *)(E + 0x10) = f;
            if (f > 0.0 && *(float *)(E + 0x3c) > 0.0f)
                E[0x4f] = f;
            else
                E[0x51] &= ~1u;
            killed++;
            continue;
        }

        *(float *)(E + 0x38) =
            (float)(rand() * 3.0518509e-05f * 10.0) - 5.0f;
        *(float *)(E + 0x3c) =
            (float)(rand() * 3.0518509e-05f * 10.0) - 5.0f;
        *(float *)(E + 0x40) =
            (float)(rand() * 3.0518509e-05f * 10.0) - 5.0f;
        *(float *)(E + 0x38) += *(float *)(P + 0);
        { float velY = *(float *)(P + 4); *(float *)(E + 0x3c) = velY + *(float *)(E + 0x3c); }
        *(float *)(E + 0x40) += *(float *)(P + 8);
        *(float *)(E + 4) = -(*(float *)(P + 4) - *(float *)(P + 0xc));
        *(float *)E = (rand() * 3.0518509e-05f) *
                          ((2.0f * *(float *)(P + 0xc)) + (2.0f * *(float *)(P + 0xc))) -
                      (2.0f * *(float *)(P + 0xc));
        *(float *)(E + 8) = (rand() * 3.0518509e-05f) *
                                ((2.0f * *(float *)(P + 0xc)) + (2.0f * *(float *)(P + 0xc))) -
                            (2.0f * *(float *)(P + 0xc));
        *(float *)E *= ratio;
        *(float *)(E + 4) *= ratio;
        *(int *)(E + 0x4c) = *(int *)(P + D3_PARTICLE_COLOR_OFFSET);
        *(float *)(E + 0x10) = 255.0f;
        *(float *)(E + 8) *= ratio;
        *(int *)(E + 0x48) = *(int *)(P + 0xe4);
        *(int *)(E + 0x30) = pos;
        E[0x51] |= 1u;
        spawned++;
    }

    *(unsigned *)(P + 0x20) &= ~1u;
    if (killed == 0)
        *(unsigned *)(P + 0x20) |= 2u;
    return 1;
}
