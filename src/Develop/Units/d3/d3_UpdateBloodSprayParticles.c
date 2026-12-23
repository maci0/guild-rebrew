#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_particle_emitter.h"
typedef struct {
	float px, py, pz;
	char p0c[4];
	float vx, vy, vz;
	char p1c[0x30 - 0x1c];
	int t;
	char p34[4];
	float nx, ny, nz;
	char p44[4];
	float w;
	char p4c[3];
	unsigned char c4f;
	char p50;
	unsigned char fl;
	char p52[2];
} Rec;

extern int rand(void);
extern float flt_0_8;
extern float flt_1_5259255em6;

/* Update the animated particle records of an emitter.  Each active record
 * integrates its position, ages the elapsed timer and re-seeds itself when it
 * expires; the live records are counted and, once the emitter is enabled, the
 * free records up to half its capacity are seeded and the dirty flag cleared. */
/* ADDRESS: GOLDTL 0x00417870 */
/* ADDRESS: GOLD 0x00415bb0 */
/* ADDRESS: GOLDDE 0x00415bb0 */
/* ADDRESS: GOLDDETL 0x00415670 */
char d3_UpdateBloodSprayParticles(char* emitter, int timeNow)
{
	Rec* rec;
	char* base;
	int count;
	int half;
	int i;
	unsigned int t;
	float v;
	float f;

	half = (((D3_PARTICLE_EMITTER*) emitter)->f_20.u32 >> 1);
	count = 0;
	base = ((D3_PARTICLE_EMITTER*) emitter)->particles;
	for (i = 0; i < ((D3_PARTICLE_EMITTER*) emitter)->particleCapacity; i++) {
		rec = (Rec*) base + i;
		if (rec->fl & 1) {
			t = (timeNow - ((Rec*) ((D3_PARTICLE_EMITTER*) emitter)->particles + i)->t);
			v = (float) t * 0.001f;
			((Rec*) ((D3_PARTICLE_EMITTER*) emitter)->particles + i)->nx =
				((Rec*) ((D3_PARTICLE_EMITTER*) emitter)->particles + i)->vx +
				((Rec*) ((D3_PARTICLE_EMITTER*) emitter)->particles + i)->px;
			((Rec*) ((D3_PARTICLE_EMITTER*) emitter)->particles + i)->ny =
				((Rec*) ((D3_PARTICLE_EMITTER*) emitter)->particles + i)->vy +
				((Rec*) ((D3_PARTICLE_EMITTER*) emitter)->particles + i)->py;
			((Rec*) ((D3_PARTICLE_EMITTER*) emitter)->particles + i)->nz =
				((Rec*) ((D3_PARTICLE_EMITTER*) emitter)->particles + i)->vz +
				*(float*) (((D3_PARTICLE_EMITTER*) emitter)->particles + i * 0x54 + 8);
			((Rec*) ((D3_PARTICLE_EMITTER*) emitter)->particles + i)->w =
				flt_0_8 * v + ((Rec*) ((D3_PARTICLE_EMITTER*) emitter)->particles + i)->w;
			((Rec*) ((D3_PARTICLE_EMITTER*) emitter)->particles + i)->py =
				((Rec*) ((D3_PARTICLE_EMITTER*) emitter)->particles + i)->py - v;
			if (((Rec*) ((D3_PARTICLE_EMITTER*) emitter)->particles + i)->ny < -10.0) {
				rec->fl &= 0xfe;
			}
			rec->vx = rec->nx;
			rec->vy = rec->ny;
			rec->vz = rec->nz;
			f = rec->ny * 1.5f + 50.0f;
			if (0.0f > f) {
				f = 0.0f;
			}
			rec->c4f = (int) f;
		}
		if (!(rec->fl & 1)) {
			count++;
		}
	}
	if (!(((D3_PARTICLE_EMITTER*) emitter)->f_20.s32 & 1) &&
		count >= ((D3_PARTICLE_EMITTER*) emitter)->particleCapacity) {
		return 0;
	}
	if ((((D3_PARTICLE_EMITTER*) emitter)->f_20.s32 & 1) != 0 && count > half) {
		rec = (Rec*) ((D3_PARTICLE_EMITTER*) emitter)->particles;
		for (i = 0; i < ((D3_PARTICLE_EMITTER*) emitter)->particleCapacity; i++, rec++) {
			if (i >= half) {
				break;
			}
			if (!(rec->fl & 1)) {
				rec->fl |= 1;
				rec->nx = (float) rand() * 3.0518509447574615e-05f - flt_0_5;
				rec->ny = (((D3_PARTICLE_EMITTER*) emitter)->f_4 + 1.0f) * (float) rand() * 3.0518509447574615e-05f +
						  ((D3_PARTICLE_EMITTER*) emitter)->f_c;
				rec->nz = (float) rand() * 3.0518509447574615e-05f - flt_0_5;
				rec->px = (float) rand() * ((D3_PARTICLE_EMITTER*) emitter)->f_4 * 6.10370189e-05f -
						  ((D3_PARTICLE_EMITTER*) emitter)->f_4;
				v = (rec->ny - 55.0f) * ((D3_PARTICLE_EMITTER*) emitter)->f_8;
				rec->py = v - ((float) rand() * 3.05185108e-06f + 0.2f);
				rec->pz = ((rec->ny - 55.0f) + rec->py) * ((D3_PARTICLE_EMITTER*) emitter)->f_0 +
						  (float) rand() * flt_1_5259255em6 + 0.4f;
				rec->t = timeNow;
				rec->w = ((D3_PARTICLE_EMITTER*) emitter)->f_e4.f32;
				rec->vx = rec->nx;
				rec->vy = rec->ny;
				rec->vz = rec->nz;
				f = rec->ny * 1.5f + 50.0f;
				if (0.0f > f) {
					f = 0.0f;
				}
				rec->c4f = (int) f;
			}
		}
		((D3_PARTICLE_EMITTER*) emitter)->f_20.s32 &= ~1;
	}
	return 1;
}
