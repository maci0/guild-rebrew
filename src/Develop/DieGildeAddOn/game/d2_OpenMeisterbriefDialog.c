


typedef struct
{
	char pad[0x21c];
} Player;
// SIZE 0x21c

typedef struct
{
	unsigned char x0;
	char pad1[0x222];
	unsigned char lv[6];
	char pad229[0x24];
} Shop;
// SIZE 0x24d

extern char gm_EntitySlotTable[];
extern unsigned char* lpGebaeudePROT;
#include "Develop/DieGildeAddOn/game/game_player.h"

void* __cdecl gm_FindBuildingOwner(unsigned char*);
#include "Develop/DieGildeAddOn/game/spiel.h"
int __cdecl gm_CheckStatLevel(int, int);
char* __cdecl he_StartHandlungSearch(int, int, int, int, int);
char* __cdecl he_fn_Handlung(void);
void __cdecl d2_ConfirmMeisterbrief(unsigned char*, int);
void __cdecl d2_RunProdSettingsDialog(int, unsigned short*);
void __cdecl d2_ShowMeisterbriefDialog(unsigned char*);
void __cdecl d2_ShowMeisterbriefPendingDialog(unsigned char*);
void __cdecl d3_EndCameraAndUiMode(void);

/* ADDRESS: GOLDDE 0x005b0f80 */
void __cdecl d2_OpenMeisterbriefDialog(unsigned char* obj)
{
	Player* me;
	Shop* t;
	void* x;
	int mode;
	int lvl;
	int i;
	char* p;

	if (obj == 0 || gm_LocalPlayerSlot != *(unsigned short*) (obj + 0x27)) {
		return;
	}
	me = &((Player*)gm_EntitySlotTable)[gm_LocalPlayerSlot];
	t = &((Shop*)lpGebaeudePROT)[obj[0]];
	x = gm_FindBuildingOwner(obj);
	if (t->x0 == 5 || t->x0 == 9) {
		mode = 0x40;
	}
	else if (x != 0) {
		mode = 0x30;
	}
	else {
		mode = 0x20;
		lvl = gm_CheckStatLevel(gm_LocalPlayerSlot, gm_MapEntityStatRange(t->lv[0]));
		if (lvl != 0) {
			for (i = 0; i < 6; i++) {
				if (lvl == t->lv[i]) {
					x = me;
					mode = 0x10;
					break;
				}
			}
		}
	}
	for (p = he_StartHandlungSearch(2, 0, 7, 3, *(int*) (obj + 1)); p != 0; p = he_fn_Handlung()) {
		if (p[0xac] == 0) {
			mode = 0x50;
			break;
		}
	}
	switch (mode) {
	case 0x10:
	case 0x20:
		d2_ConfirmMeisterbrief(obj, mode);
		break;
	case 0x30:
		d2_RunProdSettingsDialog((int) obj, (unsigned short*) x);
		break;
	case 0x40:
		d2_ShowMeisterbriefDialog(obj);
		break;
	case 0x50:
		d2_ShowMeisterbriefPendingDialog(obj);
		break;
	}
	d3_EndCameraAndUiMode();
}
