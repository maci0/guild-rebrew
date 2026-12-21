/* clang-format off */
#include <string.h>
/* clang-format on */

/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

/* SIZE 0x10 */
struct offer {
	int id;
	int taken;
	int pad8;
	int padc;
};

/* SIZE 0xc */
struct level {
	int n;
	int total;
	int x;
};

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

void gm_CheckEntityObjectSlots(ENTITY_RECORD*, int, struct offer*, struct level*);
float gm_RandomFloat01(void);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void gm_IncreaseEntityStat(ENTITY_RECORD*, int);
int io_AppendText(char*, ...);
unsigned short gm_RandomMod(int);
int d3snd_PlaySoundEffect(int, int, char*, int);
void cm_RequestMoveCredits(int, int, unsigned char, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
void evt_RequestScriptExit(char*);

/* ADDRESS: GOLDDETL 0x00574720 */
/* ADDRESS: GOLDDE 0x00586200 */
void d2_RunSeanceItemsDialog(char* e, char* res)
{
	char* m;
	float f;
	struct level lv;
	struct offer list[15];
	int mode;
	int id;
	int t;
	int h;
	int i;
	int v;

	id = 0;
	t = d3snd_SelectVoiceCode(*(int*) (res + 0x14), *(int*) (res + 0x4c));
	m = d2_RunSeance(e, res);
	memset(list, 0, sizeof(list));
	list[0].id = 0x2b8;
	list[1].id = 0x2bb;
	list[2].id = 0x2bc;
	list[3].id = 0x2bf;
	list[4].id = 0x2c2;
	list[5].id = 0x2c3;
	list[6].id = 0x2bd;
	list[7].id = 0x2c1;
	list[8].id = 0x2c4;
	list[9].id = 0x2c5;
	list[10].id = 0x2c6;
	list[11].id = 0x2ba;
	list[12].id = 0x2c0;
	list[13].id = 0x2be;
	list[14].id = 0x2b9;
	gm_CheckEntityObjectSlots(
		((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
		0xf,
		list,
		&lv
	);
	if ((lv.n == 6 && lv.x == 0) || lv.total == 0xf) {
		mode = 1;
	}
	else {
		i = gm_RandomMod(0xf);
		while (list[i].taken != 0) {
			i = (i + 1) % 0xf;
		}
		id = list[i].id;
		mode = 0;
	}
	f = gv_CalcSeanceBonus(e);
	if (gm_RandomFloat01() + f - 0.2f < 1.0f) {
		mode = 2;
	}
	h = d2_LoadForm(0, 0, "Locations\\Friedhof\\Friedhof");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_DialogButtonAction = -1;
	d2_SetForm(h, 1);
	if (mode == 0) {
		cm_SendSellObjekt(
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
			-1,
			id,
			1,
			gm_ActiveTownIndex,
			0
		);
		gm_IncreaseEntityStat(((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]), 2);
		io_AppendText((char*) (0x40f2), 0x40cc, id * 2 + 0x9a8);
		d3snd_PlaySoundEffect(t, 0, "GEIST_KOMMT", gm_RandomMod(8));
	}
	else if (mode == 1) {
		v = (gm_RandomMod(0x400) + 1000) << 5;
		cm_RequestMoveCredits(
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
			-1,
			gm_ActiveTownIndex,
			v
		);
		io_AppendText((char*) (0x40f3), 0x40cc, v);
		d3snd_PlaySoundEffect(t, 0, "GEIST_KOMMT", gm_RandomMod(8));
	}
	else {
		io_AppendText((char*) (0x40d3), 0x40cc);
		d3snd_PlaySoundEffect(t, 0, "GEIST_KOMMT_NICHT", gm_RandomMod(8));
	}
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_RunSeanceItemsDialog, 0x777c7) != 0);
	d2_DestroyForm(h);
	if (m != 0) {
		evt_RequestScriptExit(m);
	}
}
