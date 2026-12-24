#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_particle_emitter.h"
static const double dbl_2_div_9 = 0.2222222222222222;
static const double dbl_2_div_7 = 0.2857142857142857;
static const double dbl_0_25 = 0.25;

int rand(void);

/* ADDRESS: GOLDTL 0x00417570 */
unsigned char d3_UpdateParticleEmitter(D3_PARTICLE_EMITTER* obj, int now)
{
	char* rec;
	int i;
	unsigned int dt;
	float f1;
	float fv;
	unsigned char flags;

	rec = obj->particles;
	i = 0;
	if (obj->particleCapacity > 0) {
		do {
			flags = *(unsigned char*) (rec + 0x51);
			if (flags & 1) {
				dt = now - *(int*) (rec + 0x30);
				*(int*) (rec + 0x30) = now;
				f1 = dt * 0.33333334f;
				*(float*) (rec + 0x38) = f1 * *(float*) rec + *(float*) (rec + 0x38);
				*(float*) (rec + 0x3c) = f1 * *(float*) (rec + 4) + *(float*) (rec + 0x3c);
				*(float*) (rec + 0x40) = f1 * *(float*) (rec + 8) + *(float*) (rec + 0x40);
				*(float*) (rec + 0x10) -= f1 * obj->f_4;
				if (*(float*) (rec + 0x10) > 0.0) {
					*(unsigned char*) (rec + 0x4f) = (unsigned char) *(float*) (rec + 0x10);
				}
				else {
					*(unsigned char*) (rec + 0x51) = flags & 0xfe;
				}
			}
			else {
				*(float*) (rec + 0x38) =
					(obj->f_e4.f32 * dbl_2_div_7 + obj->f_e4.f32 * dbl_2_div_7) * (rand() * 3.051851e-5f) -
					obj->f_e4.f32 * dbl_2_div_7;
				*(float*) (rec + 0x3c) =
					(obj->f_e4.f32 * dbl_2_div_9 + obj->f_e4.f32 * dbl_2_div_9) * (rand() * 3.051851e-5f) -
					obj->f_e4.f32 * dbl_2_div_9;
				*(float*) (rec + 0x40) =
					(obj->f_e4.f32 * dbl_2_div_7 + obj->f_e4.f32 * dbl_2_div_7) * (rand() * 3.051851e-5f) -
					obj->f_e4.f32 * dbl_2_div_7;
				*(float*) rec =
					(obj->f_0 * dbl_0_25 + obj->f_0 * dbl_0_25) * (rand() * 3.051851e-5f) - obj->f_0 * dbl_0_25;
				*(float*) (rec + 4) = rand() * 3.051851e-5f - 0.5 + obj->f_0;
				*(float*) (rec + 8) =
					(obj->f_0 * dbl_0_25 + obj->f_0 * dbl_0_25) * (rand() * 3.051851e-5f) - obj->f_0 * dbl_0_25;
				*(unsigned char*) (rec + 0x4e) = rand() & 0x3f;
				*(unsigned char*) (rec + 0x4d) = rand() & 0x3f;
				*(unsigned char*) (rec + 0x4c) = rand() & 0x3f;
				*(float*) (rec + 0x10) = (float) (rand() & 0x3f);
				fv = obj->f_e4.f32 - 2.0f;
				*(float*) (rec + 0x48) = (fv + fv) * (rand() * 3.051851e-5f) - fv + obj->f_e4.f32;
				*(int*) (rec + 0x30) = now;
				*(unsigned char*) (rec + 0x51) |= 1;
			}
			i++;
			rec += 0x54;
		} while (i < obj->particleCapacity);
	}
	return 1;
}
