#include <math.h>


#include "Develop/Units/d3/d3_particle_emitter.h"
/* ADDRESS: GOLDTL 0x00418210 */
/* ADDRESS: GOLDDE 0x00416010 */
int __cdecl d3_UpdateRockDebrisParticles(char* obj, int now)
{
	int flags;
	unsigned int n;
	float half;
	float f;
	int color;
	int mask;
	int i;
	int alive;
	int r;
	unsigned char* e;
	char* p;
	float dt;
	float len;

	flags = ((D3_PARTICLE_EMITTER*) obj)->f_20.s32;
	if (flags & 1) {
		((D3_PARTICLE_EMITTER*) obj)->f_20.s32 = flags & ~1;
		n = 1;
		color = ((D3_PARTICLE_EMITTER*) obj)->f_24.s32;
		e = ((D3_PARTICLE_EMITTER*) obj)->f_dc.up;
		mask = ((unsigned char*) &color)[3];
		if (e != 0 && e[0x5c] > 0) {
			n = e[0x5c];
		}
		p = ((D3_PARTICLE_EMITTER*) obj)->f_28.p;
		for (i = 0; i < ((D3_PARTICLE_EMITTER*) obj)->f_d8; i++, p += 0x54) {
			if ((*(unsigned char*) (p + 0x51) & 1) == 0) {
				r = rand();
				*(unsigned char*) (p + 0x4e) = ((r & mask) + ((unsigned char*) &color)[2]);
				r = rand();
				*(unsigned char*) (p + 0x4d) = ((r & mask) + ((unsigned char*) &color)[1]);
				r = rand();
				*(unsigned char*) (p + 0x4c) = ((r & mask) + ((unsigned char*) &color)[0]);
				*(unsigned char*) (p + 0x50) =
				    (i % n);
				r = rand();
				*(float*) (p + 0x38) = (float) (((float) r
				    * 3.0518509e-05f) * 4.0) - 2.0f;
				r = rand();
				*(float*) (p + 0x3c) = ((float) r
				    * 3.0518509e-05f) * 1.5f;
				r = rand();
				*(float*) (p + 0x40) = (float) (((float) r
				    * 3.0518509e-05f) * 4.0) - 2.0f;
				r = rand();
				*(float*) p = ((float) r * 3.0518509e-05f)
				    * (((D3_PARTICLE_EMITTER*) obj)->f_10 * 2.0f)
				    - ((D3_PARTICLE_EMITTER*) obj)->f_10;
				r = rand();
				*(float*) (p + 4) = ((float) r * 3.0518509e-05f)
				    * ((D3_PARTICLE_EMITTER*) obj)->f_18
				    + ((D3_PARTICLE_EMITTER*) obj)->f_14;
				r = rand();
				*(float*) (p + 8) = ((float) r * 3.0518509e-05f)
				    * (((D3_PARTICLE_EMITTER*) obj)->f_10 * 2.0f)
				    - ((D3_PARTICLE_EMITTER*) obj)->f_10;
				len = sqrt((*(float*) p * *(float*) p
				    + *(float*) (p + 8) * *(float*) (p + 8)));
				if (len > ((D3_PARTICLE_EMITTER*) obj)->f_10
				    || len < ((D3_PARTICLE_EMITTER*) obj)->f_10 * 0.4) {
					half = ((D3_PARTICLE_EMITTER*) obj)->f_10
					    * 0.25f;
					r = rand();
					f = ((float) r * 3.0518509e-05f)
					    * (half * 2.0f) - half
					    + ((D3_PARTICLE_EMITTER*) obj)->f_10;
					f = f / len;
					*(float*) p = f * *(float*) p;
					*(float*) (p + 8) =
					    f * *(float*) (p + 8);
				}
				r = rand();
				*(float*) (p + 0x10) =
				    ((r & 0x3f) + 0xc0);
				r = rand();
				{
					unsigned char fb;
					int nnow;
					float fv;

					fb = *(unsigned char*) (p + 0x51);
					nnow = now;
					fv = ((float) r * 3.0518509e-05f)
					    * (((D3_PARTICLE_EMITTER*) obj)->f_0 * 2.0f)
					    - ((D3_PARTICLE_EMITTER*) obj)->f_0
					    + ((D3_PARTICLE_EMITTER*) obj)->f_e4.f32;
					*(int*) (p + 0x30) = nnow;
					*(unsigned char*) (p + 0x51) = (fb | 1);
					*(float*) (p + 0x48) = fv;
				}
			}
		}
	}
	p = ((D3_PARTICLE_EMITTER*) obj)->f_28.p;
	alive = 0;
	for (i = 0; i < ((D3_PARTICLE_EMITTER*) obj)->f_d8; i++, p += 0x54) {
		if (*(unsigned char*) (p + 0x51) & 1) {
			dt = (float) (unsigned int)
			    (now - *(int*) (p + 0x30))
			    * 0.33333334f;
			*(int*) (p + 0x30) = now;
			*(float*) (p + 0x38) += dt * *(float*) p;
			*(float*) (p + 0x3c) += dt * *(float*) (p + 4);
			*(float*) (p + 0x40) += dt * *(float*) (p + 8);
			if (*(float*) (p + 0x3c) < ((D3_PARTICLE_EMITTER*) obj)->f_c) {
				*(float*) (p + 0x3c) = ((D3_PARTICLE_EMITTER*) obj)->f_c;
				*(float*) p = *(float*) p
				    - *(float*) p * 0.29f;
				*(float*) (p + 4) = *(float*) (p + 4)
				    * -0.34f;
				*(float*) (p + 8) = *(float*) (p + 8)
				    - *(float*) (p + 8) * 0.31f;
				len = fabs(*(float*) (p + 4));
				if (len < 0.2) {
					*(float*) p = 0.0f;
					*(float*) (p + 4) = 0.0f;
					*(float*) (p + 8) = 0.0f;
				}
			} else {
				if (*(float*) (p + 4) != 0.0f) {
					*(float*) (p + 4) = *(float*) (p + 4)
					    - dt * ((D3_PARTICLE_EMITTER*) obj)->f_4;
				}
			}
			f = dt * ((D3_PARTICLE_EMITTER*) obj)->f_8;
			*(float*) (p + 0x10) = *(float*) (p + 0x10) - f;
			if (*(float*) (p + 0x10) > 0.0) {
				*(unsigned char*) (p + 0x4f) =
				    (int)
				    *(float*) (p + 0x10);
			} else {
				*(unsigned char*) (p + 0x51) &=
				    (unsigned char) ~1;
			}
		}
		if (!(*(unsigned char*) (p + 0x51) & 1)) {
			alive++;
		}
	}
	if (alive >= ((D3_PARTICLE_EMITTER*) obj)->f_d8
	    && (((D3_PARTICLE_EMITTER*) obj)->f_20.s32 & 2) == 0) {
		return 0;
	}
	return 1;
}
