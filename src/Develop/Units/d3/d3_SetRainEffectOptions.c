#if defined(REBREW_GOLD)
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdarg.h>

/* SIZE 0x28 */
typedef struct {
	float pos_x;
	float pos_y;
	float pos_z;
	float scale;
	float drift_x;
	float drift_y;
	char pad18[0x28 - 0x18];
} Drop;

/* SIZE 0x40 */
typedef struct {
	int count;
	int cap;
	int count_start;
	int count_end;
	Drop* drops;
	float wind_x_start;
	float wind_y_start;
	float wind_x_end;
	float wind_y_end;
	float size_start;
	float size_end;
	int size_start_tick;
	int count_start_tick;
	int count_end_tick;
	int size_end_tick;
	int size_end_tick_plus;
} Rain;

extern char str_d3t_RainDropList[17];

enum {
	D3_RAIN_OPTION_SET_COUNT = 0,
	D3_RAIN_OPTION_SET_COUNT_TRANSITION = 1,
	D3_RAIN_OPTION_SET_PROPERTIES = 2
};

/* ADDRESS: GOLD 0x00413d30 */
/* ADDRESS: GOLDDE 0x00413d30 */
void d3_SetRainEffectOptions(int* rainEffect, int optionCount, ...)
{
	Rain* effect = (Rain*) rainEffect;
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
					effect->size_start = (float) va_arg(args, int) * 0.001f;
					effect->wind_x_start = effect->wind_x_end;
					effect->wind_y_start = effect->wind_y_end;
					effect->size_end = (float) va_arg(args, int) * 0.001f;
					effect->size_end_tick = effect->size_start_tick;
					effect->size_end_tick_plus = va_arg(args, int) + effect->size_start_tick;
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
							drop->pos_x = ((float) rand() * 3.0518509447574615e-05f - 0.5f) * 2.0f;
							drop->pos_y = ((float) rand() * 3.0518509447574615e-05f - 0.5f) * 2.0f;
							drop->pos_z = ((float) rand() * 3.0518509447574615e-05f - 0.5f) * 2.0f;
							drop->scale = (float) rand() * 7.629627e-06f + 0.25f;
							drop->drift_x = (float) rand() * 1.5259255e-06f + 0.25f;
							drop->drift_y = (float) rand() * 1.5259255e-06f + 0.25f;
							drop++;
						} while (--k);
					}
				}
				if (optionMode == D3_RAIN_OPTION_SET_COUNT) {
					effect->count = *((int*) args - 1);
				}
				else {
					effect->count_start = effect->count;
					effect->count_end = *((int*) args - 1);
					effect->count_start_tick = effect->size_start_tick;
					effect->count_end_tick = va_arg(args, int) + effect->size_start_tick;
				}
			}
		}
		optionIndex++;
	} while (optionIndex < optionCount);
	va_end(args);
}
#else
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

/* SIZE 0x28 */
typedef struct {
	float pos_x;
	float pos_y;
	float pos_z;
	float scale;
	float drift_x;
	float drift_y;
	char pad18[0x28 - 0x18];
} Drop;

/* SIZE 0x40 */
typedef struct {
	int count;
	int cap;
	int count_start;
	int count_end;
	Drop* drops;
	float wind_x_start;
	float wind_y_start;
	float wind_x_end;
	float wind_y_end;
	float size_start;
	float size_end;
	int size_start_tick;
	int count_start_tick;
	int count_end_tick;
	int size_end_tick;
	int size_end_tick_plus;
} Rain;

extern char str_d3t_RainDropList[17];

enum {
	D3_RAIN_OPTION_SET_COUNT = 0,
	D3_RAIN_OPTION_SET_COUNT_TRANSITION = 1,
	D3_RAIN_OPTION_SET_PROPERTIES = 2
};

/* ADDRESS: GOLDTL 0x00415510 */
/* ADDRESS: GOLDDETL 0x00413910 */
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
					effect->size_start = (float) va_arg(args, int) * 0.001f;
					effect->wind_x_start = effect->wind_x_end;
					effect->wind_y_start = effect->wind_y_end;
					effect->size_end = (float) va_arg(args, int) * 0.001f;
					effect->size_end_tick = effect->size_start_tick;
					effect->size_end_tick_plus = va_arg(args, int) + effect->size_start_tick;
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
							drop->pos_x = ((float) rand() * 3.0518509447574615e-05f - 0.5f) * 2.0f;
							drop->pos_y = ((float) rand() * 3.0518509447574615e-05f - 0.5f) * 2.0f;
							drop->pos_z = ((float) rand() * 3.0518509447574615e-05f - 0.5f) * 2.0f;
							drop->scale = (float) rand() * 7.629627e-06f + 0.25f;
							drop->drift_x = (float) rand() * 1.5259255e-06f + 0.25f;
							drop->drift_y = (float) rand() * 1.5259255e-06f + 0.25f;
							drop++;
						} while (--k);
					}
				}
				if (optionMode == D3_RAIN_OPTION_SET_COUNT) {
					effect->count = *((int*) args - 1);
				}
				else {
					effect->count_start = effect->count;
					effect->count_end = *((int*) args - 1);
					effect->count_start_tick = effect->size_start_tick;
					effect->count_end_tick = va_arg(args, int) + effect->size_start_tick;
				}
			}
		}
		optionIndex++;
	} while (optionIndex < optionCount);
	va_end(args);
}
#endif
