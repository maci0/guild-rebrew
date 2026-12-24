#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/crime_grid_fields.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/client_types.h"
#include "client_table_names.h"

#include <string.h>
extern pos14_7f4c00 gm_GameTime;
void* gm_QueryEntities(int, int, int, int, int);
void ai_CollectGoodsResources(char*, char*);
void ai_PlanMeisterSupplies(char*, char*, int);
void ai_ArmMeisterWorkers(char*, char*);
void ai_MeisterCollectTrans(char*);
void ai_MeisterTrade(char*, char*);
void ai_ManageMeisterWorkers(char*);
void gm_TryAutoUpgradeBuildingSlots(char*, char*, int);
void ai_RequestAusbauUpgrade(char*, char*, int);
void ai_BuyStallGoods(char*);
void ai_FlagIdleWorkersForRecovery(char*);
void ai_DispatchWorkerRecovery(char*);
char* ai_CalcAngriff(char*, int);
unsigned short gm_RandomMod(int);
double gm_RandomFloat01(void);
void* cm_SendCopyEntityData(char*);
void* gm_StartFilteredEntitySearch(int, int);
void* gm_FindNextFilteredEntity(void);
int gm_PosToStatsGrid(int, int*, int*);
int gm_GetEntityRelation(int, int);
char* gm_SetupEntityQuery(char*);
BUILDING_RECORD* gm_SearchTable67(int);

#if defined(REBREW_GOLD)
extern unsigned char g_slot_table[];
#define ENTITY_TABLE g_slot_table
#define ENTITY_TABLE_BASE ((int) g_slot_table)
#else
#define ENTITY_TABLE gm_EntitySlotTable
#define ENTITY_TABLE_BASE ((int) gm_EntitySlotTable)
#endif
extern unsigned char g_entity_base[];
extern char gm_CrimeGrid[];
#define ENTITY_TABLE_END ((int) g_entity_base)
#define WACHE_PATROL_GRID ((int) gm_CrimeGrid)

typedef struct {
	unsigned short id;  /* +0x000, 0xffff = free slot */
	unsigned char kind; /* +0x002 */
	char pad_3;
	int handle;         /* +0x004 */
	unsigned char used; /* +0x008 */
	char pad_9[0x15c];
	unsigned char active; /* +0x165 */
	char pad_166[6];
	int home; /* +0x16c */
	char pad_170[0xc];
	int busy; /* +0x17c */
	char pad_180[4];
	int place; /* +0x184 */
	char pad_188[0x94];
} WACHE_WORKER;

#define WORKERS ((WACHE_WORKER*) ENTITY_TABLE)

typedef struct Master47de Master47de;

typedef struct {
	char f_0[4];
	char kind;
	char f_5[3];
	int f_8;
	int f_c;
	int f_10;
	int f_14;
	char f_18[0x28 - 0x18];
	pos14_7f4c00 when;
	char f_36;
	char f_37;
	int targets[8];
	union {
		char name[0x20];
		int f_58;
		struct {
			int f_58, f_5c, f_60, f_64, f_68, f_6c, slots[2];
		} i;
	} u;
	int f_78;
	int f_7c;
	char f_80[9];
	char f_89;
	char f_8a[0xf8 - 0x8a];
} WACHE_MESSAGE;

