#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdlib.h>
#include <string.h>
extern char str_d3t_SnowFlakeList[18];

#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* SIZE 0x28 */
typedef struct {
	float x;
	float y;
	float z;
	float speed;
	float drift_a;
	float drift_b;
	char pad18[0x28 - 0x18];
} D3_SNOW_FLAKE;

/* SIZE 0x70 */
typedef struct {
	int count;
	int cap;
	int f08;
	int f0c;
	int f10;
	int f14;
	int f18;
	int f1c;
	int f20;
	int f24;
	int f28;
	int f2c;
	int f30;
	int f34;
	D3_SNOW_FLAKE* flakes;
	int f3c;
	int f40;
	int f44;
	int f48;
	float size4c;
	float size50;
	float limit54;
	int f58;
	int f5c;
	int f60;
	int f64;
	int f68;
	int f6c;
} D3_SNOW_EFFECT;

extern float flt_inv_65534;
extern float flt_0_01_over_32767;
extern float flt_0_025;
extern float flt_2500_0;
/* ADDRESS: GOLDTL 0x00416300 */
/* ADDRESS: GOLDDE 0x00414700 */
void d3_SetSnowEffectOptions(D3_SNOW_EFFECT* effect, int n, ...)
{
	D3_SNOW_FLAKE* d;
	D3_SNOW_FLAKE* buf;
	int* p;
	int i;
	int k;
	int remaining;

	i = 0;
	if (n <= 0) {
		return;
	}
	p = &n;
	do {
		int t;

		t = *++p;
		switch (t) {
		case 0:
		case 1:
			if (*++p >= effect->cap) {
				k = *p + 100;
				buf = m_alloc(k * sizeof(D3_SNOW_FLAKE), str_d3t_SnowFlakeList);
				if (buf == 0) {
					return;
				}
				memcpy(buf, effect->flakes, effect->cap * sizeof(D3_SNOW_FLAKE));
				m_FreeTracked(effect->flakes);
				effect->flakes = buf;
				effect->cap = k;
				d = (D3_SNOW_FLAKE*) ((char*) buf + effect->count * sizeof(D3_SNOW_FLAKE));
				if (effect->count < k) {
					k -= effect->count;
					remaining = k;
					do {
						d->x = ((float) rand() * flt_inv_32767 - flt_0_5) * 2.0f;
						d->y = ((float) rand() * flt_inv_32767 - flt_0_5) * 2.0f;
						d->z = ((float) rand() * flt_inv_32767 - flt_0_5) * 2.0f;
						d->speed = (float) rand() * flt_inv_65534 + flt_0_75;
						d->drift_a = (float) rand() * flt_0_01_over_32767 + flt_0_025;
						d->drift_b = (float) rand() * flt_0_01_over_32767 + flt_0_025;
						d++;
					} while (--remaining);
				}
			}
			if (t == 0) {
				effect->count = *p;
			}
			else {
				effect->f08 = effect->count;
				effect->f0c = *p;
				effect->f60 = effect->f5c;
				effect->f64 = *++p + effect->f5c;
			}
			break;
		case 2:
			effect->size4c = (float) *++p * 0.001f;
			effect->f3c = effect->f44;
			effect->f40 = effect->f48;
			effect->size50 = (float) *++p * 0.001f;
			effect->f68 = effect->f5c;
			effect->f6c = *++p + effect->f5c;
			break;
		case 3:
			t = *++p;
			effect->limit54 = MAX(effect->limit54, (float) t * flt_2500_0);
			break;
		}
		i++;
	} while (i < n);
}
