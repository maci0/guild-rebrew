/* clang-format off */
#include "Develop/DieGildeAddOn/game/alchemistry_logic.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/client_game_tables.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/object_instance.h"
/* clang-format on */

int he_Register(int, void*, void*);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int ahm_CalcUnlockDuration(char*, int*);
void gm_AddTime(GM_CLOCK_TIMESTAMP*, int, int, int);
int gm_ff_Objekt(int, int, int, int, int);
void he_FreeHandlungsEinheit(char*);
int gm_time_GetRealSeason(GM_CLOCK_TIMESTAMP*);
int gm_time_DeltaTime(GM_CLOCK_TIMESTAMP*, GM_CLOCK_TIMESTAMP*);
char* ahm_FindRecipeSlot(char*, int);
void he_NotifyDomizil03(void* recipient, void* subject, void* targetObj, int recipeId);
void ahm_RequestSetMatchingSlotValue(char*, int, float);
void he_NotifyAlchemistEssence(char*, char*, int, int);
int ahm_RequestApplyColorComponent(char*, int, float);
unsigned short gm_RandomMod(int);
int cm_SendSetHE(int, char*);
float gm_RandomFloat01(void);
void ahm_SendSetFloatValue(char*, float);
void cm_AppendPacketFieldDelta(int a, int b, int offset, void* value);
void cm_AppendPacketFieldValue(int a, int b, int offset, void* value);
void cm_RequestChangeAttribute(void);
void gm_IncreaseEntityStat(int a, unsigned short b);
void he_NotifyDomizilAccident(char* slot, int a, char* object);
void he_NotifyDomizilEvent(char* slot, int a, char* object);
void he_NotifyDomizilSkillGain(char* slot, int a, char* object, int id);
void he_RunAhmUnlockRecipe(char* u);
void he_StartAhmRefineRecipe(char* u);
void he_StartAhmBoostEssence(char* u);
void he_RunAhmAction0x98(char* e);

/* ADDRESS: GOLDDETL 0x0055b830 */
/* ADDRESS: GOLDDE 0x0056d220 */
int he_RegisterAhmHandlers(void)
{
	if (he_Register(0x95, (void*) he_StartAhmUnlockRecipe, (void*) he_RunAhmUnlockRecipe) != 0 ||
		he_Register(0x96, (void*) he_StartAhmRefineRecipe, (void*) he_RunAhmRefineRecipe) != 0 ||
		he_Register(0x97, (void*) he_StartAhmBoostEssence, (void*) he_RunAhmBoostEssence) != 0 ||
		he_Register(0x98, (void*) he_StartAhmAction0x98, (void*) he_RunAhmAction0x98) != 0) {
		return 1;
	}
	he_RegisterActionMeta(0x95, "erforschen", 1, 0x500, -1);
	he_RegisterActionMeta(0x96, "erforschen", 1, 0x500, -1);
	return 0;
}

/* ADDRESS: GOLDDETL 0x0055b8e0 */
/* ADDRESS: GOLDDE 0x0056d2d0 */
void he_StartAhmUnlockRecipe(char* action)
{
	ENTITY_SLOT* alchemist;
	int* recipe;
	int duration;

	alchemist = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	if (alchemist != 0) {
		recipe = ahm_PickRandomUnknownRecipe((int) alchemist);
		if (recipe != 0) {
			((HE_ACTION_RECORD*) action)->f_b0 = *recipe;
			duration = ahm_CalcUnlockDuration((char*) alchemist, recipe);
			((HE_ACTION_RECORD*) action)->f_b4.s32 = duration;
			((HE_ACTION_RECORD*) action)->f_b8 = duration;
			*(GM_CLOCK_TIMESTAMP*) (action + 0xbc) = gm_ClockTimestampNow;
			*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (action + 0x52), 0, 5, 0);
			((HE_ACTION_RECORD*) action)->action_state = 0;
			((void (*)(char*, int, int, char*)) he_AssignActionSlot)(
				alchemist->home_building.p,
				gm_ff_Objekt(*(int*) (alchemist->home_building.p + 0x5d), 2, 6, 0, 0x24b),
				alchemist->entity_index.u16,
				action
			);
			snd_WorkerComment();
			return;
		}
	}
	he_FreeHandlungsEinheit(action);
}

