#define WIN32_LEAN_AND_MEAN
/* clang-format off */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#pragma function(memcpy)

extern char str_empty[];
extern AM_METHOD am_Methods[];
/* ADDRESS: GOLDTL 0x00494ed0 */
/* ADDRESS: GOLDDETL 0x00483990 */
/* ADDRESS: GOLDDE 0x00495520 */
int am_RegisterMethod(AM_METHOD* d, char* ini)
{
	char key[64];
	char value[128];
	int i;
	int present;
	char* name;
	if (d->type > 0 && d->type < 0x49) {
		if (ini != 0) {
			name = d->name;
			for (i = 0; i < 4; i++) {
				sprintf(key, "ShortDesire%li", i + 1);
				if (GetPrivateProfileStringA(name, key, str_empty, value, 128, am_MethodIniPath)) {
					d->effects[i].type = amt_GetDesireByName(value);
					sprintf(key, "ShortChange%li", i + 1);
					GetPrivateProfileStringA(name, key, str_empty, value, 128, am_MethodIniPath);
					d->effects[i].value = atof(value);
				}
				else {
					d->effects[i].type = 0xff;
					d->effects[i].value = 0;
				}
				sprintf(key, "LongDesire%li", i + 1);
				if (GetPrivateProfileStringA(name, key, str_empty, value, 128, am_MethodIniPath)) {
					d->other_effects[i].type = amt_GetDesireByName(value);
					sprintf(key, "LongChange%li", i + 1);
					GetPrivateProfileStringA(name, key, str_empty, value, 128, am_MethodIniPath);
					d->other_effects[i].value = atof(value);
				}
				else {
					d->other_effects[i].type = 0xff;
					d->other_effects[i].value = 0;
				}
			}
			present = 0;
			for (i = 0; !present; i++) {
				if (i >= 4) {
					if (!present) {
						sprintf(value, "am_RegisterMethod(): Methode '%s' hat keinerlei Auswirkungen!!!", name);
					}
					break;
				}
				if ((d->effects[i].type != -1 && d->effects[i].value != 0) ||
					(d->other_effects[i].type != -1 && d->other_effects[i].value != 0)) {
					present = 1;
				}
			}
			memcpy(d->saved_effects, d->effects, 32);
		}
		else {
			for (i = 0; i < 4; i++) {
				d->effects[i].type = 0xff;
				d->effects[i].value = 0;
				d->other_effects[i].type = 0xff;
				d->other_effects[i].value = 0;
				d->saved_effects[i].type = 0xff;
				d->saved_effects[i].value = 0;
			}
		}
		am_Methods[d->type] = *d;
	}
	return 1;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_1008420[260];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_1008424[256];
#endif
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_1008424[256];
#endif
