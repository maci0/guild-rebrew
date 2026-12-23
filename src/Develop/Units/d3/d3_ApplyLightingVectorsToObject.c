#include "Develop/DieGildeAddOn/game/hourly_weather.h"
/* Each existing block holds two 0x70-byte lighting presets. */
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
#define LIGHT_DAY_ALT 0x623c58
#define LIGHT_NIGHT_ALT 0x623da8
#define OBJECT_LIGHT_FLAGS 0x211
#define OBJECT_LIGHT_ALT 0x10
#else
#define OBJECT_LIGHT_FLAGS 0x215
#define OBJECT_LIGHT_ALT 4
#if defined(REBREW_GOLDDETL)
#define LIGHT_DAY_ALT 0x64cee0
#define LIGHT_NIGHT_ALT 0x64d030
#else
#define LIGHT_DAY_ALT 0x6a29a8
#define LIGHT_NIGHT_ALT 0x6a2af8
#endif
#endif
/* ADDRESS: GOLDTL 0x0052a320 */
/* ADDRESS: GOLDDETL 0x00513530 */
/* ADDRESS: GOLD 0x005254d0 */
/* ADDRESS: GOLDDE 0x00525490 */
char d3_ApplyLightingVectorsToObject(char* e)
{
	char* base;
	int* src;
	int i;
	char** meshSlot;

	if (gm_HourlyWeatherSlots.snow_mode == 0) {
		if (e[OBJECT_LIGHT_FLAGS] & OBJECT_LIGHT_ALT) {
			base = (char*) LIGHT_DAY_ALT;
		}
		else {
			base = (char*) _dpad_6a2938;
		}
	}
	else {
		base = (char*) LIGHT_NIGHT_ALT;
		if ((e[OBJECT_LIGHT_FLAGS] & OBJECT_LIGHT_ALT) == 0) {
			base = (char*) _dpad_6a2a88;
		}
	}

	meshSlot = (char**) (e + 0x1e8);
	src = (int*) base;
	for (i = 0; i < 0x150; i += 0x38) {
		*(int*) (*meshSlot + i + 0x18) = *src;
		*(int*) (*meshSlot + i + 0x1c) = src[1];
		*(int*) (*meshSlot + i + 0x20) = src[2];
		*(int*) (*meshSlot + i + 0x24) = src[3];
		src += 4;
	}
	return 1;
}
