#include <string.h>

/* SIZE 0x21c */
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int owner;
	unsigned char active;
	unsigned char female;
	char pada[0x26];
	char name[0x20];
	unsigned short serial;
	char pad52[0xa];
	int slots[8];
	char pad7c[0x1a0];
};

/* SIZE 0x14c */

/* SIZE 0x114 */
struct building {
	int handle;
	char pad4[4];
	unsigned char kind;
	char pad9[0x27];
	unsigned char used;
	char pad31[0xe3];
};

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/client_types.h"
extern int g_773d68;

void he_FreeAction(HE_ACTION*);
unsigned short gm_RandomMod(int);
#include "Develop/DieGildeAddOn/game/cutscene.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/Units/vfs/txt_text_ids.h"

/* ADDRESS: GOLDDETL 0x00527c60 */
/* ADDRESS: GOLDDE 0x00539620 */
void gm_ResetDynastySlot(int idx)
{
	int keep[3];
	int kill[15];
	int i;
	int j;
	int found;
	struct house* h;
	HE_ACTION* u;

	kill[0] = 0x5d;
	kill[1] = 0x11;
	kill[2] = 0x30;
	kill[3] = 0x35;
	kill[4] = 0x42;
	kill[5] = 0x60;
	kill[6] = 0x4b;
	kill[7] = 0x5b;
	kill[8] = 0x5c;
	kill[9] = 0x5a;
	kill[10] = 0x46;
	kill[11] = 0x2e;
	kill[12] = 0x2d;
	kill[13] = 0x41;
	kill[14] = 0;
	keep[0] = 0x45;
	keep[1] = 0x47;
	keep[2] = 0;
	found = 0xffff;
	for (i = 0; i < 768; i++) {
		if (((struct house*) gm_EntitySlotTable)[i].type == 6 && ((struct house*) gm_EntitySlotTable)[i].active != 0) {
			found = i;
			break;
		}
	}
	if (found == 0xffff) {
		main_ExitGameLoopFlag = 1;
		return;
	}
	if (((struct house*) gm_EntitySlotTable)[idx].type == 6 && ((struct house*) gm_EntitySlotTable)[idx].active == 0) {
		h = &((struct house*) gm_EntitySlotTable)[idx];
		for (j = 0; j < 1024; j++) {
			u = &he_ActionSlots[j];
			if (u->kind != 0 && u->house == idx) {
				for (i = 0; kill[i] != 0; i++) {
					if (kill[i] == u->kind) {
						he_FreeAction(u);
						break;
					}
				}
				for (i = 0; keep[i] != 0; i++) {
					if (kill[i] == u->kind) {
						u->action_state = -1;
						break;
					}
				}
			}
		}
		h->type = 5;
		if (h->female == 0) {
			strcpy(h->name, txt_TextEntries[679 + gm_RandomMod(0xbf)]);
		}
		else {
			strcpy(h->name, txt_TextEntries[TXT_FEMALE_NAMES + gm_RandomMod(0x70)]);
		}
		h->serial = g_773d68;
		memset(h->slots, 0xff, sizeof(h->slots));
		g_773d68++;
		for (j = 0; j < 96; j++) {
			if (((struct building*) cut_Cutscenes)[j].used != 0 &&
				cut_IsParticipant(h->owner, (unsigned char*) &((struct building*) cut_Cutscenes)[j]) != 0) {
				if (((struct building*) cut_Cutscenes)[j].kind == 3 ||
					((struct building*) cut_Cutscenes)[j].kind == 5 ||
					((struct building*) cut_Cutscenes)[j].kind == 4 ||
					((struct building*) cut_Cutscenes)[j].kind == 6 ||
					((struct building*) cut_Cutscenes)[j].kind == 9 ||
					((struct building*) cut_Cutscenes)[j].kind == 7) {
					cut_FreeCutscene(((struct building*) cut_Cutscenes)[j].handle);
				}
			}
		}
	}
}