/* ADDRESS: GOLDDETL 0x0055b9e0 */
/* ADDRESS: GOLDDE 0x0056d3d0 */
void he_RunAhmUnlockRecipe(char* u)
{
	int k;
	char* h;
	char* o;
	int q;
	int t;

	k = gm_time_GetRealSeason(&gm_ClockTimestampNow);
	h = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
	if (h == 0 || ahm_CheckFlag(h) == 0) {
		((HE_ACTION_RECORD*) u)->action_state = -2;
	}
	if (((HE_ACTION_RECORD*) u)->action_state != -2 && ((HE_ACTION_RECORD*) u)->action_state != -1) {
		t = (unsigned short) gm_ClockTimestampNow.b;
		if (!(t >= gm_BuildingCloseHours[k]) && !(t < gm_BuildingOpenHours[k])) {
			if (((HE_ACTION_RECORD*) u)->action_state == 1) {
				q = gm_ff_Objekt(*(int*) (((ENTITY_SLOT*) h)->home_building.p + 0x5d), 2, 6, 0, 0x24b);
				o = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->owner);
				if (o != 0) {
					he_NotifyDomizil01(o, h, (void*) q, ((HE_ACTION_RECORD*) u)->f_b0);
				}
				ahm_UnlockSlotRecipe(h, ((HE_ACTION_RECORD*) u)->f_b0);
				he_AssignActionSlot(0, 0, ((ENTITY_SLOT*) h)->entity_index.u16, 0);
				he_FreeHandlungsEinheit(u);
				return;
			}
			if (ahm_HasActiveLabFeature(((ENTITY_SLOT*) h)->home_building.p, 0x24b) != 0) {
				*(GM_CLOCK_TIMESTAMP*) (u + 0xbc) = gm_ClockTimestampNow;
				gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0, 0xf, 0);
				return;
			}
			if (((HE_ACTION_RECORD*) u)->action_state != 0) {
				return;
			}
			((HE_ACTION_RECORD*) u)->f_b4.s32 -=
				gm_time_DeltaTime((GM_CLOCK_TIMESTAMP*) (u + 0xbc), &gm_ClockTimestampNow);
			*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0, 5, 0);
			*(GM_CLOCK_TIMESTAMP*) (u + 0xbc) = gm_ClockTimestampNow;
			if (((HE_ACTION_RECORD*) u)->f_b4.s32 <= 0) {
				((HE_ACTION_RECORD*) u)->action_state = 1;
			}
			return;
		}
		*(GM_CLOCK_TIMESTAMP*) (u + 0xbc) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 1, 0, 0);
		return;
	}
	he_FreeHandlungsEinheit(u);
}

/* ADDRESS: GOLDDETL 0x0055bc20 */
/* ADDRESS: GOLDDE 0x0056d610 */
void he_StartAhmRefineRecipe(char* u)
{
	ENTITY_SLOT* h;
	ALCHEMY_RECIPE_PROTOTYPE* p;

	h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
	if (h != 0) {
		p = ahm_FindRecipePrototypeByKey(((HE_ACTION_RECORD*) u)->f_b0);
		if (p != 0) {
			((HE_ACTION_RECORD*) u)->f_b4.f32 = ahm_CalcResearchStep((char*) h, p, (int*) (u + 0xbc));
			if (!(((HE_ACTION_RECORD*) u)->f_b4.f32 <= 0.0f)) {
				((HE_ACTION_RECORD*) u)->f_b8 = ((HE_ACTION_RECORD*) u)->f_bc;
				*(GM_CLOCK_TIMESTAMP*) (u + 0xc0) = gm_ClockTimestampNow;
				*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
				gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0, 5, 0);
				((HE_ACTION_RECORD*) u)->action_state = 0;
				he_AssignActionSlot(
					(struct BUILDING_RECORD*) h->home_building.p,
					(char*) gm_ff_Objekt(*(int*) (h->home_building.p + 0x5d), 2, 6, 0, 0x24b),
					h->entity_index.u16,
					(unsigned char*) u
				);
				snd_WorkerComment();
				return;
			}
		}
	}
	he_FreeHandlungsEinheit(u);
}

