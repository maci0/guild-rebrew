/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/DieGildeAddOn/game/cutscene_clock.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

extern int cut_BombSampleBank;
#if defined(REBREW_GOLD)
extern int cut_CombatCancelledEntity;
#endif
extern char* d3_CombatFlagObjects[]; /* 0x9b9e40, object pointer table */

char* gm_QueryEntities(int, ...);
int gm_AccumulateTyped2(char* entity);
int cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags);
float gm_GetSeasonPrice(int id, unsigned char a);
int __ftol(void);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
ENTITY_TABLE_ENTRY* gm_GetEntityTableEntry(char* entity);

WEAPON_SPEC* gm_GetEquippedCombatGear(void* obj);
char* gm_FindEntityActiveItem(void* obj);
float gm_CalcCombatStrength(void* obj);
char* gm_LookupEntityRecordIn32SlotTable(int id);
double gm_RandomFloat01(void);
void* gm_FindOrCreateEntitySlot(void* team, char* unit);
unsigned char* cut_FindCombatTarget(char* unit);
int gm_FindBestCombatCell(char* unit, int x, int z, int range, unsigned int* out_x, unsigned int* out_z);
int cut_AssignTargetOrder(char* rec, char* e, char* target, int x, int z);
char* d3_FindNearestEnemyWare(char* unit);
int he_QueueTradeWareCommand(char* rec, char* e, char* ware);
int cut_AssignConquerTarget(char* rec, char* e, char* node);
void cut_SendExitSlotCommand(char* rec, char* e);
int cut_AssignGuardOrder(char* rec, char* e);
char* d3_FindNearestEscapeNode(char* unit);
int gm_IssueEscapeOrder(char* rec, char* e, char* node);
int gm_RandomMod(int max);
void d3_TransformPoint(char* node, char* pt, float* out);
int main_RunFrameLoop(void* fn, int id);
void d3_UpdateCameraAtScreenEdges(void);
int cut_UpdateActiveBombs(void);
int d3_UpdateMineExplosions(void);
unsigned int cut_RandMod(unsigned int n);
void sb_PlayVoice(void* bank, char* name, int a, int b, int c, int d, int e);
int d3_CreateSceneModelObject(int a, char* pos, float* rot, char* name);
int d3_ApplyObjectAnimation(int h, char* name, int flags);
int d3sm_GetObjectSuperMap(char* obj);
void cm_AppendPacketFieldValue(int a, int b, int c, int* d);
void cm_RequestChangeAttribute(void);
int d3snd_QueueSound(int a, int b, char* name, int c, int d);
int io_FormatTextBuffer(void* buf, ...);
void d2_ShowStatusBanner(char* msg);
void d3_SpawnBombObject(char* pos);
void cut_SpawnBombThrow(char* pos, int a, int b);
void ch_SetVisible(int obj, int visible);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct {
	int id;
	int f4;
	int f8;
	char fc;
	char padd[3];
	char name[0x10];
	int f20;
	int f24;
	int f28;
} ent2c;
/* SIZE 0x2c */

/* SIZE 0x2c */
typedef struct {
	int id;
	int kind;
	int f8;
	int fc;
	int target;
	int target_y;
	char pad18[0x14];
} COMBAT_ORDER;

typedef struct {
	char pad0[0x94];
	COMBAT_ORDER orders[16];
} COMBAT_TEAM;

struct BATTLE_UNIT_SLOT {
	int id;
	int active;
	char pad8[0x24];
};
/* SIZE 0x2c */
#endif

/* --- cut_InitCombatActionWeights.c --- */
/* Seed the 6x6 control-point lattice, run the cumulative edge interpolation
 * and clear the duplicate corners where the rows meet. */
