#include <string.h>

/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
typedef struct House_554b90 {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	unsigned char level;
	char pad9[0x1b1 - 9];
	unsigned char busy;
	char pad1b2[0x21c - 0x1b2];
} House_554b90;

#pragma pack(push, 1)
/* SIZE 0xe */
typedef struct Pos_554b90 {
	int a;
	int b;
	int c;
	short d;
} Pos_554b90;
#pragma pack(pop)

extern House_554b90 gm_EntitySlotTable[768];
#include "Develop/DieGildeAddOn/game/game_player.h"
extern Pos_554b90 gm_GameTime;

void he_FreeAction(char*);
int gm_AccumulateTyped2(House_554b90*);
void gm_AddTime(void*, int, int, int);
void cm_EnqueueStagedPacket(void*);
int cm_SendSetHE(int, char*);
int gm_StartFilteredEntitySearch(int, ...);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLDTL 0x00554b90 */
/* ADDRESS: GOLD 0x0054cb30 */
/* ADDRESS: GOLDDE 0x0053af40 */
void he_RunPacht(char* e)
{
	struct {
		int n;
		int ids[8];
	} L;
	int vals[8];
	char msg[0x114];
	char buf[0x200];
	House_554b90* h;
	int i;
	int k;
	int m;
	int v;
	int r;

	if (((HE_ACTION_RECORD*) e)->f_70 == -1) {
		he_FreeAction(e);
		return;
	}
	if ((e[0x78] & 4) != 0) {
		return;
	}
	switch (((HE_ACTION_RECORD*) e)->f_70) {
	case 0:
		r = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (r == 0) {
			cm_SendSetHE(-1, e);
			return;
		}
		io_FormatTextBuffer(buf, 0x11be, r, ((HE_ACTION_RECORD*) e)->f_b0);
		for (i = 0; i < 768; i++) {
			h = &gm_EntitySlotTable[i];

			if ((h->type == 6 || h->type == 7) && h->level > 0) {
				he_PostEntityMessage(h->handle, h->handle, buf, 0, 0x601, 0);
			}
		}
		(((HE_ACTION_RECORD*) e)->f_52)++;
		((HE_ACTION_RECORD*) e)->f_56.s16 = 0xd;
		((HE_ACTION_RECORD*) e)->f_58 = 0x1e;
		((HE_ACTION_RECORD*) e)->f_84 = cm_SendSetHE(1, e);
		return;
	case 1:
		memset(L.ids, 0xff, sizeof(L.ids));
		memset(vals, 0, sizeof(vals));
		memset(msg, 0, sizeof(msg));
		L.n = 0;
		for (i = 0; i < 768; i++) {
			h = &gm_EntitySlotTable[i];

			if (L.n >= 8) {
				break;
			}
			if ((h->type == 6 || h->type == 7) && h->level > 0 && h->busy == 0 &&
				gm_AccumulateTyped2(h) >= ((HE_ACTION_RECORD*) e)->f_b0) {
				((int*) (msg + 0x34))[L.n] = h->handle;
				L.n++;
			}
		}
		for (h = gm_EntitySlotTable; h < gm_EntitySlotTable + 768; h++) {
			if (h->level > 0 && h->busy == 0 && (h->type == 5 || h->type == 3 || h->type == 4)) {
				v = gm_AccumulateTyped2(h);
				if (v >= ((HE_ACTION_RECORD*) e)->f_b0) {
					for (k = 0; k < 8; k++) {
						if (L.ids[k] == -1) {
							goto put;
						}
						if (v > vals[k]) {
							goto shift;
						}
					}
					continue;
				shift:
					if (k < 7) {
						for (m = 7; m > k; m--) {
							L.ids[m] = L.ids[m - 1];
							vals[m] = vals[m - 1];
						}
					}
					v = vals[k] == vals[k] ? v : v;
					k = L.n >= 0 ? k : k;
				put:
					vals[k] = v;
					L.ids[k] = h->handle;
				}
			}
		}
		for (k = 0; k < 8; k++) {
			if (L.n >= 8) {
				break;
			}
			if (L.ids[k] != -1) {
				((int*) (msg + 0x34))[L.n] = L.ids[k];
				L.n++;
			}
		}
		if (L.n != 0) {
			msg[8] = 0xa;
			msg[0x26] = 0x22;
			*(int*) (msg + 0x14) = -1;
			msg[0x30] = L.n;
			*(int*) (msg + 0xc) = gm_EntitySlotTable[gm_LocalPlayerSlot].handle;
			*(int*) (msg + 0x80) = ((HE_ACTION_RECORD*) e)->f_b0;
			*(int*) (msg + 0x7c) = ((HE_ACTION_RECORD*) e)->f_ac.s32;
			*(int*) (msg + 0x84) = 0;
			*(Pos_554b90*) (msg + 0x18) = gm_GameTime;
			gm_AddTime(msg + 0x18, 0, 0x1e, 0);
			cm_EnqueueStagedPacket(msg);
		}
		*(Pos_554b90*) (e + 0x52) = gm_GameTime;
		gm_AddTime(e + 0x52, 0x18, 0, 0);
		((HE_ACTION_RECORD*) e)->f_84 = cm_SendSetHE(-1, e);
		return;
	}
}