/* ADDRESS: GOLDDETL 0x0055bd40 */
/* ADDRESS: GOLDDE 0x0056d730 */
void he_RunAhmRefineRecipe(char* u)
{
	int k;
	char* h;
	char* o;
	char* s;
	int q;
	int t;

	k = gm_time_GetRealSeason(&gm_ClockTimestampNow);
	s = 0;
	h = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
	if (h == 0 || ahm_CheckFlag(h) == 0 || (s = ahm_FindRecipeSlot(h, ((HE_ACTION_RECORD*) u)->f_b0)) == 0) {
		((HE_ACTION_RECORD*) u)->action_state = -2;
	}
	if (((HE_ACTION_RECORD*) u)->action_state != -2) {
		t = (unsigned short) gm_ClockTimestampNow.b;
		if (!(t >= gm_BuildingCloseHours[k]) && !(t < gm_BuildingOpenHours[k])) {
			if (ahm_HasActiveLabFeature(((ENTITY_SLOT*) h)->home_building.p, 0x24b) != 0) {
				*(GM_CLOCK_TIMESTAMP*) (u + 0xc0) = gm_ClockTimestampNow;
				gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0, 0xf, 0);
				return;
			}
			if (((HE_ACTION_RECORD*) u)->action_state == 1) {
				q = gm_ff_Objekt(*(int*) (((ENTITY_SLOT*) h)->home_building.p + 0x5d), 2, 6, 0, 0x24b);
				o = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->owner);
				if (o != 0) {
					he_NotifyDomizil03(o, h, (void*) q, ((HE_ACTION_RECORD*) u)->f_b0);
				}
				ahm_RequestSetMatchingSlotValue(
					h,
					((HE_ACTION_RECORD*) u)->f_b0,
					((HE_ACTION_RECORD*) u)->f_b4.f32 + *(float*) (s + 4)
				);
				he_AssignActionSlot(0, 0, ((ENTITY_SLOT*) h)->entity_index.u16, 0);
				he_FreeHandlungsEinheit(u);
				return;
			}
			if (((HE_ACTION_RECORD*) u)->action_state != 0) {
				return;
			}
			((HE_ACTION_RECORD*) u)->f_b8 -= gm_time_DeltaTime((GM_CLOCK_TIMESTAMP*) (u + 0xc0), &gm_ClockTimestampNow);
			*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0, 5, 0);
			*(GM_CLOCK_TIMESTAMP*) (u + 0xc0) = gm_ClockTimestampNow;
			if (((HE_ACTION_RECORD*) u)->f_b8 <= 0) {
				((HE_ACTION_RECORD*) u)->action_state = 1;
			}
			return;
		}
		*(GM_CLOCK_TIMESTAMP*) (u + 0xc0) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 1, 0, 0);
		return;
	}
	he_FreeHandlungsEinheit(u);
}

/* ADDRESS: GOLDDETL 0x0055bfa0 */
/* ADDRESS: GOLDDE 0x0056d990 */
void he_StartAhmBoostEssence(char* u)
{
	ENTITY_SLOT* h;

	h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
	if (h != 0) {
		((HE_ACTION_RECORD*) u)->f_b4.f32 =
			ahm_ConsumeEssenceCapacity((char*) h, ((HE_ACTION_RECORD*) u)->f_b0, (int*) (u + 0xbc));
		if (!(((HE_ACTION_RECORD*) u)->f_b4.f32 <= 0.0f)) {
			((HE_ACTION_RECORD*) u)->f_b8 = ((HE_ACTION_RECORD*) u)->f_bc;
			*(GM_CLOCK_TIMESTAMP*) (u + 0xc0) = gm_ClockTimestampNow;
			*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0, 5, 0);
			((HE_ACTION_RECORD*) u)->action_state = 0;
			he_AssignActionSlot(
				(struct BUILDING_RECORD*) h->home_building.p,
				(char*) gm_ff_Objekt(*(int*) (h->home_building.p + 0x5d), 2, 6, 0, 0x24b),
				h->entity_index.u16,
				(unsigned char*) u
			);
			snd_WorkerComment();
			return;
		}
	}
	he_FreeHandlungsEinheit(u);
}

