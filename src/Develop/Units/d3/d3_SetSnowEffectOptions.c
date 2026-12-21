#if defined(REBREW_GOLD)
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
enum {
	D3_SNOW_OPTION_SET_COUNT = 0,
	D3_SNOW_OPTION_SET_COUNT_TRANSITION = 1,
	D3_SNOW_OPTION_SET_PROPERTIES = 2,
	D3_SNOW_OPTION_RAISE_LIMIT = 3
};

/* ADDRESS: GOLD 0x00414c60 */
/* ADDRESS: GOLDDE 0x00414c60 */
void d3_SetSnowEffectOptions(int* effect, int optionCount, ...)
{
	D3_SNOW_EFFECT* snowEffect = (D3_SNOW_EFFECT*) effect;
	D3_SNOW_FLAKE* flake;
	D3_SNOW_FLAKE* resizedFlakes;
	int* optionCursor;
	int optionIndex;
	int k;
	int remaining;

	optionIndex = 0;
	if (optionCount <= 0) {
		return;
	}
	optionCursor = &optionCount;
	do {
		int optionMode;

		optionMode = *++optionCursor;
		switch (optionMode) {
		case D3_SNOW_OPTION_SET_COUNT:
		case D3_SNOW_OPTION_SET_COUNT_TRANSITION:
			if (*++optionCursor >= snowEffect->cap) {
				k = *optionCursor + 100;
				resizedFlakes = m_alloc(k * sizeof(D3_SNOW_FLAKE), str_d3t_SnowFlakeList);
				if (resizedFlakes == 0) {
					return;
				}
				memcpy(resizedFlakes, snowEffect->flakes, snowEffect->cap * sizeof(D3_SNOW_FLAKE));
				m_FreeTracked(snowEffect->flakes);
				snowEffect->flakes = resizedFlakes;
				snowEffect->cap = k;
				flake = (D3_SNOW_FLAKE*) ((char*) resizedFlakes + snowEffect->count * sizeof(D3_SNOW_FLAKE));
				if (snowEffect->count < k) {
					k -= snowEffect->count;
					remaining = k;
					do {
						flake->x = ((float) rand() * flt_inv_32767 - flt_0_5) * 2.0f;
						flake->y = ((float) rand() * flt_inv_32767 - flt_0_5) * 2.0f;
						flake->z = ((float) rand() * flt_inv_32767 - flt_0_5) * 2.0f;
						flake->speed = (float) rand() * flt_inv_65534 + flt_0_75;
						flake->drift_a = (float) rand() * flt_0_01_over_32767 + flt_0_025;
						flake->drift_b = (float) rand() * flt_0_01_over_32767 + flt_0_025;
						flake++;
					} while (--remaining);
				}
			}
			if (optionMode == D3_SNOW_OPTION_SET_COUNT) {
				snowEffect->count = *optionCursor;
			}
			else {
				snowEffect->f08 = snowEffect->count;
				snowEffect->f0c = *optionCursor;
				snowEffect->f60 = snowEffect->f5c;
				snowEffect->f64 = *++optionCursor + snowEffect->f5c;
			}
			break;
		case D3_SNOW_OPTION_SET_PROPERTIES:
			snowEffect->size4c = (float) *++optionCursor * 0.001f;
			snowEffect->f3c = snowEffect->f44;
			snowEffect->f40 = snowEffect->f48;
			snowEffect->size50 = (float) *++optionCursor * 0.001f;
			snowEffect->f68 = snowEffect->f5c;
			snowEffect->f6c = *++optionCursor + snowEffect->f5c;
			break;
		case D3_SNOW_OPTION_RAISE_LIMIT:
			optionMode = *++optionCursor;
			snowEffect->limit54 = MAX(snowEffect->limit54, (float) optionMode * flt_2500_0);
			break;
		}
		optionIndex++;
	} while (optionIndex < optionCount);
}
#else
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
enum {
	D3_SNOW_OPTION_SET_COUNT = 0,
	D3_SNOW_OPTION_SET_COUNT_TRANSITION = 1,
	D3_SNOW_OPTION_SET_PROPERTIES = 2,
	D3_SNOW_OPTION_RAISE_LIMIT = 3
};

/* ADDRESS: GOLDTL 0x00416300 */
/* ADDRESS: GOLDDETL 0x00414700 */
void d3_SetSnowEffectOptions(D3_SNOW_EFFECT* snowEffect, int optionCount, ...)
{
	D3_SNOW_FLAKE* flake;
	D3_SNOW_FLAKE* resizedFlakes;
	int* optionCursor;
	int optionIndex;
	int k;
	int remaining;

	optionIndex = 0;
	if (optionCount <= 0) {
		return;
	}
	optionCursor = &optionCount;
	do {
		int optionMode;

		optionMode = *++optionCursor;
		switch (optionMode) {
		case D3_SNOW_OPTION_SET_COUNT:
		case D3_SNOW_OPTION_SET_COUNT_TRANSITION:
			if (*++optionCursor >= snowEffect->cap) {
				k = *optionCursor + 100;
				resizedFlakes = m_alloc(k * sizeof(D3_SNOW_FLAKE), str_d3t_SnowFlakeList);
				if (resizedFlakes == 0) {
					return;
				}
				memcpy(resizedFlakes, snowEffect->flakes, snowEffect->cap * sizeof(D3_SNOW_FLAKE));
				m_FreeTracked(snowEffect->flakes);
				snowEffect->flakes = resizedFlakes;
				snowEffect->cap = k;
				flake = (D3_SNOW_FLAKE*) ((char*) resizedFlakes + snowEffect->count * sizeof(D3_SNOW_FLAKE));
				if (snowEffect->count < k) {
					k -= snowEffect->count;
					remaining = k;
					do {
						flake->x = ((float) rand() * flt_inv_32767 - flt_0_5) * 2.0f;
						flake->y = ((float) rand() * flt_inv_32767 - flt_0_5) * 2.0f;
						flake->z = ((float) rand() * flt_inv_32767 - flt_0_5) * 2.0f;
						flake->speed = (float) rand() * flt_inv_65534 + flt_0_75;
						flake->drift_a = (float) rand() * flt_0_01_over_32767 + flt_0_025;
						flake->drift_b = (float) rand() * flt_0_01_over_32767 + flt_0_025;
						flake++;
					} while (--remaining);
				}
			}
			if (optionMode == D3_SNOW_OPTION_SET_COUNT) {
				snowEffect->count = *optionCursor;
			}
			else {
				snowEffect->f08 = snowEffect->count;
				snowEffect->f0c = *optionCursor;
				snowEffect->f60 = snowEffect->f5c;
				snowEffect->f64 = *++optionCursor + snowEffect->f5c;
			}
			break;
		case D3_SNOW_OPTION_SET_PROPERTIES:
			snowEffect->size4c = (float) *++optionCursor * 0.001f;
			snowEffect->f3c = snowEffect->f44;
			snowEffect->f40 = snowEffect->f48;
			snowEffect->size50 = (float) *++optionCursor * 0.001f;
			snowEffect->f68 = snowEffect->f5c;
			snowEffect->f6c = *++optionCursor + snowEffect->f5c;
			break;
		case D3_SNOW_OPTION_RAISE_LIMIT:
			optionMode = *++optionCursor;
			snowEffect->limit54 = MAX(snowEffect->limit54, (float) optionMode * flt_2500_0);
			break;
		}
		optionIndex++;
	} while (optionIndex < optionCount);
}
#endif
