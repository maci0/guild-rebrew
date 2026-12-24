/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_data.h"

#include "Develop/DieGildeAddOn/game/object_instance.h"
/* clang-format on */
int gm_GetSeason(int*);
void sim_SetSyncParams(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDTL 0x00566fa0 */
/* Timed action 0x3a (HE_SIM_PERSONAL) START: start = now, due = today 06:15:00. */
/* ADDRESS: GOLDDETL 0x0054cfe0 */
/* ADDRESS: GOLDDE 0x0055e9d0 */
/* ADDRESS: GOLD 0x0055ecc0 */
void he_StartSimPersonal(char* h)
{
	*(int*) (h + 0xb0) = 3;
	*(int*) (h + 0xac) = 0;
	gm_GetSeason((int*) &gm_GameTime);
	*(pos14_7f4c00*) (h + 0x52) = gm_GameTime;
	*(pos14_7f4c00*) (h + 0x44) = gm_GameTime;
	sim_SetSyncParams((pos14_7f4c00*) (h + 0x52), 6, 0xf, 0);
}

int gm_CheckEntityType(char*);
char* gm_FindBuildingPrimarySlot(char*);
char* gm_QueryEntities(int, int, int, int);

/* ADDRESS: GOLDDETL 0x0054d070 */
/* ADDRESS: GOLDDE 0x0055ea60 */
int he_GetEntityReturnTarget(char* h, int* out1, int* out2)
{
	int id;
	char* q;
	unsigned char k;

	id = -1;
	if (h == 0 || h[2] == 0xd || h[2] == 0xe || *(char**) (h + 0x16c) == 0 || *(char**) (h + 0x184) == 0) {
		return 0;
	}
	k = h[0x180];
	if (k == 0x3f || k == 0x40 || k == 0x48 || k == 0x3c || k == 0x49 || k == 0x44 || k == 0x62 || k == 0x61 ||
		k == 0x65 || k == 0x64 || k == 0x14 || k == 0x75 || k == 0x1a || k == 0x18 || k == 0xa1) {
		return 0;
	}
	if (h[0x1b1] != 0) {
		return 0;
	}
	if (gm_CheckEntityType(*(char**) (h + 0x16c)) == 0) {
		if (*(int*) (*(char**) (h + 0x184) + 0x2c) == *(int*) (*(char**) (h + 0x16c) + 1) ||
			(q = gm_FindBuildingPrimarySlot(*(char**) (h + 0x16c))) == 0) {
			return 0;
		}
	}
	else {
		if (h[0x180] == 3 || h[0x180] == 8 || h[0x180] == 9) {
			q = gm_QueryEntities(*(int*) (*(char**) (h + 0x16c) + 0x5d), 1, 0, 0x37);
		}
		else {
			q = gm_QueryEntities(*(int*) (*(char**) (h + 0x16c) + 0x5d), 1, 0, 0xfd);
		}
		if (q == 0) {
			goto out;
		}
		if (((OBJECT_INSTANCE*) q)->entity_id.s32 == *(int*) (*(char**) (h + 0x184) + 0x30)) {
			return 0;
		}
		if (((OBJECT_INSTANCE*) q)->type.s16 == 0xfd) {
			goto out;
		}
	}
	id = ((OBJECT_INSTANCE*) q)->entity_id.s32;
out:
	*out1 = *(int*) (*(char**) (h + 0x16c) + 1);
	*out2 = id;
	return 1;
}

#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"

#include <math.h>
extern unsigned char g_entity_base[];
extern char gm_EntitySlotTable[];
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern float gm_BuildingOpenHours[];
extern float gm_BuildingCloseHours[];
static const float flt_7000_0 = 7000.0f;
extern char* lpGebaeudePROT;
extern char str_empty[];
extern unsigned char gm_ClientModeFlags;

void he_FreeAction(void*);
void gm_AddTime(void*, int, int, int);
BUILDING_RECORD* gm_SearchTable67(int);
void d3_TransformPoint(char*, char*, float*);
int gm_AccumulateTyped2(char*);
int ch_CountCharacters(int, int);
void ch_StartMovement(int, int, int, int, int, char*);
void cm_RequestChangeBits(int, int, int, int, int);
int gm_RandomMod(int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
int he_PickNearestWirtshaus(char*, int, char**, int*, int*);

/* One 0x21c-byte entity slot, as far as this function reads it. */
typedef struct DAILY_ENTITY {
	unsigned char pad_0[2];
	unsigned char kind; /* +0x002 */
	unsigned char pad_3[1];
	int id; /* +0x004 */
	unsigned char pad_8[0x15c];
	unsigned char occupation; /* +0x164 */
	unsigned char f_165;      /* +0x165 */
	unsigned char pad_166[6];
	BUILDING_RECORD* building; /* +0x16c */
	int home;                  /* +0x170 */
	unsigned char pad_174[0x10];
	int* instance; /* +0x184 */
	unsigned char pad_188[0x40];
	unsigned int flags; /* +0x1c8 */
	unsigned char pad_1cc[0x50];
} DAILY_ENTITY;

#define DAILY_ENT ((DAILY_ENTITY*) gm_EntitySlotTable)
#define DAILY_DEF(b) (lpGebaeudePROT + (b)->type.u8 * 0x24d)

/* ADDRESS: GOLDTL 0x00567590 */
/* ADDRESS: GOLDDETL 0x0054d5d0 */
/* ADDRESS: GOLDDE 0x0055efc0 */
/* ADDRESS: GOLD 0x0055f2b0 */
void he_RunDailyRoutine(char* action)
{
	BUILDING_RECORD* q;
	BUILDING_RECORD* other;
	int hour;
	int home_building_or_move_count;
	int idx;
	int count;
	char* def;
	float dist;
	float dx;
	float dy;
	float dz;
	char* list[0x20];
	float home_world_position[4];
	float current_building_world_position[4];

	home_building_or_move_count = 0;
	hour = gm_GetSeason((int*) &gm_GameTime);
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		for (idx = 0; idx < 768; idx++) {
			int out1;
			int out2;

			if (home_building_or_move_count >= 1) {
				break;
			}
			if ((DAILY_ENT[idx].f_165 != 0 || DAILY_ENT[idx].occupation != 0) && DAILY_ENT[idx].building != 0 &&
				DAILY_ENT[idx].instance != 0 && (DAILY_ENT[idx].flags & 0x1000) == 0) {
				if (he_GetEntityReturnTarget((char*) &DAILY_ENT[idx], &out1, &out2) == 0) {
					continue;
				}
				if (out1 != DAILY_ENT[idx].instance[11]) {
					if (gm_CheckEntityType((char*) DAILY_ENT[idx].building) == 0 &&
						DAILY_ENT[idx].building->scene_object.s32 != 0) {
						if (DAILY_ENT[DAILY_ENT[idx].building->slot_index.u16].kind != 6 &&
							DAILY_ENT[DAILY_ENT[idx].building->slot_index.u16].kind != 7 &&
							ch_CountCharacters(0, 0) < 0x20) {
							other = gm_SearchTable67(DAILY_ENT[idx].instance[11]);
							if (other != 0 && other->scene_object.s32 != 0) {
								d3_TransformPoint(
									DAILY_ENT[idx].building->scene_object.p,
									DAILY_ENT[idx].building->scene_object.p + 0x4c,
									home_world_position
								);
								d3_TransformPoint(
									other->scene_object.p,
									other->scene_object.p + 0x4c,
									current_building_world_position
								);
								dx = home_world_position[0] - current_building_world_position[0];
								dy = home_world_position[1] - current_building_world_position[1];
								dz = home_world_position[2] - current_building_world_position[2];
								dist = sqrt(dz * dz + dy * dy + dx * dx);
								if (!(dist < flt_7000_0)) {
									goto store0;
								}
							}
							if ((float) (gm_GameTimeHour & 0xffff) < gm_BuildingOpenHours[hour] - 1.0f) {
								cm_RequestCancelEntityEvent(DAILY_ENT[idx].id);
								ch_StartMovement(DAILY_ENT[idx].id, out1, out2, 0, 0, "Go to work");
								DAILY_ENT[idx].flags |= 0x1000;
								home_building_or_move_count += 1;
							}
						}
					}
					else {
						cm_RequestCancelEntityEvent(DAILY_ENT[idx].id);
						cm_RequestChrMoveToUniverse(DAILY_ENT[idx].id, out1, out2, "dummy_EINGANG");
						cm_RequestChrWalkToDummy(DAILY_ENT[idx].id, out1, out2, str_empty);
						DAILY_ENT[idx].flags |= 0x1000;
					}
				store0:
					((HE_ACTION_RECORD*) action)->f_ac.s32 = idx;
				}
			}
		}
		if (home_building_or_move_count != 0) {
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
			gm_AddTime(action + 0x52, 0, 5, 0);
		}
		if ((float) (gm_GameTimeHour & 0xffff) >= gm_BuildingOpenHours[hour]) {
			for (idx = 0; idx < 768; idx++) {
				int out1;
				int out2;

				if ((DAILY_ENT[idx].f_165 != 0 || DAILY_ENT[idx].occupation != 0) && DAILY_ENT[idx].building != 0 &&
					DAILY_ENT[idx].instance != 0 && (DAILY_ENT[idx].flags & 0x1000) == 0 &&
					he_GetEntityReturnTarget((char*) &DAILY_ENT[idx], &out1, &out2) != 0) {
					if (out1 != DAILY_ENT[idx].instance[11]) {
						cm_RequestCancelEntityEvent(DAILY_ENT[idx].id);
						cm_RequestChrMoveToUniverse(DAILY_ENT[idx].id, out1, out2, "dummy_EINGANG");
						cm_RequestChrWalkToDummy(DAILY_ENT[idx].id, out1, out2, str_empty);
						DAILY_ENT[idx].flags |= 0x1000;
					}
				}
			}
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
			sim_SetSyncParams((pos14_7f4c00*) (action + 0x52), gm_BuildingCloseHours[hour], 0, 0);
			((HE_ACTION_RECORD*) action)->action_state = 1;
			((HE_ACTION_RECORD*) action)->f_ac.s32 = 0;
		}
		return;
	case 1:
		if ((gm_ClientModeFlags & 0x80) != 0) {
			he_FreeAction(action);
			return;
		}
		if (*(int*) &gm_GameTime != ((HE_ACTION_RECORD*) action)->f_44) {
			he_FreeAction(action);
			return;
		}
		q = gm_StartFilteredEntitySearch(1, 5, 0x16);
		count = 0;
		if (q != 0) {
			do {
				if (count >= 0x20) {
					break;
				}
				if (q->slot_index.u16 != 0xffff && q->scene_object.s32 != 0) {
					list[count] = (char*) q;
					count += 1;
				}
				q = gm_FindNextFilteredEntity();
			} while (q != 0);
		}
		for (idx = 0; idx < 768; idx++) {
			int out1;
			int out2;

			if ((DAILY_ENT[idx].f_165 != 0 || DAILY_ENT[idx].occupation != 0) && DAILY_ENT[idx].building != 0 &&
				DAILY_ENT[idx].instance != 0 && (def = DAILY_DEF(DAILY_ENT[idx].building), *def != 4) &&
				*def != 0x10 && *def != 0x13 &&
				he_GetEntityHomeTarget((char*) &DAILY_ENT[idx], &out1, &out2, 0) != 0 &&
				(out1 != DAILY_ENT[idx].instance[11] || out2 != DAILY_ENT[idx].instance[12])) {
				if ((DAILY_ENT[idx].flags & 0x800) == 0) {
					if (DAILY_ENT[DAILY_ENT[idx].building->slot_index.u16].kind == 6 ||
						DAILY_ENT[DAILY_ENT[idx].building->slot_index.u16].kind == 7) {
						cm_RequestCancelEntityEvent(DAILY_ENT[idx].id);
						if (count != 0 && gm_AccumulateTyped2((char*) &DAILY_ENT[idx]) > 0xc80 &&
							(short) gm_RandomMod(2) != 0) {
							if (he_PickNearestWirtshaus((char*) &DAILY_ENT[idx], count, list, &out1, &out2) != 0) {
								ch_StartMovement(DAILY_ENT[idx].id, out1, out2, 0, 0, "Go to wirtshaus");
							}
						}
						else {
							if (out2 == -1) {
								ch_StartMovement(DAILY_ENT[idx].id, out1, out2, 0, 1, "Go home");
							}
							else if (home_building_or_move_count < 0x40) {
								ch_StartMovement(DAILY_ENT[idx].id, out1, out2, 0, 0, "Go home");
							}
						}
						DAILY_ENT[idx].flags |= 0x800;
						cm_RequestChangeBits(DAILY_ENT[idx].id, 0x1c8, 4, 0x800, 0x1000);
						((HE_ACTION_RECORD*) action)->f_ac.s32 = idx;
						home_building_or_move_count += 1;
					}
				}
			}
		}
		for (idx = 0; idx < 768; idx++) {
			int out1;
			int out2;

			if (home_building_or_move_count >= 1) {
				break;
			}
			if ((DAILY_ENT[idx].f_165 != 0 || DAILY_ENT[idx].occupation != 0) && DAILY_ENT[idx].building != 0 &&
				DAILY_ENT[idx].instance != 0 && (def = DAILY_DEF(DAILY_ENT[idx].building), *def != 4) &&
				*def != 0x10 && *def != 0x13 &&
				he_GetEntityHomeTarget((char*) &DAILY_ENT[idx], &out1, &out2, 0) != 0 &&
				(out1 != DAILY_ENT[idx].instance[11] || out2 != DAILY_ENT[idx].instance[12]) &&
				(DAILY_ENT[idx].flags & 0x800) == 0) {
				cm_RequestCancelEntityEvent(DAILY_ENT[idx].id);
				if (count != 0 && gm_AccumulateTyped2((char*) &DAILY_ENT[idx]) > 0xc80 &&
					(short) gm_RandomMod(2) != 0) {
					if (he_PickNearestWirtshaus((char*) &DAILY_ENT[idx], count, list, &out1, &out2) != 0) {
						ch_StartMovement(DAILY_ENT[idx].id, out1, out2, 0, 0, "Go to wirtshaus");
					}
				}
				else {
					if (out2 == -1) {
						ch_StartMovement(DAILY_ENT[idx].id, out1, out2, 0, 1, "Go home");
					}
					else {
						ch_StartMovement(DAILY_ENT[idx].id, out1, out2, 0, 0, "Go home");
					}
				}
				DAILY_ENT[idx].flags |= 0x800;
				cm_RequestChangeBits(DAILY_ENT[idx].id, 0x1c8, 4, 0x800, 0x1000);
				home_building_or_move_count += 1;
				((HE_ACTION_RECORD*) action)->f_ac.s32 = idx;
			}
		}
		if (home_building_or_move_count != 0) {
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
			gm_AddTime(action + 0x52, 0, 5, 0);
		}
		if ((float) (gm_GameTimeHour & 0xffff) > gm_BuildingCloseHours[hour] + 2.0f) {
			for (idx = 0; idx < 768; idx++) {
				int out1;
				int out2;

				if ((DAILY_ENT[idx].f_165 != 0 || DAILY_ENT[idx].occupation != 0) && DAILY_ENT[idx].building != 0 &&
					DAILY_ENT[idx].home != 0 && DAILY_ENT[idx].instance != 0 &&
					(def = DAILY_DEF(DAILY_ENT[idx].building), *def != 4) && *def != 0x10 && *def != 0x13 &&
					he_GetEntityHomeTarget((char*) &DAILY_ENT[idx], &out1, &out2, 0) != 0 &&
					(out1 != DAILY_ENT[idx].instance[11] || out2 != DAILY_ENT[idx].instance[12])) {
					if ((DAILY_ENT[idx].flags & 0x800) == 0) {
						cm_RequestCancelEntityEvent(DAILY_ENT[idx].id);
						if (count != 0 && gm_AccumulateTyped2((char*) &DAILY_ENT[idx]) > 0xc80 &&
							(short) gm_RandomMod(2) != 0) {
							if (he_PickNearestWirtshaus((char*) &DAILY_ENT[idx], count, list, &out1, &out2) != 0) {
								cm_RequestChrMoveToUniverse(DAILY_ENT[idx].id, out1, out2, "dummy_EINGANG");
								cm_RequestChrWalkToDummy(DAILY_ENT[idx].id, out1, out2, str_empty);
							}
						}
						else {
							if (out2 != -1) {
								cm_RequestChrMoveToUniverse(DAILY_ENT[idx].id, out1, out2, "dummy_EINGANG");
								cm_RequestChrWalkToDummy(DAILY_ENT[idx].id, out1, out2, str_empty);
							}
							else {
								cm_RequestChrMoveToUniverse(DAILY_ENT[idx].id, out1, -1, "dummy_TUER");
							}
						}
						DAILY_ENT[idx].flags |= 0x800;
						cm_RequestChangeBits(DAILY_ENT[idx].id, 0x1c8, 4, 0x800, 0x1000);
					}
				}
			}
			he_FreeAction(action);
		}
		return;
	case -2:
	case -1:
		he_FreeAction(action);
		return;
	default:
		return;
	}
}