/* ADDRESS: GOLDDETL 0x0055c0b0 */
/* ADDRESS: GOLDDE 0x0056daa0 */
void he_RunAhmBoostEssence(char* u)
{
	int k;
	char* h;
	char* o;
	int q;
	int t;
	float f;

	k = gm_time_GetRealSeason(&gm_ClockTimestampNow);
	f = 0.0f;
	h = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
	if (h == 0 || ahm_CheckFlag(h) == 0 || (f = ahm_GetEssenceValue(h, ((HE_ACTION_RECORD*) u)->f_b0)) <= 0.0f) {
		((HE_ACTION_RECORD*) u)->action_state = -2;
	}
	if (((HE_ACTION_RECORD*) u)->action_state != -2 && ((HE_ACTION_RECORD*) u)->action_state != -1) {
		t = (unsigned short) gm_ClockTimestampNow.b;
		if (!(t >= gm_BuildingCloseHours[k]) && !(t < gm_BuildingOpenHours[k])) {
			if (((HE_ACTION_RECORD*) u)->action_state == 1) {
				q = gm_ff_Objekt(*(int*) (((ENTITY_SLOT*) h)->home_building.p + 0x5d), 2, 6, 0, 0x24b);
				o = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->owner);
				if (o != 0) {
					he_NotifyAlchemistEssence(o, h, q, ((HE_ACTION_RECORD*) u)->f_b0);
				}
				ahm_RequestApplyColorComponent(h, ((HE_ACTION_RECORD*) u)->f_b0, f + ((HE_ACTION_RECORD*) u)->f_b4.f32);
				he_AssignActionSlot(0, 0, ((ENTITY_SLOT*) h)->entity_index.u16, 0);
				he_FreeHandlungsEinheit(u);
				return;
			}
			if (ahm_HasActiveLabFeature(((ENTITY_SLOT*) h)->home_building.p, 0x24b) != 0) {
				*(GM_CLOCK_TIMESTAMP*) (u + 0xc0) = gm_ClockTimestampNow;
				gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0, 0xf, 0);
				return;
			}
			if (((HE_ACTION_RECORD*) u)->action_state != 0) {
				return;
			}
			((HE_ACTION_RECORD*) u)->f_b8 -= gm_time_DeltaTime((GM_CLOCK_TIMESTAMP*) (u + 0xc0), &gm_ClockTimestampNow);
			*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0, 5, 0);
			*(GM_CLOCK_TIMESTAMP*) (u + 0xc0) = gm_ClockTimestampNow;
			if (((HE_ACTION_RECORD*) u)->f_b8 <= 0) {
				((HE_ACTION_RECORD*) u)->action_state = 1;
			}
			return;
		}
		*(GM_CLOCK_TIMESTAMP*) (u + 0xc0) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 1, 0, 0);
		return;
	}
	he_FreeHandlungsEinheit(u);
}

/* ADDRESS: GOLDDETL 0x0055c330 */
/* ADDRESS: GOLDDE 0x0056dd20 */
void he_StartAhmAction0x98(char* o)
{
	GM_CLOCK_TIMESTAMP* p;

	if (o[0x78] & 4) {
		return;
	}
	p = (GM_CLOCK_TIMESTAMP*) (o + 0x52);
	*p = gm_ClockTimestampNow;
	if (((HE_ACTION_RECORD*) o)->due_hour.u16 > 0x13) {
		((GM_CLOCK_TIMESTAMP*) (o + 0x52))->a++;
		((HE_ACTION_RECORD*) o)->due_hour.s16 = 0xd;
	}
	else if (((HE_ACTION_RECORD*) o)->due_hour.u16 < 9) {
		((HE_ACTION_RECORD*) o)->due_hour.s16 = gm_RandomMod(8) + 9;
	}
	((HE_ACTION_RECORD*) o)->f_ac.s32 = 0;
	((HE_ACTION_RECORD*) o)->f_b0 = -1;
	((HE_ACTION_RECORD*) o)->f_b4.s32 = -1;
	((HE_ACTION_RECORD*) o)->pending_command_id = cm_SendSetHE(0, o);
}

