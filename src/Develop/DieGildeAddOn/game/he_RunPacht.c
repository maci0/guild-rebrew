#include <string.h>

// SIZE 0x21c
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
// SIZE 0xe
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

void __cdecl he_FreeAction(char*);
int __cdecl gm_AccumulateTyped2(House_554b90*);
void __cdecl gm_AddTime(void*, int, int, int);
void __cdecl cm_EnqueueStagedPacket(void*);
int __cdecl cm_SendSetHE(int, char*);
int __cdecl gm_StartFilteredEntitySearch(int, ...);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLDTL 0x00554b90 */
/* ADDRESS: GOLDDE 0x0053af40 */
void __cdecl he_RunPacht(HE_ACTION_RECORD* e)
{
	struct { int n; int ids[8]; } L;
	int vals[8];
	char msg[0x114];
	char buf[0x200];
	House_554b90* h;
	int i;
	int k;
	int m;
	int v;
	int r;

	if (e->f_70 == -1) {
		he_FreeAction((char *) e);
		return;
	}
	if ((e->flags.c & 4) != 0) {
		return;
	}
	switch (e->f_70) {
	case 0:
		r = gm_StartFilteredEntitySearch(1, 1, e->f_ac.s32);
		if (r == 0) {
			cm_SendSetHE(-1, (char *) e);
			return;
		}
		io_FormatTextBuffer(buf, 0x11be, r, e->f_b0);
		for (i = 0; i < 768; i++) { h = &gm_EntitySlotTable[i];

			if ((h->type == 6 || h->type == 7) && h->level > 0) {
				he_PostEntityMessage(h->handle, h->handle, buf, 0, 0x601, 0);
			}
		}
		(e->f_52)++;
		e->f_56.s16 = 0xd;
		e->f_58 = 0x1e;
		e->f_84 = cm_SendSetHE(1, (char *) e);
		return;
	case 1:
		memset(L.ids, 0xff, sizeof(L.ids));
		memset(vals, 0, sizeof(vals));
		memset(msg, 0, sizeof(msg));
		L.n = 0;
		for (i = 0; i < 768; i++) { h = &gm_EntitySlotTable[i];

			if (L.n >= 8) {
				break;
			}
			if ((h->type == 6 || h->type == 7) && h->level > 0 && h->busy == 0 && gm_AccumulateTyped2(h) >= e->f_b0) {
				((int*) (msg + 0x34))[L.n] = h->handle;
				L.n++;
			}
		}
		for (h = gm_EntitySlotTable; (int) h < (int) (gm_EntitySlotTable + 768); h++) {
			if (h->level > 0 && h->busy == 0 && (h->type == 5 || h->type == 3 || h->type == 4)) {
				v = gm_AccumulateTyped2(h);
				if (v >= e->f_b0) {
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
			*(int*) (msg + 0x7c) = e->f_ac.s32;
			*(int*) (msg + 0x80) = e->f_b0;
			*(int*) (msg + 0x84) = 0;
			*(Pos_554b90*) (msg + 0x18) = gm_GameTime;
			gm_AddTime(msg + 0x18, 0, 0x1e, 0);
			cm_EnqueueStagedPacket(msg);
		}
		*(Pos_554b90*) (((char *) e) + 0x52) = gm_GameTime;
		gm_AddTime(((char *) e) + 0x52, 0x18, 0, 0);
		e->f_84 = cm_SendSetHE(-1, (char *) e);
		return;
	}
}
