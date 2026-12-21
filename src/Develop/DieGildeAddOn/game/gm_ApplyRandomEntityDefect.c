/* clang-format off */
#include <string.h>
/* clang-format on */

typedef struct ENTITY_DEFECT_WORD {
	unsigned int reserved_low : 4;
	unsigned int mode2 : 4;
	unsigned int mode3 : 4;
	unsigned int mode4 : 2;
	unsigned int mode5 : 3;
	unsigned int reserved_high : 15;
} ENTITY_DEFECT_WORD;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
unsigned short gm_RandomMod(int);
int gm_GetKindRecord(int, int*);
int cm_BeginPacketFieldDelta(int*, int);
int cm_AppendPacketFieldDelta(int, int, int, void*);
int cm_RequestChangeAttribute(void);

/* ADDRESS: GOLDTL 0x00508540 */
/* ADDRESS: GOLDDETL 0x004f36c0 */
/* ADDRESS: GOLDDE 0x005054f0 */
int gm_ApplyRandomEntityDefect(int* rec, int unused, void* out)
{
	int avail[4];
	int sel[4];
	int r;
	int left;
	int mode;
	int flags;
	ENTITY_DEFECT_WORD encoded;
	int value;
	int amount;

	avail[0] = 0;
	avail[1] = 0;
	avail[2] = 0;
	avail[3] = 0;
	sel[0] = 2;
	sel[1] = 3;
	sel[2] = 4;
	sel[3] = 5;
	flags = rec[0xb];
	if ((flags & 0xf0) == 0) {
		avail[0] = 1;
	}
	if ((flags & 0xf00) == 0) {
		avail[1] = 1;
	}
	if ((flags & 0x3000) == 0) {
		avail[2] = 1;
	}
	if ((flags & 0x1c000) == 0) {
		avail[3] = 1;
	}
	r = gm_RandomMod(4);
	left = 4;
	do {
		if (avail[r] == 1) {
			break;
		}
		left--;
		r = (r + 1) % 4;
		if (left == 0) {
			return 0;
		}
	} while (1);
	if (r == -1) {
		return 0;
	}
	mode = sel[r];
	if (gm_GetKindRecord(mode, avail) == 0) {
		return 0;
	}
	r = gm_RandomMod(((double) (unsigned int) avail[2] * 0.5));
	if (r == 0) {
		return 0;
	}
	amount = ((float) r * *(float*) &avail[1]);
	memcpy(&encoded, rec + 0xb, sizeof(encoded));
	if (mode == 2) {
		encoded.mode2 = r;
	}
	else if (mode == 3) {
		encoded.mode3 = r;
	}
	else if (mode == 4) {
		encoded.mode4 = r;
	}
	else if (mode == 5) {
		encoded.mode5 = r;
	}
	memcpy(&value, &encoded, sizeof(value));
	cm_BeginPacketFieldDelta(rec, rec[1]);
	cm_AppendPacketFieldDelta(4, 1, 0x2c, &value);
	cm_RequestChangeAttribute();
	gm_ApplyEntityHealthDelta(*(short*) rec, -amount);
	return mode;
}
