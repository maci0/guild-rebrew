#include "Develop/DieGildeAddOn/game/ch_script.h"
extern char* evt_CurrentScript;
extern char str_PreloadAnimation_Invalid_character[];

void ch_PreloadCharacterMotions(void*, int, int, int, int, int);
void evt_LogScriptError(void*, int, char*);

/* ADDRESS: GOLDDETL 0x0040c870 */
/* ADDRESS: GOLDDE 0x0040cb40 */
int PreloadAnimation(void** objectRef, int* motion_name_1, int* motion_name_2, int* motion_name_3, int* motion_name_4)
{
	void* object;

	object = *objectRef;
	if (object == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			str_PreloadAnimation_Invalid_character
		);
		return 1;
	}
	ch_PreloadCharacterMotions(object, 4, *motion_name_1, *motion_name_2, *motion_name_3, *motion_name_4);
	return 0;
}
