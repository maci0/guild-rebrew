#include "Develop/DieGildeAddOn/game/ch_script.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* evt_CurrentScript;
void d3_TransformPoint(char* src, char* pos, float* out);
#include "Develop/Units/d3/client_scene_transform.h"
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDETL 0x0040c9b0 */
/* ADDRESS: GOLDDE 0x0040cc80 */
char* DummyBlocked(char** dummy, int* range)
{
	float dummy_position[4];
	char* blocking_character;
	char* character;
	char* action;
	int slot_index;

	blocking_character = 0;
	if (*dummy == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "DummyBlocked(): invalid dummy");
		return 0;
	}
	slot_index = 0;
	d3_TransformPoint(*dummy, *dummy + 0x4c, dummy_position);
	for (; slot_index < 0x300; slot_index++) {
		character = ((char**) ch_CharacterSlots)[slot_index];
		if (character != 0 && *(char**) (character + 0x88) == ((char*) d3_ActiveScene) &&
			*(int*) (character + 0x2c) == evt_ActiveContextId) {
			if (CompareVector3WithinTolerance((float*) (*(char**) (character + 0x34) + 0x4c), dummy_position, *range)) {
				blocking_character = ((char**) ch_CharacterSlots)[slot_index];
				break;
			}
			action = *(char**) (((char**) ch_CharacterSlots)[slot_index] + 0x128);
			if (action != 0 && action[9] == 0x2d &&
				CompareVector3WithinTolerance((float*) (action + 0x134), dummy_position, *range)) {
				blocking_character = ((char**) ch_CharacterSlots)[slot_index];
				break;
			}
		}
	}
	return blocking_character;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_14d0020[532480];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_14d0024[3100];
unsigned char _dpad_14d0c44[4860];
unsigned char _dpad_14d1f44[262140];
unsigned char _dpad_1511f48[262136];
unsigned char _dpad_1552004[12];
unsigned char _dpad_1552014[12];
#endif
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_14d0024[3100];
unsigned char _dpad_14d0c44[4860];
unsigned char _dpad_14d1f44[262140];
unsigned char _dpad_1511f48[262136];
unsigned char _dpad_1552004[12];
unsigned char _dpad_1552014[12];
#endif
