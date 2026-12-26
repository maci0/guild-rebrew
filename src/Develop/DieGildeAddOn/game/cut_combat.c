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
#include <stdio.h>
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/ch_action_record.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/cut_entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/Msx/client_sound.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format on */

extern int cut_BombSampleBank;
#if defined(REBREW_GOLD)
extern int cut_CombatCancelledEntity;
#endif
extern char* d3_CombatFlagObjects[]; /* 0x9b9e40, object pointer table */
extern char* d2_CurrentWindow;
extern char str_empty[];
extern char g_9b4908[];
extern int d2_CombatTurnTimerGaugeId;
extern int d2_CombatSpecialActionBtnId;
extern char d2_CombatUnitCardFormId[];
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern int g_772f2c;
extern int g_772e9c;
extern char* g_772eb4;
#endif
extern int d2_SharedTempX;
extern int d2_SharedTempY;
extern int gm_TaskProgressCounter;
#if defined(REBREW_GOLD)
extern int cut_CombatResolved;
extern int cut_PlunderedAmount;
extern int cut_SkipMode;
extern char io_LastKeyScancode;
#endif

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
unsigned short gm_RandomMod(int max);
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
void cut_FinishBombThrow(char* action_context)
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

	obj = *(char**) (action_context + 0x180);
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

/* ========================================================================
 * Appended combat tail (GOLDTL 0x004d5490..0x004d9f20)
 * ======================================================================== */

#if defined(REBREW_GOLD)
#ifndef COMBAT_D2_CONTROL_TL_DEFINED
#define COMBAT_D2_CONTROL_TL_DEFINED
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[0x46];
	int value_06c;
	char pad60[0x14];
	short font;
	char pad76[0x2ec - 0x76];
} D2_CONTROL_TL;
#endif
#endif

typedef struct {
	int v[9];
} blk24;
/* SIZE 0x24 */

typedef struct COMBAT_CUTSCENE_DLG {
	char pad0[0xc];
	int rec;
	char pad10[4];
	int actor;
	char pad18[0x1c];
	int first;
	int second;
	char pad3c[0x40];
	unsigned char flags;
	char pad7d[3];
	int list_a[16];
	int list_b[16];
	int list_c[3];
	int owner;
} COMBAT_CUTSCENE_DLG;

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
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
#endif

/* Prototypes for tail functions not already declared in included headers */
int d2_AddElementToWindow(int x, int y, int id, int win);
void d2_SetLabelText(int, char*);
int gm_GetScaledEntitySkill(char*, int);
void d2_DrawSegmentedBar(int, int, int, int);
void d2_SetElementScale(int, int);
int d2_LoadForm(int, int, char*);
void d2_CenterForm(int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void* gm_StartFilteredEntitySearch(int, int, int);
int cut_GetBuildingCombatType(unsigned char* building);
int gm_SearchTable67(int);
int gm_FindRecordById(int);
int gm_CalcEntityInventoryStats(char*, int*);
int d2_GetWindowListItem(int, int, int);
void d2_DestroyForm(int);
void d2_SetMouseTooltip(char*);
char* gm_LookupEntityRecordById(int);
void gm_CheckCombatGearWear(char*);
short* gm_ResolveParentEntity(short* entity);
void gm_IncrementMissionActionCount(char*, int);
void cm_SendSetGebBesitzer(int, int, int);
int gm_MapEntityStatRange(int);
void cm_RequestCopyEntityData(int, int, int, int);
int gm_ConvertUnitsToAmount(int, unsigned char);
int gm_MapBuildingCatToGuildSlot(int);
int gm_CheckStatLevel(int, int);
void gm_AdjustGebaeudeCondition(char*, int);
void he_SendCmdMessage(char*, char*, char*, char*);
int cut_GetRandSeed(void);
void cut_SetRandSeed(int);
float gm_ApplyEntityHealthDelta(unsigned short, int);
void cut_SetupBattleArena(COMBAT_CUTSCENE_DLG*);
void d3_BlendSceneLightingPreset(int, int, float, int);
void cm_AppendCommandSyncField(int, int, int, int*);
unsigned int cut_RunCombatStartDialog(int dialogState);
void cut_RunTurnRound(unsigned char* cutscene, int id);
void d2_ShowCombatEndCutscene(COMBAT_CUTSCENE_DLG*);
int gm_TransferAndSellAssets(char* bld1, char* bld2, char* entity, char* otherEntity);
int cut_PlunderBuildingCarts(int* cutscene, char* building, int* attacker, int unusedDefender, float scale);
int cm_SendUpdateCutsceneEntitySlot(int slotId, void* payload);
int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, unsigned int text, unsigned int windowId);
int d2_AddWindowValueGauge(
	int x,
	int y,
	int barLength,
	int value,
	unsigned int maxValue,
	int resourceId,
	int flags,
	unsigned int win
);
float gm_GetEntityHealthRatio(char* ent);
void d3_TransformPoint(char* node, char* pt, float* out);
char d3sm_3D2SuperMap(float* tex, float* pt, int* outx, int* outy, float* out);
CH_ACTION_RECORD* ch_CreateQueuedAction(char*, void (*)(int), int, int, int);
char* ch_CreateAction(char*, int, ...);
int ch_QueuePlayAnimation(char*, char*, int);
int gm_FindBestBalancedTile(char*, int, int, int, unsigned int*, unsigned int*);
void gm_ResolveDuelHit(int action_context);
void cut_FinishBombThrow(char* action_context);
void cut_FinishPotThrow(char* e);
void d3_ApplyWorldTransformToObject(int, char*, char*);
void d3_SetObjectVisible(int, int);
char SelectTextureSet(void*, void*, unsigned char, char);
int cm_GetCommandStatus(int);
void cm_RequestChangeBits(int, int, int, int, int);
int cm_RequestChTalkAction(char*, int, int, char*);
int cm_SendCutCommand55(void*, int, void*);
int gm_FindNearestWalkableTile(int, int, int*, int*);
int gm_HasActiveSpecialObject(void*, int);
void d3_GridPointToWorld(int, int, int, float*);
float gm_GetEntityGridDistance(void*, int, int);
int gm_EntitiesDifferByOwnerPtr(char*, char*);
int cm_SendCutCommand51(int, void*);
void ch_SetAnimationPaused(void*, int);
void d2_InitCombatHud(void);
void d2_UpdateCombatFrame(char* rec);
void gm_UpdateTaskProgress(char* kontext);
void cut_RunTacticalCombat(int arg);

/* --- d2_DrawPartyStoreItems.c --- */

#pragma pack(push, 1)
typedef struct CombatStoreItem {
	unsigned short id;
	char pad2[0xa - 2];
	int owner;
	int count;
} CombatStoreItem;
#pragma pack(pop)

typedef struct CombatStoreGroup {
	char pad0[0x14];
	int first;
} CombatStoreGroup;

typedef struct CombatStoreParty {
	char pad0[0x100];
	int stores[3];
} CombatStoreParty;

/* ADDRESS: GOLDDETL 0x004c23e0 */
/* ADDRESS: GOLDDE 0x004d4090 */
int d2_DrawPartyStoreItems(int x, int y, int mode)
{
	int n;
	int total;
	int k;
	int tx;
	int lbl;
	char text[0x100];
	CombatStoreItem* e;
	int px;
	int py;

	n = 0;
	total = 0;
	for (k = 0; k < 3; k++) {
		if (((CombatStoreParty*) cut_ActiveBattleContext)->stores[k] == -1) {
			continue;
		}
		e = (CombatStoreItem*) gm_QueryEntities(0, 2, 7, 1, ((CombatStoreParty*) cut_ActiveBattleContext)->stores[k]);
		e = (CombatStoreItem*) gm_QueryEntities(((CombatStoreGroup*) e)->first, 1, 0, 0x1dd);
		e = (CombatStoreItem*) gm_QueryEntities(((CombatStoreGroup*) e)->first, 1, 5);
		for (; e != 0; e = (CombatStoreItem*) gm_NextEntityQueryMatch()) {
			if (mode != 0 && (mode != 1 || e->owner != gm_LocalPlayerSlot) &&
				(mode != 2 || e->owner == gm_LocalPlayerSlot)) {
				continue;
			}
			px = x + n % 5 * 0x78;
			py = y + n / 5 * 0x60;
			d2_AddElementToWindow(px, py, 0x525, d2_CurrentWindowId);
			d2_AddElementToWindow(px, py, e->id + 0xdf, d2_CurrentWindowId);
			tx = px - 0x10;
			lbl = d2_ShowTxt(tx, py - 0xf, &(*str_empty), d2_CurrentWindowId);
			((D2_CONTROL_TL*) d2_Controls)[lbl].font = 0x56;
			((D2_CONTROL_TL*) d2_Controls)[lbl].width = 0x50;
			((D2_CONTROL_TL*) d2_Controls)[lbl].value_06c = 1;
			sprintf(text, "%i ", e->count);
			strcat(text, txt_TextEntries[16360]);
			d2_SetLabelText(lbl, text);
			lbl = d2_ShowTxt(tx, py + 0x34, &(*str_empty), d2_CurrentWindowId);
			((D2_CONTROL_TL*) d2_Controls)[lbl].font = 0x56;
			((D2_CONTROL_TL*) d2_Controls)[lbl].width = 0x50;
			((D2_CONTROL_TL*) d2_Controls)[lbl].value_06c = 1;
			io_FormatTextBuffer(text, "%T", (int) gm_GetSeasonPrice(e->id, gm_ActiveTownIndex) * e->count);
			d2_SetLabelText(lbl, text);
			total = (gm_GetSeasonPrice(e->id, gm_ActiveTownIndex) * e->count + total);
			n++;
		}
	}
	return total;
}

/* --- d2_DrawCombatParticipants.c --- */

#if defined(REBREW_GOLD)
typedef struct {
	char pad0[8];
	short f_c;
	char pada[6];
} CombatScreen;
#else
typedef struct {
	char pad0[0xc];
	int f_c;
} CombatScreen;
#endif
/* SIZE 0x10 */

/* ADDRESS: GOLDTL 0x004d5740 */
/* ADDRESS: GOLDDETL 0x004c2690 */
/* ADDRESS: GOLDDE 0x004d4340 */
void d2_DrawCombatParticipants(char* ids, int originX, int originY)
{
	char buf[0x100];
	int total;
	int i;
	int div;
	int id;
	int x;
	int y;
	int h;
	char* rec;
	int* p;
	float f;
	int v;

	total = 0;
	for (i = 0; i < 0x10; i++) {
		if (*(int*) (ids + i * 4) != -1) {
			total++;
		}
	}
	div = (((CombatScreen*) d2_CurrentWindow)->f_c - 0x30) / (total + 1);
	for (i = 0; i < 0x10; i++) {
		id = *(int*) (ids + i * 4);
		if (id == -1) {
			continue;
		}
		rec = gm_LookupEntityRecordIn32SlotTable(id);
		x = (i % 6 + 1) * div + originX;
		y = originY + (i / 6) * 100;
		d2_AddElementToWindow(x - 0x10, y, 0x5da, d2_CurrentWindowId);
		d2_AddElementToWindow(x - 4, y, ((ENTITY_SLOT*) rec)->target_id, d2_CurrentWindowId);
		f = gm_GetScaledEntitySkill(rec, 3);
		d2_DrawSegmentedBar(x, y + 0x3c, f, 0x4eb);
		h = d2_ShowTxt(x - 0x24, y - 0x11, str_empty, d2_CurrentWindowId);
		((D2_CONTROL_TL*) (d2_Controls))[h].width = 0x78;
		((D2_CONTROL_TL*) (d2_Controls))[h].value_06c = 1;
		((D2_CONTROL_TL*) (d2_Controls))[h].font = 0x56;
		io_FormatTextBuffer(
			buf,
			"%1N1 %i%",
			((ENTITY_SLOT*) rec)->entity_index.u16,
			(int) (gm_GetEntityHealthRatio(rec) * 100.0)
		);
		d2_SetLabelText(h, buf);
		p = (int*) gm_GetEquippedCombatGear(rec);
		if (p != 0 && *p != 0) {
			v = d2_AddElementToWindow(x + 0x28, y + 0xf, *p + 0xdf, d2_CurrentWindowId);
			d2_SetElementScale(v, -2);
		}
		if (rec[8] == 0) {
			v = -(((ENTITY_SLOT*) rec)->scale.f32);
			if (((ENTITY_SLOT*) rec)->f_24 == (float) v - 20.0) {
				d2_AddElementToWindow(x, y + 6, 0x3b, d2_CurrentWindowId);
			}
			else {
				d2_AddElementToWindow(x, y + 6, 0x37, d2_CurrentWindowId);
			}
		}
	}
}

/* --- cut_RunCombatStartDialog.c --- */

/* Record buffer filled by gm_CalcEntityInventoryStats: two counts, a per-entry value table,
 * the id table and the weight table. */
struct item_table {
	int count_a;
	int count_b;
	int values[16];
	unsigned short ids[16];
	int weights[16];
	int sum1;
	int sum2;
	int acc;
	int last;
};

/* Modal sub-dialog for picking the guard shift. The first block drives the
 * generic selection page, the second the concrete shift of one guard. */
#if defined(REBREW_GOLD)
#define COMBAT_START_ACCEPT_ACTION 0
#else
#define COMBAT_START_ACCEPT_ACTION 2
#endif

