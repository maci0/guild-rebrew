

#include <string.h>

// SIZE 0x38
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
struct sel {
	char* who;
	char pad4[0x34];
};

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_BuildPersonStatusDesc(struct sel*);
float __cdecl gm_GetEntityAge(unsigned short);
int __cdecl gm_GetOppositeStatIndex(int);
#include "Develop/DieGildeAddOn/game/spiel.h"
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
void __cdecl io_FormatTextBuffer(char*, char*, ...);
#include "Develop/Units/d2.v1/d2_gui.h"
void __cdecl d2_DrawSkillBar(int, int, char*, int, int);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_ResetUiInputAndBounds(void);
void __cdecl d2_DestroyForm(int);

void __cdecl ShowPersonTooltip(char* w)
{
	int h;
	struct sel info;
	char buf[0x100];
	ENTITY_SLOT* q;
	HE_ACTION_RECORD* e;
	int any;
	int i;

	if (*(unsigned char*) (w + 2) >= 10) {
		return;
	}
	h = d2_LoadForm(0, 0, "ToolTip\\ToolTip_Personen");
	d2_CenterDialogWindows(h);
	d2_SetForm(0, 1);
	io_AppendText("$Z$[%1N3$]", *(unsigned short*) w);
	d2_SetForm(0, 4);
	memset(&info, 0, sizeof(info));
	info.who = w;
	if (d2_BuildPersonStatusDesc(&info) != 0) {
		d2_DrawPersonTile(0xa6, 5, d2_CurrentWindowId, &info);
	}
	d2_SetForm(0, 2);
	if (w[2] != 0x14) {
		io_AppendText((char*) (0x2b), (int) gm_GetEntityAge(*(unsigned short*) w));
	}
	io_AppendText((char*) (0x2c), (w[9] != 0 ? 0x18f : 0x130) + *(unsigned char*) (w + 0x164),
	    gm_GetOppositeStatIndex(*(unsigned char*) (w + 0x164)));
	io_AppendText((char*) (0x2d));
	if (w[0x166] == 0 && w[0x169] == 0) {
		io_AppendText("$3>%s$A", 0x253);
	} else {
		if (w[0x166] != 0) {
			io_AppendText("$3>%s$A", (w[9] != 0 ? 0x27b : 0x253) + *(unsigned char*) (w + 0x166));
		}
		if (w[0x169] != 0) {
			io_AppendText("$3>%s$A", (w[9] != 0 ? 0x27b : 0x253) + *(unsigned char*) (w + 0x169));
		}
	}
	io_AppendText((char*) (0x37), (w[9] != 0 ? 0x11e : 0x114) + *(unsigned char*) (w + 0xd));
	io_AppendText((char*) (0x2e), gm_CalcPersonWealth(*(unsigned short*) w));
	io_AppendText((char*) (0x2f));
	q = gm_LookupEntityRecordById(*(int*) (w + 0x5c));
	if (q != 0 && q->health.u8 > 0) {
		io_AppendText((char*) (0x30), q->entity_index.u16);
	} else {
		for (e = he_StartHandlungSearch(1, 0, 0x41); e != 0; e = he_fn_Handlung()) {
			if (e->f_ac.s32 == *(int*) (w + 4)) {
				break;
			}
		}
		if (e != 0 && (q = gm_LookupEntityRecordById(e->f_b0)) != 0) {
			io_AppendText((char*) (0x31), q->entity_index.u16);
		} else {
			io_AppendText((char*) (0x32));
		}
	}
	io_AppendText((char*) (0x33), *(unsigned char*) (w + 0xc) + 0x486);
	any = 0;
	io_AppendText((char*) (0x34));
	for (i = 0; i < 5; i++) {
		q = gm_LookupEntityRecordById(((int*) (w + 0x68))[i]);
		if (q != 0) {
			io_AppendText("$3>%1N1$A", q->entity_index.u16);
			any = 1;
		}
	}
	if (any == 0) {
		io_AppendText("$3>%s$A", 0x35);
	}
	d2_SetForm(0, 3);
	for (i = 0; i < 5; i++) {
		io_FormatTextBuffer(buf, "%s:", i + 0x16b7);
		d2_ShowTxt(0, i * 15, buf, d2_CurrentWindowId);
		d2_DrawSkillBar(0x64, i * 15 + 2, w, i, 0x4df);
	}
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(ShowPersonTooltip, 0x677c7) != 0);
	d2_ResetUiInputAndBounds();
	d2_DestroyForm(h);
}
