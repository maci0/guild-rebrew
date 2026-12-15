#include <stdlib.h>
#include <string.h>

/* SIZE 0x4 */
typedef struct {
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char d;
} Bytes4;

int* d3_CreateParticleSystem(int n, const char* name, Bytes4 f, int a, int b, void (* cb)(void));
void d3_SetEffectPosition(int* s, float* pos);
void d3_UpdateSmokeParticles(void);
extern volatile int gm_GameTicks;
#include "Develop/DieGildeAddOn/game/game_data.h"

#if defined(REBREW_GOLD)
/* Gold count loads4163d7/416530 and random calls41641d onward. */
#define D3_SMOKE_PARTICLE_COUNT_INDEX 0x34
#define rand rand
#else
#define D3_SMOKE_PARTICLE_COUNT_INDEX 0x36
#endif

/* ADDRESS: GOLDTL 0x00418000 */
/* ADDRESS: GOLDDE 0x00415e00 */
/* ADDRESS: GOLD 0x00416340 */
int* d3_CreateSmokeEmitter(
	int a1,
	float* pos,
	int n,
	int a4,
	int a5,
	int v0,
	float f6,
	int v2,
	float f8,
	float* p,
	int v3,
	int timeStep,
	Bytes4 color
)
{
	Bytes4 f;
	float v[4];
	int* s;
	int k;
	float spread;
	unsigned char* rec;
	int sum;
	int i;
	int mask;

	memset(&f, 0, sizeof(f));
	f.a = 0x7f;
	f.c |= 2;
	s = d3_CreateParticleSystem(n, "Rauch", f, a4, a1, d3_UpdateSmokeParticles);
	if (s != 0) {
		k = gm_GameTicks;
		mask = color.d;
		d3_SetEffectPosition(s, pos);
		s[0] = v2;
		s[1] = v0;
		s[4] = *(int*) &p[0];
		s[5] = *(int*) &p[1];
		s[6] = *(int*) &p[2];
		s[8] = v3;
		i = 0;
		rec = (unsigned char*) s[10];
		if (s[D3_SMOKE_PARTICLE_COUNT_INDEX] > 0) {
			sum = 0;
			spread = f8 * 0.5f;
			do {
				*(float*) (rec + 0x10) = p[0];
				*(float*) (rec + 0x14) = p[1];
				*(float*) (rec + 0x18) = p[2];
				*(float*) (rec + 0x14) = f6;
				v[0] = (float) rand() * 3.0518509447574615e-05f;
				v[1] = (float) rand() * 3.0518509447574615e-05f;
				v[2] = (float) rand() * 3.0518509447574615e-05f;
				v[0] *= f8;
				v[1] *= f8;
				v[2] *= f8;
				v[0] -= spread;
				v[1] -= spread;
				v[2] -= spread;
				*(float*) (rec + 0x10) += v[0];
				*(float*) (rec + 0x14) += v[1];
				*(float*) (rec + 0x18) += v[2];
				*(float*) rec = 1.0f / (*(float*) (rec + 0x1c) =
											(*(float*) (rec + 0x14) - *(float*) (s + 1)) / *(float*) (rec + 0x14));
				rec[0x4f] = 0;
				*(float*) (rec + 4) = 1.0f / (1.0f - *(float*) (rec + 0x1c));
				rec[0x4e] = ((rand() & mask) + color.c);
				rec[0x4d] = ((rand() & mask) + color.b);
				rec[0x4c] = ((rand() & mask) + color.a);
				*(int*) (rec + 0x30) = (rand() & 7) + sum + k;
				++i;
				sum += timeStep;
				rec += 0x54;
			} while (i < s[D3_SMOKE_PARTICLE_COUNT_INDEX]);
		}
	}
	return s;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#if !defined(REBREW_GOLD)
#pragma data_seg(".text")
#endif

