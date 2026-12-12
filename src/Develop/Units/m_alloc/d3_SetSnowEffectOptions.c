#include "Develop/DieGildeAddOn/game/game_data.h"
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
} Flake;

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
	Flake* flakes;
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
} Snow;

extern char str_d3t_SnowFlakeList[];
extern float flt_inv_65534;
extern float flt_0_01_over_32767;
extern float flt_0_025;
extern float flt_2500_0;

void* m_alloc(int size, char* tag);
void m_FreeTracked(void* p);
/* ADDRESS: GOLDTL 0x00416300 */
/* ADDRESS: GOLDDE 0x00414700 */
void d3_SetSnowEffectOptions(Snow* r, int n, ...)
{
	Flake* d;
	Flake* buf;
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
			if (*++p >= r->cap) {
				k = *p + 100;
				buf = m_alloc(k * sizeof(Flake), str_d3t_SnowFlakeList);
				if (buf == 0) {
					return;
				}
				memcpy(buf, r->flakes, r->cap * sizeof(Flake));
				m_FreeTracked(r->flakes);
				r->flakes = buf;
				r->cap = k;
				d = (Flake*) ((char*) buf + r->count * sizeof(Flake));
				if (r->count < k) {
					k -= r->count;
					remaining = k;
					do {
						d->x = ((float) rand() * 3.0518509447574615e-05f - flt_0_5) * 2.0f;
						d->y = ((float) rand() * 3.0518509447574615e-05f - flt_0_5) * 2.0f;
						d->z = ((float) rand() * 3.0518509447574615e-05f - flt_0_5) * 2.0f;
						d->speed = (float) rand() * flt_inv_65534 + flt_0_75;
						d->drift_a = (float) rand() * flt_0_01_over_32767 + flt_0_025;
						d->drift_b = (float) rand() * flt_0_01_over_32767 + flt_0_025;
						d++;
					} while (--remaining);
				}
			}
			if (t == 0) {
				r->count = *p;
			} else {
				r->f08 = r->count;
				r->f0c = *p;
				r->f60 = r->f5c;
				r->f64 = *++p + r->f5c;
			}
			break;
		case 2:
			r->size4c = (float) *++p * 0.001f;
			r->f3c = r->f44;
			r->f40 = r->f48;
			r->size50 = (float) *++p * 0.001f;
			r->f68 = r->f5c;
			r->f6c = *++p + r->f5c;
			break;
		case 3:
			t = *++p;
			r->limit54 = MAX(r->limit54, (float) t * flt_2500_0);
			break;
		}
		i++;
	} while (i < n);
}