/* ADDRESS: GOLDTL 0x004d5940 */
/* ADDRESS: GOLDDETL 0x004c2890 */
/* ADDRESS: GOLDDE 0x004d4540 */
unsigned int cut_RunCombatStartDialog(int dialogState)
{
	char str[1024];
	char text[1024];
	struct item_table items;
	int total;
	int t;
	int win;
	unsigned int answer;
	int count;
	float v;
	int sel;
	int id;
	int rec;
	int k;
	int r;
	int n;
	int t4;
	int clicked;
	int* p;
	int i;

	answer = 1;
	count = 0;
	sel = 0;
	win = d2_LoadForm(0, 0, "cutscenes\\combat_start");
	d2_CenterForm(win, 3);
	cut_CombatResolved = 0;
	id = (int) gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (dialogState + 0x14));
	rec = (int) gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (dialogState + 0x10c));
	k = cut_GetBuildingCombatType((unsigned char*) rec);
	d2_SetForm(win, 1);
	if (*((char*) cut_CombatDefenderEntity + 2) == 6) {
		if (*(unsigned char*) (dialogState + 0x7c) & 2) {
			io_AppendText((char*) (0x1138), k + 0x1125, rec, *cut_CombatAttackerEntity, id);
			d2_SetForm(win, 2);
			sel = io_AppendText((char*) (0x113a), *cut_CombatAttackerEntity, id);
		}
		else if (*(unsigned char*) (dialogState + 0x7c) & 1) {
			p = (int*) (dialogState + 0x100);
			i = 3;
			do {
				if (*p != -1) {
					count += 1;
				}
				p++;
				i--;
			} while (i);
			v = gm_GetEntitySkill((char*) cut_CombatDefenderEntity, 3);
			io_AppendText((char*) (0x112e), rec, *cut_CombatAttackerEntity);
			d2_SetForm(win, 2);
			io_AppendText((char*) (0x112f), count, 0xc10);
			if (v >= 0.5) {
				if (*(int*) (dialogState + 0x110)) {
					io_AppendText((char*) (0x1134));
				}
				else {
					io_AppendText((char*) (0x1135));
				}
			}
			if (v >= 0.75) {
				t = gm_GetScaledEntitySkill((char*) cut_CombatAttackerEntity, 3);
				t = ((float) t * 0.023809524f);
				if (t > 4) {
					t = 4;
				}
				io_AppendText((char*) (0x1131), (t < 0 ? 0 : t) + 0x1128);
			}
			if (!*((char*) cut_CombatAttackerEntity + 9)) {
				sel = io_AppendText((char*) (0x1133), 0x1136);
			}
			else {
				sel = io_AppendText((char*) (0x1133), 0x1137);
			}
		}
		else if (*(unsigned char*) (dialogState + 0x7c) & 4) {
			io_AppendText((char*) (0x113b), rec, *cut_CombatAttackerEntity);
			d2_SetForm(win, 2);
			sel = io_AppendText((char*) (0x113c), *cut_CombatAttackerEntity, id);
		}
		d2_SetForm(win, 1);
		io_AppendText((char*) (0x1132));
		d2_DrawCombatParticipants((char*) (dialogState + 0xc0), 0, 0xb4);
		d2_GetWindowListItem(win, 2, sel);
		d2_GetWindowListItem(win, 2, sel + 1);
		t = main_RunFrameLoop((void*) cut_RunCombatStartDialog, 0x7d6c6);
		while (t) {
			if (io_RightButtonReleased) {
				d2_DialogCloseRequested = 1;
				cut_CombatResolved = 1;
				answer = 0;
			}
			if (d2_DialogButtonAction == COMBAT_START_ACCEPT_ACTION) {
				answer = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_DialogButtonAction == 1) {
				cut_CombatResolved = 1;
				answer = 0;
				d2_DialogCloseRequested = 1;
			}

			t = main_RunFrameLoop((void*) cut_RunCombatStartDialog, 0x7d6c6);
		}
	}
	if ((*(unsigned char*) (dialogState + 0x7c) & 1) && *((char*) cut_CombatAttackerEntity + 2) == 6 &&
		!cut_CombatResolved) {

		items.count_a = 0;
		total = 0;
		p = &items.count_b;
		sel = 0x2d;
		while (sel) {
			*p = 0;
			p++;
			sel--;
		}
		p = (int*) (dialogState + 0x100);
		i = 3;
		do {
			if (*p != -1) {
				count += 1;
			}
			p++;
			i--;
		} while (i);
		sel = *(int*) ((int) gm_QueryEntities(0, 2, 7, 1, *(int*) (dialogState + 0x100)) + 0x24);
		d2_SetForm(win, 1);
		io_AppendText((char*) ((int) &str_dollar_C));
		if (sel) {
			sel = gm_SearchTable67(*(unsigned int*) (sel + 0xb4));
			r = 0;
			p = (int*) (dialogState + 0xc0);
			i = 0x10;
			do {
				if (*p != -1) {
					r += 1;
				}
				p++;
				i--;
			} while (i);
			if (sel) {
				io_AppendText((char*) (0x113d), count, 0xc10, sel, *cut_CombatDefenderEntity, r);
			}
		}
		t = gm_GetScaledEntitySkill((char*) cut_CombatAttackerEntity, 3);
		t = ((float) t * 0.023809524f);
		if (t > 4) {
			t = 4;
		}
		if (*(int*) (dialogState + 0x110)) {
			io_AppendText((char*) (0x113e), (t < 0 ? 0 : t) + 0x1128);
		}
		else {
			io_AppendText((char*) (0x113f));
		}
		d2_DrawPartyStoreItems(0x10, 0x96, 0);
		p = (int*) (dialogState + 0x100);
		i = 3;
		do {
			if (*p != -1) {
				sel = gm_FindRecordById(*p);
				if (sel) {
					gm_CalcEntityInventoryStats((char*) sel, (int*) &items);
					sel = 0;
					if (0 < items.count_b) {
						do {
							total =
								(gm_GetSeasonPrice(items.ids[sel], gm_ActiveTownIndex) * (float) items.weights[sel] +
								 (float) total);
							sel++;
						} while (sel < items.count_b);
					}
				}
			}
			p++;
			i--;
		} while (i);
		d2_SetForm(win, 2);
		io_AppendText((char*) ((int) &str_dollar_C));
		t = io_AppendText((char*) (0x1141), (int) (total * 0.1), (int) (total * 0.5), (int) (total * 0.8));
		sel = d2_GetWindowListItem(win, 2, t);
		r = d2_GetWindowListItem(win, 2, t + 1);
		n = d2_GetWindowListItem(win, 2, t + 2);
		clicked = 0;
		p = (int*) (dialogState + 0x80);
		i = 0x10;
		do {
			if (*p != -1) {
				clicked += 1;
			}
			p++;
			i--;
		} while (i);
		t4 = d2_GetWindowListItem(win, 2, t + 3);
		if (!clicked) {
			d2_SetSlotVisibility(t4, 0);
		}
		t = main_RunFrameLoop((void*) cut_RunCombatStartDialog, 0x7d6c6);
		while (t) {
			if (io_RightButtonReleased) {
				d2_DialogCloseRequested = 1;
				answer = 0;
			}
			if (d2_DialogButtonAction != -1) {
				clicked = d2_CurrentElementId;
				if (clicked == t4) {
					d2_DialogCloseRequested = 1;
					answer = 1;
				}
				else if (clicked == sel || clicked == r || clicked == n) {
					count = 0;
					if (clicked == sel) {
						count = 10;
					}
					else if (clicked == r) {
						count = 0x32;
					}
					else if (clicked == n) {
						count = 0x5a;
					}
					if ((gm_RandomMod(0x5a) & 0xffff) + 10 <= count) {
						rec = (int) gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (dialogState + 0x10c));
						io_FormatTextBuffer(text, (char*) 0x1142);
						d2_ShowMessageBox(text, 0);
						d2_DialogCloseRequested = 1;
						answer = 0;
						cut_CombatResolved = 1;
						cut_PlunderedAmount = cut_PlunderBuildingCarts(
							(int*) cut_ActiveBattleContext,
							(char*) rec,
							(int*) cut_CombatDefenderEntity,
							(int) cut_CombatAttackerEntity,
							(float) count * 0.01
						);
					}
					else {
						io_FormatTextBuffer(str, (char*) 0x1143);
						d2_ShowMessageBox(str, 0);
						d2_DialogCloseRequested = 1;
						answer = 1;
					}
				}
			}
			t = main_RunFrameLoop((void*) cut_RunCombatStartDialog, 0x7d6c6);
		}
	}
	else if (
		(*(unsigned char*) (dialogState + 0x7c) & 1) && *((char*) cut_CombatAttackerEntity + 2) != 6 &&
		!cut_CombatResolved
	) {

		clicked = 0;
		p = (int*) (dialogState + 0x80);
		i = 0x10;
		do {
			if (*p != -1) {
				clicked += 1;
			}
			p++;
			i--;
		} while (i);
		if (!clicked || (gm_RandomMod(5) & 0xffff) > *(int*) (dialogState + 0x110)) {
			count = 0;
			t = gm_RandomMod(4) & 0xffff;
			if (t == 0) {
				count = 10;
			}
			else if (t == 1) {
				count = 0x5a;
			}
			else if (t >= 2) {
				count = 0x32;
			}
			if ((gm_RandomMod(0x5a) & 0xffff) + 10 <= count) {
				rec = (int) gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (dialogState + 0x10c));
				answer = 0;
				cut_CombatResolved = 1;
				cut_PlunderedAmount = cut_PlunderBuildingCarts(
					(int*) cut_ActiveBattleContext,
					(char*) rec,
					(int*) cut_CombatDefenderEntity,
					(int) cut_CombatAttackerEntity,
					(float) count * 0.01
				);
			}
			else {
				cut_PlunderedAmount = -1;
				answer = 1;
			}
		}
	}

	if (win != -1) {
		d2_DestroyForm(win);
	}
	return answer;
}

/* --- d2_ShowCombatEndCutscene.c --- */

#if defined(REBREW_GOLD)
#define COMBAT_END_CLOSE_ACTION 0
#else
#define COMBAT_END_CLOSE_ACTION 2
#endif

