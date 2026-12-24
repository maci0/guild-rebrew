#include <string.h>

unsigned short gm_RandomMod(int n);
double gm_RandomFloat01(void);

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/txt_text_ids.h"

/* ADDRESS: GOLDTL 0x00492590 */
/* ADDRESS: GOLDDETL 0x00481440 */
/* ADDRESS: GOLD 0x00492fc0 */
/* ADDRESS: GOLDDE 0x00492fd0 */
int gm_PickWirtshausGuest(int kind)
{
	float tab[15];
	float r;
	int row;
	int i;
	int col;
	float* threshold;
	int cs;
	int resultBits;
	int sel;
	volatile int v;
	int bl;
	unsigned char sex;

	tab[0] = 0.2f;
	tab[1] = 0.55f;
	tab[2] = 0.85f;
	tab[3] = 0.95f;
	tab[4] = 1.0f;
	tab[5] = 0.1f;
	tab[6] = 0.4f;
	tab[7] = 0.7f;
	tab[8] = 0.9f;
	tab[9] = 1.0f;
	tab[10] = 0.05f;
	tab[11] = 0.25f;
	tab[12] = 0.55f;
	tab[13] = 0.8f;
	tab[14] = 1.0f;

	r = gm_RandomFloat01();
	if (kind == 1) {
		row = 0;
	}
	else {
		row = (kind != 2) + 1;
	}
	i = 0;
	threshold = tab + row * 5;
	do {
		i++;
		if (r <= *threshold) {
			v = i;
			break;
		}
		threshold++;
	} while (i < 5);
	if (row == 1) {
		cs = gm_RandomMod(3);
	}
	else if (row == 0) {
		cs = gm_RandomMod(2);
	}
	else {
		cs = row - gm_RandomMod(2);
	}
	r = gm_RandomFloat01();
	col = 0;
	do {
		if (r <= tab[cs * 5 + col]) {
			resultBits = (col + 1) * 0x100;
			break;
		}
		col++;
	} while (col < 5 || (resultBits = v, 0));
	memset(gm_WirtshausGuestScratch, 0, 0x21c);
	sex = gm_RandomMod(2);
	gm_WirtshausGuestScratch[9] = sex;
	if (sex == 0) {
		strncpy((char*) (gm_WirtshausGuestScratch + 0x30), txt_TextEntries[679 + (gm_RandomMod(0xbf) & 0xffff)], 0xf);
	}
	else {
		strncpy(
			(char*) (gm_WirtshausGuestScratch + 0x30),
			txt_TextEntries[TXT_FEMALE_NAMES + (gm_RandomMod(0x70) & 0xffff)],
			0xf
		);
	}
	switch (v) {
	case 1:
		bl = 0x15;
		sel = 0x2a;
		break;
	case 2:
		bl = 0x15;
		sel = 0x3f;
		break;
	case 3:
		bl = 0x3f;
		sel = 0x3f;
		break;
	case 4:
		bl = 0x69;
		sel = 0x3f;
		break;
	case 5:
		bl = 0xa8;
		sel = 0x54;
		break;
	}
	for (i = 0; i < 5; i++) {
		gm_WirtshausGuestScratch[0x80 + i] = (gm_RandomMod(sel) + bl + 1);
	}
	col = v;
	gm_WirtshausGuestScratch[2] = 10;
	return resultBits | col;
}