/* ADDRESS: GOLDDETL 0x0055c3d0 */
/* ADDRESS: GOLDDE 0x0056ddc0 */
int ahm_HasActiveLabFeature(char* e, unsigned short t)
{
	OBJECT_INSTANCE* r;

	if (t == 0x24b || t == 0x256 || t == 0x266) {
		r = (OBJECT_INSTANCE*) gm_ff_Objekt(((BUILDING_RECORD*) e)->object_list_head.s32, 2, 6, 0, t);
		if (r != 0 && r->f_1c.s32 > 0) {
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0055c420 */
/* ADDRESS: GOLDDE 0x0056de10 */
void he_RunAhmAction0x98(char* e)
{
	int a;
	int b;
	int k;
	char* o;
	char* sp;
	int s;
	float v;

	k = (gm_time_GetRealSeason(&gm_ClockTimestampNow) + 1) % 4;
	o = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->owner);
	if (((HE_ACTION_RECORD*) e)->action_state == -1 || ((HE_ACTION_RECORD*) e)->action_state == -2) {
		he_FreeHandlungsEinheit(e);
		return;
	}
	if ((e[0x78] & 4) != 0) {
		return;
	}
	if (o == 0 || ahm_CheckFlag(o) == 0 || ((HE_ACTION_RECORD*) e)->action_state == -2 ||
		((HE_ACTION_RECORD*) e)->action_state == -1) {
		cm_SendSetHE(-1, e);
		return;
	}
	sp = *(char**) (((ENTITY_SLOT*) o)->home_building.p + 0x65);
	*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
	((GM_CLOCK_TIMESTAMP*) (e + 0x52))->a++;
	((HE_ACTION_RECORD*) e)->due_hour.s16 =
		gm_RandomMod((gm_BuildingCloseHours[k] - gm_BuildingOpenHours[k])) + (int) gm_BuildingOpenHours[k];
	((HE_ACTION_RECORD*) e)->due_minute = gm_RandomMod(4) * 15;
	if (((HE_ACTION_RECORD*) e)->f_ac.s32 != 0) {
		ahm_SendSetFloatValue(o, (gm_RandomFloat01() + 1.0f) * 0.25f);
		((HE_ACTION_RECORD*) e)->f_ac.s32 = 0;
		cm_SendSetHE(0, e);
		return;
	}
	s = he_GetActionProgress(((ENTITY_SLOT*) o)->home_building.p, &b, (float*) &a, 1);
	if ((gm_RandomFloat01() + 1.0f) * 0.25f > *(float*) (sp + 4)) {
		he_TriggerAhmLabEvent((int) o, e, ((ENTITY_SLOT*) o)->home_building.p, s);
		cm_SendSetHE(0, e);
		return;
	}
	switch (s) {
	case 1:
		v = -((gm_RandomFloat01() + 1.0f) * 0.1f);
		break;
	case 2:
		v = -(gm_RandomFloat01() * 0.15f + 0.1f);
		break;
	case 3:
	case 4:
		v = -(gm_RandomFloat01() * 0.2f + 0.1f);
		break;
	default:
		v = gm_RandomFloat01() * 0.15f + 0.05f;
		break;
	}
	ahm_SendSetFloatValue(o, v);
	cm_SendSetHE(0, e);
}

/* ADDRESS: GOLDTL 0x00576750 */
/* ADDRESS: GOLDDETL 0x0055c680 */
/* ADDRESS: GOLDDE 0x0056e070 */
void he_TriggerAhmLabEvent(int city, char* owner, char* object, int mode)
{
	int flags[5];
	void* found[3];
	int selected;
	int vertices;
	char* record;
	int value;
	int index;
	int i;
	char byte;

	selected = 0;
	record = (char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[((BUILDING_RECORD*) object)->type.u8];
	if (((char) (((BUILDING_PROTOTYPE*) record)->category)) != 0x1e) {
		return;
	}
	memset(flags, 0, sizeof flags);
	flags[3] = 1;
	if (((BUILDING_RECORD*) object)->condition_percent.s8 > 0xa) {
		flags[2] = 1;
	}
	vertices = ((BUILDING_RECORD*) object)->f_65.s32;
	if (mode != 2) {
		for (i = 0; i < 6; i++) {
			if (*(int*) (vertices + 0xc + i * 8) != 0 && *(float*) (vertices + 0x10 + i * 8) > 0.2f) {
				flags[4] = 1;
				break;
			}
		}
	}
	found[0] = (void*) gm_ff_Objekt(((BUILDING_RECORD*) object)->object_list_head.s32, 2, 6, 0, 0x24b);
	if (found[0] != 0 && *(int*) ((char*) found[0] + 0x1c) == 0) {
		flags[1] = 1;
	}
	found[1] = (void*) gm_ff_Objekt(((BUILDING_RECORD*) object)->object_list_head.s32, 2, 6, 0, 0x256);
	if (found[1] != 0 && *(int*) ((char*) found[1] + 0x1c) == 0) {
		flags[1] = 1;
	}
	found[2] = (void*) gm_ff_Objekt(((BUILDING_RECORD*) object)->object_list_head.s32, 2, 6, 0, 0x266);
	if (found[2] != 0 && *(int*) ((char*) found[2] + 0x1c) == 0) {
		flags[1] = 1;
	}
	value = (gm_RandomMod(4) & 0xffff) + 1;
	for (i = 5; i != 0; i--) {
		if (value != 0 && flags[value] != 0) {
			selected = value;
			break;
		}
		value = (value + 1) % 5;
	}
	switch (selected) {
	case 1:
		index = gm_RandomMod(3) & 0xffff;
		for (i = 3; i != 0; i--) {
			if (found[index] != 0 && *(int*) ((char*) found[index] + 0x1c) == 0) {
				int one;
				int amount;

				one = 1;
				amount = (gm_RandomMod(4) & 0xffff) + 3;
				cm_BeginPacketFieldDelta(found[index], *(int*) ((char*) found[index] + 2));
				cm_AppendPacketFieldDelta(4, 1, 0x1c, &one);
				cm_AppendPacketFieldDelta(4, 1, 0x20, &amount);
				cm_RequestChangeAttribute();
				he_NotifyAlchemistDiscovery(
					(char*) (((BUILDING_RECORD*) object)->slot_index.u16 * 0x21c +
							 (int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable))),
					(void*) city,
					object,
					found[index]
				);
				break;
			}
			index = (index + 1) % 3;
		}
		break;
	case 2:
		if (((char) (((BUILDING_PROTOTYPE*) record)->level)) == 3) {
			byte = (0xfc - gm_RandomMod(3));
		}
		else if (((char) (((BUILDING_PROTOTYPE*) record)->level)) == 2) {
			byte = (0xfa - gm_RandomMod(3));
		}
		else {
			byte = (0xf8 - gm_RandomMod(3));
		}
		cm_BeginPacketFieldDelta(object, ((BUILDING_RECORD*) object)->entity_id.s32);
		cm_AppendPacketFieldValue(1, 1, 0x5c, &byte);
		cm_RequestChangeAttribute();
		he_NotifyDomizilAccident(
			(char*) (((BUILDING_RECORD*) object)->slot_index.u16 * 0x21c +
					 (int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable))),
			city,
			object
		);
		break;
	case 3:
		gm_IncreaseEntityStat(city, gm_RandomMod(3) + 1);
		he_NotifyDomizilEvent(
			(char*) (((BUILDING_RECORD*) object)->slot_index.u16 * 0x21c +
					 (int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable))),
			city,
			object
		);
		break;
	case 4:
		index = gm_RandomMod(6) & 0xffff;
		for (i = 6; i != 0; i--) {
			if (*(int*) (vertices + 0xc + index * 8) != 0 && *(float*) (vertices + 0x10 + index * 8) > 0.2f) {
				float f;

				f = *(float*) (vertices + 0x10 + index * 8) - (gm_RandomFloat01() * 0.1f + 0.05f);
				ahm_RequestSetMatchingSlotValue((char*) city, *(int*) (vertices + 0xc + index * 8), f);
				he_NotifyDomizilSkillGain(
					(char*) (((BUILDING_RECORD*) object)->slot_index.u16 * 0x21c +
							 (int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable))),
					city,
					object,
					*(int*) (vertices + 0xc + index * 8)
				);
				break;
			}
			index = (index + 1) % 6;
		}
		break;
	default:
		return;
	}
	((HE_ACTION_RECORD*) owner)->f_ac.s32 = selected;
}