/* ADDRESS: GOLD 0x004d4d70 */
/* ADDRESS: GOLDTL 0x004d6170 */
/* ADDRESS: GOLDDETL 0x004c30c0 */
/* ADDRESS: GOLDDE 0x004d4d70 */
void d2_ShowCombatEndCutscene(COMBAT_CUTSCENE_DLG* ctx)
{
	int mode;
	char* winner;
	char* side;
	OBJECT_INSTANCE* rec;
	int screen;
	char small[0x100];
	char text_buf[0x400];
	char text_teil[0x400];
	char nachricht[0x800];
	int* id;
	int n;
	int tally;
	char* entity;
	char* aktuell;
	unsigned char flags;
	unsigned char kind;
	char* zeile_rec;
	int beruf;
	int i;
	int bonus;
	int choice;
	int warten;
	BUILDING_PROTOTYPE* proto;
	char* looked;
	char looked_kind;
	char* self;

	self = (char*) ctx;
	rec = 0;
	mode = 0;
	d2_SetMouseTooltip(str_empty);
	d2_ShowStatusBanner(str_empty);
	if (*(int*) (self + 0x10c) != -1) {
		entity = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
		rec = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x116);
		if (rec == 0) {
			rec = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x2a);
		}
	}
	if (cut_CombatActive == *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c)) {
		for (id = (int*) (self + 0x80), n = 16; n != 0; n--, id++) {
			if (*id != -1) {
				entity = gm_LookupEntityRecordById(*id);
				if (entity != 0) {
					gm_CheckCombatGearWear(entity);
				}
			}
		}
		for (id = (int*) (self + 0xc0), n = 16; n != 0; n--, id++) {
			if (*id != -1) {
				entity = gm_LookupEntityRecordById(*id);
				if (entity != 0) {
					gm_CheckCombatGearWear(entity);
				}
			}
		}
	}
	if (cut_CombatCancelledEntity == 0) {
		tally = 0;
		for (id = (int*) (self + 0x80), n = 16; n != 0; n--, id++) {
			if (*id != -1) {
				looked = gm_LookupEntityRecordIn32SlotTable(*id);
				looked_kind = looked[8];
				if (looked_kind != 0 && looked_kind != 4 &&
					*(int*) (*(int*) (((ENTITY_SLOT*) looked)->character_instance.s32 + 0x34) + 0x218) != 1) {
					tally++;
				}
			}
		}
		n = 0;
		for (id = (int*) (self + 0xc0), i = 16; i != 0; i--, id++) {
			if (*id != -1) {
				looked = gm_LookupEntityRecordIn32SlotTable(*id);
				looked_kind = looked[8];
				if (looked_kind != 0 && looked_kind != 4 &&
					*(int*) (*(int*) (((ENTITY_SLOT*) looked)->character_instance.s32 + 0x34) + 0x218) != 1) {
					n++;
				}
			}
		}
		if (n > tally) {
			winner = (char*) cut_CombatDefenderEntity;
		}
		else {
			winner = (char*) cut_CombatAttackerEntity;
		}
	}
	else {
		winner = (char*) (char*) cut_CombatCancelledEntity == (char*) cut_CombatDefenderEntity
					 ? (char*) cut_CombatAttackerEntity
					 : (char*) cut_CombatDefenderEntity;
	}
	side = winner;
	screen = d2_LoadForm(0, 0, "cutscenes\\combat_end");
	d2_CenterForm(screen, 3);
	d2_SetForm(screen, 2);
	io_AppendText((char*) (0x7d));
	d2_SetForm(screen, 1);
	if (*(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c) == *(int*) (side + 4)) {
		if (side == (char*) cut_CombatAttackerEntity) {
			if (self[0x7c] & 1) {
				io_AppendText(
					(char*) (0x1189),
					*cut_CombatAttackerEntity,
					*(unsigned short*) (char*) cut_CombatDefenderEntity
				);
				io_AppendText((char*) (0x118a));
			}
			else {
				io_AppendText(
					(char*) (0x1189),
					*cut_CombatAttackerEntity,
					*(unsigned short*) (char*) cut_CombatDefenderEntity
				);
			}
		}
		else {
			/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
			if (self[0x7c] & 1) {
				io_AppendText(
					(char*) (0x118e),
					*(unsigned short*) (char*) cut_CombatDefenderEntity,
					*cut_CombatAttackerEntity
				);
			}
			else {
				io_AppendText(
					(char*) (0x118e),
					*(unsigned short*) (char*) cut_CombatDefenderEntity,
					*cut_CombatAttackerEntity
				);
			}
		}
	}
	else if (side == (char*) cut_CombatDefenderEntity) {
		io_AppendText((char*) (0x118c), *cut_CombatAttackerEntity, *(unsigned short*) (char*) cut_CombatDefenderEntity);
		if (self[0x7c] & 1) {
			entity = gm_QueryEntities(0, 2, 7, 1, *(int*) (self + 0x100));
			if (*(int*) (entity + 0x24) != 0 && gm_SearchTable67(*(int*) (*(int*) (entity + 0x24) + 0xb4)) != 0) {
				io_AppendText((char*) (0x118d));
			}
		}
	}
	else {
		io_AppendText((char*) (0x118f), *(unsigned short*) (char*) cut_CombatDefenderEntity, *cut_CombatAttackerEntity);
	}
	while (main_RunFrameLoop(d2_ShowCombatEndCutscene, 0x7d6c6) != 0) {
		if (io_RightButtonReleased || d2_DialogButtonAction == COMBAT_END_CLOSE_ACTION) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_SetForm(screen, 1);
	io_AppendText((char*) ((int) "$C"));
	io_AppendText((char*) (0x1191));
	entity = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
	proto = (BUILDING_PROTOTYPE*) lpGebaeudePROT + (unsigned char) *entity;
	kind = proto->category;
	if (kind == 0x13) {
		mode = 0;
	}
	else if (kind == 0x10) {
		mode = 1;
	}
	else if (kind == 4) {
		mode = 2;
	}
	io_AppendText((char*) (0x1193), *(unsigned short*) (char*) cut_CombatDefenderEntity, mode + 0x1125);
	d2_DrawCombatParticipants(self + 0xc0, 0, 0x64);
	entity = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x14));
	if (entity != 0 && (proto = (BUILDING_PROTOTYPE*) lpGebaeudePROT + (unsigned char) *entity)->category != 0x13) {
		if (proto->category == 0x10) {
			mode = 1;
		}
		else if (proto->category == 4) {
			mode = 2;
		}
	}
	else {
		mode = 0;
	}
	io_AppendText((char*) ((int) "$7A"));
	io_AppendText((char*) (0x1193), *cut_CombatAttackerEntity, mode + 0x1125);
	d2_DrawCombatParticipants(zeile_rec = self + 0x80, 0, 0x12c);
	while (main_RunFrameLoop(d2_ShowCombatEndCutscene, 0x7d6c6) != 0) {
		if (io_RightButtonReleased || d2_DialogButtonAction == COMBAT_END_CLOSE_ACTION) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_SetForm(screen, 1);
	io_AppendText((char*) ((int) "$C"));
	io_AppendText((char*) (0x1197));
	warten = 0;
	flags = self[0x7c];
	if (flags & 1) {
		if (gm_LocalPlayerSlot == *cut_CombatAttackerEntity) {
			d2_DrawPartyStoreItems(0x24, 0x32, 2);
		}
		else if (gm_LocalPlayerSlot == *(unsigned short*) (char*) cut_CombatDefenderEntity) {
			if (side == (char*) cut_CombatDefenderEntity) {
				bonus = d2_DrawPartyStoreItems(0x24, 0x32, 0);
			}
			else {
				bonus = d2_DrawPartyStoreItems(0x24, 0x32, 1);
			}
			aktuell = (char*) gm_GetEntityTableEntry((char*) cut_CombatDefenderEntity);
			if (aktuell != 0) {
				*(int*) (aktuell + 0x1c) += bonus;
			}
			if (*(int*) (self + 0x10c) != -1) {
				entity = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
				*(int*) (entity + 0x4d) += bonus;
			}
		}
		for (id = (int*) (self + 0x100), i = 3; i != 0; i--, id++) {
			if (*id == -1) {
				continue;
			}
			aktuell = gm_QueryEntities(0, 2, 7, 1, *id);
			aktuell = gm_QueryEntities(*(int*) (aktuell + 0x14), 1, 0, 0x1dd);
			aktuell = gm_QueryEntities(*(int*) (aktuell + 0x14), 1, 5);
			while (aktuell != 0) {
				if (side == (char*) cut_CombatDefenderEntity) {
					*(int*) (aktuell + 0xa) = *(unsigned short*) (char*) cut_CombatDefenderEntity;
				}
				if (*(int*) (aktuell + 0xa) == *(unsigned short*) (char*) cut_CombatDefenderEntity) {
					if (rec != 0 && cut_CombatActive == *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c)) {
						gm_ResolveParentEntity((short*) aktuell);
						cm_SendSellObjekt(
							rec->entity_id.s32,
							*(int*) (aktuell + 6),
							*(unsigned short*) aktuell,
							*(int*) (aktuell + 0xe),
							gm_ActiveTownIndex,
							0
						);
					}
					gm_GetSeasonPrice(*(unsigned short*) aktuell, gm_ActiveTownIndex);
				}
				aktuell = (char*) gm_NextEntityQueryMatch();
			}
		}
		warten = 1;
	}
	else if ((flags & 2) && side == (char*) cut_CombatDefenderEntity && *(unsigned short*) side == gm_LocalPlayerSlot) {
		entity = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x14));
		io_FormatTextBuffer(
			nachricht,
			(char*) 0x119f,
			entity,
			*(unsigned short*) (char*) cut_CombatDefenderEntity,
			entity
		);
		if ((unsigned char) *entity != 0x1e && (unsigned char) *entity != 0x20 && (unsigned char) *entity != 0x1f) {
			io_FormatTextBuffer(text_teil, (char*) 0x11a0, (int) (unsigned char) *entity * 14 + 0x48e);
			strcat(nachricht, text_teil);
		}
		io_FormatTextBuffer(text_teil, (char*) 0x11a1);
		strcat(nachricht, text_teil);
		io_FormatTextBuffer(text_teil, (char*) 0x11a2);
		strcat(nachricht, text_teil);
		io_FormatTextBuffer(text_teil, (char*) 0x11a3);
		strcat(nachricht, text_teil);
		choice = d2_ShowMessageBox(nachricht, 0x11);
		if ((unsigned char) *entity == 0x1e || (unsigned char) *entity == 0x20 || (unsigned char) *entity == 0x1f) {
			choice++;
		}
		if (choice == 1) {
			proto = (BUILDING_PROTOTYPE*) lpGebaeudePROT + (unsigned char) *entity;
			if (proto->category == 4 || proto->category == 0x10) {
				gm_IncrementMissionActionCount((char*) cut_CombatDefenderEntity, 0x1c);
			}
			cm_SendSetGebBesitzer(
				*(int*) (entity + 1),
				*(int*) ((char*) cut_CombatDefenderEntity + 4),
				*(int*) ((char*) cut_CombatDefenderEntity + 4)
			);
			io_FormatTextBuffer(nachricht, (char*) 0x11a4, *(unsigned short*) (char*) cut_CombatDefenderEntity, entity);
			d2_ShowMessageBox(nachricht, 0);
		}
		else if (choice == 2) {
			char* item;
			int vermoegen;

			text_buf[0] = str_empty[0];
			memset(text_buf + 1, 0, 0x3ff);
			io_FormatTextBuffer(text_buf, (char*) 0x11a5, *(unsigned short*) (char*) cut_CombatDefenderEntity, entity);
			d2_ShowMessageBox(text_buf, 0);
			aktuell = gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x2a);
			if (aktuell == 0) {
				aktuell = gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x116);
			}
			vermoegen = gm_AccumulateTyped2((char*) cut_CombatAttackerEntity);
			if (vermoegen >= 0x9c400) {
				vermoegen = 0x9c400;
			}
			mode = (cut_RandMod(0x32) * 0.001 + 0.07) * (float) (vermoegen < 0 ? 0 : vermoegen);
			io_FormatTextBuffer(text_buf, "$Z%T$A", mode);
			cm_RequestMoveCredits(
				*(int*) ((char*) cut_CombatDefenderEntity + 4),
				*(int*) ((char*) cut_CombatAttackerEntity + 4),
				gm_ActiveTownIndex,
				mode
			);
			if (aktuell != 0 && rec != 0) {
				item = gm_QueryEntities(*(int*) (aktuell + 0x14), 1, 5);
				while (item != 0) {
					n = *(int*) (item + 0xe) * ((cut_RandMod(0x14) + 0x50) * 0.01);
					if (n < 1) {
						n = 1;
					}
					sprintf(small, "%i %s$A", n, txt_TextEntries[TXT_OBJEKT_NAMES + *(unsigned short*) item * 2]);
					strcat(text_buf, small);
					if (*(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c) == cut_CombatActive) {
						cm_SendSellObjekt(
							rec->entity_id.s32,
							*(int*) (aktuell + 2),
							*(unsigned short*) item,
							n,
							gm_ActiveTownIndex,
							0
						);
					}
					mode = gm_GetSeasonPrice(*(unsigned short*) item, gm_ActiveTownIndex) * n + mode;
					item = (char*) gm_NextEntityQueryMatch();
				}
			}
			d2_SetForm(screen, 1);
			io_AppendText(text_buf);
			aktuell = (char*) gm_GetEntityTableEntry((char*) cut_CombatDefenderEntity);
			if (aktuell != 0) {
				*(int*) (aktuell + 0x1c) += mode;
			}
			if (*(int*) (self + 0x10c) != -1) {
				aktuell = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
				*(int*) (aktuell + 0x4d) += mode;
			}
			warten = 1;
		}
		else if (choice == 3) {
			goto reduce;
		}
		else if (choice == 0) {
			io_FormatTextBuffer(
				nachricht,
				(char*) 0x11a7,
				*(unsigned short*) (char*) cut_CombatDefenderEntity,
				*(unsigned short*) (char*) cut_CombatDefenderEntity
			);
			d2_ShowMessageBox(nachricht, 0);
			for (i = 0; i < 768; i++) {
				ENTITY_SLOT* person;

				person = &((ENTITY_SLOT*) gm_EntitySlotTable)[i];
				if (person->entity_index.u16 != 0xffff && person->health.u8 != 0) {
					beruf = gm_MapEntityStatRange(person->occupation_code.u8);
					if (beruf == 0xa || beruf == 0xb || beruf == 0xc) {
						cm_RequestCopyEntityData(
							*(int*) ((char*) cut_CombatDefenderEntity + 4),
							person->entity_id.s32,
							6,
							1
						);
					}
				}
			}
		}
	}
	else if (flags & 4) {
		aktuell = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
		if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *aktuell].category == 0x13) {
			int summe;
			int spalte;
			int line;

			summe = 0;
			for (id = (int*) zeile_rec, i = 0; i < 16; i++, id++) {
				if (*id != -1) {
					aktuell = gm_LookupEntityRecordIn32SlotTable(*id);
					spalte = (i % 4) * 80 + 0x30;
					line = (i / 4 + 1) * 100;
					d2_AddElementToWindow(spalte, line, 0x5db, d2_CurrentWindowId);
					d2_AddElementToWindow(spalte + 2, line, *(int*) (aktuell + 0x18c), d2_CurrentWindowId);
					d2_DrawSegmentedBar(spalte, line + 0x3c, *(unsigned char*) (aktuell + 0x83), 0x4eb);
					bonus = 0;
					if (aktuell[8] == 0) {
						bonus = (*(unsigned char*) (aktuell + 0x83) * (1.0f / 42.0f) + 1.0f);
						d2_AddElementToWindow(spalte + 6, line + 6, 0x3b, d2_CurrentWindowId);
						bonus = gm_ConvertUnitsToAmount(bonus * 40, gm_ActiveTownIndex);
					}
					if (side == (char*) cut_CombatDefenderEntity) {
						if (((unsigned char*) aktuell)[8] > 0) {
							int null_wert = 0;

							cm_BeginPacketFieldDelta(aktuell, *(int*) (aktuell + 4));
							cm_AppendCommandSyncField(
								4,
								1,
								(int) aktuell - (int) cm_PacketDeltaBase + 0x16c,
								&null_wert
							);
							cm_RequestChangeAttribute();
						}
						io_FormatTextBuffer(small, "%T", bonus);
						if (bonus != 0) {
							d2_ShowTxt(spalte, line + 0x50, small, d2_CurrentWindowId);
						}
						summe += bonus;
					}
				}
			}
			if (summe != 0) {
				cm_RequestMoveCredits(*(int*) ((char*) cut_CombatDefenderEntity + 4), -1, gm_ActiveTownIndex, summe);
			}
			else if (gm_LocalPlayerSlot == *(unsigned short*) (char*) cut_CombatDefenderEntity) {
				io_AppendText((char*) (0x11b6));
			}
			if (*(int*) (self + 0x10c) != -1) {
				aktuell = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
				*(int*) (aktuell + 0x4d) += summe;
			}
			warten = 1;
		}
	}
	else if (
		(flags & 2) && side == (char*) cut_CombatDefenderEntity && ((char*) cut_CombatDefenderEntity)[2] != 6 &&
		((char*) cut_CombatDefenderEntity)[2] != 7
	) {
		if ((gm_CheckStatLevel(
				 *(unsigned short*) (char*) cut_CombatDefenderEntity,
				 gm_MapBuildingCatToGuildSlot(proto->category)
			 ) != 0 &&
			 proto->category != 0xd && proto->category != 0xc && proto->category != 0xb) ||
			(choice = (gm_RandomMod(3) & 0xffff) + 1) == 0) {
			io_FormatTextBuffer(text_teil, (char*) 0x11a4, *(unsigned short*) (char*) cut_CombatDefenderEntity, entity);
			d2_ShowMessageBox(text_teil, 0);
		}
		else if (choice == 2) {
			char* lager;
			char* item;
			int vermoegen;
			int menge;

			text_buf[0] = str_empty[0];
			memset(text_buf + 1, 0, 0x3ff);
			io_FormatTextBuffer(text_buf, (char*) 0x11a5, *(unsigned short*) (char*) cut_CombatDefenderEntity, entity);
			d2_ShowMessageBox(text_buf, 0);
			lager = gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x2a);
			if (lager == 0) {
				lager = gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x116);
			}
			vermoegen = gm_AccumulateTyped2((char*) cut_CombatAttackerEntity);
			if (vermoegen >= 0x9c400) {
				vermoegen = 0x9c400;
			}
			mode = (cut_RandMod(0x32) * 0.001 + 0.07) * (float) (vermoegen < 0 ? 0 : vermoegen);
			io_FormatTextBuffer(text_buf, "$Z%T$A", mode);
			cm_RequestMoveCredits(
				*(int*) ((char*) cut_CombatDefenderEntity + 4),
				*(int*) ((char*) cut_CombatAttackerEntity + 4),
				gm_ActiveTownIndex,
				mode
			);
			if (lager != 0 && rec != 0) {
				item = gm_QueryEntities(*(int*) (lager + 0x14), 1, 5);
				while (item != 0) {
					menge = *(int*) (item + 0xe) * ((cut_RandMod(0x14) + 0x50) * 0.01);
					if (menge < 1) {
						menge = 1;
					}
					sprintf(small, "%i %s$A", menge, txt_TextEntries[TXT_OBJEKT_NAMES + *(unsigned short*) item * 2]);
					strcat(text_buf, small);
					if (*(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c) == cut_CombatActive) {
						cm_SendSellObjekt(
							rec->entity_id.s32,
							*(int*) (lager + 2),
							*(unsigned short*) item,
							menge,
							gm_ActiveTownIndex,
							0
						);
					}
					mode = gm_GetSeasonPrice(*(unsigned short*) item, gm_ActiveTownIndex) * menge + mode;
					item = (char*) gm_NextEntityQueryMatch();
				}
			}
			d2_SetForm(screen, 1);
			io_AppendText(text_buf);
			aktuell = (char*) gm_GetEntityTableEntry((char*) cut_CombatDefenderEntity);
			if (aktuell != 0) {
				*(int*) (aktuell + 0x1c) += mode;
			}
			if (*(int*) (self + 0x10c) != -1) {
				aktuell = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
				*(int*) (aktuell + 0x4d) += mode;
			}
			warten = 1;
		}
		else if (choice == 3) {
		reduce:
			text_buf[0] = str_empty[0];
			memset(text_buf + 1, 0, 0x3ff);
			io_FormatTextBuffer(text_buf, (char*) 0x11a6, *(unsigned short*) (char*) cut_CombatDefenderEntity, entity);
			d2_ShowMessageBox(text_buf, 0);
			if (*(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c) == cut_CombatActive) {
				gm_AdjustGebaeudeCondition(entity, 0x14 - cut_RandMod(0x14));
			}
		}
		else if (choice == 1) {
			io_FormatTextBuffer(
				text_teil,
				(char*) 0x11a7,
				*(unsigned short*) (char*) cut_CombatDefenderEntity,
				*(unsigned short*) (char*) cut_CombatDefenderEntity
			);
			d2_ShowMessageBox(text_teil, 0);
			for (i = 0; i < 768; i++) {
				ENTITY_SLOT* person;

				person = &((ENTITY_SLOT*) gm_EntitySlotTable)[i];
				if (person->entity_index.u16 != 0xffff && person->health.u8 != 0) {
					beruf = gm_MapEntityStatRange(person->occupation_code.u8);
					if (beruf == 0xa || beruf == 0xb || beruf == 0xc) {
						cm_RequestCopyEntityData(
							*(int*) ((char*) cut_CombatDefenderEntity + 4),
							person->entity_id.s32,
							6,
							1
						);
					}
				}
			}
		}
	}
	while (warten != 0 && main_RunFrameLoop(d2_ShowCombatEndCutscene, 0x7d6c6) != 0) {
		if (io_RightButtonReleased || d2_DialogButtonAction == COMBAT_END_CLOSE_ACTION) {
			d2_DialogCloseRequested = 1;
		}
	}
	io_ClearInputButtonFlags(0x10);
	d2_DestroyForm(screen);
}