/* ADDRESS: GOLDTL 0x004d3800 */
/* ADDRESS: GOLDDETL 0x004c0af0 */
/* ADDRESS: GOLDDE 0x004d27a0 */
/* ADDRESS: GOLD 0x004d27a0 */
void cut_InitCombatActionWeights(void)
{
	int i;
	int j;
	int k;
	int n;
	float (*g)[5][6];

	g = (float (*)[5][6]) cut_CombatActionWeights;
	memset(cut_CombatActionWeights, 0, 0x2d0);
	g[0][0][0] = 10.0f;
	g[0][0][1] = 10.0f;
	g[0][0][4] = 30.0f;
	g[0][0][5] = 50.0f;
	g[0][1][0] = 40.0f;
	g[0][1][1] = 20.0f;
	g[0][1][4] = 20.0f;
	g[0][1][5] = 20.0f;
	g[0][2][0] = 80.0f;
	g[0][2][1] = 20.0f;
	g[0][2][4] = 0.0f;
	g[0][2][5] = 0.0f;
	g[0][3][0] = 70.0f;
	g[0][3][1] = 30.0f;
	g[0][3][4] = 0.0f;
	g[0][3][5] = 0.0f;
	g[0][4][0] = 50.0f;
	g[0][4][1] = 50.0f;
	g[0][4][4] = 0.0f;
	g[0][4][5] = 0.0f;
	g[1][0][0] = 10.0f;
	g[1][0][1] = 10.0f;
	g[1][0][4] = 30.0f;
	g[1][0][5] = 50.0f;
	g[1][1][0] = 80.0f;
	g[1][1][1] = 20.0f;
	g[1][1][4] = 0.0f;
	g[1][1][5] = 0.0f;
	g[1][2][0] = 80.0f;
	g[1][2][1] = 20.0f;
	g[1][2][4] = 0.0f;
	g[1][2][5] = 0.0f;
	g[1][3][0] = 60.0f;
	g[1][3][1] = 40.0f;
	g[1][3][4] = 0.0f;
	g[1][3][5] = 0.0f;
	g[1][4][0] = 50.0f;
	g[1][4][1] = 50.0f;
	g[1][4][4] = 0.0f;
	g[1][4][5] = 0.0f;
	g[2][0][0] = 5.0f;
	g[2][0][2] = 5.0f;
	g[2][0][4] = 20.0f;
	g[2][0][5] = 70.0f;
	g[2][1][0] = 50.0f;
	g[2][1][2] = 10.0f;
	g[2][1][4] = 20.0f;
	g[2][1][5] = 20.0f;
	g[2][2][0] = 80.0f;
	g[2][2][2] = 20.0f;
	g[2][2][4] = 0.0f;
	g[2][2][5] = 0.0f;
	g[2][3][0] = 70.0f;
	g[2][3][2] = 30.0f;
	g[2][3][4] = 0.0f;
	g[2][3][5] = 0.0f;
	g[2][4][0] = 50.0f;
	g[2][4][2] = 50.0f;
	g[2][4][4] = 0.0f;
	g[2][4][5] = 0.0f;
	g[3][0][0] = 20.0f;
	g[3][0][2] = 80.0f;
	g[3][0][4] = 0.0f;
	g[3][0][5] = 0.0f;
	g[3][1][0] = 30.0f;
	g[3][1][2] = 70.0f;
	g[3][1][4] = 0.0f;
	g[3][1][5] = 0.0f;
	g[3][2][0] = 40.0f;
	g[3][2][2] = 60.0f;
	g[3][2][4] = 0.0f;
	g[3][2][5] = 0.0f;
	g[3][3][0] = 60.0f;
	g[3][3][2] = 40.0f;
	g[3][3][4] = 0.0f;
	g[3][3][5] = 0.0f;
	g[3][4][0] = 70.0f;
	g[3][4][2] = 30.0f;
	g[3][4][4] = 0.0f;
	g[3][4][5] = 0.0f;
	g[4][0][0] = 20.0f;
	g[4][0][2] = 0.0f;
	g[4][0][4] = 10.0f;
	g[4][0][5] = 70.0f;
	g[4][1][0] = 30.0f;
	g[4][1][2] = 0.0f;
	g[4][1][4] = 20.0f;
	g[4][1][5] = 50.0f;
	g[4][2][0] = 100.0f;
	g[4][2][2] = 0.0f;
	g[4][2][4] = 0.0f;
	g[4][2][5] = 0.0f;
	g[4][3][0] = 100.0f;
	g[4][3][2] = 0.0f;
	g[4][3][4] = 0.0f;
	g[4][3][5] = 0.0f;
	g[4][4][0] = 100.0f;
	g[4][4][2] = 0.0f;
	g[4][4][4] = 0.0f;
	g[4][4][5] = 0.0f;
	g[5][0][0] = 20.0f;
	g[5][0][2] = 0.0f;
	g[5][0][4] = 10.0f;
	g[5][0][5] = 70.0f;
	g[5][1][0] = 30.0f;
	g[5][1][2] = 0.0f;
	g[5][1][4] = 20.0f;
	g[5][1][5] = 50.0f;
	g[5][2][0] = 100.0f;
	g[5][2][2] = 0.0f;
	g[5][2][4] = 0.0f;
	g[5][2][5] = 0.0f;
	g[5][3][0] = 100.0f;
	g[5][3][2] = 0.0f;
	g[5][3][4] = 0.0f;
	g[5][3][5] = 0.0f;
	g[5][4][0] = 100.0f;
	g[5][4][2] = 0.0f;
	g[5][4][4] = 0.0f;
	g[5][4][5] = 0.0f;

	for (i = 0; i < 6; i++) {
		for (j = 0; j < 5; j++) {
			for (k = 0; k < 6; k++) {
				g[i][j][k] *= 0.01;
				if (k != 0) {
					g[i][j][k] += g[i][j][k - 1];
				}
			}
		}
	}
	for (i = 0; i < 6; i++) {
		for (j = 0; j < 5; j++) {
			for (k = 0; k < 6; k++) {
				for (n = k + 1; n < 6; n++) {
					if (g[i][j][n] == g[i][j][k]) {
						g[i][j][n] = 0.0f;
					}
				}
			}
		}
	}
}

/* --- cut_ScoreCombatUnitMode.c --- */
/* ADDRESS: GOLDTL 0x004d3e90 */
/* ADDRESS: GOLDDETL 0x004c1180 */
/* ADDRESS: GOLDDE 0x004d2e30 */
/* ADDRESS: GOLD 0x004d2e30 */
float cut_ScoreCombatUnitMode(void* obj, unsigned int mode)
{
	float r;
	int n;

	r = 0.0f;
	switch (mode) {
	case 0: {
		float f;
		if (*((char*) obj + 0x1c4) == 0) {
			f = 1.0f;
		}
		else {
			f = 0.5f;
		}
		n = *(int*) ((char*) gm_GetEquippedCombatGear(obj) + 0x58);
		if ((n == 1 || n == 2) && *(int*) (gm_FindEntityActiveItem(obj) + 0x20) <= 0) {
			f = 0.2f;
		}
		return gm_CalcCombatStrength(obj) * f;
	}
	case 1: {
		float f;
		if (*((char*) obj + 0x1c4) == 1) {
			f = 1.0f;
		}
		else if (*((char*) obj + 0x1c4) == 0) {
			f = 0.4f;
		}
		else {
			f = 0.5f;
		}
		n = *(int*) ((char*) gm_GetEquippedCombatGear(obj) + 0x58);
		if ((n == 1 || n == 2) && *(int*) (gm_FindEntityActiveItem(obj) + 0x20) <= 0) {
			f = 1.0f;
		}
		return f / gm_CalcCombatStrength(obj);
	}
	case 2:
		if (*((char*) obj + 0x1c4) != 2) {
			return 0.5f;
		}
		r = 1.0f;
		break;
	case 4:
	case 5:
		if (*((char*) obj + 0x1c4) == 2) {
			return 0.2f;
		}
		return 1.0f / gm_GetEntityHealthRatio(obj);
	case 3:
		r = 1.0f;
		break;
	}
	return r;
}

