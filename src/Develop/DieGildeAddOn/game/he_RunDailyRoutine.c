#include <math.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action.h"

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern float gm_BuildingOpenHours[];
extern float gm_BuildingCloseHours[];
extern float flt_1_0;
extern float g_662918;
extern float flt_7000_0;
extern char* lpGebaeudePROT;
extern char str_empty[];
extern unsigned char gm_ClientModeFlags;

int __cdecl gm_GetSeason(int*);
void __cdecl he_FreeAction(void*);
void __cdecl gm_AddTime(void*, int, int, int);
void __cdecl sim_SetSyncParams(int*, int, int, int);
int __cdecl he_GetEntityReturnTarget(char*, int*, int*);
int __cdecl gm_CheckEntityType(char*);
BUILDING_RECORD* __cdecl gm_SearchTable67(int);
void __cdecl d3_TransformPoint(char*, char*, float*);
int __cdecl gm_AccumulateTyped2(char*);
int __cdecl ch_CountCharacters(int, int);
void __cdecl ch_StartMovement(int, int, int, int, int, char*);
void __cdecl cm_RequestChangeBits(int, int, int, int, int);
int __cdecl gm_RandomMod(int);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
BUILDING_RECORD* __cdecl gm_FindNextFilteredEntity(void);
int __cdecl he_PickNearestWirtshaus(char*, int, char**, int*, int*);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x54d5d0: addresses read from its body (D18) */
#define ADDR_85A20C 0x8022ac
#elif defined(REBREW_GOLD)
#define ADDR_85A20C 0x7d60ec
#else
#define ADDR_85A20C 0x85a20c
#endif
#if defined(REBREW_GOLDDE)
#define DAILY_7F4E0C 0x79ceac
#define DAILY_7F4E04 0x79cea4
#define DAILY_7F4E24 0x79cec4
#define DAILY_85A204 0x8022a4
#define DAILY_85A224 0x8022c4
#define DAILY_7F4CA2 0x79cd42
#elif defined(REBREW_GOLD)
#define DAILY_7F4E0C 0x770cec
#define DAILY_7F4E04 0x770ce4
#define DAILY_7F4E24 0x770d04
#define DAILY_85A204 0x7d60e4
#define DAILY_85A224 0x7d6104
#define DAILY_7F4CA2 0x770b82
#else
#define DAILY_7F4E0C 0x7f4e0c
#define DAILY_7F4E04 0x7f4e04
#define DAILY_7F4E24 0x7f4e24
#define DAILY_85A204 0x85a204
#define DAILY_85A224 0x85a224
#define DAILY_7F4CA2 0x7f4ca2
#endif