#undef COMBAT_END_CLOSE_ACTION

/* --- cut_NotifyCombatCutscene.c --- */

typedef struct CombatStats {
	int slot_limit;
	int item_count;
	int capacities[16];
	unsigned short goods_ids[16];
	int quantities[16];
	int total_capacity;
	int total_quantity;
	int total_value;
	char* inventory;
} CombatStats;
/* SIZE 0xb8 */

/* ADDRESS: GOLDTL 0x004d74b0 */
/* ADDRESS: GOLDDETL 0x004c4400 */
/* ADDRESS: GOLDDE 0x004d60b0 */
int cut_NotifyCombatCutscene(char* event)
{
	int _t770;
	int next;
	int type;
	volatile int i;
	volatile int combatType;
	char* partyB;
	int targetObj;
	char buf[0x400];
	CombatStats st;
	volatile char* partyA;
	char* entry;
	int* targetIds;
	signed char flags;

	partyA = gm_LookupEntityRecordById(*(int*) (event + 0x34));
	partyB = gm_LookupEntityRecordById(*(int*) (event + 0x38));
	if (partyA == 0 || partyB == 0 || partyA == partyB) {
		goto ret_false;
	}
	if (0x7c [event] & 1) {
		i = 0;
		targetIds = (int*) (event + 0x100);
		do {
			int id = *targetIds;
			if (id == -1) {
				targetIds++;
			}
			else {
				entry = (char*) gm_FindRecordById(id);
				if (entry == 0) {
				ret_false:
					return 0;
				}
				gm_CalcEntityInventoryStats(entry, (int*) &st);
				if (st.total_value <= 0) {
					return 0;
				}
				targetIds++;
			}
			next = i + 1;
			i = next;
		} while (next < 3);
	}
	targetObj = gm_SearchTable67(*(int*) (event + 0x14));
	if (!gm_StartFilteredEntitySearch(1, 1, *(int*) (event + 0x10c))) {
		return 0;
	}
	flags = event[0x7c];
	if (flags & 1) {
		io_FormatTextBuffer(buf, (char*) 0x11e0, ((ENTITY_SLOT*) partyB)->entity_index.u16);
		{
			strcat(buf, txt_TextEntries[4578]);
			he_SendCmdMessage((char*) partyA, event, buf, str_empty);
		}
		io_FormatTextBuffer(buf, (char*) 0x11e1, ((ENTITY_SLOT*) partyA)->entity_index.u16);
		strcat(buf, txt_TextEntries[4578]);
		he_SendCmdMessage(partyB, event, buf, str_empty);
	}
	else if (flags & 2) {
		_t770 = gm_SearchTable67(*(int*) (event + 0x10c));
		type = cut_GetBuildingCombatType((unsigned char*) _t770) + 0x1125;
		combatType = type;
		io_FormatTextBuffer(buf, (char*) 0x11e3, type, ((ENTITY_SLOT*) partyB)->entity_index.u16, targetObj);
		strcat(buf, txt_TextEntries[4581]);
		he_SendCmdMessage((char*) partyA, event, buf, str_empty);
		io_FormatTextBuffer(buf, (char*) 0x11e4, ((ENTITY_SLOT*) partyA)->entity_index.u16, combatType, targetObj);
		strcat(buf, txt_TextEntries[4581]);
		he_SendCmdMessage(partyB, event, buf, str_empty);
		return 1;
	}
	else if (flags & 4) {
		io_FormatTextBuffer(buf, (char*) 0x11e6, ((ENTITY_SLOT*) partyB)->entity_index.u16);
		strcat(buf, txt_TextEntries[4584]);
		he_SendCmdMessage((char*) partyA, event, buf, str_empty);
		io_FormatTextBuffer(buf, (char*) 0x11e7, ((ENTITY_SLOT*) partyA)->entity_index.u16);
		strcat(buf, txt_TextEntries[4584]);
		he_SendCmdMessage(partyB, event, buf, str_empty);
	}
	return 1;
}

/* --- cut_RunCombatCutscene.c --- */

#if defined(REBREW_GOLDDETL)
#define CUT_ATTACKER_FLAG_OFS 0x176c
#elif defined(REBREW_GOLD)
#define CUT_ATTACKER_FLAG_OFS 0x1764
#else
#define CUT_ATTACKER_FLAG_OFS 0x196c
#endif
typedef struct CutsceneEnt {
	unsigned short id;
	char pad2[6];
	unsigned char live;
} CutsceneEnt;

typedef struct CutsceneQuery {
	int count;
	int f4;
	char pad8[0xa8];
	int total;
	int fbc;
} CutsceneQuery;

/* ADDRESS: GOLDTL 0x004d77e0 */
/* ADDRESS: GOLDDETL 0x004c4730 */
/* ADDRESS: GOLD 0x004d63e0 */
/* ADDRESS: GOLDDE 0x004d63e0 */
void cut_RunCombatCutscene(char* event)
{
	COMBAT_CUTSCENE_DLG* p = (COMBAT_CUTSCENE_DLG*) event;
	int changed;
	int flag;
	int saved;
	int i;
	int e;
	int v;
	int w;
	int t;
	CutsceneEnt* ep;
	CutsceneQuery q;
	char buf[0x800];

	flag = 0;
	saved = cut_GetRandSeed();
	changed = 0;
	for (i = 0; i < 0x10; i++) {
		if (p->list_a[i] != -1 && (CutsceneEnt*) gm_LookupEntityRecordById(p->list_a[i]) == 0) {
			flag = 1;
			p->list_a[i] = -1;
		}
	}
	for (i = 0; i < 0x10; i++) {
		if (p->list_b[i] != -1) {
			if ((CutsceneEnt*) gm_LookupEntityRecordById(p->list_b[i]) == 0) {
				flag = 1;
				p->list_b[i] = -1;
			}
			else {
				changed++;
			}
		}
	}
	if (p->flags & 1) {
		for (i = 0; i < 3; i++) {
			if (p->list_c[i] != -1) {
				e = gm_FindRecordById(p->list_c[i]);
				if (e == 0 || (gm_CalcEntityInventoryStats((char*) e, (int*) &q), q.total <= 0)) {
					flag = 2;
				}
			}
		}
	}
	if ((int) gm_StartFilteredEntitySearch(1, 1, p->owner) == 0 || flag == 2 || changed == 0) {
		return;
	}
	if (*&cut_SkipMode == 0) {
		cut_TurnDurationTicks = 0xc8;
		*&cut_CombatActive = p->rec;
		cut_SetupBattleArena(p);
		cut_RefreshCombatContextCharacters();
		cut_PlaceCombatTeamAtDummies(p->list_b, (int) "OFF");
		cut_PlaceCombatTeamAtDummies(p->list_a, (int) "DEF");
		((void (*)(COMBAT_CUTSCENE_DLG*)) cut_RunGfxCutscene)(p);
		if (*(int*) ((int) &cut_CombatAttackerEntity + CUT_ATTACKER_FLAG_OFS) != 0) {
			d3_BlendSceneLightingPreset(2, 0, 1.0f, 1);
		}
		else {
			d3_UpdateDaylightPhase((char*) &gm_GameTime);
		}
		*&cut_CombatCancelledEntity = 0;
		*&cut_CombatResolved = 0;
		*&cut_PlunderedAmount = 0;
		cut_RunCombatStartDialog((int) p);
		cut_SetRandSeed(saved);
		cut_RefreshCombatContextCharacters();
		cut_RefreshCombatContextCharacters();
		cut_RunTurnRound((unsigned char*) p, 0);
		if (*&cut_CombatCancelledEntity == 0 && *&cut_CombatResolved == 0) {
			cut_RunTurnRound((unsigned char*) p, 0);
		}
		if (*&cut_CombatResolved == 0) {
			for (t = (int) &g_9b4908; t < ((int) &g_9b4908 + 0x140); t += 0x14) {
				if (*(int*) t != -1) {
					d2_DestroyElement(*(int*) t);
				}
				*(int*) t = -1;
				*(int*) (t - 4) = 0;
				*(int*) (t + 4) = 0;
			}
			d2_ShowCombatEndCutscene(p);
			((void (*)(COMBAT_CUTSCENE_DLG*)) cut_RunCombatFlightOutro)(p);
		}
		else if (*&cut_PlunderedAmount != 0 && *(char*) (*(int*) &cut_CombatDefenderEntity + 2) == 6) {
			v = 0;
			w = (int)
				gm_StartFilteredEntitySearch(1, 1, *(int*) (*(int*) ((int) &cut_CombatAttackerEntity + 0x1c) + 0x10c));
			if (w != 0) {
				v = (int) gm_QueryEntities(*(int*) (w + 0x5d), 2, 6, 0, 0x116);
			}
			if (*&cut_PlunderedAmount > 0) {
				if (v == 0) {
					io_FormatTextBuffer(buf, (char*) 0x1144, *&cut_PlunderedAmount);
				}
				else {
					io_FormatTextBuffer(buf, (char*) 0x1145, *&cut_PlunderedAmount);
				}
			}
			else {
				io_FormatTextBuffer(buf, (char*) 0x1146);
			}
			d2_ShowMessageBox(buf, 0x10);
		}
		cut_CleanupCombatScene((int) p);
		return;
	}
	changed = 0;
	saved = 0;
	*(int*) &cut_CombatDefenderEntity = (int) (CutsceneEnt*) gm_LookupEntityRecordById(p->first);
	*(int*) &cut_CombatAttackerEntity = (int) (CutsceneEnt*) gm_LookupEntityRecordById(p->second);
	for (i = 0; i < 0x10; i++) {
		if (p->list_a[i] != -1) {
			ep = (CutsceneEnt*) gm_LookupEntityRecordById(p->list_a[i]);
			if (ep != 0 && ep->live != 0 && ep->live != 4) {
				changed = (gm_CalcCombatStrength((void*) ep) + changed);
				gm_ApplyEntityHealthDelta(ep->id, (unsigned short) gm_RandomMod(10) * -20);
			}
		}
	}
	for (i = 0; i < 0x10; i++) {
		if (p->list_b[i] != -1) {
			ep = (CutsceneEnt*) gm_LookupEntityRecordById(p->list_b[i]);
			if (ep != 0 && ep->live != 0 && ep->live != 4) {
				saved = (gm_CalcCombatStrength((void*) ep) + saved);
				gm_ApplyEntityHealthDelta(ep->id, (unsigned short) gm_RandomMod(10) * -20);
			}
		}
	}
	v = gm_RandomMod(0x1e) + saved;
	w = gm_RandomMod(0x1e) + changed;
	if (v > w) {
		changed = *(int*) &cut_CombatDefenderEntity;
	}
	else {
		changed = *(int*) &cut_CombatAttackerEntity;
	}
	for (i = 0; i < 0x10; i++) {
		if (p->list_a[i] != -1 && (ep = (CutsceneEnt*) gm_LookupEntityRecordById(p->list_a[i])) != 0) {
			gm_CheckCombatGearWear((char*) ep);
		}
	}
	for (i = 0; i < 0x10; i++) {
		if (p->list_b[i] != -1 && (ep = (CutsceneEnt*) gm_LookupEntityRecordById(p->list_a[i])) != 0) {
			gm_CheckCombatGearWear((char*) ep);
		}
	}
	if (p->flags & 2) {
		if (changed == *(int*) &cut_CombatDefenderEntity) {
			v = (int) gm_StartFilteredEntitySearch(1, 1, p->owner);
			w = (int) gm_StartFilteredEntitySearch(1, 1, p->actor);
			gm_TransferAndSellAssets(
				(char*) w,
				(char*) v,
				*(char**) &cut_CombatDefenderEntity,
				*(char**) &cut_CombatAttackerEntity
			);
		}
		return;
	}
	if (p->flags & 4) {
		return;
	}
	if (!(p->flags & 1)) {
		return;
	}
	if (changed == *(int*) &cut_CombatDefenderEntity) {
		v = (int) gm_StartFilteredEntitySearch(1, 1, p->owner);
		cut_PlunderBuildingCarts(
			(int*) p,
			(char*) v,
			*(int**) &cut_CombatDefenderEntity,
			*(int*) &cut_CombatAttackerEntity,
			100.0f
		);
	}
}

