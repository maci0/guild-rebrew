#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"

#include <math.h>
extern unsigned char g_entity_base[];
extern char gm_EntitySlotTable[];
extern pos14_7f4c00 gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern float gm_BuildingOpenHours[];
extern float gm_BuildingCloseHours[];
extern float flt_7000_0;
extern char* lpGebaeudePROT;
extern char str_empty[];
extern unsigned char gm_ClientModeFlags;

int gm_GetSeason(int*);
void he_FreeAction(void*);
void gm_AddTime(void*, int, int, int);
void sim_SetSyncParams(int*, int, int, int);
int he_GetEntityReturnTarget(char*, int*, int*);
int gm_CheckEntityType(char*);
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

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x54d5d0: addresses read from its body (D18) */
#define ADDR_85A20C ((int) g_entity_base + 0x16c)
#elif defined(REBREW_GOLD)
#define ADDR_85A20C ((int) g_entity_base + 0x16c)
#else
#define ADDR_85A20C ((int) g_entity_base + 0x16c)
#endif
#if defined(REBREW_GOLDDETL)
#define DAILY_7F4E0C ((int) gm_EntitySlotTable + 0x16c)
#define DAILY_7F4E04 ((int) gm_EntitySlotTable + 0x164)
#define DAILY_7F4E24 ((int) gm_EntitySlotTable + 0x184)
#define DAILY_85A204 ((int) g_entity_base + 0x164)
#define DAILY_85A224 ((int) g_entity_base + 0x184)
#define DAILY_7F4CA2 ((int) gm_EntitySlotTable + 0x2)
#elif defined(REBREW_GOLD)
#define DAILY_7F4E0C ((int) gm_EntitySlotTable + 0x16c)
#define DAILY_7F4E04 ((int) gm_EntitySlotTable + 0x164)
#define DAILY_7F4E24 ((int) gm_EntitySlotTable + 0x184)
#define DAILY_85A204 ((int) g_entity_base + 0x164)
#define DAILY_85A224 ((int) g_entity_base + 0x184)
#define DAILY_7F4CA2 ((int) gm_EntitySlotTable + 0x2)
#else
#define DAILY_7F4E0C ((int) gm_EntitySlotTable + 0x16c)
#define DAILY_7F4E04 ((int) gm_EntitySlotTable + 0x164)
#define DAILY_7F4E24 ((int) gm_EntitySlotTable + 0x184)
#define DAILY_85A204 ((int) g_entity_base + 0x164)
#define DAILY_85A224 ((int) g_entity_base + 0x184)
#define DAILY_7F4CA2 ((int) gm_EntitySlotTable + 0x2)
#endif