/* ADDRESS: GOLDTL 0x00567590 */
/* ADDRESS: GOLDDE 0x0054d5d0 */
void __cdecl he_RunDailyRoutine(char* action)
{
	char* p;
	BUILDING_RECORD* q;
	char* ent;
	BUILDING_RECORD* other;
	int hour;
	int found;
	int moved;
	int v18;
	int out1;
	int out2;
	int idx;
	int count;
	unsigned char kind;
	int c2;
	int id;
	float dist;
	char* list[0x20];
	float v10[4];
	float v11[4];

	v18 = 0;
	found = 0;
	hour = gm_GetSeason((int*) &gm_GameTime);
	switch (((HE_ACTION_RECORD*) action)->f_70) {
	case 0:
		idx = 0;
		p = (char*) DAILY_7F4E0C;
		while ((int) p < ADDR_85A20C) {
			if (1 <= found) {
				break;
			}
			if ((p[-7] != 0 || p[-8] != 0) && *(int*) p != 0 && *(int*) (p + 0x18) != 0
			    && (*(unsigned int*) (p + 0x5c) & 0x1000) == 0
			    && he_GetEntityReturnTarget(p - 0x16c, &out1, &out2) != 0) {
				if (out1 != *(int*) (*(int*) (p + 0x18) + 0x2c)) {
					v18 = *(int*) p;
					if (gm_CheckEntityType((char*) v18) != 0 || *(int*) (*(int*) p + 0x61) == 0) {
						cm_RequestCancelEntityEvent(*(int*) (p - 0x168));
						cm_RequestChrMoveToUniverse(*(int*) (p - 0x168), out1, out2, "dummy_EINGANG");
						cm_RequestChrWalkToDummy(*(int*) (p - 0x168), out1, out2, str_empty);
						*(unsigned int*) (p + 0x5c) |= 0x1000;
					}
					else {
						kind = *(unsigned char*) (DAILY_7F4CA2
						       + *(unsigned short*) (*(int*) p + 0x27) * 0x21c);
						if (kind != 6 && kind != 7 && ch_CountCharacters(0, 0) < 0x20) {
							other = gm_SearchTable67(*(int*) (*(int*) (p + 0x18) + 0x2c));
							if (other != 0 && other->f_61.s32 != 0) {
								char* src;
								char* dst;

								src = *(char**) (*(int*) p + 0x61);
								dst = other->f_61.p;
								d3_TransformPoint(src, src + 0x4c, v10);
								d3_TransformPoint(dst, dst + 0x4c, v11);
								dist = sqrt(
								    (v10[0] - v11[0]) * (v10[0] - v11[0])
								    + (v10[1] - v11[1]) * (v10[1] - v11[1])
								    + (v10[2] - v11[2]) * (v10[2] - v11[2]));
								if (!(dist < flt_7000_0)) {
									((HE_ACTION_RECORD*) action)->f_ac.s32 = idx;
									goto next0;
								}
							}
							if ((float) (gm_GameTimeHour & 0xffff) < gm_BuildingOpenHours[hour] - 1.0f) {
								cm_RequestCancelEntityEvent(*(int*) (p - 0x168));
								ch_StartMovement(*(int*) (p - 0x168), out1, out2, 0, 0, "Go to work");
								found += 1;
								*(unsigned int*) (p + 0x5c) |= 0x1000;
							}
						}
					}
					((HE_ACTION_RECORD*) action)->f_ac.s32 = idx;
				}
			}
next0:
			p += 0x21c;
			idx += 1;
		}
		if (found != 0) {
			((HE_ACTION_RECORD*) action)->f_52 = *(int*) &gm_GameTime;
			*(int*) (action + 0x56) = gm_GameTimeHour;
			*(int*) (action + 0x5a) = gm_GameTimeSliceDword;
			((HE_ACTION_RECORD*) action)->f_5e.u16 = gm_GameTimeTailWord;
			gm_AddTime(action + 0x52, 0, 5, 0);
		}
		if ((float) (gm_GameTimeHour & 0xffff) < gm_BuildingOpenHours[hour]) {
			return;
		}
		p = (char*) DAILY_7F4E04;
		while ((int) p < DAILY_85A204) {
			if ((p[1] != 0 || p[0] != 0) && *(int*) (p + 8) != 0 && *(int*) (p + 0x20) != 0
			    && (*(unsigned int*) (p + 0x64) & 0x1000) == 0
			    && he_GetEntityReturnTarget(p - 0x164, &out2, &out1) != 0) {
				if (out2 != *(int*) (*(int*) (p + 0x20) + 0x2c)) {
					cm_RequestCancelEntityEvent(*(int*) (p - 0x160));
					cm_RequestChrMoveToUniverse(*(int*) (p - 0x160), out2, out1, "dummy_EINGANG");
					cm_RequestChrWalkToDummy(*(int*) (p - 0x160), out2, out1, str_empty);
					*(unsigned int*) (p + 0x64) |= 0x1000;
				}
			}
			p += 0x21c;
		}
		((HE_ACTION_RECORD*) action)->f_52 = *(int*) &gm_GameTime;
		*(int*) (action + 0x56) = gm_GameTimeHour;
		*(int*) (action + 0x5a) = gm_GameTimeSliceDword;
		((HE_ACTION_RECORD*) action)->f_5e.u16 = gm_GameTimeTailWord;
		sim_SetSyncParams((int*) (action + 0x52), gm_BuildingCloseHours[hour], 0, 0);
		((HE_ACTION_RECORD*) action)->f_70 = 1;
		((HE_ACTION_RECORD*) action)->f_ac.s32 = 0;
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
				if (q->slot_index.u16 != 0xffff && q->f_61.s32 != 0) {
					list[count] = (char *) q;
					count += 1;
				}
				q = gm_FindNextFilteredEntity();
			} while (q != 0);
		}
		found = 0;
		idx = 0;
		p = (char*) DAILY_7F4E24;
		while ((int) p < DAILY_85A224) {
			if ((p[-0x1f] != 0 || p[-0x20] != 0) && *(int*) (p - 0x18) != 0 && *(int*) p != 0
			    && (kind = *(unsigned char*) (lpGebaeudePROT
			                + (unsigned char) ** (char**) (p - 0x18) * 0x24d)) != 4
			    && kind != 0x10 && kind != 0x13
			    && he_GetEntityHomeTarget(p - 0x184, &out1, &out2, 0) != 0
			    && (out1 != *(int*) (*(int*) p + 0x2c) || out2 != *(int*) (*(int*) p + 0x30))) {
				if ((*(unsigned int*) (p + 0x44) & 0x800) == 0) {
					c2 = *(unsigned char*) (DAILY_7F4CA2
					     + *(unsigned short*) (*(int*) (p - 0x18) + 0x27) * 0x21c);
					if (c2 == 6 || c2 == 7) {
						cm_RequestCancelEntityEvent(*(int*) (p - 0x180));
						if (count != 0 && gm_AccumulateTyped2(p - 0x184) > 0xc80
						    && gm_RandomMod(2) != 0) {
							if (he_PickNearestWirtshaus(p - 0x184, count, list, &out1, &out2) != 0) {
								ch_StartMovement(*(int*) (p - 0x180), out1, out2, 0, 0, "Go to wirtshaus");
							}
						}
						else {
							if (out2 == -1) {
								ch_StartMovement(*(int*) (p - 0x180), out1, out2, 0, 1, "Go home");
							} else {
								if (found >= 0x40) {
									goto after1;
								}
								ch_StartMovement(*(int*) (p - 0x180), out1, out2, 0, 0, "Go home");
							}
						}
after1:
						*(unsigned int*) (p + 0x44) |= 0x800;
						cm_RequestChangeBits(*(int*) (p - 0x180), 0x1c8, 4, 0x800, 0x1000);
						((HE_ACTION_RECORD*) action)->f_ac.s32 = idx;
						found += 1;
					}
				}
			}
			p += 0x21c;
			idx += 1;
		}
		moved = found;
		idx = 0;
		p = (char*) DAILY_7F4E0C;
		while ((int) p < ADDR_85A20C) {
			if (1 <= moved) {
				break;
			}
			if ((p[-7] != 0 || p[-8] != 0) && *(int*) p != 0 && *(int*) (p + 0x18) != 0
			    && (kind = *(unsigned char*) (lpGebaeudePROT
			                + (unsigned char) ** (char**) p * 0x24d)) != 4
			    && kind != 0x10 && kind != 0x13
			    && he_GetEntityHomeTarget(p - 0x16c, &out1, &out2, 0) != 0
			    && (out1 != *(int*) (*(int*) (p + 0x18) + 0x2c)
			        || out2 != *(int*) (*(int*) (p + 0x18) + 0x30))
			    && (*(unsigned int*) (p + 0x5c) & 0x800) == 0) {
				cm_RequestCancelEntityEvent(*(int*) (p - 0x168));
				if (count != 0 && gm_AccumulateTyped2(p - 0x16c) > 0xc80 && gm_RandomMod(2) != 0) {
					if (he_PickNearestWirtshaus(p - 0x16c, count, list, &out1, &out2) != 0) {
						ch_StartMovement(*(int*) (p - 0x168), out1, out2, 0, 0, "Go to wirtshaus");
					}
				}
				else {
					if (out2 != -1) {
						ch_StartMovement(*(int*) (p - 0x168), out1, out2, 0, 0, "Go home");
					}
					else {
						ch_StartMovement(*(int*) (p - 0x168), out1, out2, 0, 1, "Go home");
					}
				}
				*(unsigned int*) (p + 0x5c) |= 0x800;
				cm_RequestChangeBits(*(int*) (p - 0x168), 0x1c8, 4, 0x800, 0x1000);
				moved += 1;
				((HE_ACTION_RECORD*) action)->f_ac.s32 = idx;
			}
			p += 0x21c;
			idx += 1;
		}
		if (moved != 0) {
			((HE_ACTION_RECORD*) action)->f_52 = *(int*) &gm_GameTime;
			*(int*) (action + 0x56) = gm_GameTimeHour;
			*(int*) (action + 0x5a) = gm_GameTimeSliceDword;
			((HE_ACTION_RECORD*) action)->f_5e.u16 = gm_GameTimeTailWord;
			gm_AddTime(action + 0x52, 0, 5, 0);
		}
		if ((float) (gm_GameTimeHour & 0xffff) <= gm_BuildingCloseHours[hour] + 2.0f) {
			return;
		}
		p = (char*) DAILY_7F4E04;
		while ((int) p < DAILY_85A204) {
			if ((p[1] != 0 || p[0] != 0) && *(int*) (p + 8) != 0
			    && *(int*) (p + 0xc) != 0 && *(int*) (p + 0x20) != 0
			    && (kind = *(unsigned char*) (lpGebaeudePROT
			                + (unsigned char) ** (char**) (p + 8) * 0x24d)) != 4
			    && kind != 0x10 && kind != 0x13
			    && he_GetEntityHomeTarget(p - 0x164, &out2, &out1, 0) != 0
			    && (out2 != *(int*) (*(int*) (p + 0x20) + 0x2c)
			        || out1 != *(int*) (*(int*) (p + 0x20) + 0x30))
			    && (*(unsigned int*) (p + 0x64) & 0x800) == 0) {
				cm_RequestCancelEntityEvent(*(int*) (p - 0x160));
				if (count != 0 && gm_AccumulateTyped2(p - 0x164) > 0xc80 && gm_RandomMod(2) != 0) {
					if (he_PickNearestWirtshaus(p - 0x164, count, list, &out2, &out1) != 0) {
						cm_RequestChrMoveToUniverse(*(int*) (p - 0x160), out2, out1, "dummy_EINGANG");
						cm_RequestChrWalkToDummy(*(int*) (p - 0x160), out2, out1, str_empty);
					}
				}
				else {
					if (out1 != -1) {
						cm_RequestChrMoveToUniverse(*(int*) (p - 0x160), out2, out1, "dummy_EINGANG");
						cm_RequestChrWalkToDummy(*(int*) (p - 0x160), out2, out1, str_empty);
					}
					else {
						cm_RequestChrMoveToUniverse(*(int*) (p - 0x160), out2, -1, "dummy_TUER");
					}
				}
				*(unsigned int*) (p + 0x64) |= 0x800;
				cm_RequestChangeBits(*(int*) (p - 0x160), 0x1c8, 4, 0x800, 0x1000);
			}
			p += 0x21c;
		}
		he_FreeAction(action);
		return;
	case -2:
	case -1:
		he_FreeAction(action);
		return;
	default:
		return;
	}
}
