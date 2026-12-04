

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
void __cdecl d2_DispatchTutorialInput(int, int, int, int);

int __cdecl d2_CreatePersonTooltip(ENTITY_SLOT* entity)
{
	int dlg;
	struct sel info;
	char buf[0x100];
	ENTITY_SLOT* target;
	HE_ACTION_RECORD* action;
	int any;
	int i;
	int roleOffset;

	dlg = d2_LoadForm(0, 0, "ToolTip\\ToolTip_Personen");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(0, 1);
	io_AppendText("$Z$[%1N3$]", entity->entity_index.u16);
	d2_SetForm(0, 4);
	info.who = (char *) entity;
	if (d2_BuildPersonStatusDesc(&info) != 0) {
		d2_DrawPersonTile(0xa6, 5, d2_CurrentWindowId, &info);
	}
	d2_SetForm(0, 2);
	if (entity->entity_state.c != 0x14) {
		io_AppendText((char*) (0x2b), (int) gm_GetEntityAge(entity->entity_index.u16));
	}
	if (entity->f_166.c == 0 && entity->grade.c == 0 && (entity->entity_flags.s32 & 0xe00) == 0) {
		if ((entity->entity_flags.s32 & 0x3000) != 0) {
			if ((entity->entity_flags.s32 & 0x1000) != 0) {
				roleOffset = 0x26;
			} else if ((entity->entity_flags.s32 & 0x2000) != 0) {
				roleOffset = 0x27;
			} else if ((entity->entity_flags.s32 & 0x800) != 0) {
				roleOffset = 0x25;
			} else if ((entity->entity_flags.s32 & 0x400) != 0) {
				roleOffset = 0x24;
			} else {
				roleOffset = (entity->entity_flags.s32 & 0x200) != 0 ? 0x23 : 0;
			}
			io_AppendText((char*) (0x2d));
			io_AppendText("$3>%s$A", (entity->gender.c != 0 ? 0x27b : 0x253) + roleOffset);
			io_AppendText("$A");
		} else {
			io_AppendText((char*) (0x2c), (entity->gender.c != 0 ? 0x18f : 0x130) + entity->age.u8,
			    gm_GetOppositeStatIndex(entity->age.u8));
		}
	} else {
		if ((entity->entity_flags.s32 & 0x1000) != 0) {
			roleOffset = 0x26;
		} else if ((entity->entity_flags.s32 & 0x2000) != 0) {
			roleOffset = 0x27;
		} else if ((entity->entity_flags.s32 & 0x800) != 0) {
			roleOffset = 0x25;
		} else if ((entity->entity_flags.s32 & 0x400) != 0) {
			roleOffset = 0x24;
		} else {
			roleOffset = (entity->entity_flags.s32 & 0x200) != 0 ? 0x23 : 0;
		}
		io_AppendText((char*) (0x2c), (entity->gender.c != 0 ? 0x18f : 0x130) + entity->age.u8,
		    gm_GetOppositeStatIndex(entity->age.u8));
		io_AppendText((char*) (0x2d));
		if ((entity->entity_flags.s32 & 0xe00) != 0) {
			io_AppendText("$3>%s$A", (entity->gender.c != 0 ? 0x27b : 0x253) + roleOffset);
		}
		if (entity->f_166.c != 0) {
			io_AppendText("$3>%s$A", (entity->gender.c != 0 ? 0x27b : 0x253) + entity->f_166.u8);
		}
		if (entity->grade.c != 0) {
			io_AppendText("$3>%s$A", (entity->gender.c != 0 ? 0x27b : 0x253) + entity->grade.u8);
		}
	}
	if ((entity->entity_flags.s32 & 0x3000) == 0) {
		io_AppendText((char*) (0x37), (entity->gender.c != 0 ? 0x11e : 0x114) + entity->is_active.u8);
	}
	io_AppendText((char*) (0x2e), gm_CalcPersonWealth(entity->entity_index.u16));
	if ((entity->entity_flags.s32 & 0x3000) == 0) {
		io_AppendText((char*) (0x2f));
		target = gm_LookupEntityRecordById(entity->f_5c);
		if (target != 0 && target->health.u8 > 0) {
			io_AppendText((char*) (0x30), target->entity_index.u16);
		} else {
			for (action = he_StartHandlungSearch(1, 0, 0x41); action != 0; action = he_fn_Handlung()) {
				if (action->f_ac.s32 == entity->entity_id.s32) {
					break;
				}
			}
			if (action != 0 && (target = gm_LookupEntityRecordById(action->f_b0)) != 0) {
				io_AppendText((char*) (0x31), target->entity_index.u16);
			} else {
				io_AppendText((char*) (0x32));
			}
		}
	}
	io_AppendText((char*) (0x33), entity->side.u8 + 0x486);
	if ((entity->entity_flags.s32 & 0x3000) == 0) {
		any = 0;
		io_AppendText((char*) (0x34));
		for (i = 0; i < 5; i++) {
			target = gm_LookupEntityRecordById(((int*) (((char *) entity) + 0x68))[i]);
			if (target != 0) {
				io_AppendText("$3>%1N1$A", target->entity_index.u16);
				any = 1;
			}
		}
		if (any == 0) {
			io_AppendText("$3>%s$A", 0x35);
		}
	}
	d2_SetForm(0, 3);
	for (i = 0; i < 5; i++) {
		io_FormatTextBuffer(buf, "%s:", i + 0x16b7);
		d2_ShowTxt(0, i * 15, buf, d2_CurrentWindowId);
		d2_DrawSkillBar(0x64, i * 15 + 2, (char *) entity, i, 0x4df);
	}
	d2_DispatchTutorialInput(7, (int) entity, 0, 0);
	return dlg;
}
