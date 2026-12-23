/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern char gm_GameTicks[];
static const float flt_inv_32767 = 3.051851e-5f;
/* clang-format off */
#include <stdlib.h>
/* clang-format on */

typedef struct D3_FLICKER_ANIM {
	char pad0[0x24];
	float peak;
	char pad28[0x194 - 0x28];
	int start;
	float scale;
	unsigned int period;
	float value;
} D3_FLICKER_ANIM;

typedef struct D3_FLICKER_OBJ {
	char pad0[0x58];
	float next;
	char pad5c[4];
	float base;
	char pad64[4];
	float prev;
	char pad6c[0x1e8 - 0x6c];
	D3_FLICKER_ANIM* anim;
} D3_FLICKER_OBJ;
extern char* d3_SceneLightListHead;

void d3_UpdateLightFlicker(char* p);

/* ADDRESS: GOLDTL 0x004508a0 */
/* ADDRESS: GOLDDETL 0x004464c0 */
void d3_UpdateLightFlicker(D3_FLICKER_OBJ* o)
{
	D3_FLICKER_ANIM* a;
	float* p;
	double m;
	float s;
	float f;
	unsigned int t;
	unsigned int period;
	int now;
	int i;

	now = *(int*) &gm_GameTicks;
	a = o->anim;
	period = a->period;
	t = now - a->start;
	if (t >= period) {
		m = o->base;
		p = &a->peak;
		for (i = 7; i != 0; i--) {
			if (!(m > *p)) {
				m = *p;
			}
			p += 14;
		}
		s = (o->base * a->scale / m);
		if (a->start == 0) {
			f = rand() * *&flt_inv_32767 * s;
			o->prev = f + f - s + 1.0f;
		}
		else {
			o->prev = o->next;
		}
		f = rand() * *&flt_inv_32767 * s;
		o->next = f + f - s + 1.0f;
		o->anim->start = now;
		t = 0;
	}
	f = (float) t / (float) period;
	o->anim->value = f * o->next + (1.0f - f) * o->prev;
}

/* ADDRESS: GOLDTL 0x004509c0 */
/* ADDRESS: GOLDDETL 0x004465e0 */
void d3_UpdateSceneLightFlickers(void)
{
	char* p;

	for (p = d3_SceneLightListHead; p != 0 && d3_LightSortCount < d3_MaxLightListCount; p = *(char**) (p + 0x1f0)) {
		if (*(int*) (p + 0x218) == 6) {
			d3_UpdateLightFlicker(p);
		}
	}
}
