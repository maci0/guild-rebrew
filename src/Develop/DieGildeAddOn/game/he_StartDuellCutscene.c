#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern char str_DUELL_INTRO_EVENT_DUELLANTEN_HS_00[36];
extern pos14_7f4c00 gm_GameTime;
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int id);
int __cdecl gm_AddTime(char* sel, int a, int b, int c);
int __cdecl gm_TryRecordCrime(int a, int b, int c, int d, int e);
float __cdecl gm_CalcSkillDuelScore(char* a, char* b, int c);
double __cdecl gm_RandomFloat01(void);
int __cdecl cm_RequestChangeBits(int a, int b, int c, int d, int e);
int __cdecl cm_SendSetHE(int a, char* e);
int __cdecl io_FormatTextBuffer(char* buf, int fmt, ...);
int __cdecl he_PostEntityMessage(int a, int b, char* s, int c, int d, int e);
int __cdecl srv_GetEntityOfficeSlot(char* e, void* a, void* b);
int __cdecl gm_RandomMod(int code);
float __cdecl gm_GetEntitySkill(char* e, int a);
int __cdecl amt_AdjustOfficeHoldersFavor(char* e, int a, int b);
int __cdecl cm_RequestCopyEntityData(int a, int b, int c, int d);
int __cdecl gm_AdvanceGameTime(char* p, int id, int a, int b, int c);
int __cdecl cm_SendCopyEntityData(void* p);

/* ADDRESS: GOLDTL 0x0054f910 */
/* ADDRESS: GOLDDE 0x00535db0 */
void __cdecl he_StartDuellCutscene(char* action)
{
	ENTITY_SLOT* challenger;
	ENTITY_SLOT* target;
	unsigned char flags;
	int level;
	int home;
	int dmg;
	float score;
	int tmp[6];
	int tmp2[6];

	((HE_ACTION_RECORD*) action)->f_84 = -1;
	*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;



	gm_AddTime(action + 0x52, 0x18, 0, 0);
	flags = ((HE_ACTION_RECORD*) action)->flags.u8;
	((HE_ACTION_RECORD*) action)->f_56.s16 = 6;
	((HE_ACTION_RECORD*) action)->f_58 = 0x1e;
	if ((flags & 2) == 0) {
		return;
	}
	challenger = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	target = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b0);
	if (challenger == 0 || target == 0) {
		if ((challenger->f_1c8.s32 & 0x400) != 0
		    || (target->f_1c8.s32 & 0x400) != 0) {
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;



			gm_AddTime(action + 0x52, 0, 2, 0);
			((HE_ACTION_RECORD*) action)->f_84 = cm_SendSetHE(-1, action);
			return;
		}
	}
	level = -1;
	if (challenger->current_building.s32 != 0) {
		level = *(int*) (challenger->current_building.s32 + 1);
	} else if (target->current_building.s32 != 0) {
		level = *(int*) (target->current_building.s32 + 1);
	}
	gm_TryRecordCrime(4, 1, challenger->entity_id.s32,
	    target->entity_id.s32, level);
	if (target->entity_state.u8 == 6
	    || target->entity_state.u8 == 7) {
		goto big;
	}
	score = gm_CalcSkillDuelScore((char *) target, (char *) challenger, 3);
	score = score + gm_RandomFloat01();
	if (score >= 1.0f) {
		cm_RequestChangeBits(challenger->entity_id.s32,
		    0x1c8, 4, 0x400, 0);
		cm_RequestChangeBits(target->entity_id.s32,
		    0x1c8, 4, 0x400, 0);
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;



		gm_AddTime(action + 0x52, 0x18, 0, 0);
		((HE_ACTION_RECORD*) action)->f_56.s16 = 6;
		((HE_ACTION_RECORD*) action)->f_58 = 0x1e;
		if (challenger->entity_state.u8 == 6
		    || challenger->entity_state.u8 == 7) {
			char text[0x100];
			io_FormatTextBuffer(text, 0x1d83,
			    target->entity_index.u16, action + 0x52,
			    target->entity_index.u16);
			he_PostEntityMessage(challenger->entity_id.s32,
			    challenger->entity_id.s32,
			    text, 0, 0x5fa, (int) str_DUELL_INTRO_EVENT_DUELLANTEN_HS_00);
		}
		((HE_ACTION_RECORD*) action)->f_84 = cm_SendSetHE(2, action);
		return;
	}
	level = 0;
	if (challenger->entity_state.u8 == 6
	    || challenger->entity_state.u8 == 7) {
		char text[0x100];
		int label;
		if (target->gender.u8 != 0) {
			label = 0x1d69;
		} else {
			label = 0x1d68;
		}
		io_FormatTextBuffer(text, 0x1d81,
		    target->entity_index.u16, target->entity_index.u16, label);
		he_PostEntityMessage(challenger->entity_id.s32,
		    challenger->entity_id.s32,
		    text, 0, 0x5fa, 0);
	}
	if (target->f_166.u8 != 0) {
		home = srv_GetEntityOfficeSlot((char *) target, tmp, tmp2);
		if (home != 0) {
			level = tmp[1];
		} else {
			level = (gm_RandomMod(3) & 0xffff) + 1;
		}
	}
	dmg = -9 - (int) (gm_GetEntitySkill((char *) challenger, 4) * 8.0f);
	dmg -= gm_RandomMod(8) & 0xffff;
	amt_AdjustOfficeHoldersFavor((char *) target, level, dmg);
	cm_RequestCopyEntityData(target->entity_id.s32,
	    challenger->entity_id.s32, -0x14, 1);
	*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;



	gm_AddTime(action + 0x52, 0, 2, 0);
	((HE_ACTION_RECORD*) action)->f_84 = cm_SendSetHE(-1, action);
	return;
big:
	{
	int blk[0x3e];
	for (home = 0; home < 0x3e; home++) {
		blk[home] = 0;
	}
	blk[2] = target->entity_id.s32;
	blk[3] = blk[2];
	((HE_MESSAGE_HEADER*) blk)->f_4.u8 = 0x46;
	*((unsigned char*) blk + 0x36) = 9;
	blk[0x16] = ((HE_ACTION_RECORD*) action)->serial;
	gm_AdvanceGameTime((char*) &blk[10],
	    target->entity_index.u16, 6, 0, 0);
	cm_SendCopyEntityData(blk);
	*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;



	gm_AddTime(action + 0x52, 0x18, 0, 0);
	((HE_ACTION_RECORD*) action)->f_56.s16 = 6;
	((HE_ACTION_RECORD*) action)->f_58 = 0x1e;
	((HE_ACTION_RECORD*) action)->f_84 = cm_SendSetHE(1, action);
	cm_RequestChangeBits(challenger->entity_id.s32, 0x1c8, 4, 0x400, 0);
	cm_RequestChangeBits(target->entity_id.s32, 0x1c8, 4, 0x400, 0);
	}
}
