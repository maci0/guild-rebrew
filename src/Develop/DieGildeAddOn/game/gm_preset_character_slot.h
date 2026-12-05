#ifndef GM_PRESET_CHARACTER_SLOT_H
#define GM_PRESET_CHARACTER_SLOT_H

/* GOLDTL 0x68e020: 32 entries keyed by a FourCC; state 0xff marks one the
 * savegame did not mention. */
typedef struct {
	int key;
	char name[16];
	char family_name[16];
	unsigned char modifiers[8];
	float traits[14][3];
	unsigned char attributes_d4[3];
	char appearance[25];
	unsigned short unknown_f0;
	unsigned char state;
	char padf3;
} GM_PRESET_CHARACTER_SLOT;
/* Size 0xf4. */

extern GM_PRESET_CHARACTER_SLOT gm_PresetCharacterSlots[32];

#endif
