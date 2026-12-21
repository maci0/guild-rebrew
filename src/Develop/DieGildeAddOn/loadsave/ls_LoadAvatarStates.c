#include "Develop/DieGildeAddOn/game/gm_preset_character_slot.h"

#include <stdio.h>

extern char str_Inconsistent_Avatar_count_fmt[];
extern char str_Avatar_not_found_in_savegame[];

#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

/* ADDRESS: GOLD 0x004ed270 */
/* ADDRESS: GOLDTL 0x004ef0d0 */
/* ADDRESS: GOLDDETL 0x004db440 */
/* ADDRESS: GOLDDE 0x004ed270 */
int ls_LoadAvatarStates(void* file)
{
	unsigned char savedState;
	char avatarKeyText[5];
	unsigned int savedAvatarCount;
	int avatarKey;
	char diagnosticMessage[256];
	unsigned int avatarRecordIndex;
	unsigned int presetSlotIndex;

	if (file == 0) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&savedAvatarCount, 4, 1, file)) {
		return 0;
	}
	if (savedAvatarCount != 32) {
		sprintf(diagnosticMessage, str_Inconsistent_Avatar_count_fmt, 32, savedAvatarCount);
	}
	for (presetSlotIndex = 0; presetSlotIndex < 32; presetSlotIndex++) {
		gm_PresetCharacterSlots[presetSlotIndex].state = 0xff;
	}
	for (avatarRecordIndex = 0; avatarRecordIndex < savedAvatarCount; avatarRecordIndex++) {
		if (!ls_ReadVfsDataChecked(&avatarKey, 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&savedState, 1, 1, file)) {
			return 0;
		}
		for (presetSlotIndex = 0; presetSlotIndex < 32; presetSlotIndex++) {
			if (gm_PresetCharacterSlots[presetSlotIndex].key == avatarKey) {
				gm_PresetCharacterSlots[presetSlotIndex].state = savedState;
				goto next;
			}
		}
		*(int*) &avatarKeyText[1] = 0;
		avatarKeyText[3] = avatarKey;
		avatarKeyText[2] = ((unsigned int) avatarKey >> 8);
		avatarKeyText[4] = 0;
		avatarKeyText[1] = ((unsigned int) avatarKey >> 16);
		avatarKeyText[0] = ((unsigned int) avatarKey >> 24);
		sprintf(diagnosticMessage, str_Avatar_not_found_in_savegame, avatarKeyText);
	next:;
	}
	for (presetSlotIndex = 0; presetSlotIndex < 32; presetSlotIndex++) {
		if (gm_PresetCharacterSlots[presetSlotIndex].state == 0xff) {
			sprintf(diagnosticMessage, str_Avatar_not_found_in_savegame, gm_PresetCharacterSlots[presetSlotIndex].name);
			gm_PresetCharacterSlots[presetSlotIndex].state = 0;
		}
	}
	return 1;
}
