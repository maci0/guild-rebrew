/* clang-format off */

#if !defined(REBREW_SERVER)
#define timeGetTime timeGetTime_in_header
#endif
#include <string.h>

#if !defined(REBREW_SERVER)
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#endif
#include "Develop/rebrew_types.h"
#include "Develop/rebrew_globals.h"
#include "Develop/Units/Error/error.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/alchemistry_logic.h"
#include "Develop/DieGildeAddOn/game/entity.h"
#include "Develop/DieGildeAddOn/command/command.h"

#if !defined(REBREW_SERVER)
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"

#if !defined(REBREW_SERVER)
#include "Develop/DieGildeAddOn/game/spiel.h"
#endif
#include "Develop/Units/net/nt_connection.h"
#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"

#if !defined(REBREW_SERVER)
#include <stdio.h>
#endif
#include "Develop/DieGildeAddOn/game/entity_slot.h"

#if !defined(REBREW_SERVER)
#include "Develop/DieGildeAddOn/game/gold_client_globals.h"
#include "Develop/DieGildeAddOn/game/game_matrices.h"
#include <stdlib.h>
#include <windows.h>
#include "Develop/DieGildeAddOn/game/alchemy_command_tags.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/Units/net/net.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#endif
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

#if !defined(REBREW_SERVER)
#include "Develop/Units/vfs/vfs.h"
#endif

#if !defined(REBREW_SERVER)
#undef timeGetTime
#endif
/* clang-format on */

#if !defined(REBREW_SERVER)
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define FEUD_SLOTS ((ENTITY_SLOT*) gm_EntitySlotTable)
#define FEUD_MAX(a, b) (((a) > (b)) ? (a) : (b))
#define FEUD_MIN(a, b) (((a) < (b)) ? (a) : (b))
/* The servers link these constants by name; the clients hold them as literals. */
#define g_const_neg_1_0 (-1.0f)
#define gm_CharacterStatScale 252.0f
#endif

#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
#define AHM_BUILDING_PROTOTYPES g_entity_type_table
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
#define AHM_BUILDING_PROTOTYPES ((char*) lpGebaeudePROT)
#endif

#if defined(REBREW_SERVERDE)
/* Offset of the first avatar record: the German server's table has no leading zero dword. */
#define AVATAR_BASE 0
#endif

#if !defined(REBREW_SERVERDE)
/* Offset of the first avatar record: the German server's table has no leading zero dword. */
#define AVATAR_BASE 4
#endif

#if !defined(REBREW_SERVER)
#define MINV(a, b) ((a) < (b) ? (a) : (b))
#define MAXV(a, b) ((a) > (b) ? (a) : (b))
#endif

#if !defined(REBREW_SERVER)
typedef struct AI_TURN_ENTITY AI_TURN_ENTITY;

typedef struct AI_TURN_ENTITY_ai_UpdateEntityTurn {
	char bytes[0x21c];
} AI_TURN_ENTITY_ai_UpdateEntityTurn;

typedef struct AI_TURN_BUILDING {
	char bytes[0xa9];
} AI_TURN_BUILDING;

typedef struct AI_TURN_PROTO {
	char bytes[0x24d];
} AI_TURN_PROTO;

/* SIZE 0xe */
/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	unsigned char kind;
	char pad3;
	int h;
	char pad8[0x24 - 8];
	int gold;
	char pad28[0x1cc - 0x28];
	int flags;
	char pad1d0[0x21c - 0x1d0];
} AI_STEP_ENTITY;

typedef struct Ent {
	unsigned short id;
	unsigned char kind;
	char pad3;
	unsigned int seed;
	char pad8[0x21c - 8];
} Ent;

/* SIZE 0x24 */
typedef struct {
	int unk_00;
	int unk_04;
	int building_id;
	ALCHEMY_PLAYER_PROTOTYPE player_prototype;
	int screen_y;
	int screen_x;
	int score_bonus_attr1_bits;
} AHM_ALLOC_ALCHEMIST_MSG;

/* SIZE 0x18 */
typedef struct {
	int tag;
	int entity_id;
	int arg;
	int unk_0c;
	union {
		int s32;
		float f32;
	} value;
	int unk_14;
} AHM_COMMAND_MSG;

#endif
/* SIZE 0x8 */
typedef struct {
	int key;
	int val;
} PAIR;

/* SIZE 0x14 */
typedef struct {
	char hdr[8];
	int key;
	char pad[4];
	int val;
} SRC;

