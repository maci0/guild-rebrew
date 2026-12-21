/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct {
	int a;
	float b;
	int c;
} S0c;
/* SIZE 0xc */

typedef struct {
	unsigned int b0 : 4;
	unsigned int b4 : 4;
	unsigned int b8 : 4;
	unsigned int b12 : 2;
	unsigned int b14 : 3;
	unsigned int b17 : 3;
	unsigned int b20 : 3;
	unsigned int b23 : 2;
	unsigned int b25 : 4;
} DISEASE_FLAGS;

unsigned short gm_RandomMod(int);
int gm_GetKindRecord(int, S0c*);
void cm_BeginPacketFieldDelta(char*, int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_RequestChangeAttribute(void);

/* ADDRESS: GOLD 0x00505230 */
/* ADDRESS: GOLDTL 0x00508280 */
/* ADDRESS: GOLDDETL 0x004f3400 */
/* ADDRESS: GOLDDE 0x00505230 */
int gm_ApplyRandomDisease(char* entity, unsigned int* selectionOut, float* valueOut)
{
	DISEASE_FLAGS flags;
	int avail[8];
	S0c s;
	DISEASE_FLAGS v;
	int n;
	int i;
	int id;
	int r;
	int cost;
	float f;

	avail[0] = 0;
	avail[1] = 0;
	avail[2] = 0;
	avail[3] = 0;
	avail[4] = 0;
	avail[5] = 0;
	avail[6] = 0;
	avail[7] = 0;
	flags = *(DISEASE_FLAGS*) (entity + 0x2c);
	if (flags.b4 == 0) {
		avail[0] = 1;
	}
	if (flags.b8 == 0) {
		avail[1] = 1;
	}
	if (flags.b12 == 0) {
		avail[2] = 1;
	}
	if (flags.b14 == 0) {
		avail[3] = 1;
	}
	if (flags.b17 == 0) {
		avail[4] = 1;
	}
	if (flags.b20 == 0) {
		avail[5] = 1;
	}
	if (flags.b23 == 0) {
		avail[6] = 1;
	}
	if (flags.b25 == 0) {
		avail[7] = 1;
	}
	i = gm_RandomMod(8) & 0xffff;
	n = 8;
	do {
		if (avail[i] == 1) {
			goto found;
		}
		n--;
		i = (i + 1) % 8;
	} while (n != 0);
fail:
	return 0;
found:
	if (i == -1) {
		goto fail;
	}
	if (i >= 8) {
		goto fail;
	}
	flags = *(DISEASE_FLAGS*) (entity + 0x2c);
	id = i + 2;
	if (gm_GetKindRecord(id, &s) == 0) {
		goto fail;
	}
	r = gm_RandomMod(s.c);
	cost = ((float) r * s.b);
	if (selectionOut != 0) {
		*selectionOut = r != 0 ? id : 0;
	}
	if (r == 0) {
		goto fail;
	}
	if (id == 2) {
		flags.b4 = r;
	}
	else if (id == 3) {
		flags.b8 = r;
	}
	else if (id == 4) {
		flags.b12 = r;
	}
	else if (id == 5) {
		flags.b14 = r;
	}
	else if (id == 6) {
		flags.b17 = r;
	}
	else if (id == 7) {
		flags.b20 = r;
	}
	else if (id == 8) {
		flags.b23 = r;
	}
	else if (id == 9) {
		flags.b25 = r;
	}
	v = flags;
	cm_BeginPacketFieldDelta(entity, *(int*) (entity + 4));
	cm_AppendPacketFieldDelta(4, 1, 0x2c, &v);
	cm_RequestChangeAttribute();
	f = gm_ApplyEntityHealthDelta(*(unsigned short*) entity, -cost);
	if (valueOut != 0) {
		*valueOut = f;
	}
	return 1;
}