/* --- cut_AssignCombatTeamOrders.c --- */
/* ADDRESS: GOLDTL 0x004d3fe0 */
/* ADDRESS: GOLDDETL 0x004c12d0 */
/* ADDRESS: GOLDDE 0x004d2f80 */
/* ADDRESS: GOLD 0x004d2f80 */
void cut_AssignCombatTeamOrders(char* teamActor)
{
	char* rec;
	char* base;
	char* e;
	float* w;
	float best;
	float rnd;
	int n;
	float f;
	char* ent[16];
	int i;
	int k;
	int auswahl;
	int chosen;

	chosen = 0;
	n = 0;
	auswahl = 0;
	rec = 0;
	w = (float*) cut_GetCombatActionWeights((int) teamActor);
	for (i = 0; i < ((unsigned char*) cut_ActiveBattleContext)[0x30]; i++) {
		if (*(int*) ((char*) cut_ActiveBattleContext + 0x34 + i * 4) == ((ENTITY_SLOT*) teamActor)->entity_id.s32) {
			rec = cut_ParticipantSlots + i * 0x35c;
			break;
		}
	}
	if (teamActor == (char*) cut_CombatDefenderEntity) {
		base = (char*) cut_ActiveBattleContext + 0xc0;
	}
	else {
		base = (char*) cut_ActiveBattleContext + 0x80;
	}
	for (i = 0; i < 16; i++) {
		if (*(int*) (base + i * 4) != -1) {
			ent[i] = gm_LookupEntityRecordIn32SlotTable(*(int*) (base + i * 4));
			n++;
		}
		else {
			ent[i] = 0;
		}
	}
	if (n > 0) {
		k = n;
		do {
			rnd = gm_RandomFloat01();
			for (i = 0; i < 6; i++) {
				if (rnd <= w[i]) {
					auswahl = i;
					break;
				}
			}
			best = -1.0f;
			for (i = 0; i < 16; i++) {
				if (ent[i] != 0) {
					f = cut_ScoreCombatUnitMode(ent[i], auswahl);
					if (f > best) {
						best = f;
						chosen = i;
					}
				}
			}
			e = ent[chosen];
			if (e[0x1c4] == 0 || cut_RandFloat() > 0.25) {
				e[0x1c4] = auswahl;
				ent[chosen] = 0;
			}
			k--;
		} while (k != 0);
	}
	for (i = 0; i < 16; i++) {
		if (*(int*) (base + i * 4) != -1) {
			cut_AssignCombatUnitOrder(rec, gm_LookupEntityRecordIn32SlotTable(*(int*) (base + i * 4)));
		}
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* --- cut_AssignIdleCombatOrders.c --- */
/* ADDRESS: GOLDTL 0x004d4180 */
void cut_AssignIdleCombatOrders(char* team)
{
	char* teamSlot;
	int* base;
	int i;
	char* unit;
	ent2c* unitSlot;

	teamSlot = 0;
	for (i = 0; i < ((unsigned char*) cut_ActiveBattleContext)[0x30]; i++) {
		if (*(int*) (((unsigned char*) cut_ActiveBattleContext) + 0x34 + i * 4) == *(int*) (team + 4)) {
			teamSlot = cut_ParticipantSlots + i * 0x35c;
			break;
		}
	}
	if (team == ((char*) cut_CombatDefenderEntity)) {
		base = (int*) (((unsigned char*) cut_ActiveBattleContext) + 0xc0);
	}
	else {
		base = (int*) (((unsigned char*) cut_ActiveBattleContext) + 0x80);
	}
	for (i = 0; i < 16; i++) {
		if (base[i] == -1) {
			continue;
		}
		unit = gm_LookupEntityRecordIn32SlotTable(base[i]);
		if (unit == 0) {
			continue;
		}
		unitSlot = (ent2c*) gm_FindOrCreateEntitySlot(teamSlot, unit);
		if (unitSlot->f8 == 1 || cm_GetCommandStatus(unitSlot->f8) != 0) {
			unitSlot->f8 = -1;
			if (unitSlot->f4 == 0 &&
				*(int*) (*(char**) (((ENTITY_SLOT*) unit)->character_instance.p + 0x34) + 0x218) != 1) {
				cut_AssignCombatUnitOrder(teamSlot, unit);
			}
		}
	}
}
#endif

/* --- cut_AssignCombatUnitOrder.c --- */
/* ADDRESS: GOLD 0x004d3120 */
/* ADDRESS: GOLDTL 0x004d4250 */
/* ADDRESS: GOLDDETL 0x004c1470 */
/* ADDRESS: GOLDDE 0x004d3120 */
void cut_AssignCombatUnitOrder(char* rec, char* e)
{
	char* obj;
	char* map;
	unsigned int grid_x;
	float sampled_height;
	unsigned int grid_z;
	if (!e || !((ENTITY_SLOT*) e)->character_instance.p ||
		(e[8] && *(int*) (*(char**) (((ENTITY_SLOT*) e)->character_instance.p + 0x34) + 0x218) != 1)) {
		switch (((ENTITY_SLOT*) e)->f_1c4) {
		case 0:
			obj = (char*) gm_GetEquippedCombatGear(e);
			if (*(int*) (obj + 0x58) == 1 || *(int*) (obj + 0x58) == 2) {
				if (*(int*) (gm_FindEntityActiveItem(e) + 0x20) <= 0) {
					break;
				}
			}
			if (*(int*) (obj + 0x58) == 2) {
				map = *(char**) ((char*) d3_ActiveScene + 0xb0);
				if (d3sm_3D2SuperMap(
						(float*) map,
						(float*) (*(char**) (((ENTITY_SLOT*) e)->character_instance.p + 0x34) + 0x4c),
						(int*) &grid_x,
						(int*) &grid_z,
						&sampled_height
					)) {
					obj = (char*)
						gm_FindBestCombatCell(e, grid_x, grid_z, (500.0f / *(float*) (map + 0x10)), &grid_x, &grid_z);
					if (obj != 0) {
						cut_AssignTargetOrder(rec, e, 0, grid_x, grid_z);
						return;
					}
				}
			}
			else {
				obj = (char*) cut_FindCombatTarget(e);
				if (obj != 0) {
					cut_AssignTargetOrder(rec, e, obj, 0, 0);
					return;
				}
			}
			break;
		case 5:
			obj = d3_FindNearestEscapeNode(e);
			if (obj != 0) {
				gm_IssueEscapeOrder(rec, e, obj);
				return;
			}
			break;
		case 1:
			obj = d3_FindNearestEnemyWare(e);
			if (obj != 0) {
				he_QueueTradeWareCommand(rec, e, obj);
				return;
			}
			break;
		case 2:
			obj = d3_FindNearestConquerNode(e);
			if (obj != 0) {
				cut_AssignConquerTarget(rec, e, obj);
				return;
			}
			break;
		case 4:
			cut_AssignGuardOrder(rec, e);
			return;
		case 3:
			cut_SendExitSlotCommand(rec, e);
			break;
		}
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* --- cut_UpdateCombatTeamOrders.c --- */
/* ADDRESS: GOLDTL 0x004d4430 */
void cut_UpdateCombatTeamOrders(COMBAT_TEAM* team)
{
	int i;
	int attack;
	int* members;
	char* unit;
	char* target;
	char* node;
	COMBAT_ORDER* order;
	int map;
	int col;
	int row;
	float height;
	float pos[4]; /* native frame has one more word than three floats */

	if (cut_DuelTurnCounter < 1) {
		return;
	}
	for (i = 0; i < 16; i++) {
		if (cut_DuelTurnCounter > 1) {
			if (team->orders[i].kind == 3 || team->orders[i].kind == 4) {
				continue;
			}
			if (team->orders[i].kind == 2) {
				if (gm_LookupEntityRecordIn32SlotTable(team->orders[i].target)[8] == 0) {
					team->orders[i].id = -1;
					team->orders[i].kind = 0;
				}
			}
			else {
				team->orders[i].id = -1;
				team->orders[i].kind = 0;
			}
		}
		else {
			team->orders[i].id = -1;
			team->orders[i].kind = 0;
		}
	}

	if (cut_ActivePlayerEntity == cut_CombatDefenderEntity) {
		members = (int*) ((char*) cut_ActiveBattleContext + 0xc0);
	}
	else {
		members = (int*) ((char*) cut_ActiveBattleContext + 0x80);
	}
	for (i = 0; i < 16; i++) {
		if (members[i] == -1) {
			continue;
		}
		unit = gm_LookupEntityRecordIn32SlotTable(members[i]);
		gm_FindOrCreateEntitySlot(team, unit);
		attack = 1;
		if ((int) (gm_GetEntityHealthRatio(unit) * 100.0) < 20 && (unsigned short) gm_RandomMod(100) > 30) {
			attack = 0;
		}
		if (attack) {
			target = cut_FindCombatTarget(unit);
			if (target != 0) {
				order = (COMBAT_ORDER*) gm_FindOrCreateEntitySlot(team, unit);
				order->id = ((ENTITY_SLOT*) unit)->entity_id.s32;
				order->kind = 2;
				order->target = *(int*) (target + 4);
			}
		}
		else {
			map = *(int*) (d3_ActiveScene + 0xb0);
			node = d3_FindNearestEscapeNode(unit);
			d3_TransformPoint(node, node + 0x4c, pos);
			if (d3sm_3D2SuperMap((float*) map, pos, &col, &row, &height) == 0) {
				order = (COMBAT_ORDER*) gm_FindOrCreateEntitySlot(team, unit);
				order->id = ((ENTITY_SLOT*) unit)->entity_id.s32;
				order->kind = 3;
				order->target = col;
				order->target_y = row;
			}
		}
	}
}

/* --- cut_RunCombatTickLoop.c --- */
/* ADDRESS: GOLDTL 0x004d45c0 */
void cut_RunCombatTickLoop(int dur)
{
	int start;

	start = cut_CurrentTick;
	if (main_RunFrameLoop(cut_RunCombatTickLoop, 0x7d6c6) != 0) {
		do {
			d3_UpdateCameraAtScreenEdges();
			cut_UpdateCombatHoverTarget();
			cut_UpdateActiveBombs();
			d3_UpdateMineExplosions();
			if (io_RightButtonReleased != 0 || cut_CurrentTick >= start + dur) {
				d2_DialogCloseRequested = 1;
			}
			cut_UpdateCombatEffects();
		} while (main_RunFrameLoop(cut_RunCombatTickLoop, 0x7d6c6) != 0);
	}
}

/* --- cut_RunBattleFrameLoop.c --- */
/* ADDRESS: GOLDTL 0x004d4640 */
void cut_RunBattleFrameLoop(char* context)
{
	struct BATTLE_UNIT_SLOT* s;
	ENTITY_SLOT* r;
	int busy;
	int i;

	while (cut_CombatCancelledEntity == 0 && main_RunFrameLoop(cut_RunBattleFrameLoop, 0x7d6c6) != 0) {
		d3_UpdateCameraAtScreenEdges();
		busy = 0;
		for (i = 0; i < 16; i++) {
			s = (struct BATTLE_UNIT_SLOT*) (context + 0x94) + i;
			if (s->active != 0 && s->id != -1) {
				r = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(s->id);
				if (r != 0 && r->character_instance.p != 0 && *(int*) (r->character_instance.p + 0x128) != 0) {
					busy = 1;
					break;
				}
			}
		}
		if (cut_UpdateActiveBombs() != 0) {
			busy = 1;
		}
		if (d3_UpdateMineExplosions() != 0) {
			busy = 1;
		}
		cut_UpdateCombatEffects();
		if (busy == 0) {
			d2_DialogCloseRequested = 1;
		}
	}
}
#endif

/* --- ch_RunDeathFallAction.c --- */
/* ADDRESS: GOLDTL 0x004d4700 */
/* ADDRESS: GOLDDETL 0x004c1650 */
/* ADDRESS: GOLDDE 0x004d3300 */
/* ADDRESS: GOLD 0x004d3300 */
int ch_RunDeathFallAction(char* e)
{
	float rot[3];
	int h;

	rot[0] = 0.0f;
	rot[1] = 0.0f;
	rot[2] = 0.0f;
	rot[1] = cut_RandMod(0x168) * 3.1415927f * 0.005555555555555556;
	sb_PlayVoice(0, "Koerperfaellt", 1, 63, 127, 0, 0);
	h = d3_CreateSceneModelObject(0, *(char**) (*(char**) (e + 0x14) + 0x34) + 0x4c, rot, "ub_Blutlache");
	return d3_ApplyObjectAnimation(h, "sonstiges\\ub_Blutlache.baf", 0x12);
}

/* --- gm_ResolveDuelHit.c --- */
/* ADDRESS: GOLDTL 0x004d4950 */
/* ADDRESS: GOLDDETL 0x004c18a0 */
/* ADDRESS: GOLDDE 0x004d3550 */
/* ADDRESS: GOLD 0x004d3550 */
void gm_ResolveDuelHit(int action_context)
{
	char* attacker;
	unsigned short* target;
	WEAPON_SPEC* attacker_weapon;
	WEAPON_SPEC* target_weapon;
	int weapon_in_range;
	int hit_timer;
	char animations[2][0x20] = {"kampf/arm_greifen", "kampf/bauch_greifen"};
	char message[0x100];
	int active_item;
	int animation_action;
	int sound_roll;

	attacker = *(char**) (action_context + 0x180);
	target = *(unsigned short**) (action_context + 0x17c);
	hit_timer = *(int*) (action_context + 0x184);
	weapon_in_range = 1;
	target_weapon = gm_GetEquippedCombatGear((char*) target);
	attacker_weapon = gm_GetEquippedCombatGear(attacker);
	d3sm_GetObjectSuperMap((char*) *(int*) ((char*) target + 0x184));
	if (!attacker_weapon ||
		attacker_weapon->f_c <
			gm_CalcEntityFlatDistance(attacker, (char*) *(unsigned int*) (*(int*) ((char*) target + 0x184) + 0x34))) {
		hit_timer = 0;
		weapon_in_range = 0;
	}
	if (*(int*) ((char*) cut_ActivePlayerEntity + 4) == cut_CombatActive &&
		(attacker_weapon->f_58 == 1 || attacker_weapon->f_58 == 2)) {
		active_item = (int) gm_FindEntityActiveItem(attacker);
		if (active_item) {
			int cleared_item_state;
			cleared_item_state = -1;
			cm_BeginPacketFieldDelta((char*) active_item, *(int*) (active_item + 2));
			cm_AppendPacketFieldValue(4, 1, (active_item - (int) cm_PacketDeltaBase) + 0x20, &cleared_item_state);
			cm_RequestChangeAttribute();
		}
	}
	if (hit_timer) {
		sound_roll = cut_RandMod(10);
		if (*(unsigned short**) ((char*) target + 0x16c) == *(unsigned short* volatile*) &cut_CombatDefenderEntity) {
			d3_ScheduleActionTimer((char*) target, hit_timer, 1);
		}
		else {
			d3_ScheduleActionTimer((char*) target, hit_timer, 2);
		}
		if (sound_roll > 8) {
			if (*(int*) (action_context + 0x188) != *(int*) ((int) cut_CombatDefenderEntity + 4)) {
				d3snd_QueueSound(*target, cut_AttackerPainSampleBank, "_K_C2C_SCHMERZ", -1, 500);
			}
			else {
				d3snd_QueueSound(*target, cut_DefenderPainSampleBank, "_K_C2C_SCHMERZ", -1, 500);
			}
		}
		else if (sound_roll > 5) {
			sb_PlayVoice((char*) 0, "Schmerzschrei", 1, 0x3f, 0x7f, 0, 0);
		}
	}
	if (!*((char*) target + 8)) {
		return;
	}
	if (!attacker[8]) {
		return;
	}
	if (!weapon_in_range) {
		return;
	}
	if (attacker_weapon->f_0 == 0x156 || attacker_weapon->f_0 == 0x158) {
		if (hit_timer) {
			sb_PlayVoice(0, "Treffer", 1, 0x3f, 0x7f, 0, 0);
		}
		else {
			sb_PlayVoice(*(char**) cut_SwordSampleBank, "Daneben_s", 1, 0x3f, 0x7f, 0, 0);
		}
	}
	else if (attacker_weapon->f_0 == 0x154 || attacker_weapon->f_0 == 0x16e || attacker_weapon->f_0 == 0x172) {
		if (hit_timer) {
			sb_PlayVoice(0, "Treffer", 1, 0x3f, 0x7f, 0, 0);
		}
		else {
			sb_PlayVoice(*(char**) cut_DaggerSampleBank, "Daneben_s", 1, 0x3f, 0x7f, 0, 0);
		}
	}
	else if (attacker_weapon->f_0 == 0x15e) {
		sb_PlayVoice(*(char**) cut_PistolSampleBank, "schuss_s", 1, 0x3f, 0x7f, 0, 0);
	}
	else {
		if (attacker_weapon->f_0 == 0x160) {
			if (!hit_timer) {
				goto draw;
			}
		}
		else if (attacker_weapon->f_0) {
			goto draw;
		}
		sb_PlayVoice(0, "Treffer", 1, 0x3f, 0x7f, 0, 0);
	}
draw:
	if (cut_HandleUnitDefeat((char*) target)) {
		return;
	}
	if (hit_timer) {
		d3_SpawnBlutEffect(
			*(unsigned int*) (*(int*) ((char*) target + 0x184) + 0x34),
			0x40,
			0x3e800000,
			0x3dcccccd,
			0x3e0f5c29,
			0x425c0000
		);
		animation_action = *(int*) (*(int*) ((char*) target + 0x184) + 0x128);
		if (!animation_action || *(char*) (animation_action + 9) == ';') {
			ch_CancelActionQueue((char*) *(int*) ((char*) target + 0x184));
			ch_NewAnimationAction(*(unsigned int*) ((char*) target + 0x184), animations[cut_RandMod(2)], 1, 1.4f);
		}
		if (attacker_weapon->f_0 == 0x16e) {
			*((char*) target + 8) = 4;
			io_FormatTextBuffer(message, 0x1188, target_weapon->f_54, *target);
			d2_ShowStatusBanner(message);
			return;
		}
	}
	else {
		animation_action = *(int*) (*(int*) ((char*) target + 0x184) + 0x128);
		if (!animation_action || *(char*) (animation_action + 9) == ';') {
			ch_CancelActionQueue((char*) *(int*) ((char*) target + 0x184));
			if (attacker_weapon->f_0 != 0x15e && attacker_weapon->f_0 != 0x160) {
				ch_NewAnimationAction(*(unsigned int*) ((char*) target + 0x184), "kampf/stich_abwehr", 1, 1.4f);
				return;
			}
			ch_NewAnimationAction(*(unsigned int*) ((char*) target + 0x184), "kampf/ausweichen_seite", 1, 1.4f);
			return;
		}
	}
}

/* --- cut_FinishBombThrow.c --- */
/* ADDRESS: GOLDTL 0x004d4d80 */
/* ADDRESS: GOLDDETL 0x004c1cd0 */
/* ADDRESS: GOLDDE 0x004d3980 */
/* ADDRESS: GOLD 0x004d3980 */
void cut_FinishBombThrow(char* a0)
{
#if defined(REBREW_GOLD)
#define CUT_BOMB_SAMPLE_NAME "ZuendschnurBrennt_l_01"
#elif defined(REBREW_GOLDDETL)
#define CUT_BOMB_SAMPLE_NAME ((int) "ZuendschnurBrennt_l_01")
#else
#define CUT_BOMB_SAMPLE_NAME ((int) "ZuendschnurBrennt_l_01")
#endif
	char* obj;
	WEAPON_SPEC* rec;
	char* e;

	obj = *(char**) (a0 + 0x180);
	rec = gm_GetEquippedCombatGear(obj);
	d3_SpawnBombObject((char*) (*(int*) (*(int*) (obj + 0x184) + 0x34) + 0x4c));
	sb_PlayVoice((void*) cut_BombSampleBank, (char*) CUT_BOMB_SAMPLE_NAME, 3, 0x3f, 0x7f, 0, 0);
	if (*(int*) ((char*) cut_ActivePlayerEntity + 4) == cut_CombatActive) {
		if (rec->f_58 == 1 || rec->f_58 == 2) {
			e = gm_FindEntityActiveItem(obj);
			if (e != 0) {
				int v = -1;

				cm_BeginPacketFieldDelta(e, ((OBJECT_INSTANCE*) e)->entity_id.s32);
				cm_AppendPacketFieldValue(4, 1, (int) e - (int) cm_PacketDeltaBase + 0x20, &v);
				cm_RequestChangeAttribute();
			}
		}
	}
#undef CUT_BOMB_SAMPLE_NAME
}

/* --- cut_FinishPotThrow.c --- */
/* ADDRESS: GOLD 0x004d3a30 */
/* ADDRESS: GOLDTL 0x004d4e30 */
/* ADDRESS: GOLDDETL 0x004c1d80 */
/* ADDRESS: GOLDDE 0x004d3a30 */
void cut_FinishPotThrow(char* e)
{
	char* o;
	char* q;

	o = *(char**) (e + 0x17c);
	if (*(int*) (((char*) cut_ActivePlayerEntity) + 4) == cut_CombatActive) {
		q = gm_FindEntityActiveItem(o);
		if (q != 0) {
			int v = -1;

			cm_BeginPacketFieldDelta(q, ((OBJECT_INSTANCE*) q)->entity_id.s32);
			cm_AppendPacketFieldValue(4, 1, q - cm_PacketDeltaBase + 0x20, &v);
			cm_RequestChangeAttribute();
		}
	}
	cut_SpawnBombThrow(*(char**) (*(char**) (o + 0x184) + 0x34) + 0x4c, *(int*) (e + 0x180), *(int*) (e + 0x184));
}

/* --- ch_HideAttachedCharacter.c --- */
/* ADDRESS: GOLD 0x004d3ac0 */
/* ADDRESS: GOLDTL 0x004d4ec0 */
/* ADDRESS: GOLDDETL 0x004c1e10 */
/* ADDRESS: GOLDDE 0x004d3ac0 */
void ch_HideAttachedCharacter(char* entity)
{
	ch_SetVisible(*(int*) (*(int*) (entity + 0x17c) + 0x184), 0);
}

/* --- cut_ResolveCombatWinner.c --- */
typedef struct COMBAT_WORLD {
	char pad00[0x80];
	int listA[16]; /* +0x80 */
	int listB[16]; /* +0xc0 */
} COMBAT_WORLD;

typedef struct CUTSCENE_ENTITY_SLOT {
	int id;
	int f4;
	char pad8[0x24];
} CUTSCENE_ENTITY_SLOT; /* SIZE 0x2c */

#ifdef REBREW_GOLD
#define COMBAT_FLAG_OWNER_OFF 0x200
#else
#define COMBAT_FLAG_OWNER_OFF 0x204
#endif

/* ADDRESS: GOLDTL 0x004d4f30 */
/* ADDRESS: GOLDDETL 0x004c1e80 */
/* ADDRESS: GOLDDE 0x004d3b30 */
char* cut_ResolveCombatWinner(COMBAT_WORLD* world)
{
	int countA;
	int nB;
	int countB;
	int countC;
	char* result;
	int i;
	int n;
	int* p;
	char* rec;
	CUTSCENE_ENTITY_SLOT slot;
	CUTSCENE_ENTITY_SLOT* src;
	float out[4];

	result = 0;
	countC = 0;
	countB = 0;
	if (cut_CombatCancelledEntity != 0) {
		return (char*) cut_CombatCancelledEntity;
	}

	countA = 0;
	for (i = 0; i < 0x10; i++) {
		if (world->listA[i] != -1) {
			rec = (char*) gm_LookupEntityRecordIn32SlotTable(world->listA[i]);
			if (rec[8] != 0 && rec[8] != 4 && *(int*) (*(int*) (*(int*) (rec + 0x184) + 0x34) + 0x218) != 1) {
				countA++;
			}
		}
	}

	nB = 0;
	for (i = 0; i < 0x10; i++) {
		if (world->listB[i] != -1) {
			rec = (char*) gm_LookupEntityRecordIn32SlotTable(world->listB[i]);
			if (rec[8] != 0 && rec[8] != 4 && *(int*) (*(int*) (*(int*) (rec + 0x184) + 0x34) + 0x218) != 1) {
				nB++;
			}
		}
	}

	if (nB <= 0) {
		result = (char*) cut_CombatDefenderEntity;
	}
	else if (countA <= 0) {
		result = (char*) cut_CombatAttackerEntity;
	}

	i = 0;
	if (cut_CombatUnitCount > 0) {
		do {
			if (strstr(d3_CombatFlagObjects[i], "sp_CONQUER") != 0) {
				d3_TransformPoint(d3_CombatFlagObjects[i], d3_CombatFlagObjects[i] + 0x4c, out);
				countB++;
				rec = *(char**) (d3_CombatFlagObjects[i] + COMBAT_FLAG_OWNER_OFF);
				if (rec != 0 && *(int*) (rec + 0x16c) == *(int*) &cut_CombatDefenderEntity) {
					countC++;
				}
			}
			i++;
		} while (i < cut_CombatUnitCount);
		if (countB != 0 && countC == countB) {
			result = (char*) cut_CombatAttackerEntity;
		}
	}

	if (result != 0) {
		i = 0;
		i = 0;
		n = *(unsigned char*) ((char*) cut_ActiveBattleContext + 0x30);
		if (n > 0) {
			p = (int*) ((char*) cut_ActiveBattleContext + 0x34);
			do {
				if (*p != -1) {
					break;
				}
				i++;
				p++;
			} while (i < n);
		}
		src = gm_FindOrCreateEntitySlot(cut_ParticipantSlots + i * 0x35c, result);
		slot = *src;
		slot.id = *(int*) (result + 4);
		slot.f4 = 5;
		cm_SendUpdateCutsceneEntitySlot(*(int*) (cut_ParticipantSlots + i * 0x35c + 0x10), &slot);
	}
	return result;
}
#undef COMBAT_FLAG_OWNER_OFF

/* --- gm_TransferAndSellAssets.c --- */
/* ADDRESS: GOLD 0x004d3d10 */
/* ADDRESS: GOLDTL 0x004d5110 */
/* ADDRESS: GOLDDETL 0x004c2060 */
/* ADDRESS: GOLDDE 0x004d3d10 */
int gm_TransferAndSellAssets(char* bld1, char* bld2, char* entity, char* otherEntity)
{
	char* p1;
	OBJECT_INSTANCE* p2;
	OBJECT_INSTANCE* match;
	int v;
	int delay;

	p1 = gm_QueryEntities(*(int*) (bld2 + 0x5d), 2, 6, 0, 0x116);
	p2 = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (bld1 + 0x5d), 2, 6, 0, 0x2a);
	v = gm_AccumulateTyped2(otherEntity);
	v = v < 0 ? 0 : v;
	if (v >= 0x9c400) {
		v = 0x9c400;
	}
	v = (((double) cut_RandMod(0x32) * 0.001 + 0.07) * v);
	cm_RequestMoveCredits(*(int*) (entity + 4), *(int*) (otherEntity + 4), gm_ActiveTownIndex, v);
	if (p2 != 0 && p1 != 0) {
		match = (OBJECT_INSTANCE*) gm_QueryEntities(p2->children, 1, 5);
		while (match != 0) {
			delay = (((double) (cut_RandMod(0x14) + 0x50) * 0.01) * match->quantity);
			if (delay < 1) {
				delay = 1;
			}
			cm_SendSellObjekt(
				*(int*) (p1 + 2),
				p2->entity_id.s32,
				(unsigned int) (unsigned short) match->type.s16,
				delay,
				gm_ActiveTownIndex,
				0
			);
			v = (gm_GetSeasonPrice(match->type.u16, gm_ActiveTownIndex) * delay + v);
			match = gm_NextEntityQueryMatch();
		}
	}
	p1 = (char*) gm_GetEntityTableEntry(entity);
	if (p1 != 0) {
		*(int*) (p1 + 0x1c) += v;
	}
	return v;
}

/* --- cut_PlunderBuildingCarts.c --- */
/* Sums the price of the entities resolved from a building's three linked
 * entries and books the result on the player's record. */
/* ADDRESS: GOLD 0x004d3ea0 */
/* ADDRESS: GOLDTL 0x004d52a0 */
/* ADDRESS: GOLDDETL 0x004c21f0 */
/* ADDRESS: GOLDDE 0x004d3ea0 */
int cut_PlunderBuildingCarts(int* cutscene, char* building, int* attacker, int unusedDefender, float scale)
{
	int total;
	int i;
	int soldQty;
	float v;
	char* rec;
	char* ent;
	int* p;

	total = 0;
	if (cut_CombatDefenderEntity == 0 || cut_CombatAttackerEntity == 0) {
		return 0;
	}
	rec = gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x116);
	p = (int*) ((char*) cutscene + 0x100);
	for (i = 3; i != 0; i--) {
		if (*p != -1) {
			ent = gm_QueryEntities(0, 2, 7, 1, *p);
			ent = gm_QueryEntities(*(int*) (ent + 0x14), 1, 0, 0x1dd);
			ent = gm_QueryEntities(*(int*) (ent + 0x14), 1, 5);
			while (ent != 0) {
				gm_ResolveParentEntity((short*) ent);
				v = (float) *(int*) (ent + 0xe) * scale;
				if (1.0f > v) {
					v = 1.0f;
				}
				soldQty = v;
				if (rec != 0) {
					cm_SendSellObjekt(
						((OBJECT_INSTANCE*) rec)->entity_id.s32,
						*(int*) (ent + 6),
						*(unsigned short*) ent,
						soldQty,
						gm_ActiveTownIndex,
						0
					);
				}
				else {
					cm_SendSellObjekt(-1, *(int*) (ent + 6), *(unsigned short*) ent, soldQty, gm_ActiveTownIndex, 0);
				}
				total =
					(gm_GetSeasonPrice(*(unsigned short*) ent, gm_ActiveTownIndex) * (float) soldQty + (float) total);
				ent = (char*) gm_NextEntityQueryMatch();
			}
			if (rec == 0) {
				total = ((double) total * 0.5);
				cm_RequestMoveCredits(attacker[1], -1, gm_ActiveTownIndex, total);
			}
			ent = (char*) gm_GetEntityTableEntry((char*) cut_CombatDefenderEntity);
			if (ent != 0) {
				*(int*) (ent + 0x1c) += total;
			}
		}
		p++;
	}
	return total;
}

/* --- cut_GetBuildingCombatType.c --- */
typedef struct {
	char type;
	char pad[0x24c];
} Tile;
/* SIZE 0x24d */

/* ADDRESS: GOLDDETL 0x004c23a0 */
/* ADDRESS: GOLDDE 0x004d4050 */
int cut_GetBuildingCombatType(unsigned char* building)
{
	BUILDING_PROTOTYPE* tile;

	tile = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[building[0]];
	if (((char) tile->category) == 0x13) {
		return 0;
	}
	if (((char) tile->category) == 0x10) {
		return 1;
	}
	return ((char) tile->category) == 4 ? 2 : 0;
}
