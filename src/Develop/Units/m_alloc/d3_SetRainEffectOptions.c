#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

/* SIZE 0x28 */
typedef struct {
	float x;
	float y;
	float z;
	float size;
	float drift_a;
	float drift_b;
	char pad18[0x28 - 0x18];
} Drop;

/* SIZE 0x40 */
typedef struct {
	int count;
	int cap;
	int f08;
	int f0c;
	Drop* drops;
	int f14;
	int f18;
	int f1c;
	int f20;
	float size24;
	float size28;
	int f2c;
	int f30;
	int f34;
	int f38;
	int f3c;
} Rain;

extern char str_d3t_RainDropList[];

void* __cdecl m_alloc(int size, char* tag);
void __cdecl m_FreeTracked(void* p);

/* ADDRESS: GOLDTL 0x00415510 */
/* ADDRESS: GOLDDE 0x00413910 */
void __cdecl d3_SetRainEffectOptions(Rain* r, int n, ...)
{
	Drop* d;
	Drop* buf;
	va_list args;
	int i;
	int k;

	i = 0;
	if (n <= 0) {
		return;
	}
	va_start(args, n);
	do {
		int t;

		t = va_arg(args, int);
		if (t >= 0) {
			if (t > 1) {
				if (t == 2) {
					r->size24 = (float) va_arg(args, int) * 0.001f;
					r->f14 = r->f1c;
					r->f18 = r->f20;
					r->size28 = (float) va_arg(args, int) * 0.001f;
					r->f38 = r->f2c;
					r->f3c = va_arg(args, int) + r->f2c;
				}
			}
			else {
				if (va_arg(args, int) >= r->cap) {
					k = *((int*)args - 1) + 100;
					buf = m_alloc(k * sizeof(Drop), str_d3t_RainDropList);
					if (buf == 0) {
						va_end(args);
						return;
					}
					memcpy(buf, r->drops, r->cap * sizeof(Drop));
					m_FreeTracked(r->drops);
					r->drops = buf;
					r->cap = k;
					d = (Drop*) ((char*) r->drops + r->count * sizeof(Drop));
					if (r->count < k) {
						k -= r->count;
						do {
							d->x = ((float) rand() * 3.0518509447574615e-05f - 0.5f) * 2.0f;
							d->y = ((float) rand() * 3.0518509447574615e-05f - 0.5f) * 2.0f;
							d->z = ((float) rand() * 3.0518509447574615e-05f - 0.5f) * 2.0f;
							d->size = (float) rand() * 7.629627e-06f + 0.25f;
							d->drift_a = (float) rand() * 1.5259255e-06f + 0.25f;
							d->drift_b = (float) rand() * 1.5259255e-06f + 0.25f;
							d++;
						} while (--k);
					}
				}
				if (t == 0) {
					r->count = *((int*)args - 1);
				}
				else {
					r->f08 = r->count;
					r->f0c = *((int*)args - 1);
					r->f30 = r->f2c;
					r->f34 = va_arg(args, int) + r->f2c;
				}
			}
		}
		i++;
	} while (i < n);
	va_end(args);
}
