

// SIZE 0x38
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
struct sel {
	char* who;
	char pad4[0x34];
};

#include "Develop/DieGildeAddOn/game/game_data.h"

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
void __cdecl d2_DispatchTutorialInput(int, char*, int, int);

/* ADDRESS: GOLDDE 0x00577140 */
int __cdecl d2_ShowPersonTooltip(ENTITY_SLOT* w)
{
	int h;
	struct sel info;
	char buf[0x100];
	ENTITY_SLOT* q;
	HE_ACTION_RECORD* e;
	int any;
	int i;
	int y;
	int t;

	h = d2_LoadForm(0, 0, "ToolTip\\ToolTip_Personen");
	d2_CenterDialogWindows(h);
	d2_SetForm(0, 1);
	io_AppendText("$Z$[%1N3$]", w->entity_index.u16);
	d2_SetForm(0, 4);
	info.who = (char *) w;
	if (d2_BuildPersonStatusDesc(&info) != 0) {
		d2_DrawPersonTile(0xa6, 5, d2_CurrentWindowId, &info);
	}
	d2_SetForm(0, 2);
	if (w->entity_state.c != 0x14) {
		io_AppendText((char*) (0x2b), (int) gm_GetEntityAge(w->entity_index.u16));
	}
	if (w->f_166.c == 0 && w->grade.c == 0 && (w->entity_flags.s32 & 0xe00) == 0) {
		if ((w->entity_flags.s32 & 0x3000) != 0) {
			if ((w->entity_flags.s32 & 0x1000) != 0) {
				t = 0x26;
			} else if ((w->entity_flags.s32 & 0x2000) != 0) {
				t = 0x27;
			} else if ((w->entity_flags.s32 & 0x800) != 0) {
				t = 0x25;
			} else if ((w->entity_flags.s32 & 0x400) != 0) {
				t = 0x24;
			} else {
				t = (w->entity_flags.s32 & 0x200) != 0 ? 0x23 : 0;
			}
			io_AppendText((char*) (0x2d));
			io_AppendText("$3>%s$A", (w->gender.c != 0 ? 0x27b : 0x253) + t);
			io_AppendText("$A");
		} else {
			io_AppendText((char*) (0x2c), (w->gender.c != 0 ? 0x18f : 0x130) + w->age.u8,
			    gm_GetOppositeStatIndex(w->age.u8));
		}
	} else {
		if ((w->entity_flags.s32 & 0x1000) != 0) {
			t = 0x26;
		} else if ((w->entity_flags.s32 & 0x2000) != 0) {
			t = 0x27;
		} else if ((w->entity_flags.s32 & 0x800) != 0) {
			t = 0x25;
		} else if ((w->entity_flags.s32 & 0x400) != 0) {
			t = 0x24;
		} else {
			t = (w->entity_flags.s32 & 0x200) != 0 ? 0x23 : 0;
		}
		io_AppendText((char*) (0x2c), (w->gender.c != 0 ? 0x18f : 0x130) + w->age.u8,
		    gm_GetOppositeStatIndex(w->age.u8));
		io_AppendText((char*) (0x2d));
		if ((w->entity_flags.s32 & 0xe00) != 0) {
			io_AppendText("$3>%s$A", (w->gender.c != 0 ? 0x27b : 0x253) + t);
		}
		if (w->f_166.c != 0) {
			io_AppendText("$3>%s$A", (w->gender.c != 0 ? 0x27b : 0x253) + w->f_166.u8);
		}
		if (w->grade.c != 0) {
			io_AppendText("$3>%s$A", (w->gender.c != 0 ? 0x27b : 0x253) + w->grade.u8);
		}
	}
	if ((w->entity_flags.s32 & 0x3000) == 0) {
		io_AppendText((char*) (0x37), (w->gender.c != 0 ? 0x11e : 0x114) + w->is_active.u8);
	}
	io_AppendText((char*) (0x2e), gm_CalcPersonWealth(w->entity_index.u16));
	if ((w->entity_flags.s32 & 0x3000) == 0) {
		io_AppendText((char*) (0x2f));
		q = gm_LookupEntityRecordById(w->f_5c);
		if (q != 0 && q->health.u8 > 0) {
			io_AppendText((char*) (0x30), q->entity_index.u16);
		} else {
			for (e = he_StartHandlungSearch(1, 0, 0x41); e != 0; e = he_fn_Handlung()) {
				if (e->f_ac.s32 == w->entity_id.s32) {
					break;
				}
			}
			if (e != 0 && (q = gm_LookupEntityRecordById(e->f_b0)) != 0) {
				io_AppendText((char*) (0x31), q->entity_index.u16);
			} else {
				io_AppendText((char*) (0x32));
			}
		}
	}
	io_AppendText((char*) (0x33), w->side.u8 + 0x486);
	if ((w->entity_flags.s32 & 0x3000) == 0) {
		any = 0;
		io_AppendText((char*) (0x34));
		for (i = 0; i < 5; i++) {
			q = gm_LookupEntityRecordById(((int*) (((char *) w) + 0x68))[i]);
			if (q != 0) {
				io_AppendText("$3>%1N1$A", q->entity_index.u16);
				any = 1;
			}
		}
		if (any == 0) {
			io_AppendText("$3>%s$A", 0x35);
		}
	}
	d2_SetForm(0, 3);
	for (i = 0, y = 0; y < 0x4b; i++, y += 0xf) {
		io_FormatTextBuffer(buf, "%s:", i + 0x16b7);
		d2_ShowTxt(0, y, buf, d2_CurrentWindowId);
		d2_DrawSkillBar(0x64, y + 2, (char *) w, i, 0x4df);
	}
	d2_DispatchTutorialInput(7, (char *) w, 0, 0);
	return h;
}
