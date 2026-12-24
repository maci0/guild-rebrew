/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include <math.h>
#include <stdlib.h>
/* clang-format on */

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
/* ADDRESS: GOLDDETL 0x00415150 */
/* ADDRESS: GOLDDE 0x004156a0 */
char d3_UpdateParticleSystem(unsigned char* P, int pos)
{
	unsigned char* P_local = P;
	float normal[4]; /* 16-byte slot: d3_NormalizeVector normalizes v3[0..2] */
	unsigned char* E;
	int spawned;
	int killed;
	int i;
	unsigned int d;
	float ratio;
	float f, vx, vy, vz, nlen, len;

	spawned = 0;
	killed = 0;
	*(unsigned*) (P_local + 0x20) &= ~2u;
	ratio = *(float*) (P_local + 0x10) / (2.0f * *(float*) (P_local + 0xc) + *(float*) (P_local + 4));
	E = *(unsigned char**) (P_local + 0x28);

	for (i = 0; i < *(int*) (P_local + D3_PARTICLE_COUNT_OFFSET); i++, E += 0x54) {
		if ((*(unsigned*) (P_local + 0x20) & 1u) == 0 &&
			((E[0x51] & 1u) != 0 || (unsigned) spawned >= *(unsigned*) (P_local + 0x24))) {
			if ((E[0x51] & 1u) == 0) {
				continue;
			}

			d = (unsigned int) pos - *(unsigned int*) (E + 0x30);
			f = (float) d * 0.33333334f;
			*(int*) (E + 0x30) = pos;
			vx = f * *(float*) E + *(float*) (E + 0x38);
			*(float*) (E + 0x38) = f * *(float*) E + *(float*) (E + 0x38);
			vy = f * *(float*) (E + 4) + *(float*) (E + 0x3c);
			*(float*) (E + 0x3c) = f * *(float*) (E + 4) + *(float*) (E + 0x3c);
			vz = f * *(float*) (E + 8) + *(float*) (E + 0x40);
			*(float*) (E + 0x40) = f * *(float*) (E + 8) + *(float*) (E + 0x40);
			len = sqrt(
				*(float*) E * *(float*) E + *(float*) (E + 4) * *(float*) (E + 4) +
				*(float*) (E + 8) * *(float*) (E + 8)
			);
			nlen = len;
			if (!((float) sqrt(vz * vz + vy * vy + vx * vx) <= *(float*) (P_local + 0xc)) ||
				!(nlen > *(float*) (P_local + 0x14))) {
				*(float*) (E + 4) = *(float*) (E + 4) - f * *(float*) (P_local + 0x1c);
			}
			else {
				normal[0] = vx;
				normal[1] = vy;
				normal[2] = vz;
				d3_NormalizeVector(normal);
				if (normal[1] < 0.0f) {
					E[0x51] &= ~1u;
				}
				else {
					{
						float radius = *(float*) (P_local + 0xc);
						*(float*) (E + 0x38) = radius * normal[0];
					}
					{
						float radius = *(float*) (P_local + 0xc);
						*(float*) (E + 0x3c) = radius * normal[1];
					}
					{
						float radius = *(float*) (P_local + 0xc);
						*(float*) (E + 0x40) = radius * normal[2];
					}
					f = (normal[2] * *(float*) (E + 8) + (normal[1] * *(float*) (E + 4) + normal[0] * *(float*) E)) *
						-2.0f;
					vx = normal[0] * f + *(float*) E;
					*(float*) E = vx;
					vy = normal[1] * f + *(float*) (E + 4);
					*(float*) (E + 4) = vy;
					vz = normal[2] * f + *(float*) (E + 8);
					*(float*) (E + 8) = normal[2] * f + *(float*) (E + 8);
					if (nlen > *(float*) (P_local + 0x14)) {
						{
							float damping = *(float*) (P_local + 0x18);
							*(float*) E = damping * vx;
						}
						{
							float damping = *(float*) (P_local + 0x18);
							*(float*) (E + 4) = damping * vy;
						}
						{
							float damping = *(float*) (P_local + 0x18);
							*(float*) (E + 8) = damping * vz;
						}
					}
				}
			}

			f = MIN(1.0f, 0.2f + MAX(0.0f, *(float*) (E + 0x3c) / *(float*) (P_local + 4))) * 255.0f;
			*(float*) (E + 0x10) = f;
			if (f > 0.0 && *(float*) (E + 0x3c) > 0.0f) {
				E[0x4f] = f;
			}
			else {
				E[0x51] &= ~1u;
			}
			killed++;
			continue;
		}

		*(float*) (E + 0x38) = (float) (rand() * 3.0518509e-05f * 10.0) - 5.0f;
		*(float*) (E + 0x3c) = (float) (rand() * 3.0518509e-05f * 10.0) - 5.0f;
		*(float*) (E + 0x40) = (float) (rand() * 3.0518509e-05f * 10.0) - 5.0f;
		*(float*) (E + 0x38) += *(float*) (P_local + 0);
		{
			float velY = *(float*) (P_local + 4);
			*(float*) (E + 0x3c) = velY + *(float*) (E + 0x3c);
		}
		*(float*) (E + 0x40) += *(float*) (P_local + 8);
		*(float*) (E + 4) = -(*(float*) (P_local + 4) - *(float*) (P_local + 0xc));
		*(float*) E =
			(rand() * 3.0518509e-05f) * ((2.0f * *(float*) (P_local + 0xc)) + (2.0f * *(float*) (P_local + 0xc))) -
			(2.0f * *(float*) (P_local + 0xc));
		*(float*) (E + 8) =
			(rand() * 3.0518509e-05f) * ((2.0f * *(float*) (P_local + 0xc)) + (2.0f * *(float*) (P_local + 0xc))) -
			(2.0f * *(float*) (P_local + 0xc));
		*(float*) E *= ratio;
		{
			float r = ratio;
			*(float*) (E + 4) = r * *(float*) (E + 4);
		}
		{
			float r = ratio;
			*(float*) (E + 8) = r * *(float*) (E + 8);
		}
		*(int*) (E + 0x4c) = *(int*) (P_local + D3_PARTICLE_COLOR_OFFSET);
		*(float*) (E + 0x10) = 255.0f;
		*(float*) (E + 0x48) = *(float*) (P_local + 0xe4);
		*(int*) (E + 0x30) = pos;
		E[0x51] |= 1u;
		spawned++;
	}

	*(unsigned*) (P_local + 0x20) &= ~1u;
	if (killed == 0) {
		*(unsigned*) (P_local + 0x20) |= 2u;
	}
	return 1;
}
