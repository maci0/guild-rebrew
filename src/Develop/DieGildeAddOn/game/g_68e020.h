#ifndef G_68E020_H
#define G_68E020_H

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
} Entry68e020;
/* Size 0xf4. */

extern Entry68e020 gm_PresetCharacterSlots[32];

#endif