/* ADDRESS: GOLDTL 0x00567590 */
/* ADDRESS: GOLDDETL 0x0054d5d0 */
/* ADDRESS: GOLDDE 0x0055efc0 */
void he_RunDailyRoutine(char* action)
{
	char* p;
	BUILDING_RECORD* q;
	BUILDING_RECORD* other;
	int hour;
	int found;
	int home_building_or_move_count;
	int out1;
	int out2;
	int idx;
	int count;
	unsigned char kind;
	unsigned char c2;
	float dist;
	char* list[0x20];
	float home_world_position[4];
	float current_building_world_position[4];

	hour = gm_GetSeason((int*) &gm_GameTime);
	home_building_or_move_count = 0;
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		for (idx = 0, p = (char*) (DAILY_7F4E0C - 0x18); (int) p < ADDR_85A20C - 0x18; p += 0x21c, idx += 1) {
			if (1 <= home_building_or_move_count) {
				break;
			}
			if ((p[0x11] != 0 || p[0x10] != 0) && *(int*) (p + 0x18) != 0 && *(int*) (p + 0x30) != 0 &&
				(*(unsigned int*) (p + 0x74) & 0x1000) == 0 && he_GetEntityReturnTarget(p - 0x154, &out1, &out2) != 0) {
				if (out1 != *(int*) (*(int*) (p + 0x30) + 0x2c)) {
					if (gm_CheckEntityType(*(char**) (p + 0x18)) != 0 || *(int*) (*(int*) (p + 0x18) + 0x61) == 0) {
						cm_RequestCancelEntityEvent(*(int*) (p - 0x150));
						cm_RequestChrMoveToUniverse(*(int*) (p - 0x150), out1, out2, "dummy_EINGANG");
						cm_RequestChrWalkToDummy(*(int*) (p - 0x150), out1, out2, str_empty);
						*(unsigned int*) (p + 0x74) |= 0x1000;
					}
					else {
						kind =
							*(unsigned char*) (DAILY_7F4CA2 + *(unsigned short*) (*(int*) (p + 0x18) + 0x27) * 0x21c);
						if (kind != 6 && kind != 7 && ch_CountCharacters(0, 0) < 0x20) {
							other = gm_SearchTable67(*(int*) (*(int*) (p + 0x30) + 0x2c));
							if (other != 0 && other->scene_object.s32 != 0) {
								d3_TransformPoint(
									*(char**) (*(int*) (p + 0x18) + 0x61),
									*(char**) (*(int*) (p + 0x18) + 0x61) + 0x4c,
									home_world_position
								);
								d3_TransformPoint(
									other->scene_object.p,
									other->scene_object.p + 0x4c,
									current_building_world_position
								);
								dist = sqrt(
									(home_world_position[2] - current_building_world_position[2]) *
										(home_world_position[2] - current_building_world_position[2]) +
									(home_world_position[1] - current_building_world_position[1]) *
										(home_world_position[1] - current_building_world_position[1]) +
									(home_world_position[0] - current_building_world_position[0]) *
										(home_world_position[0] - current_building_world_position[0])
								);
								if (!(dist < flt_7000_0)) {
									goto store0;
								}
							}
							if ((float) (gm_GameTimeHour & 0xffff) < gm_BuildingOpenHours[hour] - 1.0f) {
								cm_RequestCancelEntityEvent(*(int*) (p - 0x150));
								ch_StartMovement(*(int*) (p - 0x150), out1, out2, 0, 0, "Go to work");
								*(unsigned int*) (p + 0x74) |= 0x1000;
								home_building_or_move_count += 1;
							}
						}
					}
				store0:
					((HE_ACTION_RECORD*) action)->f_ac.s32 = idx;
				}
			}
		}
		if (home_building_or_move_count != 0) {
			*(int*) (action + 0x52) = *(int*) &gm_GameTime;
			*(int*) (action + 0x56) = gm_GameTimeHour;
			*(int*) (action + 0x5a) = gm_GameTimeSliceDword;
			*(unsigned short*) (action + 0x5e) = gm_GameTimeTailWord;
			gm_AddTime(action + 0x52, 0, 5, 0);
		}
		if ((float) (gm_GameTimeHour & 0xffff) >= gm_BuildingOpenHours[hour]) {
			p = (char*) (DAILY_7F4E04 - 8);
			while ((int) p < DAILY_85A204 - 8) {
				if ((p[9] != 0 || p[8] != 0) && *(int*) (p + 0x10) != 0 && *(int*) (p + 0x28) != 0 &&
					(*(unsigned int*) (p + 0x6c) & 0x1000) == 0 &&
					he_GetEntityReturnTarget(p - 0x15c, &out2, &out1) != 0) {
					if (out2 != *(int*) (*(int*) (p + 0x28) + 0x2c)) {
						cm_RequestCancelEntityEvent(*(int*) (p - 0x158));
						cm_RequestChrMoveToUniverse(*(int*) (p - 0x158), out2, out1, "dummy_EINGANG");
						cm_RequestChrWalkToDummy(*(int*) (p - 0x158), out2, out1, str_empty);
						*(unsigned int*) (p + 0x6c) |= 0x1000;
					}
				}
				p += 0x21c;
			}
			*(int*) (action + 0x52) = *(int*) &gm_GameTime;
			*(int*) (action + 0x56) = gm_GameTimeHour;
			*(unsigned short*) (action + 0x5e) = gm_GameTimeTailWord;
			*(int*) (action + 0x5a) = gm_GameTimeSliceDword;
			sim_SetSyncParams((int*) (action + 0x52), gm_BuildingCloseHours[hour], 0, 0);
			((HE_ACTION_RECORD*) action)->action_state = 1;
			((HE_ACTION_RECORD*) action)->f_ac.s32 = 0;
		}
		return;
	case 1:
		if ((signed char) gm_ClientModeFlags < 0) {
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
		for (found = 0, idx = 0, p = (char*) (DAILY_7F4E24 - 0x18); (int) p < DAILY_85A224 - 0x18;
			 p += 0x21c, idx += 1) {
			if ((p[-7] != 0 || p[-8] != 0) && *(int*) (p + 0x18) != 0 && *(int*) p != 0 &&
				(kind = *(unsigned char*) (lpGebaeudePROT + (unsigned char) **(char**) p * 0x24d)) != 4 &&
				kind != 0x10 && kind != 0x13 && he_GetEntityHomeTarget(p - 0x16c, &out1, &out2, 0) != 0 &&
				(out1 != *(int*) (*(int*) (p + 0x18) + 0x2c) || out2 != *(int*) (*(int*) (p + 0x18) + 0x30))) {
				if ((*(unsigned int*) (p + 0x5c) & 0x800) == 0) {
					c2 = *(unsigned char*) (DAILY_7F4CA2 + *(unsigned short*) (*(int*) p + 0x27) * 0x21c);
					if (c2 == 6 || c2 == 7) {
						cm_RequestCancelEntityEvent(*(int*) (p - 0x168));
						if (count != 0 && gm_AccumulateTyped2(p - 0x16c) > 0xc80 && (short) gm_RandomMod(2) != 0) {
							if (he_PickNearestWirtshaus(p - 0x16c, count, list, &out1, &out2) != 0) {
								ch_StartMovement(*(int*) (p - 0x168), out1, out2, 0, 0, "Go to wirtshaus");
							}
						}
						else {
							if (out2 == -1) {
								ch_StartMovement(*(int*) (p - 0x168), out1, out2, 0, 1, "Go home");
							}
							else {
								if (found >= 0x40) {
									goto after1;
								}
								ch_StartMovement(*(int*) (p - 0x168), out1, out2, 0, 0, "Go home");
							}
						}
					after1:
						*(unsigned int*) (p + 0x5c) |= 0x800;
						cm_RequestChangeBits(*(int*) (p - 0x168), 0x1c8, 4, 0x800, 0x1000);
						((HE_ACTION_RECORD*) action)->f_ac.s32 = idx;
						found += 1;
					}
				}
			}
		}
		home_building_or_move_count = found;
		for (idx = 0, p = (char*) (DAILY_7F4E0C - 0x18); (int) p < ADDR_85A20C - 0x18; p += 0x21c, idx += 1) {
			if (1 <= home_building_or_move_count) {
				break;
			}
			if ((p[0x11] != 0 || p[0x10] != 0) && *(int*) (p + 0x18) != 0 && *(int*) (p + 0x30) != 0 &&
				(kind = *(unsigned char*) (lpGebaeudePROT + (unsigned char) **(char**) (p + 0x18) * 0x24d)) != 4 &&
				kind != 0x10 && kind != 0x13 && he_GetEntityHomeTarget(p - 0x154, &out1, &out2, 0) != 0 &&
				(out1 != *(int*) (*(int*) (p + 0x30) + 0x2c) || out2 != *(int*) (*(int*) (p + 0x30) + 0x30)) &&
				(*(unsigned int*) (p + 0x74) & 0x800) == 0) {
				cm_RequestCancelEntityEvent(*(int*) (p - 0x150));
				if (count != 0 && gm_AccumulateTyped2(p - 0x154) > 0xc80 && (short) gm_RandomMod(2) != 0) {
					if (he_PickNearestWirtshaus(p - 0x154, count, list, &out1, &out2) != 0) {
						ch_StartMovement(*(int*) (p - 0x150), out1, out2, 0, 0, "Go to wirtshaus");
					}
				}
				else {
					if (out2 == -1) {
						ch_StartMovement(*(int*) (p - 0x150), out1, out2, 0, 1, "Go home");
					}
					else {
						ch_StartMovement(*(int*) (p - 0x150), out1, out2, 0, 0, "Go home");
					}
				}
				*(unsigned int*) (p + 0x74) |= 0x800;
				cm_RequestChangeBits(*(int*) (p - 0x150), 0x1c8, 4, 0x800, 0x1000);
				home_building_or_move_count += 1;
				((HE_ACTION_RECORD*) action)->f_ac.s32 = idx;
			}
		}
		if (home_building_or_move_count != 0) {
			*(int*) (action + 0x52) = *(int*) &gm_GameTime;
			*(int*) (action + 0x56) = gm_GameTimeHour;
			*(int*) (action + 0x5a) = gm_GameTimeSliceDword;
			*(unsigned short*) (action + 0x5e) = gm_GameTimeTailWord;
			gm_AddTime(action + 0x52, 0, 5, 0);
		}
		if ((float) (gm_GameTimeHour & 0xffff) > gm_BuildingCloseHours[hour] + 2.0f) {
			p = (char*) (DAILY_7F4E04 - 8);
			while ((int) p < DAILY_85A204 - 8) {
				if ((p[9] != 0 || p[8] != 0) && *(int*) (p + 0x10) != 0 && *(int*) (p + 0x14) != 0 &&
					*(int*) (p + 0x28) != 0 &&
					(kind = *(unsigned char*) (lpGebaeudePROT + (unsigned char) **(char**) (p + 0x10) * 0x24d)) != 4 &&
					kind != 0x10 && kind != 0x13 && he_GetEntityHomeTarget(p - 0x15c, &out2, &out1, 0) != 0 &&
					(out2 != *(int*) (*(int*) (p + 0x28) + 0x2c) || out1 != *(int*) (*(int*) (p + 0x28) + 0x30))) {
					if ((*(unsigned int*) (p + 0x6c) & 0x800) == 0) {
						cm_RequestCancelEntityEvent(*(int*) (p - 0x158));
						if (count != 0 && gm_AccumulateTyped2(p - 0x15c) > 0xc80 && (short) gm_RandomMod(2) != 0) {
							if (he_PickNearestWirtshaus(p - 0x15c, count, list, &out2, &out1) != 0) {
								cm_RequestChrMoveToUniverse(*(int*) (p - 0x158), out2, out1, "dummy_EINGANG");
								cm_RequestChrWalkToDummy(*(int*) (p - 0x158), out2, out1, str_empty);
							}
						}
						else {
							if (out1 != -1) {
								cm_RequestChrMoveToUniverse(*(int*) (p - 0x158), out2, out1, "dummy_EINGANG");
								cm_RequestChrWalkToDummy(*(int*) (p - 0x158), out2, out1, str_empty);
							}
							else {
								cm_RequestChrMoveToUniverse(*(int*) (p - 0x158), out2, -1, "dummy_TUER");
							}
						}
						*(unsigned int*) (p + 0x6c) |= 0x800;
						cm_RequestChangeBits(*(int*) (p - 0x158), 0x1c8, 4, 0x800, 0x1000);
					}
				}
				p += 0x21c;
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
