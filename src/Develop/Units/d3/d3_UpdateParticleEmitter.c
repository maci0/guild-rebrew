#include "Develop/Units/d3/d3_particle_emitter.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern double dbl_2_div_9;
extern double dbl_2_div_7;

int __cdecl rand(void);

/* ADDRESS: GOLDTL 0x00417570 */
unsigned char __cdecl d3_UpdateParticleEmitter(D3_PARTICLE_EMITTER* obj, int now)
{
	char* rec;
	int i;
	unsigned int dt;
	double span;
	double f1;
	double v;
	float fv; unsigned char flags;

	i = 0;
	rec = obj->f_28;
	if (obj->f_d8 <= 0) {
		return 1;
	}
	do { flags = *(unsigned char*) (rec + 0x51);
		if (flags & 1) {
			dt = (unsigned int) now - *(unsigned int*) (rec + 0x30);
			*(int*) (rec + 0x30) = now;
			span = dt;
			f1 = span * flt_one_third;
			*(float*) (rec + 0x38) = (f1 * *(float*) rec + *(float*) (rec + 0x38));
			*(float*) (rec + 0x3c) = (f1 * *(float*) (rec + 4) + *(float*) (rec + 0x3c));
			*(float*) (rec + 0x40) = (f1 * *(float*) (rec + 8) + *(float*) (rec + 0x40));
			*(float*) (rec + 0x10) = fv = (*(float*) (rec + 0x10) - f1 * obj->f_4);
			if (0.0 < fv) {
				*(unsigned char*) (rec + 0x4f) = (int) fv;
			} else {
				*(unsigned char*) (rec + 0x51) = flags & 0xfe;
			}
		} else {
			v = ((double) obj->f_e4.f32 * dbl_2_div_7 + (double) obj->f_e4.f32 * dbl_2_div_7)
			    * ((double) rand() * flt_inv_32767)
			    - (double) obj->f_e4.f32 * dbl_2_div_7;
			*(float*) (rec + 0x38) = v;
			v = ((double) obj->f_e4.f32 * dbl_2_div_9 + (double) obj->f_e4.f32 * dbl_2_div_9)
			    * ((double) rand() * flt_inv_32767)
			    - (double) obj->f_e4.f32 * dbl_2_div_9;
			*(float*) (rec + 0x3c) = v;
			v = ((double) obj->f_e4.f32 * dbl_2_div_7 + (double) obj->f_e4.f32 * dbl_2_div_7)
			    * ((double) rand() * flt_inv_32767)
			    - (double) obj->f_e4.f32 * dbl_2_div_7;
			*(float*) (rec + 0x40) = v;
			*(float*) rec = (((double) obj->f_0 * dbl_0_25 + (double) obj->f_0 * dbl_0_25) * ((double) rand() * flt_inv_32767) - (double) obj->f_0 * dbl_0_25);
			*(float*) (rec + 4) = ((double) rand() * flt_inv_32767 - dbl_0_5 + obj->f_0);
			*(float*) (rec + 8) = (((double) obj->f_0 * dbl_0_25 + (double) obj->f_0 * dbl_0_25) * ((double) rand() * flt_inv_32767) - (double) obj->f_0 * dbl_0_25);
			*(unsigned char*) (rec + 0x4e) = (rand() & 0x3f);
			*(unsigned char*) (rec + 0x4d) = (rand() & 0x3f);
			*(unsigned char*) (rec + 0x4c) = (rand() & 0x3f);
			*(float*) (rec + 0x10) = (rand() & 0x3f);
			fv = obj->f_e4.f32 - 2.0f;
			*(float*) (rec + 0x48) = (((double) fv + (double) fv) * ((double) rand() * flt_inv_32767) - (double) fv + obj->f_e4.f32);
			*(int*) (rec + 0x30) = now;
			*(unsigned char*) (rec + 0x51) = *(unsigned char*) (rec + 0x51) | 1;
		}
		i++;
		rec += 0x54;
	} while (i < obj->f_d8);
	return 1;
}
