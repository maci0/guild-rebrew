#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>
#pragma intrinsic(memset)

/* SIZE 0x21c */
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	char pad8[0x214];
};

#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern char str_Locations_Friedhof_Friedhof[];
extern char str_GEIST_KOMMT[];
extern char str_GEIST_KOMMT_NICHT[];

float gm_RandomFloat01(void);
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d3/d3_object.h"
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void gm_IncreaseEntityStat(struct house*, int);
int io_AppendText(char*, ...);
unsigned short gm_RandomMod(int);
int d3snd_QueueSound(int, int, char*, int, int);
void cm_RequestMoveCredits(int, int, unsigned char, int);
void cm_SendCopyEntityData(char* msg);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
void evt_RequestScriptExit(char*);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* ADDRESS: GOLDDETL 0x00574450 */
/* ADDRESS: GOLDDE 0x00585f30 */
void d2_RunSeanceTreasureDialog(char* e, char* res)
{
	float f;
	int t;
	char* m;
	int mode;
	int amt;
	int h;

	amt = 0;
	mode = 0;
	t = d3snd_SelectVoiceCode(*(int*) (res + 0x14), *(int*) (res + 0x4c));
	m = d2_RunSeance(e, res);
	f = gv_CalcSeanceBonus(e);
	if (gm_RandomFloat01() + f - 0.4f < 1.0f) {
		mode = 2;
	}
	else {
		char ev[0xf8];

		amt = MIN(MAX((int) (gm_CalcPersonWealth(gm_LocalPlayerSlot) * 0.25f), 0x27100), 0xc3500);
		cm_RequestMoveCredits(
			((struct house*) gm_EntitySlotTable)[gm_LocalPlayerSlot].handle,
			-1,
			gm_ActiveTownIndex,
			amt
		);
		memset(ev, 0, sizeof(ev));
		ev[4] = 0x8e;
		((HE_MESSAGE_HEADER*) ev)->f_8.s32 = ((struct house*) gm_EntitySlotTable)[gm_LocalPlayerSlot].handle;
		((HE_MESSAGE_HEADER*) ev)->f_c.s32 = *(int*) (e + 1);
		((HE_MESSAGE_HEADER*) ev)->game_time = (*(int*) &gm_GameTime);
		((HE_MESSAGE_HEADER*) ev)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
		((HE_MESSAGE_HEADER*) ev)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) ev)->game_time_tail.s16 = gm_GameTimeTailWord;
		ev[0x36] = 1;
		*(int*) (ev + 0x58) = amt;
		cm_SendCopyEntityData(ev);
		gm_IncreaseEntityStat(&((struct house*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 3);
	}
	h = d2_LoadForm(0, 0, str_Locations_Friedhof_Friedhof);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_DialogButtonAction = -1;
	d2_SetForm(h, 1);
	if (mode == 0) {
		d3snd_QueueSound(t, 0, str_GEIST_KOMMT, gm_RandomMod(8), 0xfa);
		io_AppendText((char*) (0x40f1), 0x40cc, amt);
	}
	else {
		d3snd_QueueSound(t, 0, str_GEIST_KOMMT_NICHT, gm_RandomMod(8), 0xfa);
		io_AppendText((char*) (0x40d3), 0x40cc);
	}
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_RunSeanceTreasureDialog, 0x777c7) != 0);
	d2_DestroyForm(h);
	if (m != 0) {
		evt_RequestScriptExit(m);
	}
}