#undef CUT_ATTACKER_FLAG_OFS

/* --- cut_ResolveSimpleCombat.c --- */

/* ADDRESS: GOLD 0x004d6930 */
/* ADDRESS: GOLDTL 0x004d7d30 */
/* ADDRESS: GOLDDETL 0x004c4c80 */
/* ADDRESS: GOLDDE 0x004d6930 */
void cut_ResolveSimpleCombat(char* p)
{
	if (cut_CombatResolved != 0) {
		*(int*) (p + 0x354) = 0;
		*(int*) (p + 0x358) = cut_PlunderedAmount;
		return;
	}
	*(int*) (p + 0x354) = 1;
}

/* --- d2_UpdateCombatFrame.c --- */

/* ADDRESS: GOLDDETL 0x004c4cc0 */
/* ADDRESS: GOLDDE 0x004d6970 */
void d2_UpdateCombatFrame(char* rec)
{
	ent2c l;

	d2_SetElementValue(d2_CombatTurnTimerGaugeId, 0, cut_TurnDurationTicks, cut_ClockDeadline - cut_CurrentTick + 1);
	d3_UpdateCameraAtScreenEdges();
	d2_UpdateCombatUnitHud();
	cut_UpdateCombatHoverTarget();
	d2_SelectClickedCombatWorker();
	cut_UpdateCombatSelectionBox((int) rec);
	cut_UpdateCombatEffects();
	d2_UpdateEntityOverlays((int) rec);
	cut_UpdateActiveBombs();
	d3_UpdateMineExplosions();
	if (cut_ClockExpired != 0 || cut_CombatCancelledEntity != 0) {
		d2_DialogCloseRequested = 1;
		return;
	}
	if (d2_DialogButtonAction == -1 || d2_CurrentElementId != d2_CombatSpecialActionBtnId) {
		return;
	}
	l = *(ent2c*) gm_FindOrCreateEntitySlot(rec, ((char*) cut_ActivePlayerEntity));
	l.id = *(int*) (((char*) cut_ActivePlayerEntity) + 4);
	l.f4 = 5;
	cm_SendUpdateCutsceneEntitySlot(*(int*) (rec + 0x10), &l);
}

/* --- d2_InitCombatHud.c --- */

#if defined(REBREW_GOLD)
#define HUD_CTRL_STRIDE 0x2ec
#define HUD_WIN_STRIDE 0x3c4
#define HUD_WIN_CHILD_OFF 0x30c
#define HUD_CTRL_FLAG_A 0x5c
#define HUD_CTRL_GAUGE_OFF 0x74
#define HUD_CTRL_GAUGE_TYPE unsigned short
#define HUD_CTRL_FLAG_B 0x4c
#define HUD_WIN_WIDTH(p) (*(short*) ((p) + 8))
#define HUD_DIALOG_SLOT_OFF 0x342c
#else
#define HUD_CTRL_STRIDE 0x2f4
#define HUD_WIN_STRIDE 0x3cc
#define HUD_WIN_CHILD_OFF 0x31c
#define HUD_CTRL_FLAG_A 0x6c
#define HUD_CTRL_GAUGE_OFF 0x84
#define HUD_CTRL_GAUGE_TYPE unsigned int
#define HUD_CTRL_FLAG_B 0x5c
#define HUD_WIN_WIDTH(p) (*(int*) ((p) + 0xc))
#define HUD_DIALOG_SLOT_OFF 0xa00
#endif

/* ADDRESS: GOLD 0x004d6a50 */
/* ADDRESS: GOLDTL 0x004d7e50 */
/* ADDRESS: GOLDDETL 0x004c4da0 */
/* ADDRESS: GOLDDE 0x004d6a50 */
void d2_InitCombatHud(void)
{
	int dialog;

	dialog = d2_LoadForm(0, 0, "cutscenes\\combat");
	*(unsigned int*) ((int) &d2_CurrentWindowId + HUD_DIALOG_SLOT_OFF) = dialog;
	d2_CenterForm(dialog, 3);
	d2_SetForm(dialog, 0);
	*(unsigned int*) ((int) &d2_CombatTurnTimerGaugeId + 0x4) = d2_AddWindowTextButton(
		0x10,
		0xc,
		0xbf,
		*(unsigned int*) &txt_TextEntries[4541],
		*(unsigned int*) &d2_CurrentWindowId
	);
	*(unsigned int*) (*(unsigned int*) (int) &d2_Controls +
					  *(unsigned int*) ((int) &d2_CombatTurnTimerGaugeId + 0x4) * HUD_CTRL_STRIDE + HUD_CTRL_FLAG_A) =
		1;
	d2_CenterElement(*(unsigned int*) ((int) &d2_CombatTurnTimerGaugeId + 0x4));
	*(unsigned int*) &d2_CombatTurnTimerGaugeId = d2_AddWindowValueGauge(
		(HUD_WIN_WIDTH(*(unsigned int*) ((int) &d2_CurrentWindowId + 0x48)) - 0x190) / 2,
		0x37,
		0x190,
		0,
		cut_TurnDurationTicks,
		0x83,
		0x42,
		*(unsigned int*) &d2_CurrentWindowId
	);
	*(HUD_CTRL_GAUGE_TYPE*) (*(unsigned int*) (int) &d2_Controls +
							 *(unsigned int*) &d2_CombatTurnTimerGaugeId * HUD_CTRL_STRIDE + HUD_CTRL_GAUGE_OFF) = 0x54;
	*(unsigned int*) (*(unsigned int*) (int) &d2_Controls +
					  *(int*) (*(unsigned int*) &d2_CurrentWindowId * HUD_WIN_STRIDE +
							   ((int) &d2_Controls + HUD_WIN_CHILD_OFF)) *
						  HUD_CTRL_STRIDE +
					  HUD_CTRL_FLAG_B) = 1;
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) ((int) &str_dollar_C));
	d2_ClearCombatHudSlots();
	d2_InitCombatUnitCards();
}

#undef HUD_CTRL_STRIDE
#undef HUD_WIN_STRIDE
#undef HUD_WIN_CHILD_OFF
#undef HUD_CTRL_FLAG_A
#undef HUD_CTRL_GAUGE_OFF
#undef HUD_CTRL_GAUGE_TYPE
#undef HUD_CTRL_FLAG_B
#undef HUD_WIN_WIDTH
#undef HUD_DIALOG_SLOT_OFF

/* --- d2_DestroyCombatHud.c --- */

/* ADDRESS: GOLD 0x004d6b70 */
/* ADDRESS: GOLDTL 0x004d7f70 */
/* ADDRESS: GOLDDETL 0x004c4ec0 */
/* ADDRESS: GOLDDE 0x004d6b70 */
void d2_DestroyCombatHud(void)
{
	d2_DestroyForm(*(unsigned int*) &d2_CombatUnitCardFormId);
	*(unsigned int*) &d2_CombatUnitCardFormId = 0;
	cut_ClearStatusOverlaySlots();
	d2_ClearCombatHudSlots();
}

/* --- cut_UpdateCombatTeamAI.c --- */

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004d7fa0 */
void cut_UpdateCombatTeamAI(int ctx, int teamPtr)
{
	int rec;
	int level;
	int countC0;
	int count80;
	int i;
	char* base;
	char* list;
	char* s;
	CUT_ENTITY_SLOT* slotPtr;
	char* targetPtr;
	char* found;

	float point[4];
	int entityId;
	int status;
	double ratio;
	double val;

	level = g_772f2c;
	if (level < 1) {
		return;
	}
	list = g_772eb4;
	if (teamPtr == g_772e9c) {
		base = list + 0xc0;
	}
	else {
		base = list + 0x80;
	}
	count80 = 0;
	for (i = 0; i < 0x10; i++) {
		entityId = *(int*) (list + 0x80 + i * 4);
		if (entityId != -1) {
			s = gm_LookupEntityRecordIn32SlotTable(entityId);
			if (s[8] != 0 && s[8] != 4) {
				count80++;
			}
		}
	}
	countC0 = 0;
	for (i = 0; i < 0x10; i++) {
		entityId = *(int*) (list + 0xc0 + i * 4);
		if (entityId != -1) {
			s = gm_LookupEntityRecordIn32SlotTable(entityId);
			if (s[8] != 0 && s[8] != 4) {
				countC0++;
			}
		}
	}
	if (teamPtr == g_772e9c) {
		ratio = (double) countC0 / (double) count80;
	}
	else {
		ratio = (double) count80 / (double) countC0;
	}
	if (ratio <= 0.5 && (unsigned short) gm_RandomMod(0x64) > 0x14) {
		found = 0;
		i = 0;
		while (i < 0x10 && found == 0) {
			entityId = *(int*) (base + i * 4);
			if (entityId != -1) {
				found = gm_LookupEntityRecordIn32SlotTable(entityId);
			}
			i++;
		}
		if (found == 0) {
			return;
		}
		slotPtr = (CUT_ENTITY_SLOT*) gm_FindOrCreateEntitySlot((void*) ctx, found);
		slotPtr->f_0 = ((ENTITY_SLOT*) found)->entity_id.s32;
		slotPtr->f_4 = 5;
		return;
	}
	rec = ctx;
	for (teamPtr = 0; teamPtr < 0x10; teamPtr++) {
		entityId = *(int*) (base + teamPtr * 4);
		if (entityId != -1) {
			CUT_ENTITY_SLOT tmp;
			s = gm_LookupEntityRecordIn32SlotTable(entityId);
			slotPtr = (CUT_ENTITY_SLOT*) gm_FindOrCreateEntitySlot((void*) rec, s);
			tmp = *slotPtr;
			val = gm_GetEntityHealthRatio(s) * 100.0;
			status = val;
			if (status >= 0x14) {
				goto attack;
			}
			if ((unsigned short) gm_RandomMod(0x64) <= 0x1e) {
			attack:
				targetPtr = (char*) cut_FindCombatTarget(s);
				if (targetPtr == 0) {
					continue;
				}
				tmp.f_0 = ((ENTITY_SLOT*) s)->entity_id.s32;
				tmp.f_4 = 2;
				tmp.f_10 = *(int*) (targetPtr + 4);
				cm_SendUpdateCutsceneEntitySlot(*(int*) (rec + 0x10), &tmp);
			}
			else {
				int scene;

				int map_y;
				float height;
				scene = *(int*) (d3_ActiveScene + 0xb0);
				targetPtr = d3_FindNearestEscapeNode(s);
				d3_TransformPoint(targetPtr, targetPtr + 0x4c, point);
				status = d3sm_3D2SuperMap((float*) scene, point, &ctx, &map_y, &height);
				if (status != 0) {
					continue;
				}
				tmp.f_0 = ((ENTITY_SLOT*) s)->entity_id.s32;
				tmp.f_10 = ctx;
				tmp.f_4 = 3;
				tmp.f_14 = map_y;
				cm_SendUpdateCutsceneEntitySlot(*(int*) (rec + 0x10), &tmp);
			}
		}
	}
}
#endif

/* --- cut_StartCombatAttack.c --- */

char ch_PickupAnimName[36] = "spezial/einhaendig_vom_boden_nehmen";

/* Dispatches the message task of one order record: looks up the order and its
   entity, picks the dialog page by order kind and entity state, and creates the
   message task. */
/* ADDRESS: GOLDTL 0x004d8200 */
/* ADDRESS: GOLDDETL 0x004c4ef0 */
/* ADDRESS: GOLDDE 0x004d6ba0 */
void cut_StartCombatAttack(int* p)
{
	float height;
	int save;
	char* map;
	WEAPON_SPEC* r;
	char* q;
	char* c;
	CH_ACTION_RECORD* task;
	ENTITY_SLOT* rec;
	int i;
	int ext;
	ENTITY_SLOT* ent;

	map = *(char**) (((char*) d3_ActiveScene) + 0xb0);
	if (p[1] == 0) {
		return;
	}
	if (p[0] == -1) {
		return;
	}
	rec = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(p[0]);
	r = gm_GetEquippedCombatGear((char*) rec);
	save = rec->home_building.s32;
	ent = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(p[4]);
	if (ent != 0) {
		ent->f_24 = p[10];
	}
	if (r != 0) {
		if (r->f_0 == 0x174) {
			goto block_174;
		}
		if (r->f_0 == 0x176) {
			goto check_174;
		}
	}
	if (*((char*) p + 0x1d) != 0) {
		q = rec->character_instance.p;
		c = *(char**) (q + 0x128);
		if (c == 0 || c[9] == '-' || c[9] == ':') {
			goto make_task;
		}
	}
	goto check_174;
make_task:
	if ((unsigned short) gm_RandomMod(10) > 8) {
		if (*(int*) (save + 4) == *(int*) ((char*) cut_CombatDefenderEntity + 4)) {
			d3snd_QueueSound(rec->entity_index.u16, cut_AttackerAttackSampleBank, "_K_C2C_ANGRIFF", -1, 500);
		}
		else {
			d3snd_QueueSound(rec->entity_index.u16, cut_DefenderAttackSampleBank, "_K_C2C_ANGRIFF", -1, 500);
		}
	}
	i = p[8];
	ext = p[9];
	if (i != 0) {
		ent->f_24 -= ext;
	}
	if (r == 0) {
		ch_QueuePlayAnimation(rec->character_instance.p, "kampf/schlagen1", 1);
	}
	else {
		if (r->f_0 == 0) {
			if (i != 0) {
				task = ch_CreateQueuedAction(rec->character_instance.p, gm_ResolveDuelHit, 8, 0x2e, 1);
			}
			else {
				task = ch_CreateQueuedAction(rec->character_instance.p, gm_ResolveDuelHit, 2, 0x2e, 1);
			}
		}
		else if (i != 0) {
			task = ch_CreateQueuedAction(rec->character_instance.p, gm_ResolveDuelHit, 6, 0x2e, 1);
		}
		else {
			task = ch_CreateQueuedAction(rec->character_instance.p, gm_ResolveDuelHit, 2, 0x2e, 1);
		}
		task->unbekannt_178 = 1.4f;
		task->f_17c.ip = (int*) ent;
		task->f_180.u16p = (unsigned short*) rec;
		task->f_184 = ext;
		task->f_188 = *(int*) (save + 4);
		strcpy(((char*) task) + 0xf0, ((char*) r) + 0x11);
		if ((r->f_0 == 0x16e || r->f_0 == 0x172) && i != 0) {
			p[0] = -1;
			p[1] = 0;
		}
	}
	ch_CreateAction(rec->character_instance.p, 0x3b, cut_RandMod(0x1e) + 0x8c);
check_174:
	if (r->f_0 != 0x174) {
		goto check_pot_throw;
	}
block_174:
	if (p[8] == 0) {
		goto check_pot_throw;
	}
	task = ch_CreateQueuedAction(rec->character_instance.p, (void (*)(int)) cut_FinishBombThrow, 6, 0x2e, 1);
	task->f_17c.ip = (int*) ent;
	task->f_180.u16p = (unsigned short*) rec;
	task->f_184 = p[5];
	task->f_188 = p[6];
	q = ((char*) task) + 0xf0;
	*(blk24*) q = *(blk24*) ch_PickupAnimName;
	if (*(int*) (((char*) cut_ActivePlayerEntity) + 4) == cut_CombatActive) {
		unsigned int tileX;
		int tileY;
		if (!d3sm_3D2SuperMap(
				(float*) map,
				(float*) (*(int*) (rec->character_instance.p + 0x34) + 0x4c),
				&d2_SharedTempX,
				&d2_SharedTempY,
				&height
			)) {
			return;
		}
		gm_FindBestBalancedTile((char*) rec, d2_SharedTempX, d2_SharedTempY, 8, &tileX, (unsigned int*) &tileY);
		cm_RequestChTalkAction((char*) *(int*) (rec->character_instance.p + 0x34), (int) tileX, tileY, 0);
		p[0] = -1;
		p[1] = 0;
	}
check_pot_throw:
	if (r->f_0 != 0x176) {
		return;
	}
	if (*((char*) p + 0x1d) == 0) {
		return;
	}
	task = ch_CreateQueuedAction(rec->character_instance.p, (void (*)(int)) cut_FinishPotThrow, 5, 0x2e, 1);
	task->f_17c.u16p = (unsigned short*) rec;
	task->f_180.s32 = p[5];
	task->f_184 = p[6];
	task->f_188 = *(int*) (save + 4);
	strcpy(((char*) task) + 0xf0, ((char*) r) + 0x11);
	ch_CreateAction(rec->character_instance.p, 0x3b, cut_RandMod(0x1e) + 0x8c);
	sb_PlayVoice((void*) cut_BombSampleBank, "topfwerfen_s", 1, 0x3f, 0x7f, 0, 0);
	p[0] = -1;
	p[1] = 0;
}
char cut_ShufflePoolLimit[4] = {0x01, 0x00, 0x00, 0x00};

