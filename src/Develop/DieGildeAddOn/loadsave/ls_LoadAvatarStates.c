#include "Develop/DieGildeAddOn/game/gm_preset_character_slot.h"

#include <stdio.h>

extern char str_Inconsistent_Avatar_count_fmt[];
extern char str_Avatar_not_found_in_savegame[];

#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

/* ADDRESS: GOLDDE 0x004db440 */
int ls_LoadAvatarStates(void* file)
{
	unsigned char val;
	char avatarKeyText[5];
	unsigned int n;
	int key;
	char buf[256];
	unsigned int i;
	unsigned int k;

	if (file == 0) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&n, 4, 1, file)) {
		return 0;
	}
	if (n != 32) {
		sprintf(buf, str_Inconsistent_Avatar_count_fmt, 32, n);
	}
	for (k = 0; k < 32; k++) {
		gm_PresetCharacterSlots[k].state = 0xff;
	}
	for (i = 0; i < n; i++) {
		if (!ls_ReadVfsDataChecked(&key, 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&val, 1, 1, file)) {
			return 0;
		}
		for (k = 0; k < 32; k++) {
			if (gm_PresetCharacterSlots[k].key == key) {
				gm_PresetCharacterSlots[k].state = val;
				goto next;
			}
		}
		*(int*) &avatarKeyText[1] = 0;
		avatarKeyText[3] = key;
		avatarKeyText[2] = ((unsigned int) key >> 8);
		avatarKeyText[4] = 0;
		avatarKeyText[1] = ((unsigned int) key >> 16);
		avatarKeyText[0] = ((unsigned int) key >> 24);
		sprintf(buf, str_Avatar_not_found_in_savegame, avatarKeyText);
	next:;
	}
	for (k = 0; k < 32; k++) {
		if (gm_PresetCharacterSlots[k].state == 0xff) {
			sprintf(buf, str_Avatar_not_found_in_savegame, gm_PresetCharacterSlots[k].name);
			gm_PresetCharacterSlots[k].state = 0;
		}
	}
	return 1;
}
