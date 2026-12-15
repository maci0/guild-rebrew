#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdarg.h>
#include <stdlib.h>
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

extern char str_d3t_RainDropList[17];

enum {
	D3_RAIN_OPTION_SET_COUNT = 0,
	D3_RAIN_OPTION_SET_COUNT_TRANSITION = 1,
	D3_RAIN_OPTION_SET_PROPERTIES = 2
};

/* ADDRESS: GOLDTL 0x00415510 */
/* ADDRESS: GOLDDE 0x00413910 */
void d3_SetRainEffectOptions(Rain* effect, int optionCount, ...)
{
	Drop* drop;
	Drop* resizedDrops;
	va_list args;
	int optionIndex;
	int k;

	optionIndex = 0;
	if (optionCount <= 0) {
		return;
	}
	va_start(args, optionCount);
	do {
		int optionMode;

		optionMode = va_arg(args, int);
		if (optionMode >= 0) {
			if (optionMode > 1) {
				if (optionMode == D3_RAIN_OPTION_SET_PROPERTIES) {
					effect->size24 = (float) va_arg(args, int) * 0.001f;
					effect->f14 = effect->f1c;
					effect->f18 = effect->f20;
					effect->size28 = (float) va_arg(args, int) * 0.001f;
					effect->f38 = effect->f2c;
					effect->f3c = va_arg(args, int) + effect->f2c;
				}
			}
			else {
				if (va_arg(args, int) >= effect->cap) {
					k = *((int*) args - 1) + 100;
					resizedDrops = m_alloc(k * sizeof(Drop), str_d3t_RainDropList);
					if (resizedDrops == 0) {
						va_end(args);
						return;
					}
					memcpy(resizedDrops, effect->drops, effect->cap * sizeof(Drop));
					m_FreeTracked(effect->drops);
					effect->drops = resizedDrops;
					effect->cap = k;
					drop = (Drop*) ((char*) effect->drops + effect->count * sizeof(Drop));
					if (effect->count < k) {
						k -= effect->count;
						do {
							drop->x = ((float) rand() * 3.0518509447574615e-05f - 0.5f) * 2.0f;
							drop->y = ((float) rand() * 3.0518509447574615e-05f - 0.5f) * 2.0f;
							drop->z = ((float) rand() * 3.0518509447574615e-05f - 0.5f) * 2.0f;
							drop->size = (float) rand() * 7.629627e-06f + 0.25f;
							drop->drift_a = (float) rand() * 1.5259255e-06f + 0.25f;
							drop->drift_b = (float) rand() * 1.5259255e-06f + 0.25f;
							drop++;
						} while (--k);
					}
				}
				if (optionMode == D3_RAIN_OPTION_SET_COUNT) {
					effect->count = *((int*) args - 1);
				}
				else {
					effect->f08 = effect->count;
					effect->f0c = *((int*) args - 1);
					effect->f30 = effect->f2c;
					effect->f34 = va_arg(args, int) + effect->f2c;
				}
			}
		}
		optionIndex++;
	} while (optionIndex < optionCount);
	va_end(args);
}