/* --- gm_CancelEntityActionQueue.c --- */

/* ADDRESS: GOLDTL 0x004d85c0 */
/* ADDRESS: GOLDDETL 0x004c52b0 */
/* ADDRESS: GOLDDE 0x004d6f60 */
void gm_CancelEntityActionQueue(int* request)
{
	ENTITY_SLOT* record;

	if (request[1] == 0) {
		return;
	}
	if (request[0] == -1) {
		return;
	}
	record = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(request[0]);
	if (record == 0) {
		return;
	}
	ch_CancelActionQueue((char*) record->character_instance.s32);
}

/* --- cut_QueueHideCharacter.c --- */

typedef struct {
	short v[7];
} stamp14;
/* SIZE 0xe */

/* ADDRESS: GOLDDETL 0x004c52e0 */
/* ADDRESS: GOLDDE 0x004d6f90 */
void cut_QueueHideCharacter(int* a)
{
	char* e;
	char* o;

	if (a[1] == 0 || a[0] == -1) {
		return;
	}
	e = gm_LookupEntityRecordIn32SlotTable(a[0]);
	o = (char*) ch_CreateQueuedAction(
		(char*) ((ENTITY_SLOT*) e)->character_instance.s32,
		(void (*)(int)) ch_HideAttachedCharacter,
		5,
		0x2e,
		1
	);
	((CH_ACTION_RECORD*) o)->f_17c.p = e;
	*(stamp14*) (o + 0xf0) = *(stamp14*) "gestik/jubeln";
}

/* --- gm_StartGroundCollectAction.c --- */

/* ADDRESS: GOLD 0x004d7000 */
/* ADDRESS: GOLDDETL 0x004c5350 */
/* ADDRESS: GOLDDE 0x004d7000 */
void gm_StartGroundCollectAction(int* args)
{
	ENTITY_SLOT* e;
	unsigned short* s;
	char* p;
	char* o;

	if (args[1] == 0 || args[0] == -1) {
		return;
	}
	e = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(args[0]);
	s = e->home_building.u16p;
	ch_CancelActionQueue((char*) e->character_instance.s32);
	p = d3_FindSceneObject(0, 0x40, 0, (char*) (args + 4));
	if (p == 0) {
		return;
	}
#ifdef REBREW_GOLD
	*(int*) (*(char**) (p + 0x200) + 0xa) = *s;
#else
	*(int*) (*(char**) (p + 0x204) + 0xa) = *s;
#endif
	o = (char*)
		ch_CreateQueuedAction((char*) e->character_instance.s32, (void (*)(int)) cut_CollectGroundItem, 5, 0x2e, 1);
	((CH_ACTION_RECORD*) o)->f_17c.p = (char*) e;
	((CH_ACTION_RECORD*) o)->f_180.p = p;
	*(blk24*) (o + 0xf0) = *(blk24*) ch_PickupAnimName;
}

/* --- gm_StartGroundPickupAnimation.c --- */

/* ADDRESS: GOLDDETL 0x004c53f0 */
/* ADDRESS: GOLDDE 0x004d70a0 */
void gm_StartGroundPickupAnimation(int* a)
{
	ENTITY_SLOT* e;
	char* q;
	char* o;
	int h;

	if (a[1] == 0 || a[0] == -1) {
		return;
	}
	e = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(a[0]);
	ch_CancelActionQueue((char*) e->character_instance.s32);
	d3_FindSceneObject(0, 0x40, 0, (char*) (a + 4));
	h = e->f_1ac;
	if (h != 0) {
		q = *(char**) (e->character_instance.p + 0x34);
		d3_ApplyWorldTransformToObject(h, q + 0x4c, q + 0x18c);
		d3_SetObjectVisible(h, 1);
		e->f_1ac = 0;
	}
	o = ch_CreateAction((char*) e->character_instance.s32, 0x2e, 1);
	*(blk24*) (o + 0xf0) = *(blk24*) ch_PickupAnimName;
}

/* --- cut_CancelActorActions.c --- */

/* ADDRESS: GOLDDETL 0x004c54a0 */
/* ADDRESS: GOLDDE 0x004d7150 */
void cut_CancelActorActions(void* request)
{
	char buf[0x100];

	cut_CombatCancelledEntity = (int) gm_LookupEntityRecordById(*(int*) request);
	io_FormatTextBuffer(buf, (char*) 0x11b7, *(unsigned short*) cut_CombatCancelledEntity);
	d2_ShowStatusBanner(buf);
}

/* --- d3_UpdateConquerFlag.c --- */

#if defined(REBREW_GOLD)
#define FLAG_OWNER_OFF 0x200
#define FLAG_OBJ_OFF 0x204
#define FLAG_BITS_OFF 0x212
#define FLAG_BITS_MASK 0xf7
#define FLAG_BITS_OR 0x44
#else
#define FLAG_OWNER_OFF 0x204
#define FLAG_OBJ_OFF 0x208
#define FLAG_BITS_OFF 0x216
#define FLAG_BITS_MASK 0xfd
#define FLAG_BITS_OR 0x11
#endif

/* ADDRESS: GOLDTL 0x004d87f0 */
/* ADDRESS: GOLDDETL 0x004c54e0 */
/* ADDRESS: GOLDDE 0x004d7190 */
void d3_UpdateConquerFlag(int* orderRecord)
{
	char buf[0x100];
	float rotation[3];
	float position[4];
	char* info;
	ENTITY_SLOT* ent = 0;
	char* obj;
	BUILDING_RECORD* mode;
	unsigned char lod;

	ent = 0;
	if (orderRecord[1] == 0) {
		return;
	}
	info = d3_FindSceneObject(0, 0x40, 0, (char*) orderRecord + 0x10);
	if (orderRecord[0] != -1) {
		ent = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(orderRecord[0]);
		*(unsigned short*) (ent->character_instance.s32 + 0x8c) |= 0x400;
		io_FormatTextBuffer(buf, (char*) 0x11b8, ent->entity_index.u16);
		d2_ShowStatusBanner(buf);
	}
	if (*(char**) (info + FLAG_OWNER_OFF) != ((char*) ent)) {
		if (*(int*) (info + FLAG_OBJ_OFF) != 0) {
			d3_DestroyObject(*(D3_OBJECT**) (info + FLAG_OBJ_OFF));
			*(int*) (info + FLAG_OBJ_OFF) = 0;
		}
		if (ent != 0) {
			rotation[0] = 0.0f;
			rotation[1] = 0.0f;
			rotation[2] = 0.0f;
			d3_TransformPoint(info, info + 0x4c, position);
			obj = (char*) d3_CreateSceneModelObject(0, (char*) position, rotation, "ub_FLUCHTFLAGGE");
			d3_CombatFlagObjects[cut_CombatUnitCount] =
				(char*) d3_CreateSceneModelObject(0, (char*) position, rotation, str_empty);
			d3_ApplyObjectAnimation((int) obj, "sonstiges/anim_FLUCHTFLAGGE.baf", 1);
			mode = (BUILDING_RECORD*) ent->home_building.ip;
			if (mode != 0 && *(int*) ((char*) mode + 0x54) != 0 &&
				(*((char*) mode + 2) == 5 || *((char*) mode + 2) == 6 || *((char*) mode + 2) == 7)) {
				lod = mode->f_54 + 0x67;
			}
			else {
				lod = 0;
			}
			if (lod != 0) {
				SelectTextureSet(obj, *(void**) (obj + 0x1cc), lod, 1);
			}
			sprintf(obj, "CONQUER_FLAG");
			*(int*) (obj + FLAG_OWNER_OFF) = 0;
			((D3_OBJECT*) obj)->scene_kind = 4;
			((D3_OBJECT*) obj)->pick_mask = 1;
			*(unsigned char*) (obj + FLAG_BITS_OFF) =
				(*(unsigned char*) (obj + FLAG_BITS_OFF) & FLAG_BITS_MASK) | FLAG_BITS_OR;
			*(int*) (info + FLAG_OBJ_OFF) = (int) obj;
		}
		else {
			*(int*) (info + FLAG_OBJ_OFF) = 0;
		}
	}
	*(int*) (info + FLAG_OWNER_OFF) = (int) ent;
}

#undef FLAG_OWNER_OFF
#undef FLAG_OBJ_OFF
#undef FLAG_BITS_OFF
#undef FLAG_BITS_MASK
#undef FLAG_BITS_OR

/* --- cut_ExecuteCombatAttack.c --- */

#pragma intrinsic(memset)
/* SIZE 0x2c: event record passed to cm_SendCutCommand55 */
typedef struct {
	unsigned int ent;
	unsigned int kind;
	unsigned int p8;
	unsigned int pc;
	unsigned int target;
	unsigned int p14;
	unsigned int p18;
	unsigned char busy;
	unsigned char done;
	char p1e[2];
	int hit;
	int amount;
	unsigned int p28;
} Ev_4d89c0;

/* ADDRESS: GOLDTL 0x004d89c0 */
/* ADDRESS: GOLDDETL 0x004c56b0 */
/* ADDRESS: GOLDDE 0x004d7360 */
unsigned int cut_ExecuteCombatAttack(int ctx, unsigned int actor, int target)
{
	Ev_4d89c0 ev;
	int scene_supermap;
	WEAPON_SPEC* weapon;
	int item;
	int unit;

	scene_supermap = *(int*) (d3_ActiveScene + 0xb0);
	memset(&ev, 0, sizeof(ev));
	ev.ent = *(unsigned int*) (actor + 4);
	ev.kind = 2;
	ev.target = *(unsigned int*) (target + 4);
	if (*(char*) (actor + 0x1c4) == 1 || *(char*) (actor + 0x1c4) == 2 || *(char*) (actor + 0x1c4) == 3) {
		ev.busy = 1;
	}
	weapon = gm_GetEquippedCombatGear((void*) actor);
	if ((weapon->f_58 != 1 && weapon->f_58 != 2) || (item = (int) gm_FindEntityActiveItem((void*) actor)) == 0 ||
		*(int*) (item + 0x20) > 0) {
		if ((weapon->f_0 != 0x154 && weapon->f_0 != 0x156 && weapon->f_0 != 0x158 && weapon->f_0 != 0x16e &&
			 weapon->f_0 != 0x172 && weapon->f_0 != 0 && weapon->f_0 != 0x176) ||
			!(gm_CalcEntityFlatDistance((char*) actor, *(char**) ((unit = *(int*) (target + 0x184)) + 0x34)) >
			  weapon->f_c)) {
			if (*(int*) (*(int*) (actor + 0x184) + 0x128) == 0) {
				int roll;
				int building;
				int chance;
				int hit;

				roll = gm_RandomMod(0xff);
				building = *(int*) (actor + 0x16c);
				chance = (weapon->f_4 * 0.01) * *(unsigned char*) (actor + 0x83);
				if (roll > 0xff - chance) {
					hit = 1;
				}
				else {
					hit = 0;
				}
				if (hit) {
					ev.amount = (unsigned int) (cut_RandMod(weapon->f_6.u8 - weapon->f_5.u8) + weapon->f_5.u8) *
								*(float*) (target + 0x1c) * 0.01;
				}
				else {
					ev.amount = 0;
				}
				if (building != 0 && gm_HasActiveSpecialObject((void*) building, 0x2b9)) {
					ev.amount = ev.amount * 1.25f;
				}
				ev.done = 1;
				ev.hit = hit;
				if (*(int*) ((char*) cut_ActivePlayerEntity + 4) == cut_CombatActive && weapon->f_58 == 0) {
					int found;
					int count;
					int slot;
					int i;

					found = 0;
					count = *(unsigned char*) ((char*) cut_ActiveBattleContext + 0x30);
					for (i = 0; i < count; i++) {
						if (*(int*) ((char*) cut_ActiveBattleContext + 0x34 + i * 4) != -1 &&
							ctx != (int) (cut_ParticipantSlots + i * 0x35c)) {
							found = (int) (cut_ParticipantSlots + i * 0x35c);
							break;
						}
					}
					slot = (int) gm_FindOrCreateEntitySlot((void*) found, (char*) target);
					if (*(int*) (slot + 8) == -1 || cm_GetCommandStatus(*(int*) (slot + 8))) {
						*(int*) (slot + 8) = -1;
						if (*(int*) (slot + 4) == 0) {
							item = (int) gm_FindEntityActiveItem((void*) target);
							if (item != 0 && *(int*) (item + 0x20) > 0) {
								*(int*) (slot + 8) =
									cut_AssignTargetOrder((char*) found, (char*) target, (char*) actor, 0, 0);
							}
						}
					}
				}
				cm_RequestChangeBits(*(int*) (actor + 4), 0x1c8, 4, 0x20000000, 0);
				return cm_SendCutCommand55((void*) actor, 2, &ev);
			}
		}
		else {
			int spalte;
			int zeile;
			int hoehe;

			if (*(int*) (*(int*) (actor + 0x184) + 0x128) == 0 && !ev.busy &&
				d3sm_3D2SuperMap(
					(float*) scene_supermap,
					(float*) (*(int*) (unit + 0x34) + 0x4c),
					&spalte,
					&zeile,
					(float*) &hoehe
				) != 0 &&
				gm_FindNearestWalkableTile(spalte, zeile, &spalte, &zeile) != 0) {
				return cm_RequestChTalkAction((char*) *(int*) (*(int*) (actor + 0x184) + 0x34), spalte, zeile, 0);
			}
		}
	}
	return 0xffffffff;
}