/* ADDRESS: GOLD 0x00480e60 */
/* ADDRESS: GOLDTL 0x00480330 */
/* ADDRESS: GOLDDETL 0x0046f2e0 */
/* ADDRESS: GOLDDE 0x00480e70 */
void ai_CalcMeisterWache(Master47de* master)
{
	char buf[0x400];
	int seen;
	int count;
	BUILDING_RECORD* home;
	char* res;
	int action;
	int coord_x;
	unsigned char kind;
	int i;

	res = gm_QueryEntities(*(int*) (((ENTITY_SLOT*) master)->home_building.s32 + 0x5d), 2, 6, 0, 0x2a);
	if (res != 0) {
		ai_ProductionGoodsCount = 0;
		ai_ResourceRequestCount = 0;
		ai_CollectGoodsResources((char*) master, res);
		ai_PlanMeisterSupplies((char*) master, res, *(int*) (((ENTITY_SLOT*) master)->home_building.s32 + 0x39));
		ai_ArmMeisterWorkers((char*) master, res);
		ai_MeisterCollectTrans((char*) master);
		ai_MeisterTrade((char*) master, res);
	}
	ai_ManageMeisterWorkers((char*) master);
	gm_TryAutoUpgradeBuildingSlots(res, (char*) master, 10);
	ai_RequestAusbauUpgrade(res, (char*) master, 10);
	ai_BuyStallGoods((char*) master);
	ai_FlagIdleWorkersForRecovery((char*) master);
	ai_DispatchWorkerRecovery((char*) master);
	if (((unsigned short) gm_GameTime.b <= 6) ||
		((((ENTITY_SLOT*) master)->entity_id.s32 + (unsigned int) (unsigned short) gm_GameTime.b) % 3 != 0)) {
		((ENTITY_SLOT*) master)->f_1b4.u32 &= 0xffffffdf;
		return;
	}
	if (((ENTITY_SLOT*) master)->f_1b4.u32 & 0x20) {
		return;
	}
	((ENTITY_SLOT*) master)->f_1b4.u32 |= 0x20;
	seen = 0;
	count = 0;
	for (i = 0; i < 768; i++) {
		if (WORKERS[i].used <= 0) {
			continue;
		}
		if (WORKERS[i].id == 0xffff) {
			continue;
		}
		if (WORKERS[i].kind == 0x0a) {
			continue;
		}
		if (WORKERS[i].home != ((ENTITY_SLOT*) master)->home_building.s32) {
			continue;
		}
		if (WORKERS[i].active == 0) {
			continue;
		}
		if (WORKERS[i].place == 0) {
			continue;
		}
		if (*(int*) (WORKERS[i].place + 0x2c) != *(int*) (WORKERS[i].home + 1)) {
			continue;
		}
		seen++;
		if (WORKERS[i].busy == 0) {
			count++;
		}
	}
	if (ai_MeisterDebugState.owner == ((ENTITY_SLOT*) master)->home_building.s32) {
		ai_MeisterHelperCount = count;
		if (((ENTITY_SLOT*) master)->ai_target_entity_id != -1) {
			ai_MeisterAssignedEntityId = (int) gm_SearchTable67(((ENTITY_SLOT*) master)->ai_target_entity_id);
		}
	}
	i = seen >> 1;
	if (i >= seen - i) {
		i = seen - i;
	}
	if (count < i) {
		sprintf(buf, "ai_CalcMeisterWache(): Meister %s hat gerade keine Leute...", ((char*) master) + 0x30);
		return;
	}
	home = (BUILDING_RECORD*) ((ENTITY_SLOT*) master)->home_building.p;
	kind = WORKERS[home->slot_index.u16].kind;
	if (kind == 6 || kind == 7) {
		action = gm_RandomMod(3);
		if (action != 0 && ((ENTITY_SLOT*) master)->ai_target_entity_id != -1 && gm_RandomMod(2) != 0) {
			action = 0;
		}
	}
	else {
		action = (gm_RandomFloat01() > 0.85 && count >= 3 && gm_GameTime.a >= (7 - gm_DifficultyLevel))
					 ? 4
					 : gm_RandomMod(3);
	}
	if (action == 4) {
		if (ai_CalcAngriff((char*) master, count) == 0) {
			action = 0;
		}
	}
	if (action == 0) {
		WACHE_MESSAGE msg;
		int coord_y;
		char* quarter;
		char* cell;
		char* row;
		int rows;
		char* target;
		unsigned short owner;
		char* building;
		BUILDING_RECORD* home;
		int w;
		int sent;
		int wanted;

		sprintf(
			buf,
			"ai_CalcMeisterWache(): Meister %s m\xf6"
			"chte in der Stadt patroullieren",
			((char*) master) + 0x30
		);
		quarter = (char*) WACHE_PATROL_GRID;
		coord_y = 8;
		row = quarter;
		coord_x = 8;
		for (; (int) row < (WACHE_PATROL_GRID + 0xc0); row += 0x18) {
			rows = 8;
			cell = row;
			do {
				/* NOLINTNEXTLINE(bugprone-branch-clone): native keeps the two tests apart */
				if (*(unsigned char*) (quarter + CRIME_GRID_PATROL_CANDIDATE_OFFSET) == 0) {
					quarter = cell;
				}
				else if (
					*(unsigned char*) (cell + CRIME_GRID_PATROL_CANDIDATE_OFFSET) != 0 &&
					((int) (*(unsigned short*) cell >> 3) + *(unsigned short*) (cell + 2)) >
						((int) (*(unsigned short*) quarter >> 3) + *(unsigned short*) (quarter + 2))
				) {
					quarter = cell;
				}
				cell += 0xc0;
				rows--;
			} while (rows != 0);
		}
		target = 0;
		building = gm_StartFilteredEntitySearch(1, 6);
		while (building != 0) {
			if (*(int*) (building + 0x61) != 0 &&
				gm_PosToStatsGrid(*(int*) (building + 0x61) + 0x4c, &coord_y, &coord_x) != 0 &&
				quarter == (char*) ((coord_y * 8 + coord_x) * 0x18 + WACHE_PATROL_GRID)) {
				if (target == 0) {
					target = building;
				}
				else {
					owner = *(unsigned short*) (building + 0x27);
					if (owner != 0xffff && gm_GetEntityRelation(((ENTITY_SLOT*) master)->entity_index.u16, owner) >
											   gm_GetEntityRelation(
												   ((ENTITY_SLOT*) master)->entity_index.u16,
												   *(unsigned short*) (target + 0x27)
											   )) {
						target = building;
					}
				}
			}
			building = gm_FindNextFilteredEntity();
		}
		if (target != 0) {
			sprintf(
				buf,
				"ai_CalcMeisterWache(): Meister %s patroulliert bei '%s'",
				((char*) master) + 0x30,
				target + 5
			);
			memset(&msg, 0, sizeof(msg));
			msg.kind = 0x43;
			home = (BUILDING_RECORD*) ((ENTITY_SLOT*) master)->home_building.p;
			msg.f_8 = WORKERS[home->slot_index.u16].handle;
			msg.f_c = home->entity_id.s32;
			msg.when.a = gm_GameTime.a;
			msg.when.b = gm_GameTime.b;
			msg.when.c = gm_GameTime.c;
			msg.when.d = gm_GameTime.d;
			msg.f_36 = 2;
			msg.u.i.f_58 = *(int*) (target + 1);
			msg.u.i.f_5c = home->entity_id.s32;
			msg.f_89 = (unsigned char) (gm_RandomMod(4) + 2);
			wanted = count < 4 ? count : 4;
			sent = 0;
			for (w = 0; sent < wanted && w < 768; w++) {
				if (WORKERS[w].id == 0xffff) {
					continue;
				}
				if (WORKERS[w].home != ((ENTITY_SLOT*) master)->home_building.s32) {
					continue;
				}
				if (WORKERS[w].active == 0) {
					continue;
				}
				if (WORKERS[w].busy != 0) {
					continue;
				}
				if (WORKERS[w].place == 0) {
					continue;
				}
				if (*(int*) (WORKERS[w].place + 0x2c) != *(int*) (WORKERS[w].home + 1)) {
					continue;
				}
				msg.u.i.slots[sent] = WORKERS[w].handle;
				sent++;
			}
			for (; sent < 4; sent++) {
				msg.u.i.slots[sent] = -1;
			}
			if (msg.u.i.slots[0] == -1) {
				return;
			}
			cm_SendCopyEntityData((char*) &msg);
			return;
		}
		action = 2;
	}
	if (action == 1) {
		WACHE_MESSAGE msg;
		int coord_y;
		char* quarter;
		char* cell;
		char* row;
		int rows;
		char* target;
		unsigned short owner;
		char* building;
		BUILDING_RECORD* home;
		char* meister_name;
		int w;
		int found;
		char* room;

		meister_name = ((char*) master) + 0x30;
		sprintf(
			buf,
			"ai_CalcMeisterWache(): Meister %s m\xf6"
			"chte Betrieb pr\xfc"
			"fen",
			meister_name
		);
		quarter = (char*) WACHE_PATROL_GRID;
		coord_y = 8;
		row = quarter;
		coord_x = 8;
		for (; (int) row < (WACHE_PATROL_GRID + 0xc0); row += 0x18) {
			rows = 8;
			cell = row;
			do {
				if (*(unsigned char*) (quarter + CRIME_GRID_PATROL_CANDIDATE_OFFSET) == 0 ||
					(*(unsigned char*) (cell + CRIME_GRID_PATROL_CANDIDATE_OFFSET) != 0 &&
					 ((int) (*(unsigned short*) cell >> 3) + *(unsigned short*) (cell + 2)) >
						 ((int) (*(unsigned short*) quarter >> 3) + *(unsigned short*) (quarter + 2)))) {
					quarter = cell;
				}
				cell += 0xc0;
				rows--;
			} while (rows != 0);
		}
		target = 0;
		building = gm_StartFilteredEntitySearch(1, 6);
		while (building != 0) {
			if (*(int*) (building + 0x61) != 0 &&
				gm_PosToStatsGrid(*(int*) (building + 0x61) + 0x4c, &coord_y, &coord_x) != 0 &&
				quarter == (char*) ((coord_y * 8 + coord_x) * 0x18 + WACHE_PATROL_GRID)) {
				if (target == 0) {
					target = building;
				}
				else {
					owner = *(unsigned short*) (building + 0x27);
					if (owner != 0xffff && (*(unsigned char*) (building + 0x5a) & 1) == 0 &&
						gm_GetEntityRelation(((ENTITY_SLOT*) master)->entity_index.u16, owner) <
							gm_GetEntityRelation(
								((ENTITY_SLOT*) master)->entity_index.u16,
								*(unsigned short*) (target + 0x27)
							)) {
						target = building;
					}
				}
			}
			building = gm_FindNextFilteredEntity();
		}
		if (target != 0) {
			sprintf(
				buf,
				"ai_CalcMeisterWache(): Meister %s \xfc"
				"berpr\xfc"
				"ft '%s'",
				meister_name,
				target + 5
			);
			memset(&msg, 0, sizeof(msg));
			msg.kind = 0x64;
			home = (BUILDING_RECORD*) ((ENTITY_SLOT*) master)->home_building.p;
			msg.f_8 = WORKERS[home->slot_index.u16].handle;
			msg.f_c = home->entity_id.s32;
			msg.when.a = gm_GameTime.a;
			msg.when.b = gm_GameTime.b;
			msg.when.c = gm_GameTime.c;
			msg.when.d = gm_GameTime.d;
			msg.f_36 = 1;
			msg.u.i.f_5c = *(int*) (target + 1);
			msg.u.i.f_60 = home->entity_id.s32;
			room = gm_SetupEntityQuery((char*) home);
			if (room == 0) {
				sprintf(buf, "ai_CalcMeisterWache() : gm_GetGebaeudeHauptraum() failed !!!");
				return;
			}
			msg.u.i.f_64 = *(int*) (room + 2);
			msg.u.i.f_58 = -1;
			for (w = 0; found == 0 && w < 768; w++) {
				if (WORKERS[w].id == 0xffff) {
					continue;
				}
				if (WORKERS[w].home != ((ENTITY_SLOT*) master)->home_building.s32) {
					continue;
				}
				if (WORKERS[w].active == 0) {
					continue;
				}
				if (WORKERS[w].busy != 0) {
					continue;
				}
				if (WORKERS[w].place == 0) {
					continue;
				}
				if (*(int*) (WORKERS[w].place + 0x2c) != *(int*) (WORKERS[w].home + 1)) {
					continue;
				}
				msg.u.i.f_58 = WORKERS[w].handle;
				found++;
			}
			if (msg.u.i.f_58 == -1) {
				return;
			}
			cm_SendCopyEntityData((char*) &msg);
		}
		else {
			action = 2;
		}
	}
	if (action >= 2) {
		WACHE_MESSAGE msg;
		char* room;
		int w;
		int sent;
		int wanted;
		int slot;
		BUILDING_RECORD* home;

		sprintf(buf, "ai_CalcMeisterWache(): Meister %s patroulliert im Umland", ((char*) master) + 0x30);
		memset(&msg, 0, sizeof(msg));
		msg.kind = 0x65;
		home = (BUILDING_RECORD*) ((ENTITY_SLOT*) master)->home_building.p;
		msg.f_8 = WORKERS[home->slot_index.u16].handle;
		msg.f_c = home->entity_id.s32;
		msg.when.a = gm_GameTime.a;
		msg.when.b = gm_GameTime.b;
		msg.when.c = gm_GameTime.c;
		msg.when.d = gm_GameTime.d;
		msg.f_36 = 2;
		strcpy(msg.u.name, g_AmbushLocationNames[gm_RandomMod(8)]);
		msg.f_78 = *(int*) (((ENTITY_SLOT*) master)->home_building.s32 + 1);
		room = gm_SetupEntityQuery(((ENTITY_SLOT*) master)->home_building.vp);
		if (room == 0) {
			sprintf(buf, "ai_CalcMeisterWache() : gm_GetGebaeudeHauptraum() failed !!!");
		}
		else {
			msg.f_7c = *(int*) (room + 2);
			wanted = count < 6 ? count : 6;
			sent = 0;
			slot = 0;
			for (w = 0; sent < wanted && w < 768; w++) {
				if (WORKERS[w].id == 0xffff) {
					continue;
				}
				if (WORKERS[w].home != ((ENTITY_SLOT*) master)->home_building.s32) {
					continue;
				}
				if (WORKERS[w].active == 0) {
					continue;
				}
				if (WORKERS[w].busy != 0) {
					continue;
				}
				if (WORKERS[w].place == 0) {
					continue;
				}
				if (*(int*) (WORKERS[w].place + 0x2c) != *(int*) (WORKERS[w].home + 1)) {
					continue;
				}
				msg.targets[slot] = WORKERS[w].handle;
				slot++;
				sent++;
			}
			for (; slot < 6; slot++) {
				msg.targets[slot] = -1;
			}
			if (msg.targets[0] == -1) {
				return;
			}
			if (sent < 2) {
				return;
			}
			cm_SendCopyEntityData((char*) &msg);
		}
	}
}