/* SIZE 0x3c */
typedef struct {
	char hdr[0xc];
	PAIR entries[6];
} TGT;

#if !defined(REBREW_SERVER)
extern GAME_TIMESTAMP ai_LastTurnTimestamp;
#endif

#if defined(REBREW_GOLD)
extern int g_f89580;
extern int g_f89584;
extern int g_f89594;
extern int g_f8a0f4;
extern int g_f8a0b0;
extern int g_f8a0e4;
extern int g_f8a0e0;
extern int g_f8a0e8;
extern int g_f8a0ec;
extern int g_f8a0f0;
extern int g_f8a0a0;
extern int g_f8a0a4;
extern int g_f8a0a8;
extern int g_f8a0ac;
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
extern int g_100e774;
extern int g_100e730;
extern int g_100e764;
extern int g_100e768;
extern int g_100e76c;
extern int g_100e770;
extern int g_100e724;
extern int g_100e728;
extern int g_100e72c;
#endif

#if !defined(REBREW_SERVER)
char* he_StartHandlungSearch(int, int, int);
char* he_fn_Handlung(void);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
unsigned short gm_RandomMod(int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_AppendPacketFieldValue(int, int, int, void*);
void cm_RequestChangeAttribute(void);
void cm_RequestCopyEntityData(int, int, int, int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int he_NotifyFeudDeclared(void*, void*);
void* he_NotifyFeudEscalated(void*, void*);
void he_NotifyFeudEnded(void*, void*);
extern char* g_889f74;
extern char* g_7e3f30;
extern char g_770b82[];
extern char g_7d5f82[];
extern int g_770ae4;
extern int g_770ae6;
extern int g_6f0468;
extern AM_METHOD am_Methods[];
int cm_RequestAssignWorker(int player, char assignment_flag, int role_id, int worker_kind);
void ai_BuildActionCandidates(AI_TURN_ENTITY_ai_UpdateEntityTurn* subjectArg);
int gm_GetElapsedMinutes(GAME_TIMESTAMP* a, GAME_TIMESTAMP* b);
void ai_RepairMeisterObjects(char* e);
#endif
extern char* txt_TextEntries[];
extern unsigned int vfs_fwrite(void* buf, int size, int count, char* stream);

#if defined(REBREW_SERVER)
int gm_RandomMod(int range);
#endif
void gm_AddObjekt(int p1, int p2, int p3);

#if defined(REBREW_SERVER)
int gm_LookupEntityRecordById(int);
#endif
void gm_KillSpieler(int index, int param);
void* gm_NextEntityQueryMatch(void);
extern unsigned char ahm_AvatarTable[];
int* gm_LookupWeaponSpec(int);

#if !defined(REBREW_SERVER)
extern ALCHEMY_PLAYER_PROTOTYPE* ahm_PlayerPrototypes;
extern ALCHEMY_RECIPE_PROTOTYPE* ahm_RecipePrototypes;
__declspec(dllimport) unsigned long __stdcall timeGetTime(void);
unsigned int vfs_ReadData(char* buf, unsigned int size, unsigned int count, void* f);
extern char s_6b5c60[];
void ahm_ShufflePlayerPrototypes(void);
int ahm_FindObjektByObName(char* name);
char* ahm_GetWorkshopOwner(char* building);
int cm_SendAllocAlchemist(AHM_ALLOC_ALCHEMIST_MSG* message);
int cm_RequestAhmCommand(AHM_COMMAND_MSG* message);
#endif
int ahm_CountActiveSlots(char* entity);
unsigned short* gm_QueryEntities(int, int, ...);
extern void gm_RemoveObjectByType(int*, int);
void init_SpawnBuildingCharacter(int, int, int, int, int);
void ch_AssignHeadIcon(unsigned short*);
int ahm_CountUnusedAvatars(void);
unsigned char* ahm_FindAvatar(int key);
int ahm_fio_SaveAvatars(void* file);
int ahm_fio_LoadAvatars(void* file);
float ahm_CalcTraitBonus(int level, int percent, int count);
void ahm_CalcTraitLimits(int level, int* out);
int ahm_CanAffordUpgrade(char* entity, int level, int percent, int count, int* need_rank, int* need_money);
void ahm_GetLabUpgrades(char* lab, int* furnace, int* tools);
void ahm_GetLabRisk(char* lab, float* explode, float* fail);
float ahm_GetLabYieldFactor(char* lab);
int ahm_CountBusyWorkers(char* building);
int ahm_PickBestWorker(char* workers, int n);
int ahm_CompareBestWorkers(char* a, int na, char* b, int nb);

#if !defined(REBREW_SERVER)
float ai_DifficultyFactor = 1.0f;
float ai_DifficultyRate = 0.5f;
char* ai_FeudTargetEntity = 0;
#endif

#if defined(REBREW_GOLD)
int g_f8a0a8;
int g_f8a0ac;
int g_f8a0b0;
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
int g_100e728;
int g_100e72c;
int g_100e730;
#endif

#if !defined(REBREW_SERVER)
char* ai_CurrentMeisterBuilding;
int ai_TradeCartCount;
int ai_WeaponGoodsIds[1];
int g_100e764;
#endif

#if defined(REBREW_GOLD)
int g_f8a0e8;
int g_f8a0ec;
int g_f8a0f0;
int g_f8a0f4;
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
int g_100e768;
int g_100e76c;
int g_100e770;
int g_100e774;
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0047d9d0 */
/* ADDRESS: GOLDDE 0x0047d9e0 */
int ai_InitGoodsAndContext(void)
{
	g_f89580 = 0;
	g_f89584 = 0;
	sim_SetSyncParams(((int) &ai_LastTurnTimestamp), 6, 0, 0);
	g_f89594 = 0;
	if (am_InitMethods() == 0) {
		return 0;
	}

	g_f8a0f4 = 0;
	g_f8a0b0 = 0;
	g_f8a0e4 = 0x154;
	g_f8a0e0 = 0x156;
	g_f8a0e8 = 0x158;
	g_f8a0ec = 0x172;
	g_f8a0f0 = 0x16e;
	g_f8a0a0 = 0x174;
	g_f8a0a4 = 0x176;
	g_f8a0a8 = 0x15e;
	g_f8a0ac = 0x160;

	return 1;
}

#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0047ce90 */
/* ADDRESS: GOLDDETL 0x0046be50 */
int ai_InitContextAndGoodsLists(void)
{
	ai_NextTurnEntityIndex = 0;
	ai_LastTurnTimestamp.unit_0 = 0;
	((void (*)(void*, int, int, int)) sim_SetSyncParams)(&ai_LastTurnTimestamp, 6, 0, 0);
	ai_TurnCarryAccumulator = 0;
	if (!am_InitMethods()) {
		return 0;
	}
	g_100e774 = 0;
	g_100e730 = 0;
	g_100e764 = 0x154;
	ai_WeaponGoodsIds[0] = 0x156;
	g_100e768 = 0x158;
	g_100e76c = 0x172;
	g_100e770 = 0x16e;
	ai_ArmorGoodsIds[0] = 0x174;
	g_100e724 = 0x176;
	g_100e728 = 0x15e;
	g_100e72c = 0x160;
	return 1;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0047da70 */
/* ADDRESS: GOLDDE 0x0047da80 */
void ai_UpdateAllEntityDrives(void)
{
	int p;
	for (p = (int) g_slot_table; p < ((int) g_slot_table + 0x65400); p += 0x21c) {
		if (*(unsigned short*) p != 0xffff) {
			ai_UpdateEntityDrives(p);
		}
	}
}

#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0047cf30 */
/* ADDRESS: GOLDDETL 0x0046bef0 */
void ai_UpdateAllEntityDrives(void)
{
	int p;
	for (p = (int) &gm_EntitySlotTable; p < ((int) &gm_EntitySlotTable + 0x65400); p += 0x21c) {
		if (*(unsigned short*) p != 0xffff) {
			ai_UpdateEntityDrives(p);
		}
	}
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x0047daa0 */
/* ADDRESS: GOLDTL 0x0047cf60 */
/* ADDRESS: GOLDDETL 0x0046bf20 */
/* ADDRESS: GOLDDE 0x0047dab0 */
void ai_UpdateEntityDrives(char* entity_bytes)
{
	double weighted_score;
	float best_score;
	float* drive_score;
	int selected_drive;
	int drive_index;
	ENTITY_RECORD* entity = (ENTITY_RECORD*) entity_bytes;

	entity->drive_focus_decay = (float) MIN(
		MAX(0.0,
			entity->drive_focus_decay_increment + entity->drive_focus_decay -
				entity->drive_focus_decay_damping * entity->drive_focus_decay),
		1000.0
	);
	best_score = 0.0f;
	selected_drive = *(int*) &best_score;
	for (drive_index = 0; drive_index < ENTITY_DRIVE_COUNT; drive_index++) {
		if (drive_index != entity->current_drive_id) {
			if (drive_index == 1) {
				entity->drives[1].score = 0.0f;
			}
			else if (drive_index == 0) {
				if (*(int*) (entity_bytes + 0x194) > 6) {
					entity->drives[0].score = 0.0f;
				}
				else {
					goto update;
				}
			}
			else if (drive_index == 2) {
				if (*(int*) (entity_bytes + 0x170) != 0 || entity_bytes[2] == 3) {
					entity->drives[2].score = 0.0f;
				}
				else {
					goto update;
				}
			}
			else if (drive_index == 3) {
				entity->drives[drive_index].score = (float) MIN(
					MAX(0.0,
						entity->drives[drive_index].increment * *(float*) (entity_bytes + 0x1e4) +
							entity->drives[drive_index].score -
							entity->drives[drive_index].damping * entity->drives[drive_index].score),
					1000.0
				);
			}
			else {
			update:
				drive_score = &entity->drives[drive_index].score;
				*drive_score = (float) MIN(
					MAX(0.0,
						entity->drives[drive_index].increment + *drive_score -
							entity->drives[drive_index].damping * *drive_score),
					1000.0
				);
			}
		}
		if (drive_index == entity->current_drive_id) {
			weighted_score = (2.0 - entity->drive_focus_decay * 0.002) * entity->drives[drive_index].score;
			if (weighted_score >= best_score) {
				best_score = weighted_score;
				selected_drive = drive_index;
			}
		}
		else if (entity->drives[drive_index].score >= best_score) {
			best_score = entity->drives[drive_index].score;
			selected_drive = drive_index;
		}
	}
	if (selected_drive != entity->current_drive_id) {
		drive_score = &entity->drives[entity->current_drive_id].score;
		if (*drive_score >= 1000.0f) {
			*drive_score -= 50.0f;
		}
		entity->current_drive_id = (unsigned char) selected_drive;
		entity->drive_focus_decay = 0.0f;
	}
}

/* ADDRESS: GOLD 0x0047dcf0 */
/* ADDRESS: GOLDTL 0x0047d1b0 */
/* ADDRESS: GOLDDETL 0x0046c170 */
/* ADDRESS: GOLDDE 0x0047dd00 */
int ai_GetMaxActiveTradeActions(void)
{
	int v;

	v = (*(float*) ((char*) &gm_TargetCityPopulation) * 0.006);
	if (v < 5) {
		return 5;
	}
	if (v > 0x10) {
		return 0x10;
	}
	return v;
}

/* ADDRESS: GOLDTL 0x0047d1e0 */
/* ADDRESS: GOLDDETL 0x0046c1a0 */
/* ADDRESS: GOLDDE 0x0047dd30 */
int he_CountActiveTradeActions(void)
{
	int n;
	char* p;

	n = 0;
	for (p = he_StartHandlungSearch(1, 0, 0xb); p != 0; p = he_fn_Handlung()) {
		if (p[0xf1] == 0) {
			n++;
		}
	}
	return gm_PlayerCount * ai_DispatchedTradeCount + n;
}

/* gm_IsNpcEntityState -- a[2] in {2,5,4,3}. */
/* ADDRESS: GOLD 0x0047dd60 */
/* ADDRESS: GOLDTL 0x0047d220 */
/* ADDRESS: GOLDDETL 0x0046c1e0 */
/* ADDRESS: GOLDDE 0x0047dd70 */
int gm_IsNpcEntityState(char* a)
{
	return a[2] == 2 || a[2] == 5 || a[2] == 4 || a[2] == 3;
}

/* Both TL clients keep the entity pointer in ECX across the adjacent helper. */
/* ADDRESS: GOLDTL 0x0047d240 */
/* ADDRESS: GOLD 0x0047dd80 */
/* ADDRESS: GOLDDETL 0x0046c200 */
/* ADDRESS: GOLDDE 0x0047dd90 */
int ai_IsEntityTurnActive(char* entity)
{
	int client_socket;

	if (gm_IsNpcEntityState(entity) == 0) {
		return 0;
	}
	if (gm_PlayerCount == 0) {
		return 1;
	}
	client_socket = nt_ClientSocket;
	if (client_socket != -1) {
		if (((ENTITY_SLOT*) entity)->entity_id.u32 % gm_PlayerCount != nt_LocalShardIndex) {
			return 0;
		}
	}
	else {
		if (((ENTITY_SLOT*) entity)->entity_id.u32 % gm_PlayerCount != main_PlayerTurnIndex) {
			return 0;
		}
	}
	return 1;
}

/* ADDRESS: GOLD 0x0047dde0 */
/* ADDRESS: GOLDTL 0x0047d2a0 */
/* ADDRESS: GOLDDETL 0x0046c260 */
/* ADDRESS: GOLDDE 0x0047ddf0 */
AI_TURN_ENTITY* ai_UpdateEntityFeud(AI_TURN_ENTITY* entityArg)
{
	ENTITY_SLOT* entity;
	ENTITY_SLOT* other;
	int best;
	float bestscore;
	int i;
	int d;
	float f;
	unsigned short self;
	int action;

	entity = (ENTITY_SLOT*) entityArg;
	if (entity->patrol_target == -1) {
		best = -1;
		bestscore = 128.0f;
		if (!(entity->f_166.c != 0 || entity->grade.c != 0 || entity->entity_state.c == 5)) {
			return (0);
		}
		for (i = 0; i < 0x300; i++) {
			self = entity->entity_index.u16;
			if ((i != self && FEUD_SLOTS[i].entity_state.c == 6) || FEUD_SLOTS[i].entity_state.c == 7 ||
				(gm_IsNpcEntityState(&FEUD_SLOTS[i]) != 0 &&
				 (FEUD_SLOTS[i].f_166.c != 0 || FEUD_SLOTS[i].grade.c != 0))) {
				d = abs(amt_GetEffectiveRoleLevel(i, 0) - amt_GetEffectiveRoleLevel(self, 0));
				f = (10.0f - (float) d * 0.5f) * 0.1f;
				if ((float) gm_RelationDeltaMatrix[i][entity->entity_index.u16] * f < bestscore) {
					if (gm_CalcEntityFavor(i, entity->entity_index.u16, 1) < 34.0f) {
						bestscore = (float) gm_RelationDeltaMatrix[i][entity->entity_index.u16] * f;
						best = i;
					}
				}
			}
		}
		if (best == -1) {
			return 0;
		}
		d = gm_EntityRelationMatrix[best][entity->entity_index.u16] / 2 +
			gm_RelationDeltaMatrix[best][entity->entity_index.u16];
		if (d < -50 - gm_RandomMod(0x20)) {
			unsigned char b;

			b = 0;
			cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
			cm_AppendPacketFieldDelta(1, 1, 0x215, &b);
			b = abs((int) bestscore) / 3 + 1;
			b = FEUD_MAX(FEUD_MIN(b, gm_DifficultyLevel * 2 + 0x23), gm_DifficultyLevel * 2 + 0xf);
			cm_AppendPacketFieldDelta(1, 1, 0x216, &b);
			cm_AppendPacketFieldDelta(4, 1, 0x210, &FEUD_SLOTS[best].entity_id);
			cm_AppendPacketFieldDelta(1, 1, 0x214, &gm_RelationDeltaMatrix[best][entity->entity_index.u16]);
			cm_RequestChangeAttribute();
			cm_RequestCopyEntityData(FEUD_SLOTS[best].entity_id.s32, entity->entity_id.s32, 0, 2);
			he_NotifyFeudDeclared(entity, &FEUD_SLOTS[best]);
		}
		return 0;
	}
	other = gm_LookupEntityRecordById(entity->patrol_target);
	/* action: 0 = end the feud, 1 = escalate, 2 = keep level 1, 3 = raise the level */
	if ((entity->f_166.c != 0 || entity->grade.c != 0 || entity->entity_state.c == 5) && other != 0 &&
		(other->grade.c != 0 || other->f_166.c != 0 || other->entity_state.c == 6 || other->entity_state.c == 7 ||
		 other->entity_state.c == 5) &&
		entity->f_215.u8 <= entity->f_216.u8 + 5) {
		if (entity->f_215.u8 >= entity->f_216.u8) {
			action = 2;
		}
		else if (gm_RelationDeltaMatrix[other->entity_index.u16][entity->entity_index.u16] + entity->f_214 > 0) {
			action = 3;
		}
		else {
			action = 1;
		}
	}
	else {
		action = 0;
	}
	if (action == 0) {
		unsigned char b;
		int none;
		char delta;

		b = 0;
		delta = 0;
		none = -1;
		cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0x215, &b);
		cm_AppendPacketFieldDelta(1, 1, 0x216, &b);
		cm_AppendPacketFieldDelta(4, 1, 0x210, &none);
		cm_AppendPacketFieldDelta(1, 1, 0x214, &delta);
		b = 1;
		cm_AppendPacketFieldDelta(1, 1, 0x218, &b);
		cm_RequestChangeAttribute();
		if (other != 0) {
			cm_RequestCopyEntityData(entity->patrol_target, entity->entity_id.s32, 0x3c, 2);
			he_NotifyFeudEnded(entity, other);
		}
		goto zero;
	}
	/*2*/ if (action == 2) {
		unsigned char b;

		b = 1;
		cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
		cm_AppendPacketFieldValue(1, 1, 0x215, &b);
		b = 1;
		cm_AppendPacketFieldDelta(1, 1, 0x218, &b);
		cm_RequestChangeAttribute();
		goto zero;
	}
	/*3*/ if (action == 3) {
		unsigned char b;

		b = entity->f_216.u8 + 1;
		cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0x215, &b);
		b = 1;
		cm_AppendPacketFieldDelta(1, 1, 0x218, &b);
		cm_RequestChangeAttribute();
		goto zero;
	}
	if (entity->f_215.u8 > 3) {
		goto done;
	}
	/*1*/ {
		unsigned char b;

		b = gm_RandomMod(2) + 1;
		cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
		cm_AppendPacketFieldValue(1, 1, 0x215, &b);
		if (entity->f_215.u8 + b > 3) {
			cm_AppendPacketFieldDelta(1, 1, 0x218, &entity->f_217);
		}
		cm_RequestChangeAttribute();
		if (entity->f_215.u8 + b > 3) {
			he_NotifyFeudEscalated(entity, other);
		}
		else {
			other = 0;
		}
		goto done;
	}

zero:
	other = 0;
done:
	return (AI_TURN_ENTITY*) other;
}

/* ADDRESS: GOLD 0x0047e350 */
/* ADDRESS: GOLDTL 0x0047d810 */
/* ADDRESS: GOLDDETL 0x0046c7d0 */
/* ADDRESS: GOLDDE 0x0047e360 */
void ai_UpdateEntityTurn(AI_TURN_ENTITY_ai_UpdateEntityTurn* entity)
{
	int remaining;
	char buf[1024];
	int found;
	unsigned int lo;
	unsigned int hi;
	AI_TURN_BUILDING* building;
	AI_TURN_PROTO* proto;
	char* candidate;
	unsigned int state;
	int x223;
	int x230;

	if (!ai_IsEntityTurnActive(entity)) {
		return;
	}
	if (*(unsigned int*) ((char*) entity + 0x1cc) & 0x3000) {
		return;
	}
	remaining = 0x100;
	building = (AI_TURN_BUILDING*) g_889f74;
	do {
		if (*(unsigned char*) building) {
			proto = &((AI_TURN_PROTO*) g_7e3f30)[*(unsigned char*) building];
			lo = 0;
			hi = 0;
			if (*(unsigned char*) proto > 0x1f) {
				hi = 1 << (*(unsigned char*) proto - 0x20);
			}
			else {
				lo = 1 << *(unsigned char*) proto;
			}
			if (*(unsigned short*) ((char*) building + 0x27) == *(unsigned short*) ((char*) entity) &&
				!(*(unsigned char*) ((char*) building + 0x5a) & 1) &&
				((((unsigned int) gm_ResidenceBuildingMaskLo) & lo) ||
				 (((unsigned int) gm_ResidenceBuildingMaskHi) & hi))) {
				found = 0;
				candidate = g_770b82;
				do {
					if ((int) candidate >= (int) g_7d5f82) {
						break;
					}
					if (*(unsigned short*) (candidate - 2) != 0xffff &&
						*(char**) (candidate + 0x16a) == (char*) building &&
						(*(unsigned char*) candidate == 1 || *(unsigned char*) candidate == 2)) {
						found = 1;
					}
					candidate += 0x21c;
				} while (!found);
				if (gm_GetBuildingTypeCategory(*(unsigned char*) building) != 6 && !found) {
					proto = &((AI_TURN_PROTO*) g_7e3f30)[*(unsigned char*) building];
					x223 = *((unsigned char*) proto + 0x223);
					x230 = *((unsigned char*) proto + 0x230);
					cm_RequestAssignWorker((int) building, 1, x230, x223);
					sprintf(
						buf,
						"%li:%02li - %s stellt Meister f\374r '%s' ein",
						g_770ae4 & 0xffff,
						g_770ae6,
						(char*) entity + 0x30,
						(char*) building + 5
					);
				}
			}
		}
		building++;
		remaining--;
	} while (remaining);
	if (*(unsigned char*) ((char*) entity + 8) <= 0) {
		return;
	}
	g_6f0468 = (int) ai_UpdateEntityFeud(entity);
	ai_BuildActionCandidates(entity);
	state = *(unsigned char*) ((char*) entity + 0x132);
	if (!*(unsigned char*) ((char*) entity + 0x1b1) && ai_SelectEntityMethod(*(unsigned short*) ((char*) entity))) {
		if (*(unsigned char*) ((char*) entity + 0x132) != state ||
			(am_Methods[*(unsigned char*) ((char*) entity + 0x132)].flags & 0x200)) {
			ai_RunSelectedMethod(*(unsigned short*) ((char*) entity));
		}
	}
	g_6f0468 = 0;
}

/* ADDRESS: GOLD 0x0047e550 */
/* ADDRESS: GOLDTL 0x0047da10 */
/* ADDRESS: GOLDDETL 0x0046c9d0 */
/* ADDRESS: GOLDDE 0x0047e560 */
void ai_StepEntityTurns(void)
{
	float f;
	int n;
	GAME_TIMESTAMP now;
	char buf[0x400];
	AI_STEP_ENTITY* e;
	int d;
	int k;
	int idx;

	now = (*(GAME_TIMESTAMP*) &gm_GameTime);
	d = gm_GetElapsedMinutes(&ai_LastTurnTimestamp, &now);
	f = d * 12.8f;
	n = f;
	ai_DifficultyFactor = gm_DifficultyLevel;
	ai_DifficultyRate = gm_DifficultyLevel * 0.0625f + 0.5f;
	if (d <= 0 || (*(GAME_TIMESTAMP*) &gm_GameTime).hour > 0x16 || (*(GAME_TIMESTAMP*) &gm_GameTime).hour < 6) {
		return;
	}
	if (ai_LastTurnTimestamp.unit_0 < now.unit_0) {
		ai_LastTurnTimestamp = now;
		return;
	}
	if (d > 0x3c) {
		ai_LastTurnTimestamp.hour++;
		n = 0x300;
	}
	else {
		ai_LastTurnTimestamp = now;
		(*(float*) &ai_TurnCarryAccumulator) += f - n;
		if ((*(float*) &ai_TurnCarryAccumulator) >= 1.0f) {
			(*(float*) &ai_TurnCarryAccumulator) -= 1.0f;
			n++;
		}
	}
	sprintf(buf, "Player count: %i, Starting with: %i Count: %i Deltatime: %i", n, ai_NextTurnEntityIndex, n, d);
	idx = ai_NextTurnEntityIndex;
	for (k = n; k != 0; k--) {
		if ((*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx].entity_index) != 0xffff) {
			e = ((AI_STEP_ENTITY*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx]);
			ai_RepairMeisterObjects(e);
			if ((*(GAME_TIMESTAMP*) &gm_GameTime).hour > 6 && (*(GAME_TIMESTAMP*) &gm_GameTime).hour < 0x16 &&
				(gm_ClientModeFlags & 0x80) == 0 &&
				(e->kind == 5 || ((e->id ^ (*(GAME_TIMESTAMP*) &gm_GameTime).hour) & 1) == 0)) {
				ai_UpdateEntityTurn(e);
			}
			if ((gm_IsLocalSimEntity(e) != 0 && e->gold != 0) || (e->flags & 0x3000)) {
				int v;

				v = -e->gold - (int) (e->gold * -0.89f);
				cm_BeginPacketFieldDelta((char*) e, e->h);
				cm_AppendPacketFieldValue(4, 1, 0x24, &v);
				cm_RequestChangeAttribute();
			}
		}
		idx = (idx + 1) % 0x300;
	}
	ai_NextTurnEntityIndex = idx;
	if (ai_NextTurnEntityIndex == 0x300) {
		ai_NextTurnEntityIndex = 0;
		ai_LastTurnTimestamp.hour++;
		ai_LastTurnTimestamp.minute = 0;
		ai_LastTurnTimestamp.second = 0;
		(*(float*) &ai_TurnCarryAccumulator) = 0;
	}
	sprintf(buf, "Next Player: %i", ai_NextTurnEntityIndex);
}

/* ADDRESS: GOLDTL 0x0047dca0 */
/* ADDRESS: GOLDDETL 0x0046cc60 */
/* ADDRESS: GOLDDE 0x0047e7f0 */
int gm_IsLocalSimEntity(char* entity)
{
	if ((nt_ClientSocket == -1 || entity[2] == 6 ||
		 *(unsigned int*) (entity + 4) % gm_PlayerCount == nt_LocalShardIndex) &&
		(*(int*) (entity + 0x1cc) & 0x3000) == 0) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0047dcf0 */
/* ADDRESS: GOLDDETL 0x0046ccb0 */
/* ADDRESS: GOLDDE 0x0047e840 */
int gm_IsEntityHomeInLocalShard(unsigned short* e_arg)
{
	char* e = (char*) e_arg;
	char* o;
	char* p;

	if (e[2] != 0 && e[2] != 1) {
		return 0;
	}
	o = e;
	p = *(char**) (e + 0x16c);
	if (p && *(unsigned short*) (p + 0x27) != 0xffff) {
		o = (char*) &((Ent*) gm_EntitySlotTable)[*(unsigned short*) (p + 0x27)];
	}
	if (nt_ClientSocket != -1 && *(unsigned int*) (o + 4) % gm_PlayerCount != nt_LocalShardIndex) {
		return 0;
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x0047dd60 */
/* ADDRESS: GOLDDETL 0x0046cd20 */
/* ADDRESS: GOLDDE 0x0047e8b0 */
int gm_CanEvaluateMaster(ENTITY_SLOT* e)
{
	char* p;
	unsigned short idx;

	if (e->entity_state.c != 1 && e->entity_state.c != 2) {
		return 0;
	}
	if (!e->occupation_code.c) {
		return 0;
	}
	p = e->home_building.p;
	if (!p) {
		return 0;
	}
	idx = ((BUILDING_RECORD*) p)->slot_index.u16;
	if (idx == 0xffff) {
		return 0;
	}
	if (((Ent*) gm_EntitySlotTable)[idx].kind == 7) {
		return 0;
	}
	if (nt_ClientSocket != -1 && ((Ent*) gm_EntitySlotTable)[idx].kind != 6 &&
		((Ent*) gm_EntitySlotTable)[idx].seed % gm_PlayerCount != nt_LocalShardIndex) {
		return 0;
	}
	return 1;
}

#endif
/* Clamps a floating-point alchemy value into [0.0, 1.0]. Prevents stat overflow/underflow during
 * recipe processing. g_const_0_0 (0x100256cc) and g_const_1_0f (0x100256a0) hold 0.0f and 1.0f.
 *
 * The in-range test is one short-circuit `&&`, not a nested if, and the two clamp arms select a
 * value into a local that a single trailing store writes. That shape alone gives the target's
 * bytes; no volatile, flag local or merge blocker is needed.
 *
 * Why the nested-if spellings could not get there: of the target's three blocks, the in-range one
 * stores then sets eax, while both clamp blocks set eax before the store. A nested if makes all
 * three tails identical, so the cross-jump pass merges the clamp arms into a 74-byte body.
 * Splitting the value selection from the store makes the clamp tails differ from the in-range tail,
 * which blocks the merge and also fixes the eax scheduling.
 *
 * Dead ends from earlier passes, all on nested-if variants: routing the constants through a float
 * local, per-arm float temps, a `static const int` return blocker (83 bytes and the right block
 * order, but the return then loads from memory instead of an immediate), volatile on the constant,
 * the destination or the local, goto chains for block layout, and a /G3../G6 /Ox /Gy /Gf /Op /Za
 * flag sweep. None beat 64/83. */
/* Resets an alchemy entity to its initial state by zeroing
 * out its operational fields via memset. */
/* ADDRESS: GOLDDETL 0x0046cdb0 */
/* ADDRESS: SERVERDE 0x1000b030 */
/* ADDRESS: GOLDDE 0x0047e940 */
void ahm_ResetEntityState(void* a)
{
	if (*(unsigned char*) ((char*) a + 2) == 1 || *(unsigned char*) ((char*) a + 2) == 2) {
		if (*(unsigned char*) ((char*) a + 0x164) != 0) {
			memset((char*) a + 0x1b4, 0, 0x10);
			*(int*) ((char*) a + 0x1c0) = -1;
			*(int*) ((char*) a + 0x1b4) |= 1;
		}
	}
}

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0047de40 */
void gm_LeaveEntityStateUnchanged(void)
{
}

#endif