#pragma function(memset)

/* --- gm_UpdateTaskProgress.c --- */

typedef struct TaskRec {
	int type;  /* 0x00 */
	int state; /* 0x04 */
	int timer; /* 0x08 */
	char c0c;  /* 0x0c */
	char pad0d[3];
	int f10;  /* 0x10 */
	int f14;  /* 0x14 */
	int f18;  /* 0x18 */
	char c1c; /* 0x1c */
	char c1d; /* 0x1d */
	char pad1e[2];
	int f20;   /* 0x20 */
	int f24;   /* 0x24 */
	int pad28; /* 0x28 */
} TaskRec;

typedef struct MsgRec {
	int f[11];
} MsgRec;

#define ENTITY_OBJECT(e) (*(int*) (*(int*) ((e) + 0x184) + 0x34))

#if defined(REBREW_GOLD)
#define SCENE_ENTITY_OFFSET 0x200
#else
#define SCENE_ENTITY_OFFSET 0x204
#endif

/* ADDRESS: GOLDTL 0x004d8d00 */
/* ADDRESS: GOLDDETL 0x004c59f0 */
/* ADDRESS: GOLDDE 0x004d76a0 */
void gm_UpdateTaskProgress(char* kontext)
{
	char talk_buf_b[0x30];
	char talk_buf_d[0x30];
	char talk_buf_c[0x30];
	char talk_buf_a[0x30];
	int ziel_entity_oder_null;
	int i;
	MsgRec nachricht;
	float welt_vec[4];
	float hoehe;
	int bereit;
	char* ziel;
	char* szenen_basis;
	WEAPON_SPEC* waffe;
	int begehbare_zeile;
	int begehbare_spalte;
	char* ziel_objekt;
	TaskRec* aufgabe;
	char* entity_zeiger;
	int anzahl;

	ziel_entity_oder_null = 0;
	szenen_basis = (char*) *(int*) (d3_ActiveScene + 0xb0);
	i = ziel_entity_oder_null;
	for (; i < 0x10; i++) {
		if (cut_CombatCancelledEntity) {
			return;
		}
		aufgabe = (TaskRec*) (kontext + 0x94) + i;
		if (aufgabe) {
			nachricht = *(MsgRec*) aufgabe;
		}
		if (aufgabe->state != 0 && aufgabe->type != -1) {
			ziel_objekt = (aufgabe->state == 5) ? gm_LookupEntityRecordById(aufgabe->type)
												: gm_LookupEntityRecordIn32SlotTable(aufgabe->type);
			waffe = (WEAPON_SPEC*) gm_GetEquippedCombatGear(ziel_objekt);
			if (!ziel_objekt || !*((unsigned char*) ziel_objekt + 8)) {
				if (waffe) {
					aufgabe->type = -1;
					aufgabe->state = 0;
					return;
				}
			}
			switch (aufgabe->state) {
			case 5:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				nachricht.f[0] = *(int*) (ziel_objekt + 4);
				nachricht.f[1] = 0;
				cm_SendCutCommand55(ziel_objekt, 7, nachricht.f);
				aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				break;
			case 1:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				if (!aufgabe->c0c) {
					if (!gm_FindNearestWalkableTile(aufgabe->f10, aufgabe->f14, &begehbare_spalte, &begehbare_zeile)) {
						break;
					}
					sprintf(talk_buf_a, "cmb_%i", *(int*) (ziel_objekt + 4));
					aufgabe->c0c = 1;
					cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
					aufgabe->timer = cm_RequestChTalkAction(talk_buf_a, begehbare_spalte, begehbare_zeile, 0);
				}
				else {
					d3_GridPointToWorld((int) szenen_basis, aufgabe->f10, aufgabe->f14, welt_vec);
					if (!CompareVector3WithinTolerance(
							welt_vec,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							30.0f
						)) {
						break;
					}
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				}
				break;
			case 2:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				ziel = gm_LookupEntityRecordIn32SlotTable(aufgabe->f10);
				if (ziel) {
					if (!*((unsigned char*) ziel + 8) ||
						*(int*) ((*(int*) (((ENTITY_SLOT*) ziel)->character_instance.s32 + 0x34)) + 0x218) == 1 ||
						ziel_objekt == 0 || *((unsigned char*) ziel_objekt + 8) == 0) {
						nachricht.f[0] = *(int*) (ziel_objekt + 4);
						nachricht.f[1] = 0;
						cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
						aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
						break;
					}
				}
				if (waffe->f_58 == 1 || waffe->f_58 == 2) {
					anzahl = (int) gm_FindEntityActiveItem(ziel_objekt);
					if (anzahl && *(int*) (anzahl + 0x20) <= 0) {
						nachricht.f[0] = *(int*) (ziel_objekt + 4);
						nachricht.f[1] = 0;
						aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
						break;
					}
				}
				bereit = 1;
				if (waffe->f_0 != 0x174) {
					if (waffe->f_0 == 0x176) {
						if (ziel) {
							int objekt = ENTITY_OBJECT(ziel);

							if (gm_CalcEntityFlatDistance(ziel_objekt, (char*) objekt) > waffe->f_c) {
								bereit = 0;
							}
							if (!aufgabe->c0c &&
								gm_CalcEntityFlatDistance(ziel_objekt, (char*) objekt) < waffe->f_c * 0.1) {
								bereit = 0;
							}
						}
						else {
							if (gm_GetEntityGridDistance(ziel_objekt, aufgabe->f14, aufgabe->f18) > waffe->f_c) {
								bereit = 0;
							}
							if (!aufgabe->c0c &&
								gm_GetEntityGridDistance(ziel_objekt, aufgabe->f14, aufgabe->f18) < waffe->f_c * 0.1) {
								bereit = 0;
							}
						}
					}
					else {
						if (ziel) {
							if (gm_CalcEntityFlatDistance(ziel_objekt, (char*) ENTITY_OBJECT(ziel)) > waffe->f_c) {
								bereit = 0;
							}
						}
						else {
							if (gm_GetEntityGridDistance(ziel_objekt, aufgabe->f14, aufgabe->f18) > waffe->f_c) {
								bereit = 0;
							}
						}
					}
				}
				else {
					bereit = 0;
					if (!aufgabe->c1d && !aufgabe->c0c) {
						if (gm_FindNearestWalkableTile(
								aufgabe->f14,
								aufgabe->f18,
								&begehbare_spalte,
								&begehbare_zeile
							)) {
							aufgabe->f14 = begehbare_spalte;
							aufgabe->f18 = begehbare_zeile;
							cm_RequestChTalkAction((char*) ENTITY_OBJECT(ziel_objekt), aufgabe->f14, aufgabe->f18, 0);
						}
						aufgabe->c0c = 1;
					}
					else if (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x128) == 0 && aufgabe->c0c) {
						d3_GridPointToWorld((int) szenen_basis, aufgabe->f14, aufgabe->f18, welt_vec);
						if (CompareVector3WithinTolerance(
								welt_vec,
								(float*) (ENTITY_OBJECT(ziel_objekt) + 0x4c),
								120.0f
							)) {
							bereit = 1;
						}
						else {
							bereit = 0;
						}
					}
				}
				if (bereit != *((unsigned char*) aufgabe + 0x1d) ||
					*(int*) (*(int*) (ziel_objekt + 0x184) + 0x128) == 0) {
					*((unsigned char*) aufgabe + 0x1d) = bereit;
					if (bereit) {
						int treffer;

						if (waffe->f_58 == 2) {
							treffer = 1;
						}
						else {
							int trupp = *(int*) (ziel_objekt + 0x16c);
							int wurf = gm_RandomMod(0xff);
							int chance;

							if (trupp == (int) cut_CombatAttackerEntity) {
								chance = ((waffe->f_4 * 0.01) * *((unsigned char*) ziel_objekt + 0x83)) *
										 cut_CombatDamageScale;
							}
							else {
								chance = (waffe->f_4 * 0.01) * *((unsigned char*) ziel_objekt + 0x83);
							}
							if (wurf > 0xff - chance) {
								treffer = 1;
							}
							else {
								treffer = 0;
							}
						}
						if (treffer) {
							if (ziel) {
								aufgabe->f24 = (cut_RandMod(waffe->f_6.u8 - waffe->f_5.u8) + waffe->f_5.u8) *
											   ((ENTITY_SLOT*) ziel)->scale.f32 * 0.01;
							}
							else {
								aufgabe->f24 = (cut_RandMod(waffe->f_6.u8 - waffe->f_5.u8) + waffe->f_5.u8) * 9.0;
							}
						}
						else {
							aufgabe->f24 = 0;
						}
						aufgabe->f20 = treffer;
						if (treffer && *(int*) (ziel_objekt + 0x16c) &&
							gm_HasActiveSpecialObject((void*) *(int*) (ziel_objekt + 0x16c), 0x2b9)) {
							aufgabe->f24 = aufgabe->f24 * 1.25f;
						}
						if (*(int*) ((char*) cut_ActivePlayerEntity + 4) == cut_CombatActive && waffe->f_58 == 0 &&
							ziel) {
							char* kampf = (char*) cut_ActiveBattleContext;
							int anzahl = *((unsigned char*) kampf + 0x30);
							char* gegner = 0;
							char* platz;
							int k;

							for (k = 0; k < anzahl; k++) {
								if (((int*) (kampf + 0x34))[k] != -1 && kontext != cut_ParticipantSlots + k * 0x35c) {
									gegner = cut_ParticipantSlots + k * 0x35c;
									break;
								}
							}
							platz = (char*) gm_FindOrCreateEntitySlot(gegner, ziel);
							if (*(int*) (platz + 8) == -1 || cm_GetCommandStatus(*(int*) (platz + 8))) {
								*(int*) (platz + 8) = -1;
								if (*(int*) (platz + 4) == 0) {
									char* gegenstand = (char*) gm_FindEntityActiveItem(ziel);

									if (gegenstand && *(int*) (gegenstand + 0x20) > 0) {
										cm_RequestChangeBits(*(int*) (ziel_objekt + 4), 0x1c8, 4, 0x20000000, 0);
										*(int*) (platz + 8) = cut_AssignTargetOrder(gegner, ziel, ziel_objekt, 0, 0);
									}
								}
							}
						}
					}
				}
				if (waffe->f_58 == 0) {
					if (!aufgabe->c1d && *(int*) (*(int*) (ziel_objekt + 0x184) + 0x128) == 0 && !aufgabe->c1c) {
						if (!d3sm_3D2SuperMap(
								(float*) szenen_basis,
								(float*) (ENTITY_OBJECT(ziel) + 0x4c),
								&begehbare_spalte,
								&begehbare_zeile,
								&hoehe
							)) {
							break;
						}
						aufgabe->f14 = begehbare_spalte;
						aufgabe->f18 = begehbare_zeile;
						sprintf(talk_buf_d, "cmb_%i", *(int*) (ziel_objekt + 4));
						aufgabe->timer = cm_RequestChTalkAction(
							talk_buf_d,
							begehbare_spalte,
							begehbare_zeile,
							(char*) ENTITY_OBJECT(ziel)
						);
					}
				}
				else if (waffe->f_58 == 1 || waffe->f_0 == 0x176) {
					if (!aufgabe->c1d && *(int*) (*(int*) (ziel_objekt + 0x184) + 0x128) == 0 && !aufgabe->c1c) {
						int spalte;
						int zeile;

						if (!d3sm_3D2SuperMap(
								(float*) szenen_basis,
								(float*) (ENTITY_OBJECT(ziel_objekt) + 0x4c),
								&spalte,
								&zeile,
								&hoehe
							)) {
							break;
						}
						if (ziel) {
							if (!d3sm_3D2SuperMap(
									(float*) szenen_basis,
									(float*) (ENTITY_OBJECT(ziel) + 0x4c),
									&aufgabe->f14,
									&aufgabe->f18,
									&hoehe
								)) {
								break;
							}
						}
						if (gm_FindBestBalancedTile(
								ziel_objekt,
								aufgabe->f14,
								aufgabe->f18,
								(waffe->f_c / *(float*) (szenen_basis + 0x10)) * 0.9,
								(unsigned int*) &begehbare_spalte,
								(unsigned int*) &begehbare_zeile
							)) {
							aufgabe->timer = cm_RequestChTalkAction(
								(char*) ENTITY_OBJECT(ziel_objekt),
								begehbare_spalte,
								begehbare_zeile,
								0
							);
						}
					}
				}
				if (aufgabe->c1d && *(int*) (*(int*) (ziel_objekt + 0x184) + 0x128) == 0) {
					if (waffe->f_58 == 2 && aufgabe->f20) {
						cm_RequestChangeBits(*(int*) (ziel_objekt + 4), 0x1c8, 4, 0x20000000, 0);
						cm_SendCutCommand55(ziel_objekt, 2, aufgabe);
						nachricht.f[0] = *(int*) (ziel_objekt + 4);
						nachricht.f[1] = 0;
						if (!d3sm_3D2SuperMap(
								(float*) szenen_basis,
								(float*) (ENTITY_OBJECT(ziel_objekt) + 0x4c),
								&d2_SharedTempX,
								&d2_SharedTempY,
								&hoehe
							)) {
							break;
						}
						if (gm_FindBestBalancedTile(
								ziel_objekt,
								d2_SharedTempX,
								d2_SharedTempY,
								0xc,
								(unsigned int*) &begehbare_spalte,
								(unsigned int*) &begehbare_zeile
							)) {
							aufgabe->timer = cm_RequestChTalkAction(
								(char*) ENTITY_OBJECT(ziel_objekt),
								begehbare_spalte,
								begehbare_zeile,
								0
							);
						}
						aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
					}
					else {
						cm_RequestChangeBits(*(int*) (ziel_objekt + 4), 0x1c8, 4, 0x20000000, 0);
						aufgabe->timer = cm_SendCutCommand55(ziel_objekt, 2, aufgabe);
					}
				}
				if ((waffe->f_0 == 0x16e || waffe->f_0 == 0x172) && aufgabe->f20) {
					if (!d3sm_3D2SuperMap(
							(float*) szenen_basis,
							(float*) (ENTITY_OBJECT(ziel_objekt) + 0x4c),
							&d2_SharedTempX,
							&d2_SharedTempY,
							&hoehe
						)) {
						break;
					}
					if (gm_FindBestBalancedTile(
							ziel_objekt,
							d2_SharedTempX,
							d2_SharedTempY,
							0xc,
							(unsigned int*) &begehbare_spalte,
							(unsigned int*) &begehbare_zeile
						)) {
						aufgabe->timer = cm_RequestChTalkAction(
							(char*) ENTITY_OBJECT(ziel_objekt),
							begehbare_spalte,
							begehbare_zeile,
							0
						);
					}
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				}
				break;
			case 3:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				if (!aufgabe->c0c) {
					if (!CompareVector3WithinTolerance(
							welt_vec,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							50.0f
						)) {
						if (gm_FindNearestWalkableTile(
								aufgabe->f10,
								aufgabe->f14,
								&begehbare_spalte,
								&begehbare_zeile
							)) {
							sprintf(talk_buf_c, "cmb_%i", *(int*) (ziel_objekt + 4));
							aufgabe->c0c = 1;
							aufgabe->timer = cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
							aufgabe->timer = cm_RequestChTalkAction(talk_buf_c, begehbare_spalte, begehbare_zeile, 0);
						}
					}
				}
				d3_GridPointToWorld((int) szenen_basis, aufgabe->f10, aufgabe->f14, welt_vec);
				if (!CompareVector3WithinTolerance(
						welt_vec,
						(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
						50.0f
					)) {
					break;
				}
				cm_SendCutCommand55(ziel_objekt, 1, nachricht.f);
				nachricht.f[0] = *(int*) (ziel_objekt + 4);
				nachricht.f[1] = 0;
				aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				break;
			case 6:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				if (!d3_FindSceneObject(0, 0x40, 0, (char*) &aufgabe->f10)) {
					cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				}
				anzahl = *(int*) (*(int*) (ziel_objekt + 0x184) + 0x128);
				if (!*((unsigned char*) aufgabe + 0x22)) {
					if (!anzahl) {
						aufgabe->c0c = 1;
						cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
						if (!gm_FindNearestWalkableTile(
								*((unsigned char*) aufgabe + 0x20),
								*((unsigned char*) aufgabe + 0x21),
								&begehbare_spalte,
								&begehbare_zeile
							)) {
							break;
						}
						aufgabe->timer = cm_RequestChTalkAction(
							(char*) *(int*) (*(int*) (ziel_objekt + 0x184) + 0x34),
							begehbare_spalte,
							begehbare_zeile,
							0
						);
					}
					else {
						d3_GridPointToWorld(
							(int) szenen_basis,
							*((unsigned char*) aufgabe + 0x20),
							*((unsigned char*) aufgabe + 0x21),
							welt_vec
						);
						if (!CompareVector3WithinTolerance(
								welt_vec,
								(float*) ((*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34)) + 0x4c),
								50.0f
							)) {
							break;
						}
						cm_SendCutCommand55(ziel_objekt, 4, nachricht.f);
						*((unsigned char*) nachricht.f + 0x22) = 1;
						aufgabe->timer = cm_SendCutCommand51(*(int*) (kontext + 0x10), nachricht.f);
					}
				}
				else if (*((unsigned char*) aufgabe + 0x22) == 1) {
					if (anzahl) {
						break;
					}
					if (*(int*) (ziel_objekt + 0x16c) == *(int*) ((int) &cut_CombatDefenderEntity)) {
						entity_zeiger = d3_FindSceneObject(0, 0x100, 0, "dummy_sp_OFF_WARENSAVE");
					}
					else {
						entity_zeiger = d3_FindSceneObject(0, 0x100, 0, "dummy_sp_DEF_WARENSAVE");
					}
					d3_TransformPoint(entity_zeiger, entity_zeiger + 0x4c, welt_vec);
					if (!d3sm_3D2SuperMap(
							(float*) szenen_basis,
							welt_vec,
							&begehbare_spalte,
							&begehbare_zeile,
							&hoehe
						)) {
						break;
					}
					if (!gm_FindNearestWalkableTile(
							begehbare_spalte,
							begehbare_zeile,
							&begehbare_spalte,
							&begehbare_zeile
						)) {
						break;
					}
					*((unsigned char*) nachricht.f + 0x20) = begehbare_spalte;
					*((unsigned char*) nachricht.f + 0x21) = begehbare_zeile;
					*((unsigned char*) nachricht.f + 0x22) = 2;
					cm_SendCutCommand51(*(int*) (kontext + 0x10), nachricht.f);
					aufgabe->timer = cm_RequestChTalkAction(
						(char*) *(int*) (*(int*) (ziel_objekt + 0x184) + 0x34),
						begehbare_spalte,
						begehbare_zeile,
						0
					);
				}
				else if (*((unsigned char*) aufgabe + 0x22) == 2) {
					d3_GridPointToWorld(
						(int) szenen_basis,
						*((unsigned char*) aufgabe + 0x20),
						*((unsigned char*) aufgabe + 0x21),
						welt_vec
					);
					if (!CompareVector3WithinTolerance(
							welt_vec,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							50.0f
						)) {
						break;
					}
					cm_SendCutCommand55(ziel_objekt, 5, nachricht.f);
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				}
				break;
			case 4:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				entity_zeiger = d3_FindSceneObject(0, 0x40, 0, (char*) &aufgabe->f10);
				if (entity_zeiger) {
					ziel_entity_oder_null = *(int*) (entity_zeiger + SCENE_ENTITY_OFFSET);
					d3_TransformPoint(entity_zeiger, entity_zeiger + 0x4c, welt_vec);
				}
				if (entity_zeiger &&
					(!ziel_entity_oder_null ||
					 (gm_EntitiesDifferByOwnerPtr(ziel_objekt, (char*) ziel_entity_oder_null) &&
					  (*((unsigned char*) ziel_entity_oder_null + 8) == 0 ||
					   !CompareVector3WithinTolerance(
						   welt_vec,
						   (float*) ((*(int*) (*(int*) ((char*) ziel_entity_oder_null + 0x184) + 0x34)) + 0x4c),
						   49.5f
					   ))))) {
					if (!aufgabe->c0c) {
						if (!CompareVector3WithinTolerance(
								welt_vec,
								(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
								49.5f
							)) {
							if (gm_FindNearestWalkableTile(
									aufgabe->f20,
									aufgabe->f24,
									&begehbare_spalte,
									&begehbare_zeile
								)) {
								aufgabe->c0c = 1;
								aufgabe->f20 = begehbare_spalte;
								aufgabe->f24 = begehbare_zeile;
								cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
								aufgabe->timer = cm_RequestChTalkAction(
									(char*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34)),
									begehbare_spalte,
									begehbare_zeile,
									0
								);
								goto after2;
							}
						}
					}
					if (aufgabe->c0c == 1 && *(int*) (*(int*) (ziel_objekt + 0x184) + 0x128) == 0 &&
						!CompareVector3WithinTolerance(
							welt_vec,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							49.5f
						)) {
						aufgabe->c0c = 0;
						goto after2;
					}
					if (!CompareVector3WithinTolerance(
							welt_vec,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							49.5f
						)) {
						break;
					}
					cm_SendCutCommand55(ziel_objekt, 3, nachricht.f);
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
					break;
				}
				else {
					d3_TransformPoint(entity_zeiger, entity_zeiger + 0x4c, welt_vec);
					if (gm_EntitiesDifferByOwnerPtr(
							ziel_objekt,
							(char*) *(int*) (entity_zeiger + SCENE_ENTITY_OFFSET)
						)) {
						if (*((unsigned char*) ziel_entity_oder_null + 8) > 0) {
							if (CompareVector3WithinTolerance(
									welt_vec,
									(float*) (*(int*) (*(int*) (ziel_entity_oder_null + 0x184) + 0x34) + 0x4c),
									49.5f
								)) {
								aufgabe->timer = cut_ExecuteCombatAttack(
									(int) kontext,
									(unsigned int) ziel_objekt,
									*(int*) (entity_zeiger + SCENE_ENTITY_OFFSET)
								);
								goto after2;
							}
						}
						else {
							goto case4b_msg;
						}
					}
					if (*((unsigned char*) ziel_entity_oder_null + 8) > 0) {
						break;
					}
				case4b_msg:
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
					break;
				}
				break;
			case 7:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				if (!aufgabe->c0c) {
					if (!gm_FindNearestWalkableTile(aufgabe->f10, aufgabe->f14, &begehbare_spalte, &begehbare_zeile)) {
						break;
					}
					sprintf(talk_buf_b, "cmb_%i", *(int*) (ziel_objekt + 4));
					aufgabe->c0c = 1;
					cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
					aufgabe->timer = cm_RequestChTalkAction(talk_buf_b, begehbare_spalte, begehbare_zeile, 0);
				}
				else {
					d3_GridPointToWorld((int) szenen_basis, aufgabe->f10, aufgabe->f14, welt_vec);
					if (!CompareVector3WithinTolerance(
							welt_vec,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							30.0f
						)) {
						break;
					}
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				}
				break;
			case 8:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				if (aufgabe->c0c) {
					break;
				}
				aufgabe->c0c = 1;
				aufgabe->timer = cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
				break;
			after2:;
			}
			*(int*) ((int) &gm_TaskProgressCounter) += 0x1f;
		}
	}
}

#undef ENTITY_OBJECT
#undef SCENE_ENTITY_OFFSET

/* --- cut_RunTacticalCombat.c --- */

typedef struct TacticalEnt {
	unsigned short id;
	unsigned char kind;
} TacticalEnt;

typedef struct TacticalParty {
	char pad0[0x30];
	unsigned char count;
	char pad31[3];
	int ids[1];
} TacticalParty;

typedef struct TacticalObj {
	char pad0[0x88];
	int owner;
} TacticalObj;

typedef struct TacticalUnit {
	char pad0[0x184];
	TacticalObj* obj;
} TacticalUnit;

typedef struct TacticalSlot {
	char pad0[0x35c];
} TacticalSlot;
/* SIZE 0x35c */

typedef struct TacticalGame {
	int pad0;
	int player;
} TacticalGame;

/* ADDRESS: GOLD 0x004d88c0 */
/* ADDRESS: GOLDDETL 0x004c6c10 */
/* ADDRESS: GOLDDE 0x004d88c0 */
void cut_RunTacticalCombat(int arg)
{
	unsigned int last;
	int r;
	TacticalEnt* e;
	int id;
	int i;

	last = (unsigned int) tb_TimerTicks - 0x15e;
	r = gm_RandomMod(100);
	cut_RefreshCombatContextCharacters();
	((void (*)(int)) d2_InitCombatHud)(arg);
	tp_cut_CombatAmbientTrack = 0;
	if (r < 0x32) {
		tp_cut_CombatAmbientTrack = msx_StartAmbientTrack("Athmos\\Kampfathmo_1.mp3", 0xb);
	}
	else {
		tp_cut_CombatAmbientTrack = msx_StartAmbientTrack("Athmos\\Kampfathmo_2.mp3", 0xb);
	}
	cut_TacticalCombatPaused = 0;
	while (main_RunFrameLoop(cut_RunTacticalCombat, 0xfd6c6) != 0) {
		if (cut_CombatResolved != 0) {
			break;
		}
		if (((*(int*) &gm_ClientModeFlags) & 4) == 0 && io_LastKeyScancode == 0x39) {
			cut_TacticalCombatPaused = cut_TacticalCombatPaused == 0;
			for (i = 0; i < 0x20; i++) {
				if (((TacticalUnit**) ch_ContextCharacters)[i] != 0 &&
					((TacticalUnit**) ch_ContextCharacters)[i]->obj->owner == d3_ActiveScene) {
					ch_SetAnimationPaused(((TacticalUnit**) ch_ContextCharacters)[i]->obj, cut_TacticalCombatPaused);
				}
			}
			d2_ShowStatusBanner(&(*str_empty));
		}
		if (cut_TacticalCombatPaused != 0) {
			d2_ShowStatusBanner(txt_TextEntries[4397]);
		}
		else {
			d2_UpdateCombatFrame((char*) arg);
		}
		if (cut_CombatCancelledEntity != 0 || cut_CombatResolved != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (cut_TacticalCombatPaused == 0) {
			if ((unsigned int) tb_TimerTicks > last + 0x1a4) {
				for (i = 0; i < ((TacticalParty*) cut_ActiveBattleContext)->count; i++) {
					id = ((TacticalParty*) cut_ActiveBattleContext)->ids[i];
					if (id != -1) {
						e = (TacticalEnt*) gm_LookupEntityRecordById(id);
						if (e != 0 && e->kind != 6 && e->kind != 7) {
							cut_AssignCombatTeamOrders((char*) e);
						}
					}
				}
				last = tb_TimerTicks;
			}
			if (((TacticalGame*) cut_ActivePlayerEntity)->player == cut_CombatActive) {
				cut_ResolveCombatWinner((struct COMBAT_WORLD*) ((TacticalParty*) cut_ActiveBattleContext));
				for (i = 0; i < ((TacticalParty*) cut_ActiveBattleContext)->count; i++) {
					if (((TacticalParty*) cut_ActiveBattleContext)->ids[i] != -1) {
						gm_UpdateTaskProgress((char*) &((TacticalSlot*) cut_ParticipantSlots)[i]);
					}
				}
			}
			if (cut_CombatCancelledEntity != 0 || cut_CombatResolved != 0) {
				d2_DialogCloseRequested = 1;
			}
		}
	}
	d2_DestroyCombatHud();
}
