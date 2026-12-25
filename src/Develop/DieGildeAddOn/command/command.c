/* clang-format off */
#define timeGetTime timeGetTime_in_header
#include "Develop/Units/Error/error.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"

#if !defined(REBREW_SERVER)
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#endif
#include "Develop/rebrew_globals.h"
#include "Develop/rebrew_types.h"
#include "Develop/DieGildeAddOn/command/player_slot.h"
#include "Develop/DieGildeAddOn/game/entity.h"

#if defined(REBREW_SERVERDE)
#include <winsock2.h>
#endif

#if !defined(REBREW_SERVER)
#include "Develop/DieGildeAddOn/command/cm_alloc_client_spieler_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_alloc_spieler_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_assign_office_body.h"
#include "Develop/DieGildeAddOn/command/cm_assign_residence_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_block_character_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_cancel_character_actions_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_change_player_he_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_change_player_identity_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_clear_evidence_link_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_clear_storage_slot_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_cut_command55.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_participant_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_employ_worker_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_ex_update_straftat_state_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_execute_office_body.h"
#include "Develop/DieGildeAddOn/command/cm_link_evidence_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_modify_entity_level_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_modify_health_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_move_credits_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_move_object_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_production_order_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_recv_scene_init_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_reduce_lifespan_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_sell_objekt_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_set_entity_level_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_set_geb_besitzer_cmd.h"
#include "Develop/DieGildeAddOn/command/cm_set_law_body.h"
#include "Develop/DieGildeAddOn/command/cm_update_residence_decor_cmd.h"
#include "Develop/DieGildeAddOn/command/cutscene_action_ids.h"
#endif
#include "Develop/DieGildeAddOn/game/alchemistry_logic.h"

#if !defined(REBREW_SERVER)
#include "Develop/DieGildeAddOn/game/alchemy_command_tags.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/ch_action_record.h"
#include "Develop/DieGildeAddOn/game/ch_character_record.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/client_table_names.h"
#include "Develop/DieGildeAddOn/game/cutscene.h"
#include "Develop/DieGildeAddOn/game/cutscene_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/evidence_link.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/game_matrices.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/route_point.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/client_scene_transform.h"
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/net/nt_connection.h"
#include "Develop/game_common.h"
#include <stdio.h>
#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/cm_market_slot_delta.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"
#include "Develop/DieGildeAddOn/command/command_status_queue.h"
#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/net/net.h"
#include "Develop/client_types.h"
#include <stdlib.h>
#include <string.h>
#endif
#include "Develop/DieGildeAddOn/auxillary/plant.h"
#undef timeGetTime
/* clang-format on */

/* gm_QueryEntitySum keeps its (int, unsigned char) form here by design;
 * see command_internal.h. LogMessageInternal comes from error.h. */
#define CM_QUERY_ENTITY_SUM ((int (*)(int, unsigned char)) gm_QueryEntitySum)
#define STAT(off) (*(float*) ((char*) resolved + (off)))
#define AVATAR_ZERO_2 "\0\0"
#define AVATAR_ZERO_4 AVATAR_ZERO_2 AVATAR_ZERO_2
#define AVATAR_ZERO_8 AVATAR_ZERO_4 AVATAR_ZERO_4
#define AVATAR_ZERO_16 AVATAR_ZERO_8 AVATAR_ZERO_8

#if defined(REBREW_SERVERDE)
/* The client and server network units use different names for the same fields. */
#define nt_ConnectionClosed nt_Closed
#define nt_SendBuffer nt_SendCmd
#define nt_CloseClientConnection nt_Disconnect
#define nt_FlushSend nt_Send
#endif

#if !defined(REBREW_SERVER)
#define CM_EXEC_EXIT_HANDLER ((int) main_RunGameLoop)
#define CM_EXEC_DISPATCH_TABLE ((int) cm_CommandDispatchTable)
/* Packet type 6 (trace end); no cmdt_ constant evidenced in command_ids.h. */
#define CM_TRACE_END_TYPE 6
#endif

#if defined(REBREW_SERVERDE)
/* g_alchemy_one/g_alchemy_half declared in game_data.h. */
#define ai_DifficultyRate g_alchemy_half
#define ai_DifficultyFactor g_alchemy_one
#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
#define RAW_PACKET_ALLOC_TAG "tmp"
#endif

#if defined(REBREW_SERVERDE)
#define CM_GAME_CLOCK ((pos14_7f4c00*) &gm_CurrentYear)
#endif

#if !defined(REBREW_SERVER)
#define CM_GAME_CLOCK (&gm_GameTime)
#endif

#if defined(REBREW_SERVERDE)
#define cm_LastCrimeId cm_NextCrimeId
#endif

#if !defined(REBREW_SERVER)
/* Dispatch 0x2e -> cm_ExWalkToDummyAction (table at 0x68a9e0+0x2e*4). */
#define cmdt_EX_WALK_TO_DUMMY_ACTION 0x2e
/* Dispatch 0x3f -> cm_ExSetMarktSlot (ledger 2323). */
#define cmdt_EX_SET_MARKT_SLOT 0x3f
/* Opcode 0x41; cmdt_UPDATE_ECONOMY_STATS belongs in command_ids.h. */
#define cmdt_UPDATE_ECONOMY_STATS 0x41
/* Dispatch 0x58 -> cut_RemoveCutsceneCommand (ledger 1897). */
#define cmdt_REMOVE_CUTSCENE 0x58
#endif

#if defined(REBREW_SERVERDE)
/*
 * Ghidra decompilation reference:
 * /+ WARNING: Unknown calling convention -- yet parameter storage is locked * / * / *
 *    Origin: GAME
 *    Size: 6B
 *    CFlags:
 *    Symbol: _RejectCommand
 *    Files: DieGildeAddOn/command/command.c * /
 *
 * int cm_RejectCommand(void)
 *
 * {
 *   return 1;
 * }
 */
#define CM_LOAD_TAG "cm_LoadBuf"
#endif

#if !defined(REBREW_SERVER)
#define CM_LOAD_TAG str_cm_LoadBuf
/* The native call passes the age as a word; game_data.h declares an int. */
#define CM_ALLOC_CLIENT_SPIELER                                                                                        \
	((unsigned short (*)(unsigned int, int, int, unsigned short, int, unsigned int, unsigned int, unsigned int))       \
		 gm_AllocClientSpieler)
/* Execution handler: modifies a character's desire/need stat.
 * Resolves the entity, then adds each float delta from the command
 * payload to the corresponding stat slot, clamping to
 * [0.0, 1000.0].
 *
 * Byte-match note: RELOC, 214/214.  Four shapes are load-bearing:
 *   1. Address the slot by byte offset off `resolved` rather than
 *      caching a `float*`.  `resolved` is address-taken, so the target
 *      reloads it per use and addresses as [ecx+reg] with the scaled
 *      offset in ecx (`lea ecx,[eax+eax*2+0x24]` + `shl ecx,2`).
 *   2. Load the payload float into a local before computing the
 *      offset.  That emits `fld [edx]` ahead of `fadd [ecx+eax]`,
 *      matching the target; `STAT(off) += *(float*)src` inline instead
 *      emits `fld [slot]` + `fadds -4(src)` in the other order.
 *   3. Spell the clamp as an explicit goto chain over a `double` join
 *      temp, with the two early tests jumping forward to the shared
 *      min-recheck block and the max-const block placed between them
 *      and the store.  That is the target's own layout: it falls
 *      through the second test into the min recheck and reaches the
 *      1000.0 load only by the `je` taken from that test.
 *   4. Both early tests must branch to the same label.  Any expression
 *      form of the same predicate (`||` with a nested ternary, its De
 *      Morgan dual, `&&` with the bounds negated, `>=` compares,
 *      operand-swapped `||`, if/else with a `float` or `double` join
 *      temp, goto layouts placing the max block last) leaves msvc6 free
 *      to pick its own block order and lands on 188/214 at the exact
 *      214-byte size, with the two branch polarities inverted.  Only
 *      the goto chain below pins the order.
 *
 * Note the symbol names are reversed relative to their values: the
 * constant at 0x10025698 (0.0) is 0.0 and 0x10025690
 * (1000.0) is 1000.0. */
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define REL_MAX(a, b) (((a) > (b)) ? (a) : (b))
#define REL_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define REL_FLOOR(a, b) (((a) >= (b)) ? (a) : (b))
/* SIZE 0xf8 */
/* The text follows the request. */
#define cm_MessageBoxText ((char*) &cm_IncomingPacketData[sizeof(CM_EVENT_REQUEST)])
#define ADDR_79CD44 ((int) gm_EntitySlotTable + 0x4)
#define ADDR_71DA90 ((int) &gm_LocalPlayerSlot)
#define ADDR_71C1A4 ((int) &main_FrameCountdownTicks)
#endif

#if defined(REBREW_GOLD)
#define CHR_DUMMY_SCENE_STRIDE 992
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
#define CHR_DUMMY_SCENE_STRIDE 988
#endif

#if defined(REBREW_GOLD)
#define PATHGRID_STRIDE 248
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
#define PATHGRID_STRIDE 247
#endif

#if !defined(REBREW_SERVER)
#define MINF(a, b) ((a) < (b) ? (a) : (b))
#define MAXF(a, b) ((a) > (b) ? (a) : (b))
/* 0x100256cc: stat lower bound, 0.0 */
/* Execution handler: modifies a character stat by index.
 * Reads entity ID, stat index, and delta from the command
 * payload. Applies change with clamping via gm_MapEntityStatRange.
 *
 * RELOC 159/159. The head tests the raw (float)(int)(...) expression and the
 * local is assigned only at the retest; assigning it before the head makes
 * the retest's condition textually identical to the first head test, so the
 * compiler folds the `<` retest away and its mask reads 0x41 (52-58 at obj
 * 167-179 for every `<` spelling tried). Comparing the just-computed value
 * in the head against the local in the retest breaks the identity, and the
 * `<` retest survives with `test ah,1`. A `v >= _g_stat_min` retest scores
 * 159/159 too but compares the wrong global (stores max for min < v < max);
 * the float slots here resolve to the reference's own globals, gm_CharacterStatScale
 * (252.0) and 0.0f (0.0), verified against the .obj relocations.
 * Prior full dead-end log in .scratch/a0_baseline2.c. */
/* The servers link this constant by name; the clients hold it as a literal. */
#define gm_CharacterStatScale 252.0f
#endif

/* SIZE 0x30 */
typedef struct copy_12_dwords {
	uint data[12];
} copy_12_dwords;

/* SIZE 0x10 */
typedef struct coords_16 {
	int data[4];
} coords_16;

typedef int (*dispatch_fn)(unsigned char*);

#pragma pack(push, 1)
/* SIZE 0x99 */
typedef struct ChainNode {
	unsigned char cmd; /* +0x00 */
	char pad[0x94];
	struct ChainNode* next; /* +0x95 (unaligned) */
} ChainNode;

#if !defined(REBREW_SERVER)
/* Queue links share CLIENT_QUEUED_PACKET offsets 0x91 and 0x95. */
typedef struct CM_QUEUE_NODE_99 {
	unsigned char type;
	char pad[0x90];
	struct CM_QUEUE_NODE_99* prev;
	struct CM_QUEUE_NODE_99* next;
} CM_QUEUE_NODE_99;

#endif
#pragma pack(pop)

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
typedef struct {
	int v[12];
} ALLOC_RAUM_BLK;

#endif
#pragma pack(push, 1)

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
typedef struct {
	unsigned char type;
	char pad0[0x13];
	unsigned short id;
	int value;
	unsigned short extra;
	int has_blk;
	ALLOC_RAUM_BLK blk;
	char pad2[0x4c];
} ALLOC_RAUM_MSG;

#endif
#pragma pack(pop)

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
typedef struct PKT99_PAYLOAD {
	unsigned char b[0x80];
} PKT99_PAYLOAD;

#endif

#if !defined(REBREW_SERVER)
typedef struct {
	int v[6];
} CM_AHM_COMMAND_BODY;

typedef struct CM_LOAD_CHUNK_BODY {
	int v[0x20];
} CM_LOAD_CHUNK_BODY;

typedef struct {
	short words[7];
} stamp14;

typedef struct {
	short s;
	char c;
} THEMA_PREDIGT_EXTRA;

/* Position components read as floats by ch_SetPosition on the receive side. */
typedef struct CM_CHARACTER_POSITION_VEC3 {
	float x;
	float y;
	float z;
} CM_CHARACTER_POSITION_VEC3;

#endif
#pragma pack(push, 1)

#if !defined(REBREW_SERVER)
typedef struct CH_START_MOVEMENT_PACKET {
	unsigned char type;
	unsigned short packet_size;
	unsigned char sender_connection_slot;
	int status_slot_index;
	int command_tick;
	int next_fragment_tick;
	int who;
	int key;
	int target;
	unsigned char mode;
	char name[0x20];
	char text[0x20];
	char rest[0x3c];
} CH_START_MOVEMENT_PACKET;

#endif
#pragma pack(pop)

#if !defined(REBREW_SERVER)
typedef struct {
	float v[4];
} FLOAT4_PACK;

/* SIZE 0x10 */
typedef struct {
	float v[3];
} FLOAT3_PACK;

typedef struct CM_ELECTION_TRADE_BODY {
	int v[5];
} CM_ELECTION_TRADE_BODY;

typedef struct {
	int code;
	int entity_id;
	int unknown_8;
} CM_JOIN_LEAVE_ELECTION_BODY;

typedef struct {
	int v[0xa];
} SCHEDULER_STATE_CMD;

typedef struct {
	int v[0x12];
} CUTSCENE_READY_BODY;

#endif
#pragma pack(push, 1)

#if !defined(REBREW_SERVER)
typedef struct {
	int entity_id;
	unsigned char first_office_kind;
	unsigned char second_office_kind;
	int cost;
} OFFICE_SWAP_BODY;

#endif
#pragma pack(pop)

#if !defined(REBREW_SERVER)
typedef struct CM_ALLOC_ALCHEMIST_BODY {
	int payload[9];
} CM_ALLOC_ALCHEMIST_BODY;

typedef struct CM_ADJUST_RESOURCE_SLOTS_BODY {
	int v[0x20];
} CM_ADJUST_RESOURCE_SLOTS_BODY;

#endif
#pragma pack(push, 1)
/* SIZE 0xe */
typedef struct war_event_fields {
	int f0;
	int f4;
	int f8;
	unsigned short fc;
} war_event_fields;

#pragma pack(pop)

#if !defined(REBREW_SERVER)
/* SIZE 0x30 */
typedef struct {
	int d[12];
} CM_GEB_BUILDING_INIT;

typedef struct {
	char pad[0x10];
	unsigned short entity_id;
} CM_FREE_ENTITY_CMD;

#endif
#pragma pack(push, 1)

#if !defined(REBREW_SERVER)
typedef struct CM_TRANSFER_CURRENCY_CMD {
	char packet_header[0x10];
	int destination_entity_id;
	int source_entity_id;
	int next_entity_id;
	unsigned char slot_kind;
	int amount;
} CM_TRANSFER_CURRENCY_CMD;

#endif
#pragma pack(pop)

#if !defined(REBREW_SERVER)
typedef struct {
	float a;
	float b;
	float c;
} tri12;

#endif
#pragma pack(push, 1)

#if !defined(REBREW_SERVER)
/* Relation-matrix command body at +0x10: source/target ids, delta, kind,
 * float factor and mode. Offsets and widths are the indexed reads below. */
typedef struct {
	char command_prefix[0x10];
	int source_id;
	int target_id;
	int delta;
	int kind;
	float factor;
	int mode;
} CM_RELATION_MATRIX_CMD;

#endif
#pragma pack(pop)

#if !defined(REBREW_SERVER)
typedef Msg_aed340 CM_EVENT_REQUEST;

#endif
#pragma pack(push, 1)

#if !defined(REBREW_SERVER)
/* Chain handler: writes the next sequential chain ID at packet offset 0x10, then increments the global counter. */
typedef struct HE_HDR14 {
	int x0;
	int x4;
	int x8;
	short xc;
} HE_HDR14;

#endif
#pragma pack(pop)
#pragma pack(push, 2)

#if !defined(REBREW_SERVER)
/* 14-byte packed time stamp used by the set-time message. */
typedef struct {
	int day;
	int minute;
	int second;
	unsigned short hour;
} Stamp;

#endif
#pragma pack(pop)

#if !defined(REBREW_SERVER)
/* SIZE 0x2d */
typedef struct Straftat {
	int id;
	char pad04[0x12];
	int f16;
	char pad1a[0x13];
} Straftat;

/* SIZE 0xc */
typedef struct Area {
	unsigned int a;
	unsigned int b;
	unsigned int c;
	unsigned int d;
} Area;

struct cut_4c9d10 {
	int f0;
	int time;
	int ready;
	int fc;
	int id;
	int rest[210];
};

#endif
#pragma pack(push, 1)

#if !defined(REBREW_SERVER)
/* SIZE 0xb, block copied to a record at +0xf0 */
typedef struct {
	int a;
	int b;
	short c;
	char d;
} TLBLK11;

#endif
#pragma pack(pop)

#if !defined(REBREW_SERVER)
/* 18-byte block copied to record at +0xf0. */
typedef struct {
	int a;
	int b;
	int c;
	int d;
	short e;
} TLBLK18;

struct BUILDING_SLOT_LIMITS {
	unsigned short capacity;
	short pad2;
	int pad4;
};

typedef struct {
	unsigned char kind;
	char name;
	char unknown002[0x245];
	unsigned char level, max_level;
	char unknown249[4];
} BUILDING_UPGRADE_PROTO;

/* SIZE 0x10 */
typedef struct CM_WORKPLACE_COORDS {
	int data[4];
} CM_WORKPLACE_COORDS;

#endif
#pragma pack(push, 1)

#if !defined(REBREW_SERVER)
/* Execution handler: assigns the office described by the command
 * payload at offset 0x10 to the requesting player. Returns 1 on
 * success, 0 on failure. */
/* Command reply: status bytes at +0/+1, result word at +6 (zeroed here). */
typedef struct {
	char code;
	char subcode;
	char pad_2[4];
	int result;
} CM_COMMAND_REPLY;

#endif
#pragma pack(pop)

#if !defined(REBREW_SERVER)
/* Round-536: ascending REF VA decl order (R521/R531–R535 mid-pocket lever; 2-string cluster). */
struct ALLOC_CHAR_RECORD {
	char pad0[2];
	char kind;
	char pad3;
	int id;
	char pad8[0x164];
	int owner;
	char pad170[0xac];
};

#endif
#pragma pack(push, 1)

#if !defined(REBREW_SERVER)
/* Sub-record at CH_CHARACTER_RECORD.f_128; only +0xf0/+0xf4 evidenced here. */
typedef struct CH_SUB_RECORD_VIEW {
	unsigned char pad_0[0xf0];
	int count_f0;
	char* entries_f4;
} CH_SUB_RECORD_VIEW;

#endif
#pragma pack(pop)

#if !defined(REBREW_SERVER)
typedef struct {
	char pad[0x10];
	int action;
	int character_id;
	int building_id;
} CM_JOIN_LEAVE_ELECTION_CMD;

typedef struct {
	char pad[0x10];
	int action;
	int buyer_id;
	int building_id;
	int good_id;
	int amount;
} CM_ELECTION_TRADE_CMD;

/* The war handlers use the complete object layout. */
/* Command and building declarations. */
typedef struct {
	short v[7];
} CM_WAR_EVENT_STAMP;

#endif

extern const float g_const_0_0;
extern int gm_NextEntityId;
extern int cut_ServerNextCutsceneId;
unsigned short* gm_QueryEntities(int, int, int, ...);
extern int ls_NetworkSaveRequest;
extern char* txt_TextEntries[];
ushort gm_AllocSpieler(uint, int, int, ushort, int, uint, uint, uint);
char* gm_AllocGebaeude(uchar, unsigned short);
short* gm_ResolveParentEntity(short*);
void* gm_AddObjekt(int, unsigned int, int);
extern unsigned char gm_ActiveTownIndex;
double eval_ObjektPreis2Credits(uint, int);
int gm_EntityAccumulate(void*);
void gm_SubObjectNoKill(unsigned int, unsigned int, unsigned int);
int gm_RemoveLinkedNodeById(int*, int);
char* sim_CreateCitizen(char, unsigned int, int, unsigned char, unsigned char, unsigned short*);
ushort* sim_StartEntityQueryByType(uchar*);
int* gm_GetEquippedCombatGear(int);
int sim_PriorityUpdate(char*, char*);
int ahm_ResetEntityState(char*);
extern int gm_eval_SlotVoll(char*, int, int);
int amt_ValidateCommand(char*);
int gm_ChangePlayerIdentityImpl(int, int);
int gm_GetStorageSlotCapacity(char*, int);
int gm_RemoveObjectWrapper(int, uint);
char* gm_AllocRaum(char*, int);
int cm_ChkCommandType();
int cm_MarkAndReturn();
int cm_RejectCommand();
int cm_ExAllocRaum();
int cm_ExAllocSpieler();
int cm_ExAllocClientSpieler();
int cm_ExChangePlayerIdentity();
int cm_ExFree();
int cm_ExMoveCredits();
int cm_ExTransferCurrencyNoKill();
uint cm_ExSellObjekt(char*, uchar*);
int cm_ExProdObjekt();
int cm_ExMoveObjekt();
int cm_ExClearLagerslot();
int cm_ExAllocObjekt();
int cm_ExChangeAttribute();
int cm_ExSetAttribute();
int cm_ExChangeDesire();
int cm_ExChangeBits();
int cm_ExChangeFloat();
int cm_ExCopyEntityData();
int cm_ExSetHE();
int cm_ChainNoop();
int cm_ExSysMessage();
int cm_ExRemoveSpieler(char*, char*);
int cm_ExAddStraftat();
int cm_ExAllocCutscene();
int cm_ExRemoveLinkedObject();
int cm_ChainRecordLookup();
int cm_ExAllocThemaPredigt();
int cm_ExSetGebBesitzer();
int cm_ExSetWohnsitz();
int cm_ExSetGebUpgrade();
int cm_ExDestroyBuilding();
int cm_ExEmployWorker();
int cm_ExAssignOffice();
int cm_ExExecuteOffice();
int cm_ExAllocCharacter();
int cm_ExKillTransporter();
int cm_ExCondWrite();
int cm_ExCreateGeb();
int cm_InitDefaultResponse();
int cm_ExElectionOrTrade();
int cm_ExJoinLeaveElection();
int cm_ExCondWrite2();
int cm_ChkEntityLookup();
int cm_ExCutsceneReady();
int cm_ExModifyHealth();
int cm_ExModifyStamina();
int cm_ExSimCommand();
int cm_ExModifyStat();
int cm_ExAllocWarEvent();
int cm_DispatchProduction();
int cm_DispatchMoveSlot();
int cm_ExAllocGraveyardWorker();
int cm_ExAllocAlchemist();
int cm_ExSimSpecialAction();

#if defined(REBREW_SERVERDE)
extern int nt_Socket;
#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
void cm_RequestSysMessage(char kind, char* data);
extern void main_RunGameLoop(int skipBuildingInit);
int gm_CompareGameTime(pos14_7f4c00* first_time, pos14_7f4c00* second_time);
#endif

#if !defined(REBREW_SERVER)
extern unsigned int cm_NextLocalTickDeadline;
extern int cm_LastRequCount;
void main_ExitToFrameHandler(int);
int gm_FindAndReserveEntity(int a, int b, int c);
void* gm_FindAvailableResidence(int a, int b);
extern ENTITY_SLOT* gm_LookupEntityRecordIn32SlotTable(int id);
extern int cm_PolledCommandCount;
int cm_PollCommandQueue(void);
void gm_KillSpieler(int entity_id, int flag);
#endif
extern void* gm_SearchTable67(int);

#if !defined(REBREW_SERVER)
int gm_CheckEntityType(char*);
char* gm_SetupEntityQuery(char*);
int amt_ValidateOfficeRequest(char*);
int d2_IsPrivilegeMessageEnabled(int);
void* evt_FindScriptById(int);
int evt_RequestScriptExit(char*);
CUTSCENE_RECORD* cut_FindCutsceneById(int id);
extern int g_633444;
extern int g_6f0748;
extern unsigned char* g_7e3f30;
extern signed char g_76fa60[];
void d3_SelectSceneContext(int a, int b);
char* ch_CreateAction(char*, int, ...);
int ch_FindCharacterByName(void* name);
int init_EnsureObjektSceneContext(char*);
int init_AllocateGebaeudeSceneSlot(char*);
void d3_UpdateEntityTextureVariant(char*);
void d3_TransformPoint(char*, char*, char*);
char* init_SpawnBuildingCharacter(int, int, int, int, int);
int d3_GetContextIndex(int);
char* ch_UseGate(char*, char*, char*, int, int, int);
char* d3_FindSceneObjectByPtrOrName(char*, int, int, char*);
/* tp_ch_PathGrid is a byte array of 0x3dc-byte (GOLD 0x3e0) scene-context slots; slot k is at byte offset k*stride*4, not a char* array. */
extern char tp_ch_PathGrid[];
int ch_QueuePlayAnimation(int, char*, int);
extern void* vfs_RootDir;
extern char d3_CurrentSeason;
extern float d3_UnitAxisVectors[3];
#endif
void gm_SetBuildingWorkerLimits(uchar*);

#if !defined(REBREW_SERVER)
void gm_InitBuildingStartingGoods(unsigned char*);
#endif
void gv_UpgradeField(uchar*);

#if !defined(REBREW_SERVER)
int vfs_ResolvePath(char* path, int a, int b, char* out);
int d3_LoadObjectFile(char* path, void* stream, char* parent);
void d3_TransformDirection(char*, float*, float*);
void d3_SetNodePosition(int h, void* p);
void d3_SetObjectRotation(int h, void* p);
void d3_RemoveSubTreeFromCellTree(int, int*);
EVT_SCRIPT_RECORD* evt_LoadGfxScript(int);
void evt_CallScriptFunction(char*, int, ...);
void d3_CreateEntityFlagPennant(void* p);
int gm_GetSeason(char*);
void d3_ApplySeasonTextureSet(int);
char d3_TraverseSceneObjects(char*, char*, unsigned int, void (*)(char*));
void d3_VisitSceneObjects(int a, int b, int c, int d, void* out);
void gm_UpdateBuildingSmokeEffect(char*);
char* gm_FindBuildingPrimarySlot(ushort*);
extern char str_empty[];
char* d3_CreateSceneModelObject(int, float*, float*, char*);
void gm_UpdateCityEconomyStats(void*);
void gm_UpdateResidenceOwnerDecor(unsigned char*);
extern char lb_QuickChatBuffer[];
void ch_AssignHeadIcon(unsigned short*);
int* gm_FindOrCreateEntitySlot(char*, char*);
void he_NotifyPlotSlotPurchase(ENTITY_SLOT*, ENTITY_SLOT*, int, int);
void gm_HandleAllianceCommand(int a, int b, int c, int d);
void cut_SyncEntityTransform(ENTITY_SLOT*, float*, float*, int);
void cut_CancelActorActions(void*);
int gm_DispatchDisasterCommand(void*);
int cm_ChkCutsceneReady();
#endif
void amt_ReleaseEntityOffices(int, int);

#if !defined(REBREW_SERVER)
int amt_SwapOfficeOccupants(unsigned char*);
#endif
unsigned int gv_ExtendProductionTime(uint32_t*);
int gv_ActivateSection(uchar*);
uint ahm_ExAllocAlchemist(void*);
int ahm_ApplyColorComponent(char*, char*);
int ahm_AllocateEntitySlot(int obj, int tgt, int src);
extern char g_774988[];
extern int cm_NextCrimeId;
int cm_ChkMoveCredits();
int cm_ChkSellObjekt();
int cm_ChkChangeAttribute();
int cm_ChkChangeBits();
int cm_ChkSetGebBesitzer();
int cm_ChkOfficeCandidate();
int cm_ValidateGeneric();
int cm_ChkElectionOrTrade();
int cm_ChkJoinLeaveElection();

#if !defined(REBREW_SERVER)
/* The client runs its own handler for each packet. */
int ahm_DispatchCommand();
int cm_AllocateLoadBuffer();
int cm_AppendLoadChunk();
int cm_ApplyFieldDeltaPacket();
int cm_ChkClientElectionOrTrade();
int cm_ChkClientSellObjekt();
void cm_ChkGraveyardTransfer();
int cm_ChkOfficeCandidateGold();
int cm_ClientExAllocAlchemist();
int cm_ClientExChangeFloat();
int cm_ClientExElectionOrTrade();
int cm_ClientExEmployWorker();
int cm_ClientExExecuteOffice();
int cm_ClientExJoinLeaveElection();
int cm_ClientExMoveCredits();
int cm_CreateGebaeude();
int cm_DispatchGraveyardCommand();
int cm_ExAddCutsceneParticipant();
int cm_ExAdjustResourceSlots();
int cm_ExAdvanceGameTick();
int cm_ExAllocObjektCmd();
int cm_ExAssignResidence();
int cm_ExBlockCharacter();
int cm_ExBroadcastChatMessage();
int cm_ExCancelCharacterActions();
int cm_ExChangePlayerHe();
int cm_ExChrGotoBuilding();
int cm_ExChrGotoSceneObject();
int cm_ExChrWalkToDummy();
int cm_ExClearEvidenceLink();
int cm_ExClearObjektResources();
int cm_ExClearStorageSlot();
int cm_ExCreateAction0x38();
int cm_ExCreateCutsceneCharAction();
int cm_ExCreateCutsceneEntry();
int cm_ExCreateEvent();
int cm_ExDestroyEntityCharacter();
int cm_ExDisasterCommand();
int cm_ExDispatchCutsceneAction();
int cm_ExDispatchSlotNCt();
int cm_ExExitToFrameLoop();
int cm_ExExitToMainFrame();
int cm_ExFreeEntity();
int cm_ExGebUpgrade();
int cm_ExLinkEvidence();
int cm_ExMarktSlotDelta();
int cm_ExModifyEntityFieldBits();
int cm_ExModifyEntityLevel();
int cm_ExPlayCharacterAnimation();
int cm_ExReduceLifespan();
int cm_ExRemoveCutsceneParticipant();
int cm_ExRemoveStraftat();
int cm_ExReplaceCharacterModel();
int cm_ExSendCutCommand51();
int cm_ExSendCutInfo();
int cm_ExSetCutsceneState();
int cm_ExSetEntityLevel();
int cm_ExSetEntityRoute();
int cm_ExSetLaw();
int cm_ExSetMarktSlot();
int cm_ExSpawnBuildingCharacter();
int cm_ExStopEntityScript();
int cm_ExSwapEntityModel();
int cm_ExTransferCurrency();
int cm_ExUpdateBuildingSmoke();
int cm_ExUpdateCharacterSubRecord();
int cm_ExUpdateCityEconomy();
int cm_ExUpdateCutsceneEntitySlot();
int cm_ExUpdateRelationMatrix();
int cm_ExUpdateResidenceDecor();
int cm_ExUpdateStraftatState();
int cm_ExUpdateWarEvent();
int cm_ExUpgradeBuilding();
int cm_ExUseGate();
int cm_ExWalkToDummyAction();
int cm_OrCommandFlags();
int cm_SetCharacterPosition();
int cm_ValidateAttributeDelta();
int cm_ValidateOfficeCandidateCmd();
int cut_RemoveCutsceneCommand();
int lb_DispatchLobbyCommand();
int plt_ExecutePlantSlotCommand();
#endif
__declspec(dllimport) unsigned long __stdcall timeGetTime(void);
void gm_AssignBuildingOwner(char*, uint, uint);
int gm_GetBuildingSlotLimits(int, int*);
void gm_AllocBuildingDefaults(uchar*);
void gm_ObjectsAvailble(int);
int amt_ApplyOfficeAssignment(char*);
int cm_ChkCutsceneReady(char*);
int amt_SwapOfficeHolders(int*);
unsigned int AssignProductionSlot(void*);
unsigned int gv_HireProductionWorker(int);
int gv_SetGraveHolder(void*);
int gv_UpdateGraveCondition(void*);
int gv_ValidateEntityAction(void*);
uint gv_ExAllocGraveyardWorker(void*);
int ahm_CheckFlag(void*);
void ahm_SearchAndSet(void*, void*);
void ahm_FireEntityAndCleanup(void*, void*, void*);
void ahm_ClampFloatValue(void*, void*);

#if !defined(REBREW_SERVER)
int gv_FindEntityGraveyardSlot(int h, char** obj, int** val);
void gv_RequestAddCandidateToOfficePool(int h, char* obj, int v, int flag);
char* he_CreateEventFromRequest(CM_EVENT_REQUEST*);
HE_ACTION* he_StartHandlungSearch(int, ...);
extern pos14_7f4c00 gm_SyncGameTime;
extern unsigned char gm_PlayerCount;
extern signed char gm_SelectedMissionIndex;
int tb_IsCallbackPaused(void* fn);
int tb_SetCallbackPaused(void* fn, int flag);
void d3sm_Rebuild(int a, int b);
void d2_ShowStatusBanner(char* a);
extern char ls_NetSavePeerChecksums[];
void gm_IncrementMissionActionCount(char*, int);
void gm_AddNeighborhoodLawEffect(int, char, unsigned int*, unsigned int*);
void cm_CrimeGridCellToWorld(unsigned int, unsigned int, Area*);
HE_ACTION* he_fn_Handlung(void);
void he_NotifyCrimeRecorded(char*, char*);
/* Execution handler: resolves a building by ID, deallocates its contents with gm_FreeGebaeude and
 * removes it from the game world. */
extern char* d2_SelectedBuilding;
void lc_GetBauplatzPrefix(int id, char* dst);
int lc_GetGebaeudeBauplatz(char* name, void* p);
int rd_ConnectBuildingToSupermap(int sceneObjectArg, int typeIdArg);
extern char g_75dca0[];
extern char g_7e1ae0[];
#endif

#if defined(REBREW_GOLD)
/* game_data.h declares this for the other clients only. */
extern char gm_InWorldHud;
void d3_UpdateObjectLighting(char*);
#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
void cm_SendCommandQueueInit(void);
int cm_EnqueueCommand(char* src);
void cm_RecycleCommandQueueNode(char* node);
#endif
int cm_CheckCommandGroup(char* cmd_payload);

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
int cm_AllocateLoadBuffer(void* packet, char* reply);
int cm_AppendLoadChunk(char* src, char* out);
#endif

#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
int cm_ExKillSpieler(int cmd);
#endif

#if !defined(REBREW_SERVER)
int cm_GetBuildingStatCount(uchar* cmd);
#endif
/* Four leading zero bytes, then 32 profiles of 0xf4 bytes each.
 * Per profile: FourCC in little-endian order, two 16-byte names,
 * five stat bytes and three zero bytes,
 * 14 triples of little-endian floats, three attributes, a 25-byte
 * appearance name, and four final bytes (state at +0xf2). */
#if defined(REBREW_SERVERDE)
/* The German server's table starts with the first profile (German .data 0x10028308). */
unsigned char ahm_AvatarTable[0x1e80] =
#else
unsigned char ahm_AvatarTable[0x1e84] = AVATAR_ZERO_4
#endif

	/* mVen */
	"neVm"
	"Maven" AVATAR_ZERO_8 AVATAR_ZERO_2 "\0"
	"of Reading" AVATAR_ZERO_4 AVATAR_ZERO_2 "\x40\x20\x60\x60\x40"
	"\0" AVATAR_ZERO_2 "\x66\x66\x26\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\x19\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x66\x66\x06\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x20\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x9a\x99\x29\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\xcd\xcc\x2c\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\x29\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x33\x33\x33\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x00\x00\x30\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x66\x66\x16\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x30\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x33\x33\x23\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x00\x00\x30\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\xa4\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x03\x00\x01"
	"Dieb4_KUTTE" AVATAR_ZERO_8 AVATAR_ZERO_4 AVATAR_ZERO_2 "\xff\xff" AVATAR_ZERO_2

	/* nRAG */
	"GARn"
	"Rangaroek" AVATAR_ZERO_4 AVATAR_ZERO_2 "\0"
	"Lhutien" AVATAR_ZERO_8 "\0"
	"\x54\x0a\x60\x40\x54"
	"\0" AVATAR_ZERO_2 "\xcd\xcc\x2c\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\x19\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x66\x66\x06\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x20\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x9a\x99\x29\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\xcd\xcc\x2c\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x66\x66\x16\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x80\x5e\x44"
	"\x33\x33\x33\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x00\x00\x30\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x9a\x99\x19\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x00\x5c\x44"
	"\xcd\xcc\x2c\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x64\x44"
	"\x66\x66\x26\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x61\x44"
	"\x66\x66\x26\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\xa4\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x29\x00\x01"
	"zigeuner_MANN" AVATAR_ZERO_8 AVATAR_ZERO_4 "\xff\xff" AVATAR_ZERO_2

	/* sWNe */
	"eNWs"
	"Swine" AVATAR_ZERO_8 AVATAR_ZERO_2 "\0"
	"von Severing" AVATAR_ZERO_4 "\x40\x80\x40\x20\x40"
	"\0" AVATAR_ZERO_2 "\x66\x66\x26\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\x19\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x80\x5e\x44"
	"\x66\x66\x06\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x20\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\xc0\x61\x44"
	"\x9a\x99\x29\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x80\x63\x44"
	"\xcd\xcc\x2c\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\x29\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x80\x5e\x44"
	"\x33\x33\x33\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\xc0\x64\x44"
	"\x00\x00\x30\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x40\x62\x44"
	"\x66\x66\x16\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x30\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x64\x44"
	"\x33\x33\x23\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x61\x44"
	"\x00\x00\x30\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\xa4\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x3a\x00\x01"
	"Dieb4_KUTTE" AVATAR_ZERO_8 AVATAR_ZERO_4 AVATAR_ZERO_2 "\xff\xff" AVATAR_ZERO_2

	/* DEX_ */
	"_XED"
	"Dex" AVATAR_ZERO_8 AVATAR_ZERO_4 "\0"
	"Loomer" AVATAR_ZERO_8 AVATAR_ZERO_2 "\x80\x19\x40\x30\x28"
	"\0" AVATAR_ZERO_2 "\x66\x66\x26\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\x19\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x80\x5e\x44"
	"\x66\x66\x06\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x20\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\xc0\x61\x44"
	"\x9a\x99\x29\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x80\x63\x44"
	"\xcd\xcc\x2c\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\x29\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x80\x5e\x44"
	"\x33\x33\x33\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\xc0\x64\x44"
	"\x00\x00\x30\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x40\x62\x44"
	"\x66\x66\x16\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x30\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x64\x44"
	"\x33\x33\x23\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x61\x44"
	"\x00\x00\x30\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\xa4\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x07\x00\x01"
	"Dieb4_KUTTE" AVATAR_ZERO_8 AVATAR_ZERO_4 AVATAR_ZERO_2 "\xff\xff" AVATAR_ZERO_2

	/* _MAT */
	"TAM_"
	"Matti" AVATAR_ZERO_8 AVATAR_ZERO_2 "\0"
	"der Heilige" AVATAR_ZERO_4 "\0"
	"\x20\x00\x40\x20\x80"
	"\0" AVATAR_ZERO_2 "\x66\x66\x26\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\x19\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x80\x5e\x44"
	"\x66\x66\x06\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x20\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\xc0\x61\x44"
	"\x9a\x99\x29\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x80\x63\x44"
	"\xcd\xcc\x2c\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\x29\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x80\x5e\x44"
	"\x33\x33\x33\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\xc0\x64\x44"
	"\x00\x00\x30\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x40\x62\x44"
	"\x66\x66\x16\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x30\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x64\x44"
	"\x33\x33\x23\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x61\x44"
	"\x00\x00\x30\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\xa4\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x0e\x00\x01"
	"Dieb4_KUTTE" AVATAR_ZERO_8 AVATAR_ZERO_4 AVATAR_ZERO_2 "\xff\xff" AVATAR_ZERO_2

	/* *VIC */
	"CIV*"
	"Vic" AVATAR_ZERO_8 AVATAR_ZERO_4 "\0"
	"Frag" AVATAR_ZERO_8 AVATAR_ZERO_4 "\x40\x40\x80\x20\x40"
	"\0" AVATAR_ZERO_2 "\x66\x66\x26\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\x19\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x80\x5e\x44"
	"\x66\x66\x06\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x20\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\xc0\x61\x44"
	"\x9a\x99\x29\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x80\x63\x44"
	"\xcd\xcc\x2c\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\x29\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x80\x5e\x44"
	"\x33\x33\x33\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\xc0\x64\x44"
	"\x00\x00\x30\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x40\x62\x44"
	"\x66\x66\x16\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x30\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x64\x44"
	"\x33\x33\x23\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x61\x44"
	"\x00\x00\x30\x40"
	"\xc3\x64\x2a\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\xa4\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x16\x00\x01"
	"Dieb4_KUTTE" AVATAR_ZERO_8 AVATAR_ZERO_4 AVATAR_ZERO_2 "\xff\xff" AVATAR_ZERO_2

	/* sTgM */
	"MgTs"
	"Francois de" AVATAR_ZERO_4 "\0"
	"Saint-Germain" AVATAR_ZERO_2 "\0"
	"\x15\x00\x54\x15\x7e"
	"\0" AVATAR_ZERO_2 "\x00\x00\x30\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x66\x66\x06\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x33\x33\x13\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x66\x66\x06\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x00\x00\x20\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\x40\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x40\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x00\x00\x20\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\xcd\xcc\x0c\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x66\x66\x26\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x33\x33\x33\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x66\x66\x06\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\xac\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x03\x00\x00"
	"Dieb4_KUTTE" AVATAR_ZERO_8 AVATAR_ZERO_4 AVATAR_ZERO_2 "\xff\xff" AVATAR_ZERO_2

	/* mLMq */
	"qMLm"
	"Don Alfonso" AVATAR_ZERO_4 "\0"
	"de Melmaque" AVATAR_ZERO_4 "\0"
	"\x2a\x00\x3f\x54\x2a"
	"\0" AVATAR_ZERO_2 "\x66\x66\x16\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x33\x33\x13\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x40\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x33\x33\x13\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x9a\x99\x19\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x66\x66\x26\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x40\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x00\x00\x20\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x00\x00\x00\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x33\x33\x33\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x9a\x99\x19\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x9a\x99\x19\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\xa4\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x03\x00\x00"
	"Dieb4_KUTTE" AVATAR_ZERO_8 AVATAR_ZERO_4 AVATAR_ZERO_2 "\xff\xff" AVATAR_ZERO_2

	/* vFRB */
	"BRFv"
	"Walther" AVATAR_ZERO_8 "\0"
	"von F\374rstenberg"
	"\0"
	"\x2a\x00\x15\x54\x69"
	"\0" AVATAR_ZERO_2 "\x66\x66\x26\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x66\x66\x06\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x20\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x66\x66\x06\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x9a\x99\x29\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x33\x33\x33\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x9a\x99\x39\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x00\x00\x20\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\xcd\xcc\x0c\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\xcd\xcc\x2c\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x66\x66\x26\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x66\x66\x26\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x66\x66\xae\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x03\x00\x00"
	"Dieb4_KUTTE" AVATAR_ZERO_8 AVATAR_ZERO_4 AVATAR_ZERO_2 "\xff\xff" AVATAR_ZERO_2

	/* reRC */
	"CRer"
	"Rowenna" AVATAR_ZERO_8 "\0"
	"Eriksson" AVATAR_ZERO_8 "\x3f\x54\x15\x2a\x2a"
	"\0" AVATAR_ZERO_2 "\x33\x33\x33\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\x2c\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x20\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\xcd\xcc\x2c\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x66\x66\x36\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\x2c\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x9a\x99\x19\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x66\x66\x26\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x33\x33\x13\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x20\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x00\x00\x20\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x9a\x99\x19\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\xa1\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x24\x01\x00"
	"Zigeunerin_FRAU" AVATAR_ZERO_8 AVATAR_ZERO_2 "\xff\xff" AVATAR_ZERO_2

	/* gldB */
	"Bdlg"
	"Stefan" AVATAR_ZERO_8 AVATAR_ZERO_2 "Goldberg" AVATAR_ZERO_8 "\x54\x54\x00\x2a\x2a"
	"\0" AVATAR_ZERO_2 "\xcd\xcc\x1c\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\x20\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\xcd\xcc\x2c\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x00\x00\x20\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\xcd\xcc\x1c\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x33\x33\x23\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x66\x66\x26\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x00\x00\x20\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x33\x33\x23\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x66\x66\x16\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x9a\x99\x19\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x9a\x99\x09\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\xa0\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x3d\x00\x00"
	"Handwerker2_MANN" AVATAR_ZERO_8 "\0"
	"\xff\xff" AVATAR_ZERO_2

	/* AgpC */
	"CpgA"
	"Boktorus" AVATAR_ZERO_8 "Apagack" AVATAR_ZERO_8 "\0"
	"\x00\x00\x7e\x00\x7e"
	"\0" AVATAR_ZERO_2 "\x66\x66\x36\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x33\x33\x13\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x40\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x33\x33\x13\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\xcd\xcc\x3c\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\x40\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x40\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x66\x66\x06\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x00\x00\x00\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x9a\x99\x39\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x9a\x99\x19\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x33\x33\x13\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\xb0\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x2a\x00\x00"
	"raeubermeister_SOLDAT" AVATAR_ZERO_4 "\xff\xff" AVATAR_ZERO_2

	/* wdLf */
	"fLdw"
	"Cathringin" AVATAR_ZERO_4 AVATAR_ZERO_2 "Widolf" AVATAR_ZERO_8 AVATAR_ZERO_2 "\x69\x3f\x00\x2a\x2a"
	"\0" AVATAR_ZERO_2 "\x66\x66\x16\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x33\x33\x33\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x33\x33\x33\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x33\x33\x33\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x66\x66\x16\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x66\x66\x26\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x66\x66\x06\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x33\x33\x13\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x33\x33\x13\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x9a\x99\x19\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x9a\x99\x19\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x00\x00\x20\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\xac\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x43\x01\x00"
	"Handwerkerin3_FRAU" AVATAR_ZERO_4 AVATAR_ZERO_2 "\0"
	"\xff\xff" AVATAR_ZERO_2

	/* sNHB */
	"BHNs"
	"Eginhard" AVATAR_ZERO_8 "Eisenheber" AVATAR_ZERO_4 AVATAR_ZERO_2 "\x54\x3f\x00\x15\x54"
	"\0" AVATAR_ZERO_2 "\x33\x33\x23\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\x10\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x66\x66\x26\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x00\x00\x10\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x00\x00\x30\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\x2c\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x9a\x99\x29\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\xcd\xcc\x1c\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x00\x00\x30\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x10\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x33\x33\x23\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x33\x33\x13\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\xa4\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x43\x00\x01"
	"wirt3_MANN" AVATAR_ZERO_8 AVATAR_ZERO_4 AVATAR_ZERO_2 "\0"
	"\xff\xff" AVATAR_ZERO_2

	/* glDg */
	"gDlg"
	"Getrud" AVATAR_ZERO_8 AVATAR_ZERO_2 "Goldgier" AVATAR_ZERO_8 "\x54\x54\x3f\x00\x15"
	"\0" AVATAR_ZERO_2 "\x00\x00\x10\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\x2c\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x33\x33\x33\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\xcd\xcc\x2c\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x9a\x99\x09\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x33\x33\x23\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x33\x33\x13\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x00\x00\x10\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x00\x00\x10\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x9a\x99\x29\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x66\x66\x26\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x9a\x99\x19\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x66\x66\x9e\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x48\x01\x00"
	"Buergerin3_FRAU" AVATAR_ZERO_8 AVATAR_ZERO_2 "\xff\xff" AVATAR_ZERO_2

	/* hlVT */
	"TVlh"
	"Marcus" AVATAR_ZERO_8 AVATAR_ZERO_2 "Helveticus" AVATAR_ZERO_4 AVATAR_ZERO_2 "\x54\x54\x15\x2a\x15"
	"\0" AVATAR_ZERO_2 "\x66\x66\x36\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\x2c\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x33\x33\x33\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\xcd\xcc\x2c\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x9a\x99\x29\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\x1c\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\xcd\xcc\x0c\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x9a\x99\x29\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x9a\x99\x09\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x66\x66\x36\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x33\x33\x13\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x66\x66\x26\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x66\x66\x9e\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x14\x00\x00"
	"buerger2_MANN" AVATAR_ZERO_8 AVATAR_ZERO_4 "\xff\xff" AVATAR_ZERO_2

	/* Sfls */
	"slfS"
	"Darion" AVATAR_ZERO_8 AVATAR_ZERO_2 "Sturmfels" AVATAR_ZERO_4 AVATAR_ZERO_2 "\0"
	"\x00\x15\x2a\x54\x69"
	"\0" AVATAR_ZERO_2 "\x00\x00\x10\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\x0c\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x9a\x99\x19\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\xcd\xcc\x0c\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\xcd\xcc\x1c\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\x39\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x40\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x9a\x99\x29\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\xcd\xcc\x2c\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x33\x33\x13\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x33\x33\x13\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\xcd\xcc\x0c\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\xa2\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x30\x00\x00"
	"buerger_MANN" AVATAR_ZERO_8 AVATAR_ZERO_4 "\0"
	"\xff\xff" AVATAR_ZERO_2

	/* rchL */
	"Lhcr"
	"Armand Jean" AVATAR_ZERO_4 "\0"
	"de Richelieu" AVATAR_ZERO_4 "\x2a\x00\x54\x15\x69"
	"\0" AVATAR_ZERO_2 "\x33\x33\x23\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x33\x33\x33\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\xcd\xcc\x2c\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x33\x33\x33\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\xcd\xcc\x1c\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\x2c\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\xcd\xcc\x3c\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\xcd\xcc\x3c\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x00\x00\x10\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x30\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x00\x00\x10\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x66\x66\x06\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\xab\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x0d\x00\x00"
	"abt_KUTTE" AVATAR_ZERO_16 "\xff\xff" AVATAR_ZERO_2

	/* SPGl */
	"lGPS"
	"Sascha" AVATAR_ZERO_8 AVATAR_ZERO_2 "Spiegel" AVATAR_ZERO_8 "\0"
	"\x54\x00\x2a\x2a\x54"
	"\0" AVATAR_ZERO_2 "\x00\x00\x10\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\x0c\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\xcd\xcc\x2c\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\xcd\xcc\x0c\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x66\x66\x26\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x66\x66\x26\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x33\x33\x33\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x00\x00\x20\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x66\x66\x26\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x33\x33\x13\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x9a\x99\x19\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x33\x33\x13\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\xae\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x1b\x00\x00"
	"dieb_MANN2" AVATAR_ZERO_8 AVATAR_ZERO_4 AVATAR_ZERO_2 "\0"
	"\xff\xff" AVATAR_ZERO_2

	/* wltS */
	"Stlw"
	"Sarif" AVATAR_ZERO_8 AVATAR_ZERO_2 "\0"
	"Weltenstein" AVATAR_ZERO_4 "\0"
	"\x2a\x69\x2a\x00\x3f"
	"\0" AVATAR_ZERO_2 "\x33\x33\x23\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\x3c\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x33\x33\x33\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\xcd\xcc\x3c\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\xcd\xcc\x0c\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\x39\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x66\x66\x26\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\xcd\xcc\x1c\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\xcd\xcc\x0c\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x9a\x99\x29\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x66\x66\x06\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x00\x00\x10\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\xaa\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x23\x00\x01"
	"Patrizier_MANN2" AVATAR_ZERO_8 AVATAR_ZERO_2 "\xff\xff" AVATAR_ZERO_2

	/* LbLs */
	"sLbL"
	"Tirzah" AVATAR_ZERO_8 AVATAR_ZERO_2 "Liebenfels" AVATAR_ZERO_4 AVATAR_ZERO_2 "\x54\x69\x2a\x00\x15"
	"\0" AVATAR_ZERO_2 "\x66\x66\x36\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x33\x33\x33\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x33\x33\x23\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x33\x33\x33\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x33\x33\x33\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x33\x33\x23\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x10\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x9a\x99\x29\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x00\x00\x10\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x33\x33\x23\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x9a\x99\x29\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x33\x33\x13\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\xaf\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x47\x01\x01"
	"Patrizierin_FRAU" AVATAR_ZERO_8 "\0"
	"\xff\xff" AVATAR_ZERO_2

	/* lQuE */
	"EuQl"
	"Kagaine G. J." AVATAR_ZERO_2 "\0"
	"Laque" AVATAR_ZERO_8 AVATAR_ZERO_2 "\0"
	"\x54\x00\x2a\x54\x3f"
	"\0" AVATAR_ZERO_2 "\x9a\x99\x29\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\x19\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x66\x66\x26\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x9a\x99\x19\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x9a\x99\x39\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x66\x66\x26\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x9a\x99\x19\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x66\x66\x36\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x33\x33\x13\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x33\x33\x33\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x66\x66\x26\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x9a\x99\x19\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\xaa\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x1a\x01\x01"
	"Buergerin_FRAU" AVATAR_ZERO_8 AVATAR_ZERO_2 "\0"
	"\xff\xff" AVATAR_ZERO_2

	/* MvLS */
	"SLvM"
	"Dorahn" AVATAR_ZERO_8 AVATAR_ZERO_2 "Mavelius" AVATAR_ZERO_8 "\x54\x69\x00\x15\x2a"
	"\0" AVATAR_ZERO_2 "\x9a\x99\x09\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x66\x66\x26\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x9a\x99\x19\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x66\x66\x26\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x33\x33\x13\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\x19\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\xcd\xcc\x1c\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x66\x66\x16\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x33\x33\x13\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x9a\x99\x19\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x33\x33\x13\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x00\x00\x30\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\xaa\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x40\x00\x01"
	"Handwerker_MANN" AVATAR_ZERO_8 AVATAR_ZERO_2 "\xff\xff" AVATAR_ZERO_2

	/* eStB */
	"BtSe"
	"Ferrando" AVATAR_ZERO_8 "Esteban" AVATAR_ZERO_8 "\0"
	"\x2a\x15\x69\x00\x54"
	"\0" AVATAR_ZERO_2 "\x33\x33\x23\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\x0c\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x30\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\xcd\xcc\x0c\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x9a\x99\x39\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\x10\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\xcd\xcc\x3c\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x00\x00\x20\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x00\x00\x20\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x20\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x66\x66\x36\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x66\x66\x06\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\xa6\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x01\x00\x01"
	"dieb4_KUTTE" AVATAR_ZERO_8 AVATAR_ZERO_4 AVATAR_ZERO_2 "\xff\xff" AVATAR_ZERO_2

	/* bRNl */
	"lNRb"
	"Friedrich" AVATAR_ZERO_4 AVATAR_ZERO_2 "\0"
	"Bernoulli" AVATAR_ZERO_4 AVATAR_ZERO_2 "\0"
	"\x69\x15\x15\x00\x7e"
	"\0" AVATAR_ZERO_2 "\x66\x66\x36\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x66\x66\x06\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x9a\x99\x19\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x66\x66\x06\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x33\x33\x13\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x33\x33\x33\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x40\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x9a\x99\x39\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x00\x00\x20\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x33\x33\x13\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x66\x66\x26\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\xcd\xcc\x0c\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x33\x33\xad\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x3a\x00\x01"
	"Priester_KUTTE" AVATAR_ZERO_8 AVATAR_ZERO_2 "\0"
	"\xff\xff" AVATAR_ZERO_2

	/* BrbR */
	"RbrB"
	"Bernhart" AVATAR_ZERO_8 "Bierbrauer" AVATAR_ZERO_4 AVATAR_ZERO_2 "\x3f\x2a\x2a\x15\x54"
	"\0" AVATAR_ZERO_2 "\x66\x66\x16\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x33\x33\x13\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x33\x33\x33\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x33\x33\x13\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x9a\x99\x19\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\x2c\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x33\x33\x33\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x00\x00\x20\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x66\x66\x06\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x33\x33\x33\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\xcd\xcc\x0c\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x9a\x99\x19\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\xaa\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x08\x00\x00"
	"Ratsherr2_KUTTE" AVATAR_ZERO_8 AVATAR_ZERO_2 "\xff\xff" AVATAR_ZERO_2

	/* GMLi */
	"iLMG"
	"Gimli" AVATAR_ZERO_8 AVATAR_ZERO_2 "\0"
	"Zwergenh\366h" AVATAR_ZERO_4 AVATAR_ZERO_2 "\x2a\x15\xa9\x54\x15"
	"\0" AVATAR_ZERO_2 "\xcd\xcc\x1c\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x33\x33\x13\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\xcd\xcc\x2c\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x33\x33\x13\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\xcd\xcc\x2c\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\x0c\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x33\x33\x33\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x66\x66\x06\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\xcd\xcc\x0c\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x00\x00\x20\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x33\x33\x33\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x9a\x99\x19\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x66\x66\xa4\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x31\x00\x00"
	"Handwerker2_MANN" AVATAR_ZERO_8 "\0"
	"\xff\xff" AVATAR_ZERO_2

	/* grMN */
	"NMrg"
	"Germanicus" AVATAR_ZERO_4 AVATAR_ZERO_2 "von Mailand" AVATAR_ZERO_4 "\0"
	"\x15\x54\x15\x54\x2a"
	"\0" AVATAR_ZERO_2 "\x33\x33\x23\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\x10\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\xcd\xcc\x1c\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x00\x00\x10\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x33\x33\x13\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\x19\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x33\x33\x33\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\x00\x00\x20\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\xcd\xcc\x2c\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x9a\x99\x19\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x66\x66\x26\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x00\x00\x20\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\xb0\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x13\x00\x00"
	"buerger_MANN" AVATAR_ZERO_8 AVATAR_ZERO_4 "\0"
	"\xff\xff" AVATAR_ZERO_2

	/* snHt */
	"tHns"
	"Alchatron" AVATAR_ZERO_4 AVATAR_ZERO_2 "\0"
	"Eisenhart" AVATAR_ZERO_4 AVATAR_ZERO_2 "\0"
	"\x2a\x54\x00\x7e\x00"
	"\0" AVATAR_ZERO_2 "\xcd\xcc\x0c\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\x20\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x9a\x99\x19\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x00\x00\x20\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x00\x00\x20\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\x0c\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x33\x33\x13\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\xcd\xcc\x0c\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x33\x33\x33\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x9a\x99\x19\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x00\x00\x40\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\xcd\xcc\x0c\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\xac\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x35\x00\x00"
	"ratsherr_SOLDAT" AVATAR_ZERO_8 AVATAR_ZERO_2 "\xff\xff" AVATAR_ZERO_2

	/* RmsR */
	"RsmR"
	"Gerhard" AVATAR_ZERO_8 "\0"
	"Riemeister" AVATAR_ZERO_4 AVATAR_ZERO_2 "\x69\x54\x00\x15\x2a"
	"\0" AVATAR_ZERO_2 "\xb8\x1e\x15\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x33\x33\x23\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\xcd\xcc\x2c\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x33\x33\x23\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\xae\x47\x31\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\x20\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\xcd\xcc\x1c\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\xf6\x28\x1c\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x9a\x99\x29\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\xb8\x1e\x15\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x66\x66\x16\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x66\x66\x16\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x66\x66\xae\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x19\x00\x01"
	"buerger3_DICKER" AVATAR_ZERO_8 AVATAR_ZERO_2 "\xff\xff" AVATAR_ZERO_2

	/* rDhM */
	"MhDr"
	"Johannes I." AVATAR_ZERO_4 "\0"
	"von R\374desheim" AVATAR_ZERO_2 "\0"
	"\x54\x54\x15\x15\x2a"
	"\0" AVATAR_ZERO_2 "\xae\x47\x31\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x66\x66\x26\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x33\x33\x33\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x66\x66\x26\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x00\x00\x00\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\x1c\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\x9a\x99\x29\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\xb8\x1e\x15\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x66\x66\x16\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\x66\x66\x26\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x66\x66\x16\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x00\x00\x20\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\xcd\xcc\xac\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x23\x00\x01"
	"bauer_MANN2" AVATAR_ZERO_8 AVATAR_ZERO_4 AVATAR_ZERO_2 "\xff\xff" AVATAR_ZERO_2

	/* mTAn */
	"nATm"
	"Wotan" AVATAR_ZERO_8 AVATAR_ZERO_2 "\0"
	"von Meucheltann"
	"\0"
	"\x3f\x15\x3f\x15\x54"
	"\0" AVATAR_ZERO_2 "\xcd\xcc\x1c\x40"
	"\x2e\x90\x20\x3b"
	"\x00\x00\x66\x44"
	"\x33\x33\x23\x40"
	"\x52\x49\x1d\x3b"
	"\x00\x80\x5e\x44"
	"\x00\x00\x00\x40"
	"\x27\xa0\x09\x3b"
	"\x00\x00\x5c\x44"
	"\x33\x33\x23\x40"
	"\x0a\xd7\x23\x3b"
	"\x00\xc0\x61\x44"
	"\x00\x00\x30\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x63\x44"
	"\x66\x66\x26\x40"
	"\x7c\xf2\x30\x3b"
	"\x00\x00\x66\x44"
	"\x00\x00\x20\x40"
	"\xa0\xab\x2d\x3b"
	"\x00\x80\x5e\x44"
	"\xcd\xcc\x2c\x40"
	"\x34\x80\x37\x3b"
	"\x00\xc0\x64\x44"
	"\xc3\xf5\x28\x40"
	"\x58\x39\x34\x3b"
	"\x00\x40\x62\x44"
	"\x66\x66\x06\x40"
	"\x75\x02\x1a\x3b"
	"\x00\x00\x5c\x44"
	"\xcd\xcc\x2c\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x64\x44"
	"\x9a\x99\x09\x40"
	"\xe6\x1d\x27\x3b"
	"\x00\x00\x61\x44"
	"\x00\x00\x30\x40"
	"\x58\x39\x34\x3b"
	"\x00\x00\x66\x44"
	"\x9a\x99\xa9\x41"
	"\x9e\xef\xa7\x3c"
	"\x00\x80\x63\x44"
	"\x33\x00\x00"
	"buerger3_DICKER" AVATAR_ZERO_8 AVATAR_ZERO_2 "\xff\xff" AVATAR_ZERO_2;
unsigned char ahm_CombatActionRecords[920] =
	/* Entity 340 */
	"\x54\x01\x00\x00\x78\x05\x14\x00\x01\x04\x01\x00\x00\x00\xa0\x42\x02"
	"kampf/stich\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x63\x11\x00\x00\x00\x00\x00\x00"

	/* Entity 342 */
	"\x56\x01\x00\x00\x5f\x0a\x0f\x00\x01\x04\x01\x00\x00\x00\xa0\x42\x05"
	"kampf/streich\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x64\x11\x00\x00\x00\x00\x00\x00"

	/* Entity 344 */
	"\x58\x01\x00\x00\x50\x14\x28\x00\x01\x04\x01\x00\x00\x00\xa0\x42\x0a"
	"kampf/hieb\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x65\x11\x00\x00\x00\x00\x00\x00"

	/* Entity 370 */
	"\x72\x01\x00\x00\x6e\x05\x0a\x00\x01\x05\x00\x00\x00\x00\xa0\x42\x0a"
	"kampf/stich\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x66\x11\x00\x00\x00\x00\x00\x00"

	/* Entity 366 */
	"\x6e\x01\x00\x00\x64\x05\x0a\x00\x01\x05\x00\x00\x00\x00\xa0\x42\x0a"
	"kampf/stich\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x67\x11\x00\x00\x00\x00\x00\x00"

	/* Entity 372 */
	"\x74\x01\x00\x00\x64\x00\x1e\x01\x02\x06\x00\x00\x00\x00\x48\x43\x02"
	"kampf/werfen\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x68\x11\x00\x00\x02\x00\x00\x00"

	/* Entity 374 */
	"\x76\x01\x00\x00\x5a\x00\x1e\x01\x01\x06\x00\x00\x00\x00\x48\x43\x02"
	"kampf/werfen\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x69\x11\x00\x00\x02\x00\x00\x00"

	/* Entity 350 */
	"\x5e\x01\x00\x00\x3c\x05\x14\x01\x01\x03\x00\x00\x00\x00\xc8\x43\x05"
	"kampf/schiessen_pistole\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x6a\x11\x00\x00\x01\x00\x00\x00"

	/* Entity 352 */
	"\x60\x01\x00\x00\x46\x0a\x1e\x01\x01\x03\x00\x00\x00\x00\x16\x44\x05"
	"kampf/schiessen_armbrust\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x6b\x11\x00\x00\x01\x00\x00\x00"

	/* Entity 0 */
	"\x00\x00\x00\x00\x96\x02\x08\x00\x01\x05\x01\x00\x00\x00\xa0\x42\x02"
	"kampf/schlagen1\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x63\x11\x00\x00\x00\x00\x00\x00";
float cut_CombatDamageScale = 1.0f;
int cut_CombatActive = -1;

#if !defined(REBREW_SERVER)
/* Writes the next cutscene ID at packet offset 0x10
 * and the timestamp at 0x14, then advances the
 * server cutscene counter. */
int cut_NextCutsceneId = 1;
#endif

#if defined(REBREW_SERVER)
extern dispatch_fn cm_CommandChainHandlerTable[106];
extern int (*cm_CommandDispatchTable[106])(unsigned char* pkt, int param);
#endif
int cm_SimulationTickIntervalMs = 770;
int cm_GameSpeedIndex = 2;

#if !defined(REBREW_SERVER)
int cm_LastEntityId = -1;
int cm_LastBuildingId = -1;
int cm_LastObjectId = -1;
int cm_SessionQuitEntityId = -1;
#endif

#if defined(REBREW_SERVER)
int (*cm_CommandDispatchTable[106])(unsigned char* pkt, int param) = {
	(int (*)(unsigned char*, int)) cm_ChkCommandType,
	(int (*)(unsigned char*, int)) cm_MarkAndReturn,
	(int (*)(unsigned char*, int)) cm_RejectCommand,
	(int (*)(unsigned char*, int)) cm_ChkCommandType,
	(int (*)(unsigned char*, int)) cm_MarkAndReturn,
	(int (*)(unsigned char*, int)) cm_ChkCommandType,
	(int (*)(unsigned char*, int)) cm_ChkCommandType,
	(int (*)(unsigned char*, int)) cm_ChkCommandType,
	(int (*)(unsigned char*, int)) cm_MarkAndReturn,
	(int (*)(unsigned char*, int)) cm_MarkAndReturn,
	(int (*)(unsigned char*, int)) cm_ExAllocRaum,
	(int (*)(unsigned char*, int)) cm_ExAllocSpieler,
	(int (*)(unsigned char*, int)) cm_ExAllocClientSpieler,
	(int (*)(unsigned char*, int)) cm_ExChangePlayerIdentity,
	(int (*)(unsigned char*, int)) cm_ExFree,
	(int (*)(unsigned char*, int)) cm_ExMoveCredits,
	(int (*)(unsigned char*, int)) cm_ExTransferCurrencyNoKill,
	(int (*)(unsigned char*, int)) cm_ExSellObjekt,
	(int (*)(unsigned char*, int)) cm_ExProdObjekt,
	(int (*)(unsigned char*, int)) cm_ExMoveObjekt,
	(int (*)(unsigned char*, int)) cm_ExClearLagerslot,
	(int (*)(unsigned char*, int)) cm_ExAllocObjekt,
	(int (*)(unsigned char*, int)) cm_ExChangeAttribute,
	(int (*)(unsigned char*, int)) cm_ExSetAttribute,
	(int (*)(unsigned char*, int)) cm_ExChangeDesire,
	(int (*)(unsigned char*, int)) cm_ExChangeBits,
	(int (*)(unsigned char*, int)) cm_ExChangeFloat,
	(int (*)(unsigned char*, int)) cm_ExCopyEntityData,
	(int (*)(unsigned char*, int)) cm_ExSetHE,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ExSysMessage,
	(int (*)(unsigned char*, int)) cm_ExKillSpieler,
	(int (*)(unsigned char*, int)) cm_ExAddStraftat,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ExAllocCutscene,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ExRemoveLinkedObject,
	(int (*)(unsigned char*, int)) cm_ChainRecordLookup,
	(int (*)(unsigned char*, int)) cm_ExAllocThemaPredigt,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ExSetGebBesitzer,
	(int (*)(unsigned char*, int)) cm_ExSetWohnsitz,
	(int (*)(unsigned char*, int)) cm_ExSetGebUpgrade,
	(int (*)(unsigned char*, int)) cm_ExDestroyBuilding,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ExEmployWorker,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ExAssignOffice,
	(int (*)(unsigned char*, int)) cm_ExExecuteOffice,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ExAllocCharacter,
	(int (*)(unsigned char*, int)) cm_ExKillTransporter,
	(int (*)(unsigned char*, int)) cm_ExCondWrite,
	(int (*)(unsigned char*, int)) cm_ExCreateGeb,
	(int (*)(unsigned char*, int)) cm_ExCondWrite,
	(int (*)(unsigned char*, int)) cm_ExCondWrite,
	(int (*)(unsigned char*, int)) cm_ExCondWrite,
	(int (*)(unsigned char*, int)) cm_InitDefaultResponse,
	(int (*)(unsigned char*, int)) cm_InitDefaultResponse,
	(int (*)(unsigned char*, int)) cm_InitDefaultResponse,
	(int (*)(unsigned char*, int)) cm_ExElectionOrTrade,
	(int (*)(unsigned char*, int)) cm_ExJoinLeaveElection,
	(int (*)(unsigned char*, int)) cm_InitDefaultResponse,
	(int (*)(unsigned char*, int)) cm_ExCondWrite2,
	(int (*)(unsigned char*, int)) cm_ChkEntityLookup,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ExCutsceneReady,
	(int (*)(unsigned char*, int)) cm_ExModifyHealth,
	(int (*)(unsigned char*, int)) cm_ExModifyStamina,
	(int (*)(unsigned char*, int)) cm_ExSimCommand,
	(int (*)(unsigned char*, int)) cm_ExModifyStat,
	(int (*)(unsigned char*, int)) cm_ExAllocWarEvent,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_DispatchProduction,
	(int (*)(unsigned char*, int)) cm_DispatchMoveSlot,
	(int (*)(unsigned char*, int)) cm_ExAllocGraveyardWorker,
	(int (*)(unsigned char*, int)) cm_ExAllocAlchemist,
	(int (*)(unsigned char*, int)) cm_ExSimSpecialAction,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
	(int (*)(unsigned char*, int)) cm_ChainNoop,
};
#endif

#if !defined(REBREW_SERVER)
int (*cm_CommandDispatchTable[106])(unsigned char* pkt, int param) = {
	(int (*)(unsigned char*, int)) cm_ChkCommandType,
	(int (*)(unsigned char*, int)) cm_MarkAndReturn,
	(int (*)(unsigned char*, int)) cm_RejectCommand,
	(int (*)(unsigned char*, int)) cm_ChkCommandType,
	(int (*)(unsigned char*, int)) cm_OrCommandFlags,
	(int (*)(unsigned char*, int)) cm_ChkCommandType,
	(int (*)(unsigned char*, int)) cm_ChkCommandType,
	(int (*)(unsigned char*, int)) cm_ChkCommandType,
	(int (*)(unsigned char*, int)) cm_AllocateLoadBuffer,
	(int (*)(unsigned char*, int)) cm_AppendLoadChunk,
	(int (*)(unsigned char*, int)) cm_CreateGebaeude,
	(int (*)(unsigned char*, int)) cm_ExAllocSpieler,
	(int (*)(unsigned char*, int)) cm_ExAllocClientSpieler,
	(int (*)(unsigned char*, int)) cm_ExChangePlayerIdentity,
	(int (*)(unsigned char*, int)) cm_ExFreeEntity,
	(int (*)(unsigned char*, int)) cm_ClientExMoveCredits,
	(int (*)(unsigned char*, int)) cm_ExTransferCurrency,
	(int (*)(unsigned char*, int)) cm_ExSellObjekt,
	(int (*)(unsigned char*, int)) cm_ExProdObjekt,
	(int (*)(unsigned char*, int)) cm_ExMoveObjekt,
	(int (*)(unsigned char*, int)) cm_ExClearStorageSlot,
	(int (*)(unsigned char*, int)) cm_ExAllocObjektCmd,
	(int (*)(unsigned char*, int)) cm_ApplyFieldDeltaPacket,
	(int (*)(unsigned char*, int)) cm_ExSetAttribute,
	(int (*)(unsigned char*, int)) cm_ExChangeDesire,
	(int (*)(unsigned char*, int)) cm_ExModifyEntityFieldBits,
	(int (*)(unsigned char*, int)) cm_ClientExChangeFloat,
	(int (*)(unsigned char*, int)) cm_ExUpdateRelationMatrix,
	(int (*)(unsigned char*, int)) cm_ExCreateEvent,
	(int (*)(unsigned char*, int)) cm_ExSetHE,
	(int (*)(unsigned char*, int)) cm_ExAdvanceGameTick,
#if defined(REBREW_GOLD)
	(int (*)(unsigned char*, int)) cm_ExExitToFrameLoop,
#else
	(int (*)(unsigned char*, int)) cm_ExExitToMainFrame,
#endif
	(int (*)(unsigned char*, int)) cm_ExSysMessage,
	(int (*)(unsigned char*, int)) cm_ExRemoveSpieler,
	(int (*)(unsigned char*, int)) cm_ExAddStraftat,
	(int (*)(unsigned char*, int)) cm_ExRemoveStraftat,
	(int (*)(unsigned char*, int)) cm_ExLinkEvidence,
	(int (*)(unsigned char*, int)) cm_ExClearEvidenceLink,
	(int (*)(unsigned char*, int)) cm_ExSendCutInfo,
	(int (*)(unsigned char*, int)) cm_ExAllocCutscene,
	(int (*)(unsigned char*, int)) cm_ExCreateCutsceneEntry,
	(int (*)(unsigned char*, int)) cm_ExAddCutsceneParticipant,
	(int (*)(unsigned char*, int)) cm_ExRemoveCutsceneParticipant,
	(int (*)(unsigned char*, int)) cm_ExRemoveLinkedObject,
	(int (*)(unsigned char*, int)) plt_ExecutePlantSlotCommand,
	(int (*)(unsigned char*, int)) cm_ExAllocThemaPredigt,
	(int (*)(unsigned char*, int)) cm_ExWalkToDummyAction,
	(int (*)(unsigned char*, int)) cm_ExChrWalkToDummy,
	(int (*)(unsigned char*, int)) cm_ExChrGotoSceneObject,
	(int (*)(unsigned char*, int)) cm_ExCancelCharacterActions,
	(int (*)(unsigned char*, int)) cm_SetCharacterPosition,
	(int (*)(unsigned char*, int)) cm_ExCreateAction0x38,
	(int (*)(unsigned char*, int)) cm_ExSpawnBuildingCharacter,
	(int (*)(unsigned char*, int)) cm_ExChrGotoBuilding,
	(int (*)(unsigned char*, int)) cm_ExUseGate,
	(int (*)(unsigned char*, int)) cm_ExPlayCharacterAnimation,
	(int (*)(unsigned char*, int)) cm_ExSetGebBesitzer,
	(int (*)(unsigned char*, int)) cm_ExAssignResidence,
#if defined(REBREW_GOLD)
	(int (*)(unsigned char*, int)) cm_ExUpgradeBuilding,
#else
	(int (*)(unsigned char*, int)) cm_ExGebUpgrade,
#endif
	(int (*)(unsigned char*, int)) cm_ExDestroyBuilding,
	(int (*)(unsigned char*, int)) cm_ExUpdateStraftatState,
	(int (*)(unsigned char*, int)) cm_ClientExEmployWorker,
#if defined(REBREW_GOLD)
	(int (*)(unsigned char*, int)) cm_ExReplaceCharacterModel,
#else
	(int (*)(unsigned char*, int)) cm_ExSwapEntityModel,
#endif
	(int (*)(unsigned char*, int)) cm_ExSetMarktSlot,
	(int (*)(unsigned char*, int)) cm_ExMarktSlotDelta,
	(int (*)(unsigned char*, int)) cm_ExUpdateCityEconomy,
	(int (*)(unsigned char*, int)) cm_ExUpdateBuildingSmoke,
	(int (*)(unsigned char*, int)) cm_ExUpdateResidenceDecor,
	(int (*)(unsigned char*, int)) cm_ExAssignOffice,
	(int (*)(unsigned char*, int)) cm_ClientExExecuteOffice,
	(int (*)(unsigned char*, int)) cm_ExSetLaw,
	(int (*)(unsigned char*, int)) cm_ExChangePlayerHe,
	(int (*)(unsigned char*, int)) cm_ExSetEntityLevel,
	(int (*)(unsigned char*, int)) cm_ExAllocCharacter,
	(int (*)(unsigned char*, int)) cm_ExKillTransporter,
	(int (*)(unsigned char*, int)) cm_ExBroadcastChatMessage,
	(int (*)(unsigned char*, int)) cm_ExCreateGeb,
	(int (*)(unsigned char*, int)) cm_ExStopEntityScript,
	(int (*)(unsigned char*, int)) cm_ExCreateCutsceneCharAction,
	(int (*)(unsigned char*, int)) cm_ExUpdateCharacterSubRecord,
	(int (*)(unsigned char*, int)) cm_ExUpdateCutsceneEntitySlot,
	(int (*)(unsigned char*, int)) cm_ExSendCutCommand51,
	(int (*)(unsigned char*, int)) cm_ExReduceLifespan,
	(int (*)(unsigned char*, int)) cm_ClientExElectionOrTrade,
	(int (*)(unsigned char*, int)) cm_ClientExJoinLeaveElection,
	(int (*)(unsigned char*, int)) cm_ExDispatchCutsceneAction,
	(int (*)(unsigned char*, int)) cm_ExDisasterCommand,
	(int (*)(unsigned char*, int)) cm_ExDestroyEntityCharacter,
	(int (*)(unsigned char*, int)) cut_RemoveCutsceneCommand,
	(int (*)(unsigned char*, int)) cm_ExCutsceneReady,
	(int (*)(unsigned char*, int)) cm_ExModifyHealth,
	(int (*)(unsigned char*, int)) cm_ExBlockCharacter,
	(int (*)(unsigned char*, int)) cm_ExSimCommand,
	(int (*)(unsigned char*, int)) cm_ExModifyEntityLevel,
	(int (*)(unsigned char*, int)) cm_ExUpdateWarEvent,
	(int (*)(unsigned char*, int)) lb_DispatchLobbyCommand,
	(int (*)(unsigned char*, int)) cm_DispatchGraveyardCommand,
	(int (*)(unsigned char*, int)) cm_ChkGraveyardTransfer,
	(int (*)(unsigned char*, int)) cm_ExAllocGraveyardWorker,
	(int (*)(unsigned char*, int)) cm_ClientExAllocAlchemist,
	(int (*)(unsigned char*, int)) ahm_DispatchCommand,
	(int (*)(unsigned char*, int)) cm_ExSetCutsceneState,
	(int (*)(unsigned char*, int)) cm_ExDispatchSlotNCt,
	(int (*)(unsigned char*, int)) cm_ExAdjustResourceSlots,
	(int (*)(unsigned char*, int)) cm_ExSetEntityRoute,
	(int (*)(unsigned char*, int)) cm_ExClearObjektResources,
};
#endif

#if defined(REBREW_SERVER)
dispatch_fn cm_CommandChainHandlerTable[106] = {
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChkMoveCredits,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChkSellObjekt,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChkChangeAttribute,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChkChangeBits,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChkSetGebBesitzer,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChkOfficeCandidate,
	(dispatch_fn) cm_ValidateGeneric,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChkElectionOrTrade,
	(dispatch_fn) cm_ChkJoinLeaveElection,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChkCutsceneReady,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
};
#endif

#if !defined(REBREW_SERVER)
dispatch_fn cm_CommandChainHandlerTable[106] = {
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChkMoveCredits,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChkClientSellObjekt,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ValidateAttributeDelta,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChkChangeBits,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChkSetGebBesitzer,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
#if defined(REBREW_GOLD)
	(dispatch_fn) cm_ChkOfficeCandidateGold,
#else
	(dispatch_fn) cm_ValidateOfficeCandidateCmd,
#endif
	(dispatch_fn) cm_ValidateGeneric,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChkClientElectionOrTrade,
	(dispatch_fn) cm_ChkJoinLeaveElection,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChkCutsceneReady,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
	(dispatch_fn) cm_ChainNoop,
};
int cm_PolledCommandCount = 0;
unsigned int main_FrameCountdownTicks = 0;
#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
CLIENT_QUEUED_PACKET cm_CommandQueuePool[0x2000];
#endif

#if !defined(REBREW_SERVER)
int cm_LastSyncCount;
unsigned int cm_NextLocalTickDeadline;
#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
unsigned char cm_RawPacketPayloadBuf[0x400];
char* cm_CommandQueueFreeHead;
unsigned int cm_CommandSyncEnd;
unsigned int cm_AttributePacketBytes;
COMMAND_PACKET_DELTA cm_AttributePacketData;
COMMAND_PACKET_DELTA cm_SecondaryPacketDelta;
#endif

#if !defined(REBREW_SERVER)
int cm_LastRequCount;
#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
unsigned int cm_SecondaryPacketBytes;
char* cm_CommandQueueHead;
unsigned int cm_LoadBufSize;
char* cm_PacketDeltaBase;
int cm_StagedRawPacketLen;
int* cm_SecondaryPacketSource;
/* ADDRESS: GOLD 0x00a68d40 */
/* ADDRESS: GOLDTL 0x00aed340 */
/* ADDRESS: GOLDDETL 0x00a94f00 */
unsigned char cm_IncomingPacketData[1024];
CLIENT_QUEUED_PACKET cm_ClientPacketPool[0x8000];
char* cm_LoadBuf;
#endif

#if !defined(REBREW_SERVER)
int ai_SysMessageRoundFlag;
#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
CM_COMMAND_STATUS_SLOT cm_CommandStatusQueue[0x8000];
CLIENT_QUEUED_PACKET* cm_ClientPacketQueueHead;
/* ADDRESS: GOLD 0x00f81164 */
/* ADDRESS: GOLDTL 0x01005764 */
/* ADDRESS: GOLDDETL 0x00fad324 */
int cm_ReassembledCommandLen;
unsigned int cm_CommandTick;
CLIENT_QUEUED_PACKET cm_RecvCommandSlot;
unsigned int cm_CommandSyncStart;
unsigned int cm_LoadBufOffset;
#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004c3480 */
/* ADDRESS: GOLDTL 0x004c3d50 */
/* ADDRESS: GOLDDETL 0x004b1800 */
/* ADDRESS: GOLDDE 0x004c3480 */
void cm_ResetCommandQueue(void)
{
	int i;

	cm_SessionQuitEntityId = -1;
	for (i = 0; i < 0x2000; i++) {
		((CM_QUEUE_NODE_99*) cm_CommandQueuePool)[i].type = 0;
		if (i == 0) {
			((CM_QUEUE_NODE_99*) cm_CommandQueuePool)[0].prev = 0;
		}
		else {
			((CM_QUEUE_NODE_99*) cm_CommandQueuePool)[i].prev = &((CM_QUEUE_NODE_99*) cm_CommandQueuePool)[i - 1];
		}
		if (i < 0x1fff) {
			((CM_QUEUE_NODE_99*) cm_CommandQueuePool)[i].next = &((CM_QUEUE_NODE_99*) cm_CommandQueuePool)[i + 1];
		}
		else {
			((CM_QUEUE_NODE_99*) cm_CommandQueuePool)[i].next = 0;
		}
	}
	cm_CommandQueueFreeHead = (char*) cm_CommandQueuePool;
	cm_CommandQueueHead = 0;
	cm_RecvCommandSlot.type = 0;
	cm_CommandTick = 0;
	cm_ClientPacketQueueHead = 0;
	for (i = 0; i < 0x8000; i++) {
		cm_CommandStatusQueue[i].sequence_id = -1;
		cm_CommandStatusQueue[i].status = 1;
	}
	nt_RecvBuffer = (char*) &cm_RecvCommandSlot;
	cm_SendCommandQueueInit();
	if (cm_RecvSceneInitPacket() != 0) {
		nt_CloseClientConnection();
	}
	cm_NextLocalTickDeadline = gm_GameTicks;
}

#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
/* ADDRESS: GOLDTL 0x004c3e30 */
/* ADDRESS: GOLDDETL 0x004b18e0 */
/* ADDRESS: GOLDDE 0x004c3560 */
void cm_InitCommandQueue(void)
{
	int i;

	for (i = 0; i < 0x2000; i++) {
		cm_CommandQueuePool[i].type = 0;
		if (i == 0) {
			cm_CommandQueuePool[0].prev = 0;
		}
		else {
			cm_CommandQueuePool[i].prev = &cm_CommandQueuePool[i - 1];
		}
		if (i < 0x1fff) {
			cm_CommandQueuePool[i].next = &cm_CommandQueuePool[i + 1];
		}
		else {
			cm_CommandQueuePool[i].next = 0;
		}
	}
	cm_CommandQueueFreeHead = (char*) cm_CommandQueuePool;
	cm_CommandQueueHead = 0;
	cm_RecvCommandSlot.type = 0;
	cm_CommandTick = 0;
	cm_ClientPacketQueueHead = 0;
	for (i = 0; i < 0x8000; i++) {
		cm_CommandStatusQueue[i].sequence_id = -1;
		cm_CommandStatusQueue[i].status = 1;
	}
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004c3ed0 */
void cm_InitCommandQueuePool(void)
{
	char* rec;
	char* e;
	int i;
	int z;
	int one;

	z = 0;
	for (i = 0; i < 0x2000; i++) {
		rec = (char*) cm_CommandQueuePool + i * 0x99;
		rec[0] = z;
		if (i == 0) {
			*(int*) ((char*) cm_CommandQueuePool + 0x91) = z;
			*(int*) (rec + 0x95) = (int) (rec + 0x99);
		}
		else {
			*(int*) (rec + 0x91) = (int) (rec - 0x99);
			if (i < 0x1fff) {
				*(int*) (rec + 0x95) = (int) (rec + 0x99);
			}
			else {
				*(int*) (rec + 0x95) = z;
			}
		}
	}
	*(int*) &cm_CommandQueueFreeHead = (int) cm_CommandQueuePool;
	*(int*) &cm_CommandQueueHead = z;
	cm_RecvCommandSlot.type = z;
	cm_CommandTick = z;
	*(int*) &cm_ClientPacketQueueHead = z;
	one = -1;
	for (e = (char*) cm_CommandStatusQueue; (int) e < ((int) cm_CommandStatusQueue + 0x50000); e += 0xa) {
		*(int*) (e + 2) = one;
		e[0] = 1;
	}
}

#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
/* ADDRESS: GOLD 0x004c3600 */
/* ADDRESS: GOLDTL 0x004c3f70 */
/* ADDRESS: GOLDDETL 0x004b1980 */
/* ADDRESS: GOLDDE 0x004c3600 */
void cm_SendCommandQueueInit(void)
{
	char buf[0x9c];

	buf[0] = 3;
	*(int*) (buf + 0x10) = 0xa03ef57c;
	*(int*) (buf + 0x14) = 0;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004c3630 */
/* ADDRESS: GOLDTL 0x004c3fa0 */
/* ADDRESS: GOLDDETL 0x004b19b0 */
/* ADDRESS: GOLDDE 0x004c3630 */
int cm_RecvSceneInitPacket(void)
{
	CM_RECV_SCENE_INIT_CMD* packet;

	packet = (CM_RECV_SCENE_INIT_CMD*) cm_WaitForQueuedCommand(3, 0x165);
	if (packet == 0) {
		return 1;
	}
	if (packet->magic != 0xa03ef57c) {
		return 1;
	}
	lb_InitLobby(packet->client_id, packet->session_param);
	cm_RecycleCommandQueueNode((char*) packet);
	return 0;
}

#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* ADDRESS: GOLD 0x004c3680 */
/* ADDRESS: GOLDTL 0x004c3ff0 */
/* ADDRESS: GOLDDETL 0x004b1a00 */
/* ADDRESS: GOLDDE 0x004c3680 */
int cm_FlushCommandQueue(void)
{
	if (cm_ClientPacketQueueHead == 0) {
		return 0;
	}
	if (nt_ClientSocket == -1) {
		while (1) {
			if (cm_EnqueueCommand((char*) cm_ClientPacketQueueHead) != 0) {
				break;
			}
			cm_ClientPacketQueueHead = cm_ClientPacketQueueHead->next;
			if (cm_ClientPacketQueueHead == 0) {
				return 0;
			}
			cm_ClientPacketQueueHead->prev = 0;
		}
		return 1;
	}
	do {
		if (nt_SendBuffer != 0) {
			nt_FlushSend();
			if (nt_SendBuffer != 0) {
				return 0;
			}
		}
		nt_SendBuffer = (unsigned char*) cm_ClientPacketQueueHead;
		cm_ClientPacketQueueHead = cm_ClientPacketQueueHead->next;
		if (cm_ClientPacketQueueHead != 0) {
			cm_ClientPacketQueueHead->prev = 0;
		}
		nt_FlushSend();
	} while (cm_ClientPacketQueueHead != 0);
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

/* ADDRESS: GOLD 0x004c3720 */
/* ADDRESS: GOLDTL 0x004c4090 */
/* ADDRESS: GOLDDETL 0x004b1aa0 */
/* ADDRESS: GOLDDE 0x004c3720 */
int cm_FlushPendingDataPackets(void)
{
	CLIENT_QUEUED_PACKET* fragment_packet;
	CLIENT_QUEUED_PACKET* queue_tail;
	struct {
		int daten_offset;
		CLIENT_QUEUED_PACKET* voriges;
		int erste_folge;
	} state;
	int status_slot;

	if (cm_StagedRawPacketLen == 0) {
		return 0;
	}
	if (nt_ConnectionClosed != 0) {
		return 0;
	}
	state.voriges = 0;
	state.erste_folge = cm_CommandTick + 1;
	for (state.daten_offset = 0; state.daten_offset < cm_StagedRawPacketLen; state.daten_offset += 0x80) {
		status_slot = (cm_CommandTick += 1) & 0x7fff;
		fragment_packet = &cm_ClientPacketPool[status_slot];
		fragment_packet->type = 7;
		fragment_packet->packet_size = ahm_GetCommandPayloadSize((unsigned char*) fragment_packet);
		*(PKT99_PAYLOAD*) fragment_packet->data = *(PKT99_PAYLOAD*) (cm_RawPacketPayloadBuf + state.daten_offset);
		fragment_packet->sender_connection_slot = 0;
		fragment_packet->status_slot_index = status_slot;
		fragment_packet->command_tick = cm_CommandTick;
		fragment_packet->next_fragment_tick = 0;
		if (state.voriges != 0) {
			state.voriges->next_fragment_tick = cm_CommandTick;
		}
		state.voriges = fragment_packet;
		cm_CommandStatusQueue[status_slot].status = 0;
		cm_CommandStatusQueue[status_slot].sequence_id = status_slot;
		queue_tail = cm_ClientPacketQueueHead;
		if (queue_tail != 0) {
			while (queue_tail->next != 0) {
				queue_tail = queue_tail->next;
			}
			fragment_packet->prev = queue_tail;
			queue_tail->next = fragment_packet;
		}
		else {
			cm_ClientPacketQueueHead = fragment_packet;
			fragment_packet->prev = 0;
		}
		fragment_packet->next = 0;
	}
	cm_StagedRawPacketLen = 0;
	return state.erste_folge;
}

/* ADDRESS: GOLD 0x004c3850 */
/* ADDRESS: GOLDTL 0x004c41c0 */
/* ADDRESS: GOLDDETL 0x004b1bd0 */
/* ADDRESS: GOLDDE 0x004c3850 */
int cm_IsQueuedCommandComplete(CLIENT_QUEUED_PACKET* command)
{
	CLIENT_QUEUED_PACKET* candidate_fragment;
	CLIENT_QUEUED_PACKET* previous_fragment;
	int payload_length;
	int payload_offset;

	if (command->type == 7 || command->next_fragment_tick == 0) {
		return 1;
	}
	for (candidate_fragment = ((CLIENT_QUEUED_PACKET*) cm_CommandQueueHead); candidate_fragment != 0;
		 candidate_fragment = candidate_fragment->next) {
		if (candidate_fragment->sender_connection_slot == command->sender_connection_slot &&
			candidate_fragment->command_tick == command->next_fragment_tick) {
			break;
		}
	}
	if (candidate_fragment == 0) {
		return 0;
	}
	payload_length = *(unsigned short*) candidate_fragment->data;
	previous_fragment = candidate_fragment;
	for (payload_offset = 0x7e; payload_offset < payload_length; payload_offset += 0x80) {
		for (candidate_fragment = ((CLIENT_QUEUED_PACKET*) cm_CommandQueueHead); candidate_fragment != 0;
			 candidate_fragment = candidate_fragment->next) {
			if (candidate_fragment->sender_connection_slot == previous_fragment->sender_connection_slot &&
				candidate_fragment->command_tick == previous_fragment->next_fragment_tick) {
				break;
			}
		}
		if (candidate_fragment == 0) {
			return 0;
		}
		previous_fragment = candidate_fragment;
	}
	return 1;
}

/* ADDRESS: GOLD 0x004c38e0 */
/* ADDRESS: GOLDTL 0x004c4250 */
/* ADDRESS: GOLDDETL 0x004b1c60 */
/* ADDRESS: GOLDDE 0x004c38e0 */
int cm_ReassembleQueuedCommand(CLIENT_QUEUED_PACKET* request)
{
	CLIENT_QUEUED_PACKET* part;
	CLIENT_QUEUED_PACKET* previous;
	int offset;

	if (!request->next_fragment_tick) {
		return 0;
	}
	part = (CLIENT_QUEUED_PACKET*) cm_CommandQueueHead;
	while (part) {
		if (part->sender_connection_slot == request->sender_connection_slot &&
			part->command_tick == request->next_fragment_tick) {
			request->next_fragment_tick = 0;
			break;
		}
		part = part->next;
		if (!part) {
			return 0;
		}
	}
	if (!part) {
		return 0;
	}

	cm_ReassembledCommandLen = *(unsigned short*) part->data;
	memcpy(cm_IncomingPacketData, part->data + 2, 126);
	part->type = 0;
	offset = 126;
	previous = part;
	while (offset < cm_ReassembledCommandLen) {
		part = (CLIENT_QUEUED_PACKET*) cm_CommandQueueHead;
		if (!part) {
			return 0;
		}
		while (part->sender_connection_slot != previous->sender_connection_slot ||
			   part->command_tick != previous->next_fragment_tick) {
			part = part->next;
			if (!part) {
				return 0;
			}
		}
		previous->next_fragment_tick = 0;
		previous = part;
		memcpy(cm_IncomingPacketData + offset, part->data, 128);
		part->type = 0;
		offset += 128;
	}
	part->next_fragment_tick = 0;
	return cm_ReassembledCommandLen;
}

#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* ADDRESS: GOLD 0x004c39c0 */
/* ADDRESS: GOLDTL 0x004c4330 */
/* ADDRESS: GOLDDETL 0x004b1d40 */
/* ADDRESS: GOLDDE 0x004c39c0 */
int cm_EnqueueClientPacket(CLIENT_QUEUED_PACKET* queuedInput)
{
	CLIENT_QUEUED_PACKET* packet;
	CLIENT_QUEUED_PACKET* queued_packet;
	CLIENT_QUEUED_PACKET* queue_tail;
	int next_command_tick;
	int status_slot;

	if (nt_ConnectionClosed != 0) {
		return -1;
	}
	next_command_tick = cm_CommandTick + 1;
	status_slot = next_command_tick & 0x7fff;
	packet = &cm_ClientPacketPool[status_slot];
	if (nt_ClientSocket != -1 && (*(CLIENT_QUEUED_PACKET**) &nt_SendBuffer) == packet) {
		return -1;
	}
	for (queued_packet = cm_ClientPacketQueueHead; queued_packet != 0; queued_packet = queued_packet->next) {
		if (queued_packet == packet) {
			return -1;
		}
	}
	cm_CommandTick = next_command_tick;
	*packet = *queuedInput;
	packet->packet_size = ahm_GetCommandPayloadSize((unsigned char*) packet);
	packet->sender_connection_slot = 0;
	packet->status_slot_index = status_slot;
	packet->command_tick = cm_CommandTick;
	packet->next_fragment_tick = 0;
	if (queuedInput->type == 0x20 && queuedInput->data[0] == 0xe) {
		cm_LastSyncCount = packet->command_tick;
	}
	cm_CommandStatusQueue[status_slot].status = 0;
	cm_CommandStatusQueue[status_slot].sequence_id = status_slot;
	queue_tail = cm_ClientPacketQueueHead;
	if (queue_tail != 0) {
		while (queue_tail->next != 0) {
			queue_tail = queue_tail->next;
		}
		packet->prev = queue_tail;
		queue_tail->next = packet;
	}
	else {
		cm_ClientPacketQueueHead = packet;
		packet->prev = 0;
	}
	packet->next = 0;
	if (cm_StagedRawPacketLen != 0) {
		packet->next_fragment_tick = cm_FlushPendingDataPackets();
	}
	return status_slot;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

/* ADDRESS: GOLD 0x004c3ae0 */
/* ADDRESS: GOLDTL 0x004c4450 */
/* ADDRESS: GOLDDETL 0x004b1e60 */
/* ADDRESS: GOLDDE 0x004c3ae0 */
int cm_GetCommandStatus(int command_handle)
{
	if (command_handle >= 0 && command_handle < 0x8000) {
		return (unsigned char) cm_CommandStatusQueue[command_handle].status;
	}
	return -1;
}

/* ADDRESS: GOLD 0x004c3b10 */
/* ADDRESS: GOLDTL 0x004c4480 */
/* ADDRESS: GOLDDETL 0x004b1e90 */
/* ADDRESS: GOLDDE 0x004c3b10 */
int cm_GetCommandResult(int slot_idx)
{
	if (slot_idx >= 0 && slot_idx < 0x8000) {
		return cm_CommandStatusQueue[slot_idx].result;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004c3b30 */
/* ADDRESS: GOLDTL 0x004c44a0 */
/* ADDRESS: GOLDDETL 0x004b1eb0 */
/* ADDRESS: GOLDDE 0x004c3b30 */
void cm_BeginCommandSync(void)
{
	cm_CommandSyncStart = cm_CommandTick + 1;
}

/* ADDRESS: GOLD 0x004c3b40 */
/* ADDRESS: GOLDTL 0x004c44b0 */
/* ADDRESS: GOLDDETL 0x004b1ec0 */
/* ADDRESS: GOLDDE 0x004c3b40 */
void cm_EndCommandSync(void)
{
	cm_CommandSyncEnd = cm_CommandTick + 1;
}

/* ADDRESS: GOLD 0x004c3b50 */
/* ADDRESS: GOLDTL 0x004c44c0 */
/* ADDRESS: GOLDDETL 0x004b1ed0 */
/* ADDRESS: GOLDDE 0x004c3b50 */
int cm_AreQueuedCommandsDone(void)
{
	unsigned int i;
	unsigned int end;
	int r;

	i = cm_CommandSyncStart;
	end = cm_CommandSyncEnd;
	r = 1;
	while (i != end) {
		if (i >= end) {
			break;
		}
		if (cm_CommandStatusQueue[i & 0x7fff].status == 0) {
			return 0;
		}
		if (cm_CommandStatusQueue[i & 0x7fff].status == 2) {
			r = -1;
		}
		i++;
		if (i >= end) {
			break;
		}
	}
	return r;
}

/* ADDRESS: GOLD 0x004c3ba0 */
/* ADDRESS: GOLDTL 0x004c4510 */
/* ADDRESS: GOLDDETL 0x004b1f20 */
/* ADDRESS: GOLDDE 0x004c3ba0 */
void cm_BeginPacketFieldDelta(char* src, int id)
{
	void* l0;
	void* l1;
	void* static_ptr;

	cm_AttributePacketData.id = id;
	cm_AttributePacketData.count = 0;
	memset(cm_AttributePacketData.data, 0, sizeof(cm_AttributePacketData.data));
	cm_AttributePacketBytes = 0;
	if (gm_ResolveEntityById(&l1, &l0, &static_ptr, id) != 0) {
		cm_PacketDeltaBase = src;
	}
}

/* ADDRESS: GOLD 0x004c3c00 */
/* ADDRESS: GOLDTL 0x004c4570 */
/* ADDRESS: GOLDDETL 0x004b1f80 */
/* ADDRESS: GOLDDE 0x004c3c00 */
int cm_AppendPacketFieldDelta(
	unsigned char element_size,
	unsigned char element_count,
	unsigned short field_offset,
	char* current_field
)
{
	unsigned char* write_cursor;
	char* previous_field;
	unsigned int packet_bytes_needed;
	unsigned int element_index;

	if (element_size != 1 && element_size != 2 && element_size != 4) {
		return 1;
	}
	packet_bytes_needed = element_count * element_size + cm_AttributePacketBytes + 4;
	if (packet_bytes_needed >= 0x77) {
		return 1;
	}
	write_cursor = cm_AttributePacketData.data + cm_AttributePacketBytes;
	cm_AttributePacketBytes = packet_bytes_needed;
	cm_AttributePacketData.count++;
	*write_cursor++ = element_size;
	*write_cursor++ = element_count;
	*(unsigned short*) write_cursor = field_offset;
	write_cursor += 2;
	previous_field = cm_PacketDeltaBase + field_offset;
	switch (element_size) {
	case 1:
		for (element_index = 0; element_index < element_count; element_index++) {
			*write_cursor++ = *current_field++ - *previous_field++;
		}
		break;
	case 2:
		for (element_index = 0; element_index < element_count; element_index++) {
			*(short*) write_cursor = *(short*) current_field - *(short*) previous_field;
			previous_field += 2;
			write_cursor += 2;
			current_field += 2;
		}
		break;
	case 4:
		for (element_index = 0; element_index < element_count; element_index++) {
			*(int*) write_cursor = *(int*) current_field - *(int*) previous_field;
			previous_field += 4;
			write_cursor += 4;
			current_field += 4;
		}
		break;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004c3d00 */
/* ADDRESS: GOLDTL 0x004c4670 */
/* ADDRESS: GOLDDETL 0x004b2080 */
/* ADDRESS: GOLDDE 0x004c3d00 */
int cm_AppendPacketFieldValue(unsigned char type, unsigned char count, short id, void* data)
{
	unsigned int new_packet_size;
	char* entry_cursor;

	if (type != 1 && type != 2 && type != 4) {
		return 1;
	}
	new_packet_size = cm_AttributePacketBytes + type * count + 4;
	if (new_packet_size >= 0x77) {
		return 1;
	}
	entry_cursor = (char*) cm_AttributePacketData.data + cm_AttributePacketBytes;
	cm_AttributePacketBytes = new_packet_size;
	cm_AttributePacketData.count++;
	*entry_cursor++ = type;
	*entry_cursor++ = count;
	*(short*) entry_cursor = id;
	memcpy(entry_cursor + 2, data, type * count);
	return 0;
}

/* ADDRESS: GOLD 0x004c3d90 */
/* ADDRESS: GOLDTL 0x004c4700 */
/* ADDRESS: GOLDDETL 0x004b2110 */
/* ADDRESS: GOLDDE 0x004c3d90 */
int cm_AppendCommandSyncField(unsigned char type, unsigned char count, short id, char* data)
{
	unsigned int size;
	unsigned int updated_packet_bytes;
	unsigned int i;
	char* output_cursor;

	if (type != 1 && type != 2 && type != 4) {
		return 1;
	}
	size = type * count;
	updated_packet_bytes = size + cm_AttributePacketBytes + 4;
	if (updated_packet_bytes >= 0x77) {
		return 1;
	}
	output_cursor = (char*) cm_AttributePacketData.data + cm_AttributePacketBytes;
	cm_AttributePacketData.count++;
	cm_AttributePacketBytes = updated_packet_bytes;
	*output_cursor++ = type;
	*output_cursor++ = count;
	*(short*) output_cursor = id;
	output_cursor += 2;
	switch (type) {
	case 1:
		for (i = 0; i < count; i++) {
			*output_cursor = *data;
			output_cursor++;
			data++;
		}
		break;
	case 2:
		for (i = 0; i < count; i++) {
			*(short*) output_cursor = *(short*) data;
			output_cursor += 2;
			data += 2;
		}
		break;
	case 4:
		for (i = 0; i < count; i++) {
			*(int*) output_cursor = *(int*) data;
			output_cursor += 4;
			data += 4;
		}
		break;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004c3e70 */
/* ADDRESS: GOLDTL 0x004c47e0 */
/* ADDRESS: GOLDDETL 0x004b21f0 */
/* ADDRESS: GOLDDE 0x004c3e70 */
void cm_BeginSecondaryPacketDelta(int* entity)
{
	int entity_id;

	entity_id = entity[1];
	cm_SecondaryPacketDelta.count = 0;
	cm_SecondaryPacketDelta.id = entity_id;
	memset(cm_SecondaryPacketDelta.data, 0, sizeof(cm_SecondaryPacketDelta.data));
	cm_SecondaryPacketBytes = 0;
	cm_SecondaryPacketSource = entity;
}

/* ADDRESS: GOLD 0x004c3eb0 */
/* ADDRESS: GOLDTL 0x004c4820 */
/* ADDRESS: GOLDDETL 0x004b2230 */
/* ADDRESS: GOLDDE 0x004c3eb0 */
int cm_AppendDesireDelta(unsigned char kind, int value)
{
	unsigned char* p;

	if (cm_SecondaryPacketBytes + 5 >= 0x77) {
		return 1;
	}
	p = &cm_SecondaryPacketDelta.data[cm_SecondaryPacketBytes];
	cm_SecondaryPacketBytes += 5;
	cm_SecondaryPacketDelta.count++;
	p[0] = kind;
	*(int*) (p + 1) = value;
	return 0;
}

/* ADDRESS: GOLD 0x004c3ef0 */
/* ADDRESS: GOLDTL 0x004c4860 */
/* ADDRESS: GOLDDETL 0x004b2270 */
/* ADDRESS: GOLDDE 0x004c3ef0 */
void cm_SetGameSpeedSetting(unsigned int speed)
{
	char buf[0x7c];

	if (speed >= 4) {
		speed = 4;
	}
	if (speed != ((unsigned int) cm_GameSpeedIndex)) {
		*(unsigned int*) buf = speed;
		cm_RequestSysMessage(0x12, buf);
	}
}

/* ADDRESS: GOLD 0x004c3f20 */
/* ADDRESS: GOLDTL 0x004c4890 */
/* ADDRESS: GOLDDETL 0x004b22a0 */
/* ADDRESS: GOLDDE 0x004c3f20 */
void cm_RequestIncreaseGameSpeed(void)
{
	char buf[0x7c];

	if ((unsigned int) cm_GameSpeedIndex < 4) {
		*(int*) buf = (unsigned int) cm_GameSpeedIndex + 1;
		cm_RequestSysMessage(0x12, buf);
	}
}

/* ADDRESS: GOLD 0x004c3f50 */
/* ADDRESS: GOLDTL 0x004c48c0 */
/* ADDRESS: GOLDDETL 0x004b22d0 */
/* ADDRESS: GOLDDE 0x004c3f50 */
void cm_SendDecreaseGameSpeed(void)
{
	char buf[0x7c];

	if ((unsigned int) cm_GameSpeedIndex > 0) {
		*(int*) buf = (unsigned int) cm_GameSpeedIndex - 1;
		cm_RequestSysMessage(0x12, buf);
	}
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004c48f0 */
/* ADDRESS: GOLDDE 0x004c3f80 */
/* ADDRESS: GOLDDETL 0x004b2300 */
int gm_GetGameSpeedSetting(void)
{
	return cm_GameSpeedIndex;
}

/* ADDRESS: GOLD 0x004c3f90 */
/* ADDRESS: GOLDTL 0x004c4900 */
/* ADDRESS: GOLDDETL 0x004b2310 */
/* ADDRESS: GOLDDE 0x004c3f90 */
void cm_SendQuitGameCommand(void)
{
	char buf[0x7c];
	*(int*) buf =
		*(int*) (gm_EntityIdField + (unsigned int) *(unsigned short*) ((char*) &gm_LocalPlayerSlot) * 135 * 4);
	cm_RequestSysMessage(0x13, buf);
}

#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* ADDRESS: GOLD 0x004c3fd0 */
/* ADDRESS: GOLDTL 0x004c4940 */
/* ADDRESS: GOLDDETL 0x004b2350 */
/* ADDRESS: GOLDDE 0x004c3fd0 */
int cm_PollCommandQueue(void)
{
	if (nt_ClientSocket == -1) {
		return 0;
	}
	if (nt_RecvBuffer != 0) {
		nt_Recv();
		if (nt_RecvBuffer != 0) {
			return 0;
		}
	}
	do {
		cm_PolledCommandCount++;
		if (cm_EnqueueCommand((char*) &cm_RecvCommandSlot) != 0) {
			return 1;
		}
		nt_RecvBuffer = (char*) &cm_RecvCommandSlot;
		nt_Recv();
	} while (nt_RecvBuffer == 0);
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

/* ADDRESS: GOLD 0x004c4030 */
/* ADDRESS: GOLDTL 0x004c49a0 */
/* ADDRESS: GOLDDETL 0x004b23b0 */
/* ADDRESS: GOLDDE 0x004c4030 */
char* cm_WaitForQueuedCommand(char kind, int timeout)
{
	unsigned int end;
	char* p;

	end = (unsigned int) gm_GameTicks + timeout;
	while ((unsigned int) gm_GameTicks < end) {
		cm_FlushCommandQueue();
		cm_PollCommandQueue();
		for (p = cm_CommandQueueHead; p != 0; p = *(char**) (p + 0x95)) {
			if (*p == kind) {
				return p;
			}
		}
	}
	return 0;
}

#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* ADDRESS: GOLD 0x004c4080 */
/* ADDRESS: GOLDTL 0x004c49f0 */
/* ADDRESS: GOLDDETL 0x004b2400 */
/* ADDRESS: GOLDDE 0x004c4080 */
int cm_EnqueueCommand(char* src)
{
	CLIENT_QUEUED_PACKET* node;
	CLIENT_QUEUED_PACKET* tail;

	node = (CLIENT_QUEUED_PACKET*) cm_CommandQueueFreeHead;
	if (node == 0) {
		if (nt_ClientSocket != -1) {
			nt_CloseClientConnection();
		}
		return 1;
	}
	cm_CommandQueueFreeHead = (char*) ((CLIENT_QUEUED_PACKET*) cm_CommandQueueFreeHead)->next;
	memcpy(node, src, sizeof(*node));
	node->packet_size = ahm_GetCommandPayloadSize((unsigned char*) node);
	tail = (CLIENT_QUEUED_PACKET*) cm_CommandQueueHead;
	if (tail != 0) {
		while (tail->next != 0) {
			tail = tail->next;
		}
		node->prev = tail;
		node->next = 0;
		tail->next = node;
	}
	else {
		node->prev = 0;
		node->next = 0;
		cm_CommandQueueHead = (char*) node;
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

/* ADDRESS: GOLD 0x004c4130 */
/* ADDRESS: GOLDTL 0x004c4aa0 */
/* ADDRESS: GOLDDETL 0x004b24b0 */
/* ADDRESS: GOLDDE 0x004c4130 */
void cm_RecycleCommandQueueNode(char* node)
{
	CLIENT_QUEUED_PACKET* pkt;
	CLIENT_QUEUED_PACKET* prev;
	CLIENT_QUEUED_PACKET* next;

	pkt = (CLIENT_QUEUED_PACKET*) node;
	prev = pkt->prev;
	if (prev != 0) {
		prev->next = pkt->next;
	}
	else {
		cm_CommandQueueHead = (char*) pkt->next;
	}
	next = pkt->next;
	if (next != 0) {
		next->prev = pkt->prev;
	}
	pkt->prev = 0;
	pkt->next = (CLIENT_QUEUED_PACKET*) cm_CommandQueueFreeHead;
	cm_CommandQueueFreeHead = node;
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004c4190 */
/* ADDRESS: GOLDTL 0x004c4b00 */
/* ADDRESS: GOLDDETL 0x004b2510 */
/* ADDRESS: GOLDDE 0x004c4190 */
int cm_ExecCommand(void)
{
	char* node;
	char* prev;
	char* next;
	char* slot;
	CM_COMMAND_STATUS_SLOT* cell;
	char* p;
	int pass;
	int seq;
	int lastreq;
	char buf1[256];
	char buf2[256];
	char buf3[256];

	node = cm_CommandQueueHead;
	if (nt_ConnectionClosed) {
		while (node) {
			if (*(int*) (node + 4) != -1) {
				cell = &cm_CommandStatusQueue[*(int*) (node + 4) & 0x7fff];
				cell->status = 2;
				cell->f1 = 0;
				cell->result = 0;
			}
			cm_RecycleCommandQueueNode(node);
			node = cm_CommandQueueHead;
		}
		p = (char*) cm_CommandStatusQueue;
		do {
			*p = 2;
			p += 10;
		} while ((int) p < (int) cm_CommandStatusQueue + 0x50000);
		if (!main_ExitGameLoopFlag) {
			main_ExitGameLoopFlag = 1;
			main_ExitToFrameHandler(CM_EXEC_EXIT_HANDLER);
			node = cm_CommandQueueHead;
		}
	}
	prev = 0;
	if (node) {
		do {
			slot = node + 0x95;
			next = *(char**) slot;
			pass = 1;
			if (!prev) {
				if (*node == 5) {
					prev = node;
				}
			}
			else if (*node == 6) {
				if (!cm_CheckCommandGroup(prev)) {
					pass = 0;
				}
				slot = prev + 0x95;
				next = *(char**) slot;
				node = prev;
				prev = 0;
			}
			if (prev) {
				pass = 0;
			}
			if (*node != 7 && cm_IsQueuedCommandComplete((CLIENT_QUEUED_PACKET*) node) && pass) {
				if (node == cm_CommandQueueHead) {
					cm_CommandQueueHead = next;
				}
				else {
					*(char**) (*(char**) (node + 0x91) + 0x95) = *(char**) slot;
					if (*(char**) slot) {
						*(char**) (*(char**) slot + 0x91) = *(char**) (node + 0x91);
					}
				}
				*(int*) (node + 0x91) = 0;
				*(char**) slot = cm_CommandQueueFreeHead;
				cm_CommandQueueFreeHead = node;
				cm_ReassembleQueuedCommand((struct pkt99*) node);
				if ((unsigned char) *node < 0x6a) {
					if (*(int*) (node + 4) == -1) {
						cell = 0;
					}
					else {
						lastreq = cm_LastRequCount;
						cell = &cm_CommandStatusQueue[*(int*) (node + 4) & 0x7fff];
						cell->status = 2;
						cell->f1 = 0;
						cell->result = 0;
						seq = *(int*) (node + 8);
						if (seq == lastreq + 1) {
							cm_LastRequCount = seq;
						}
						else if (seq == cm_LastSyncCount) {
							sprintf(
								buf1,
								"cm_ExecCommand(): Received a Command with Count == cm_LastSyncCount, cmd->Count is "
								"%li, LastRequCnt is %li",
								seq,
								lastreq
							);
						}
						else if (*node == 0x20 && node[0x10] == 0xe) {
							sprintf(
								buf2,
								"cm_ExecCommand(): Received Sync, cmd->Count is %li, LastRequCnt is %li",
								seq,
								lastreq
							);
						}
						else {
							sprintf(
								buf3,
								"cm_ExecCommand(): Lost a Command, cmd->Count is %li, cm_LastRequCount is %li",
								seq,
								lastreq
							);
							cm_LastRequCount = *(int*) (node + 8);
						}
					}
					(*(void (**)(char*, char*))((int) (unsigned char) *node * 4 + CM_EXEC_DISPATCH_TABLE))(
						node,
						(char*) cell
					);
				}
			}
			node = next;
		} while (node);
	}
	return 0;
}

#endif
/* ADDRESS: GOLDDETL 0x004b2740 */
/* ADDRESS: SERVERDE 0x1000bcc0 */
/* ADDRESS: GOLDDE 0x004c43c0 */
int cm_CheckCommandGroup(char* cmd_payload)
{
	ChainNode* node;
	ChainNode* n;
	int ok;

	ok = 1;
	node = ((ChainNode*) cmd_payload)->next;
	while (ok != 0) {
		if (node->cmd == 6) {
			goto check_result;
		}
		if (cm_CommandChainHandlerTable[node->cmd]((unsigned char*) node) != 0) {
			ok = 0;
		}
		node = node->next;
	}
	goto error;
check_result:
	if (ok == 0) {
		goto error;
	}
	/* success: mark head and chain terminator as processed */
	n = (ChainNode*) cmd_payload;
	n->cmd = 1;
	while (n->cmd != 6) {
		n = n->next;
	}
	n->cmd = 1;
	return 1;

error:
	/* failure: mark every node in the chain */
	n = (ChainNode*) cmd_payload;
	while (n->cmd != 6) {
		n->cmd = 2;
		n = n->next;
	}
	n->cmd = 2;
	return 1;
}

#if defined(REBREW_SERVER)
/* Resolves a field value by type from a command packet.
 * Performs entity ID resolution through the global entity
 * tables. Returns the resolved value or 0 on failure. */
/* ADDRESS: SERVERDE 0x1000bd50 */
int cm_ResolveSpecialEntityId(char* packet, int value_or_selector)
{
	unsigned int byte_value;
	unsigned int i;

	if (value_or_selector == -2) {
		byte_value = (unsigned char) packet[3];
		i = byte_value << 4;
		i += byte_value;
		i <<= 8;
		i += byte_value;
		i <<= 4;
		i += byte_value;
		return ((int*) (srv_ConnectionSlots + 0x264200))[i * 9];
	}
	if (value_or_selector == -3) {
		byte_value = (unsigned char) packet[3];
		i = byte_value << 4;
		i += byte_value;
		i <<= 8;
		i += byte_value;
		i <<= 4;
		i += byte_value;
		return ((int*) (srv_ConnectionSlots + 0x264204))[i * 9];
	}
	if (value_or_selector == -4) {
		byte_value = (unsigned char) packet[3];
		i = byte_value << 4;
		i += byte_value;
		i <<= 8;
		i += byte_value;
		i <<= 4;
		i += byte_value;
		return ((int*) (srv_ConnectionSlots + 0x264208))[i * 9];
	}
	return value_or_selector;
}

#endif

#if !defined(REBREW_SERVER)
/* The native caller 0x4C7A60 keeps a live ecx across the call to 0x4C4DC0
 * and stores through it after the call, which MSVC 6 only emits when the callee
 * is defined in the same translation unit. Both bodies live in this file. */
/* ADDRESS: GOLD 0x004c4450 */
/* ADDRESS: GOLDTL 0x004c4dc0 */
/* ADDRESS: GOLDDETL 0x004b27d0 */
/* ADDRESS: GOLDDE 0x004c4450 */
int cm_ResolveSpecialEntityId(char* unused_packet, int value)
{
	if (value == -2) {
		return cm_LastEntityId;
	}
	if (value == -3) {
		return cm_LastBuildingId;
	}
	if (value == -4) {
		return cm_LastObjectId;
	}
	return value;
}

#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
/* ADDRESS: GOLD 0x004c4480 */
/* ADDRESS: GOLDTL 0x004c4df0 */
/* ADDRESS: GOLDDETL 0x004b2800 */
/* ADDRESS: GOLDDE 0x004c4480 */
int cm_StageRawPacketPayload(unsigned short payload_size, void* payload)
{
	if (cm_StagedRawPacketLen != 0) {
		return 0;
	}
	if (payload_size > 0x3fe) {
		return 0;
	}
	*(unsigned short*) cm_RawPacketPayloadBuf = payload_size;
	memcpy(cm_RawPacketPayloadBuf + sizeof(payload_size), payload, payload_size);
	cm_StagedRawPacketLen = payload_size + 2;
	return 1;
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDDETL 0x004b2850 */
/* ADDRESS: GOLD 0x004c44d0 */
/* ADDRESS: GOLDTL 0x004c4e40 */
/* ADDRESS: GOLDDE 0x004c44d0 */
void cm_RequestSendGameHeader(int totalBytes)
{
	char buf[0x9c];

	buf[0] = 8;
	*(int*) (buf + 0x10) = totalBytes;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c4500 */
/* ADDRESS: GOLDTL 0x004c4e70 */
/* ADDRESS: GOLDDETL 0x004b2880 */
/* ADDRESS: GOLDDE 0x004c4500 */
void cm_SendLoadChunk(CM_LOAD_CHUNK_BODY* data)
{
	char buf[0x9c];

	buf[0] = 9;
	*(CM_LOAD_CHUNK_BODY*) (buf + 0x10) = *data;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c4540 */
/* ADDRESS: GOLDTL 0x004c4eb0 */
/* ADDRESS: GOLDDETL 0x004b28c0 */
/* ADDRESS: GOLDDE 0x004c4540 */
void cm_SendLogAction(int source)
{
	char buf[0x9c];

	buf[0] = 5;
	strncpy(buf + 0x10, (char*) source, 0x80);
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c4580 */
/* ADDRESS: GOLDTL 0x004c4ef0 */
/* ADDRESS: GOLDDETL 0x004b2900 */
/* ADDRESS: GOLDDE 0x004c4580 */
void cm_SendTraceEnd(int source)
{
	char buf[0x9c];

	buf[0] = CM_TRACE_END_TYPE;
	strncpy(buf + 0x10, (char*) source, 0x80);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c45c0 */
/* ADDRESS: GOLDTL 0x004c4f30 */
/* ADDRESS: GOLDDETL 0x004b2940 */
/* ADDRESS: GOLDDE 0x004c45c0 */
int cm_RequestAllocRaum(unsigned char id, int value, ALLOC_RAUM_BLK* block, unsigned short extra)
{
	ALLOC_RAUM_MSG msg;

	msg.type = 0xa;
	if (id == 0) {
		return -1;
	}
	msg.id = id;
	msg.value = value;
	msg.extra = extra;
	if (block != 0) {
		msg.blk = *block;
		msg.has_blk = 1;
	}
	else {
		memset(&msg.blk, 0, sizeof(msg.blk));
		msg.has_blk = 0;
	}
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) &msg);
}

/* ADDRESS: GOLD 0x004c4650 */
/* ADDRESS: GOLDTL 0x004c4fc0 */
/* ADDRESS: GOLDDETL 0x004b29d0 */
/* ADDRESS: GOLDDE 0x004c4650 */
int cm_RequestAllocSpieler(
	char type,
	int motherId,
	int fatherId,
	short parentId,
	int locationId,
	char statA,
	char statB,
	char flags
)
{
	char buf[0x9c];
	CM_ALLOC_SPIELER_CMD* packet;

	packet = (CM_ALLOC_SPIELER_CMD*) buf;
	packet->command_id = cmdt_ALLOC_SPIELER;
	packet->player_type = (unsigned char) type;
	packet->mother_id = motherId;
	packet->father_id = fatherId;
	packet->parent_id = (unsigned short) parentId;
	packet->location_id = locationId;
	packet->stat_a = (unsigned char) statA;
	packet->stat_b = (unsigned char) statB;
	packet->flags = (unsigned char) flags;
	return cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c46d0 */
/* ADDRESS: GOLDTL 0x004c5040 */
/* ADDRESS: GOLDDETL 0x004b2a50 */
/* ADDRESS: GOLDDE 0x004c46d0 */
int cm_SendAllocClientSpieler(
	int motherId,
	int fatherId,
	short look,
	char face,
	int seed,
	char hair,
	char body,
	char* name,
	char* familyName
)
{
	char buf[0x9c];
	CM_ALLOC_CLIENT_SPIELER_CMD* buf_record = (CM_ALLOC_CLIENT_SPIELER_CMD*) buf;

	buf_record->command_id = cmdt_ALLOC_CLIENT_SPIELER;
	buf_record->mother_id = motherId;
	buf_record->father_id = fatherId;
	buf_record->look.s16 = look;
	buf_record->face = face;
	buf_record->random_seed = seed;
	buf_record->hair = hair;
	buf_record->body.c = body;
	strncpy(buf_record->name, name, sizeof(buf_record->name));
	strncpy(buf_record->family_name, familyName, sizeof(buf_record->family_name));
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c4770 */
/* ADDRESS: GOLDTL 0x004c50e0 */
/* ADDRESS: GOLDDETL 0x004b2af0 */
/* ADDRESS: GOLDDE 0x004c4770 */
void cm_SendChangePlayerIdentity(int player_id, int identity_id)
{
	char buf[0x9c];
	CM_CHANGE_PLAYER_IDENTITY_CMD* packet = (CM_CHANGE_PLAYER_IDENTITY_CMD*) buf;

	packet->command_id = cmdt_CHANGE_PLAYER_IDENTITY;
	packet->player_id = player_id;
	packet->identity_id = identity_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c47b0 */
/* ADDRESS: GOLDTL 0x004c5120 */
/* ADDRESS: GOLDDETL 0x004b2b30 */
/* ADDRESS: GOLDDE 0x004c47b0 */
void cm_RequestFreeEntity(unsigned short entityId)
{
	char buf[0x9c];

	buf[0] = cmdt_FREE;
	*(unsigned short*) (buf + 0x10) = entityId;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c47e0 */
/* ADDRESS: GOLDTL 0x004c5150 */
/* ADDRESS: GOLDDETL 0x004b2b60 */
/* ADDRESS: GOLDDE 0x004c47e0 */
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount)
{
	char buf[0x9c];
	CM_MOVE_CREDITS_CMD* packet = (CM_MOVE_CREDITS_CMD*) buf;

	packet->command_id = cmdt_MOVE_CREDITS;
	packet->destination_entity_id = destination_entity_id;
	packet->source_entity_id.s32 = source_entity_id;
	packet->slot_kind.c = slot_kind;
	packet->amount = amount;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c4830 */
/* ADDRESS: GOLDTL 0x004c51a0 */
/* ADDRESS: GOLDDETL 0x004b2bb0 */
/* ADDRESS: GOLDDE 0x004c4830 */
void cm_RequestTransferCurrencyNoKill(int destination_entity_id, int source_entity_id, char slot_kind, int amount)
{
	char buf[0x9c];
	CM_MOVE_CREDITS_CMD* packet = (CM_MOVE_CREDITS_CMD*) buf;

	packet->command_id = cmdt_TRANSFER_CURRENCY_NO_KILL;
	packet->destination_entity_id = destination_entity_id;
	packet->source_entity_id.s32 = source_entity_id;
	packet->slot_kind.c = slot_kind;
	packet->amount = amount;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c4880 */
/* ADDRESS: GOLDTL 0x004c51f0 */
/* ADDRESS: GOLDDETL 0x004b2c00 */
/* ADDRESS: GOLDDE 0x004c4880 */
int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags)
{
	char buf[0x9c];

	buf[0] = cmdt_SELL_OBJEKT;
	*(int*) (buf + 0x10) = targetId;
	*(int*) (buf + 0x14) = buildingId;
	*(short*) (buf + 0x18) = itemId;
	buf[0x1e] = marketId;
	*(int*) (buf + 0x1f) = amount;
	*(int*) (buf + 0x23) = flags;
	return cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c48e0 */
/* ADDRESS: GOLDTL 0x004c5250 */
/* ADDRESS: GOLDDETL 0x004b2c60 */
/* ADDRESS: GOLDDE 0x004c48e0 */
int cm_SendProdObjekt(int building_id, unsigned short item_id, int amount)
{
	char buf[0x9c];
	CM_PRODUCTION_ORDER_CMD* buf_record = (CM_PRODUCTION_ORDER_CMD*) buf;

	buf[0] = cmdt_PROD_OBJEKT;
	buf_record->building_id = building_id;
	buf_record->item_id = item_id;
	buf_record->amount = amount;
	return cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c4920 */
/* ADDRESS: GOLDTL 0x004c5290 */
/* ADDRESS: GOLDDETL 0x004b2ca0 */
/* ADDRESS: GOLDDE 0x004c4920 */
void cm_RequestMoveObjekt(int destination_owner_id, int source_owner_id, int object_id)
{
	char buf[0x9c];
	CLIENT_QUEUED_PACKET* pkt;
	CM_MOVE_OBJECT_CMD* payload;

	pkt = (CLIENT_QUEUED_PACKET*) buf;
	payload = (CM_MOVE_OBJECT_CMD*) buf;
	pkt->type = cmdt_MOVE_OBJEKT;
	payload->destination_owner_id = destination_owner_id;
	payload->source_owner_id = source_owner_id;
	payload->object_id = object_id;
	cm_EnqueueClientPacket(pkt);
}

/* ADDRESS: GOLD 0x004c4960 */
/* ADDRESS: GOLDTL 0x004c52d0 */
/* ADDRESS: GOLDDETL 0x004b2ce0 */
/* ADDRESS: GOLDDE 0x004c4960 */
void cm_RequestClearLagerslot(int entity_id, int item_id)
{
	char buf[0x9c];

	buf[0] = cmdt_CLEAR_LAGERSLOT;
	*(int*) (buf + 0x10) = entity_id;
	*(unsigned short*) (buf + 0x14) = item_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLDTL 0x004c5310 */
void cm_SendAllocObjekt(int entityId, unsigned short categoryId, char* data)
{
	char buf[0x9c];
	CLIENT_QUEUED_PACKET* pkt;

	pkt = (CLIENT_QUEUED_PACKET*) buf;
	pkt->type = cmdt_ALLOC_OBJEKT;
	*(int*) pkt->data = entityId;
	*(unsigned short*) (pkt->data + 4) = categoryId;
	memcpy(pkt->data + 6, data, 0x1f);
	cm_EnqueueClientPacket(pkt);
}

#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
/* ADDRESS: GOLD 0x004c49a0 */
/* ADDRESS: GOLDTL 0x004c5360 */
/* ADDRESS: GOLDDETL 0x004b2d20 */
/* ADDRESS: GOLDDE 0x004c49a0 */
void cm_RequestChangeAttribute(void)
{
	char buf[0x9c];

	buf[0] = cmdt_CHANGE_ATTRIBUTE;
	memcpy(buf + 0x10, &cm_AttributePacketData, sizeof(cm_AttributePacketData));
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c49e0 */
/* ADDRESS: GOLDTL 0x004c53a0 */
/* ADDRESS: GOLDDETL 0x004b2d60 */
/* ADDRESS: GOLDDE 0x004c49e0 */
void cm_SendSetAttribute(void)
{
	char buf[0x9c];

	buf[0] = cmdt_SET_ATTRIBUTE;
	memcpy(buf + 0x10, &cm_AttributePacketData, sizeof(cm_AttributePacketData));
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c4a20 */
/* ADDRESS: GOLDTL 0x004c53e0 */
/* ADDRESS: GOLDDETL 0x004b2da0 */
/* ADDRESS: GOLDDE 0x004c4a20 */
void cm_SendChangeDesire(void)
{
	char buf[0x9c];

	buf[0] = cmdt_CHANGE_DESIRE;
	memcpy(buf + 0x10, &cm_SecondaryPacketDelta, sizeof(cm_SecondaryPacketDelta));
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004c4a60 */
/* ADDRESS: GOLDTL 0x004c5420 */
/* ADDRESS: GOLDDETL 0x004b2de0 */
/* ADDRESS: GOLDDE 0x004c4a60 */
void cm_RequestChangeBits(int entityId, int offset, int size, int setMask, int clearMask)
{
	char buf[0x9c];

	buf[0] = cmdt_CHANGE_BITS;
	*(int*) (buf + 0x10) = entityId;
	*(int*) (buf + 0x14) = offset;
	*(int*) (buf + 0x18) = size;
	*(int*) (buf + 0x1c) = setMask;
	*(int*) (buf + 0x20) = clearMask;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
/* ADDRESS: GOLDTL 0x004c5480 */
/* ADDRESS: GOLD 0x004c4ac0 */
/* ADDRESS: GOLDDETL 0x004b2e40 */
/* ADDRESS: GOLDDE 0x004c4ac0 */
void cm_RequestChangeFloat(int entity_id, int offset, int delta)
{
	char buf[0x9c];

	buf[0] = cmdt_CHANGE_FLOAT;
	*(int*) (buf + 0x10) = entity_id;
	*(int*) (buf + 0x14) = offset;
	*(int*) (buf + 0x18) = delta;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c4b00 */
/* ADDRESS: GOLDTL 0x004c54c0 */
/* ADDRESS: GOLDDETL 0x004b2e80 */
/* ADDRESS: GOLDDE 0x004c4b00 */
void cm_RequestCopyEntityData(int targetId, int sourceId, int value, int mode)
{
	char buf[0x9c];

	buf[0] = cmdt_COPY_ENTITY_DATA;
	*(int*) (buf + 0x10) = targetId;
	*(int*) (buf + 0x14) = sourceId;
	*(int*) (buf + 0x18) = value;
	*(int*) (buf + 0x1c) = mode;
	*(int*) (buf + 0x20) = (*(int*) &ai_DifficultyRate);
	*(int*) (buf + 0x24) = ai_DifficultyFactor;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c4b70 */
/* ADDRESS: GOLDTL 0x004c5530 */
/* ADDRESS: GOLDDETL 0x004b2ef0 */
/* ADDRESS: GOLDDE 0x004c4b70 */
void cm_SendCopyEntityData(char* packet)
{
	char buf[0x9c];
	int i;
	int* cursor;

	buf[0] = cmdt_SET_HE;
	cursor = (int*) (packet + 0x38);
	for (i = 8; i != 0; i--) {
		if (*cursor == 0) {
			*cursor = -1;
		}
		cursor++;
	}
	cm_StageRawPacketPayload(0xf8, packet);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c4bc0 */
/* ADDRESS: GOLDTL 0x004c5580 */
/* ADDRESS: GOLDDETL 0x004b2f40 */
/* ADDRESS: GOLDDE 0x004c4bc0 */
int cm_SendRawEntityPacket(char* rec, int size, char* src)
{
	char tmp[0x9c];
	char* p;

	tmp[0] = 0x1c;
	if (gm_LookupEntityRecordById(*(int*) (rec + 8)) == 0) {
		return -1;
	}
	p = m_alloc(size + 0xf8, RAW_PACKET_ALLOC_TAG);
	memcpy(p, rec, 0xf8);
	memcpy(p + 0xf8, src, size);
	cm_StageRawPacketPayload(size + 0xf8, p);
	m_FreeTracked(p);
	return cm_EnqueueClientPacket((struct pkt99*) tmp);
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004c4c60 */
/* ADDRESS: GOLDTL 0x004c5620 */
/* ADDRESS: GOLDDETL 0x004b2fe0 */
/* ADDRESS: GOLDDE 0x004c4c60 */
int cm_SendSetHE(char mode, unsigned char* action_record)
{
	char packet[0x9c];

	packet[0] = 0x1d;
	*(int*) (packet + 0x10) = *(int*) (action_record + 4);
	*(stamp14*) (packet + 0x14) = *(stamp14*) (action_record + 0x44);
	*(stamp14*) (packet + 0x22) = *(stamp14*) (action_record + 0x52);
	*(stamp14*) (packet + 0x30) = *(stamp14*) (action_record + 0x60);
	packet[0x3e] = mode;
	strcpy(packet + 0x3f, he_ActionNames[*action_record]);
	cm_StageRawPacketPayload(0xa0, action_record + 0xac);
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) packet);
}

#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
/* ADDRESS: GOLD 0x004c4d40 */
/* ADDRESS: GOLDTL 0x004c5700 */
/* ADDRESS: GOLDDETL 0x004b30c0 */
/* ADDRESS: GOLDDE 0x004c4d40 */
int cm_RequestUpdateGameTime(pos14_7f4c00* stamp)
{
	char buf[0x9c];

	if (gm_CompareGameTime(stamp, CM_GAME_CLOCK) == 0) {
		return -1;
	}
	buf[0] = 0x1e;
	*(int*) (buf + 0x10) = stamp->a;
	*(int*) (buf + 0x14) = stamp->b;
	*(int*) (buf + 0x18) = stamp->c;
	*(short*) (buf + 0x1c) = stamp->d;
	return cm_EnqueueClientPacket((struct pkt99*) buf);
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004c5770 */
void cm_RequestExitToFrameLoop(void)
{
	char buf[0x9c];

	buf[0] = 0x1f;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
/* ADDRESS: GOLD 0x004c4db0 */
/* ADDRESS: GOLDTL 0x004c5790 */
/* ADDRESS: GOLDDETL 0x004b3130 */
/* ADDRESS: GOLDDE 0x004c4db0 */
void cm_RequestSysMessage(char kind, char* data)
{
	char buf[0x9c];

	buf[0] = cmdt_SYS_MESSAGE;
	buf[0x10] = kind;
	if (data != 0) {
		memcpy(buf + 0x11, data, 0x7c);
	}
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004c4e00 */
/* ADDRESS: GOLDTL 0x004c57e0 */
/* ADDRESS: GOLDDETL 0x004b3180 */
/* ADDRESS: GOLDDE 0x004c4e00 */
void cm_RequestKillSpieler(int entityId, int flag)
{
	char buf[0x9c];

	buf[0] = cmdt_KILL_SPIELER;
	*(int*) (buf + 0x10) = entityId;
	*(int*) (buf + 0x14) = flag;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
/* ADDRESS: GOLD 0x004c4e40 */
/* ADDRESS: GOLDTL 0x004c5820 */
/* ADDRESS: GOLDDETL 0x004b31c0 */
/* ADDRESS: GOLDDE 0x004c4e40 */
int cm_SendAddStraftat(void* crimeRecord)
{
	char buf[0x9c];

	buf[0] = cmdt_ADD_STRAFTAT;
	memcpy(buf + 0x10, crimeRecord, 0x2d);
	*(int*) (buf + 0x10) = cm_LastCrimeId;
	*(int*) (buf + 0x35) = 1;
	*(int*) (buf + 0x39) = rand();
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

#endif

#if defined(REBREW_SERVERDE)
#undef cm_LastCrimeId

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004c4e90 */
/* ADDRESS: GOLDTL 0x004c5870 */
/* ADDRESS: GOLDDETL 0x004b3210 */
/* ADDRESS: GOLDDE 0x004c4e90 */
int cm_SendRemoveStraftat(int crime_id, int entity_id)
{
	char buf[0x9c];

	buf[0] = 0x23;
	*(int*) (buf + 0x10) = crime_id;
	*(int*) (buf + 0x14) = entity_id;
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c4ed0 */
/* ADDRESS: GOLDTL 0x004c58b0 */
/* ADDRESS: GOLDDETL 0x004b3250 */
/* ADDRESS: GOLDDE 0x004c4ed0 */
void cm_RequestLinkEvidence(int evidenceKey, int ownerId)
{
	char buf[0x9c];
	CM_LINK_EVIDENCE_CMD* packet;

	packet = (CM_LINK_EVIDENCE_CMD*) buf;
	packet->command_id = 0x24;
	packet->owner_id = ownerId;
	packet->key = evidenceKey;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c4f10 */
/* ADDRESS: GOLDTL 0x004c58f0 */
/* ADDRESS: GOLDDETL 0x004b3290 */
/* ADDRESS: GOLDDE 0x004c4f10 */
void cm_RequestClearEvidenceLink(int key, int owner, int unused)
{
	CM_CLEAR_EVIDENCE_LINK_CMD buf;

	buf.owner_id = owner;
	buf.pad_0[0] = 0x25;
	buf.key = key;
	*(int*) buf.pad_18 = unused;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) &buf);
}

/* ADDRESS: GOLD 0x004c4f50 */
/* ADDRESS: GOLDTL 0x004c5930 */
/* ADDRESS: GOLDDETL 0x004b32d0 */
/* ADDRESS: GOLDDE 0x004c4f50 */
int cm_RequestSendCutInfo(int playerId, int cutsceneId)
{
	char buf[0x19c];

	buf[0] = 0x26;
	*(int*) (buf + 0x10) = playerId;
	*(int*) (buf + 0x14) = cutsceneId;
	sprintf(buf + 0x9c, "cm_RequestSendCutInfo(): PlayerId:%i Time:%i", playerId, gm_GameTicks);
	return cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLDTL 0x004c5980 */
/* ADDRESS: GOLDDETL 0x004b3320 */
/* ADDRESS: GOLD 0x004c4fa0 */
/* ADDRESS: GOLDDE 0x004c4fa0 */
int cm_EnqueueStagedPacket(void* data)
{
	char buf[0x9c];

	buf[0] = cmdt_ALLOC_CUTSCENE;
	cm_StageRawPacketPayload(0x114, data);
	return cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLDTL 0x004c59b0 */
void cm_RequestCreateCutscene(void* source)
{
	char buf[0x9c];

	buf[0] = 0x28;
	cm_StageRawPacketPayload(0x114, source);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLDTL 0x004c59e0 */
int cm_RequestAddCutsceneParticipant(int cutscene_id, int participant_id)
{
	char buf[0x9c];

	buf[0] = 0x29;
	*(int*) (buf + 0x10) = cutscene_id;
	*(int*) (buf + 0x14) = participant_id;
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c4fd0 */
/* ADDRESS: GOLDTL 0x004c5a20 */
/* ADDRESS: GOLDDETL 0x004b3350 */
/* ADDRESS: GOLDDE 0x004c4fd0 */
void cm_RequestRemoveCutsceneParticipant(int cutsceneId, int participantId)
{
	char buf[0x9c];
	CM_CUTSCENE_PARTICIPANT_CMD* buf_record = (CM_CUTSCENE_PARTICIPANT_CMD*) buf;

	buf[0] = 0x2a;
	buf_record->cutscene_id = cutsceneId;
	buf_record->participant_id = participantId;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5010 */
/* ADDRESS: GOLDTL 0x004c5a60 */
/* ADDRESS: GOLDDETL 0x004b3390 */
/* ADDRESS: GOLDDE 0x004c5010 */
void cm_SendRemoveLinkedObject(int entityId, int slotKind, int nodeId)
{
	char buf[0x9c];

	buf[0] = cmdt_REMOVE_LINKED_OBJECT;
	*(int*) (buf + 0x10) = entityId;
	*(int*) (buf + 0x14) = slotKind;
	*(int*) (buf + 0x18) = nodeId;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5050 */
/* ADDRESS: GOLDTL 0x004c5aa0 */
/* ADDRESS: GOLDDETL 0x004b33d0 */
/* ADDRESS: GOLDDE 0x004c5050 */
int cm_SendChainRecordLookup(
	int entity_id,
	char grid_x,
	char grid_y,
	int plant_type_id,
	char lookup_mode,
	int action_serial
)
{
	char packet[0x9c];

	packet[0] = 0x2c;
	*(int*) (packet + 0x14) = entity_id;
	packet[0x18] = grid_x;
	packet[0x19] = grid_y;
	*(short*) (packet + 0x1a) = plant_type_id;
	packet[0x1c] = lookup_mode;
	*(int*) (packet + 0x1d) = action_serial;
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) packet);
}

/* ADDRESS: GOLD 0x004c50b0 */
/* ADDRESS: GOLDTL 0x004c5b00 */
/* ADDRESS: GOLDDETL 0x004b3430 */
/* ADDRESS: GOLDDE 0x004c50b0 */
int cm_RequestAllocThemaPredigt(int ownerId, int topic, THEMA_PREDIGT_EXTRA extra)
{
	char buf[0x9c];

	*(int*) (buf + 0x18) = topic;
	*(short*) (buf + 0x1c) = extra.s;
	buf[0] = cmdt_ALLOC_THEMA_PREDIGT;
	buf[0x1e] = extra.c;
	*(int*) (buf + 0x14) = ownerId;
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5100 */
/* ADDRESS: GOLDTL 0x004c5b50 */
/* ADDRESS: GOLDDETL 0x004b3480 */
/* ADDRESS: GOLDDE 0x004c5100 */
void cm_RequestWalkOnPath(int entity_id, int cell_x, int cell_y, int target_id)
{
	char packet[0x9c];

	packet[0] = cmdt_EX_WALK_TO_DUMMY_ACTION;
	*(int*) (packet + 0x10) = entity_id;
	*(int*) (packet + 0x14) = cell_x;
	*(int*) (packet + 0x18) = cell_y;
	*(int*) (packet + 0x1c) = target_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) packet);
}

/* ADDRESS: GOLD 0x004c5150 */
/* ADDRESS: GOLDTL 0x004c5ba0 */
/* ADDRESS: GOLDDETL 0x004b34d0 */
/* ADDRESS: GOLDDE 0x004c5150 */
void cm_RequestChrWalkToDummy(int charId, int gebId, int objId, char* text)
{
	char buf[0x9c];
	CLIENT_QUEUED_PACKET* pkt;

	pkt = (CLIENT_QUEUED_PACKET*) buf;
	pkt->type = 0x2f;
	*(int*) pkt->data = charId;
	*(int*) (pkt->data + 4) = gebId;
	*(int*) (pkt->data + 8) = objId;
	strcpy((char*) pkt->data + 0xc, text);
	cm_EnqueueClientPacket(pkt);
}

/* ADDRESS: GOLD 0x004c51b0 */
/* ADDRESS: GOLDTL 0x004c5c00 */
/* ADDRESS: GOLDDETL 0x004b3530 */
/* ADDRESS: GOLDDE 0x004c51b0 */
void cm_RequestChrMoveToUniverse(
	int character_id,
	int first_destination_value,
	int second_destination_value,
	char* dummy_name
)
{
	char buf[0x9c];

	buf[0] = 0x30;
	*(int*) (buf + 0x10) = character_id;
	*(int*) (buf + 0x14) = first_destination_value;
	*(int*) (buf + 0x18) = second_destination_value;
	if (strlen(dummy_name) < 0x20) {
		strcpy(buf + 0x1c, dummy_name);
	}
	else {
		ReportMessage("cm_RequestChrMoveToUniverse(): dummyname is too long...");
	}
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c5230 */
/* ADDRESS: GOLDTL 0x004c5c80 */
/* ADDRESS: GOLDDETL 0x004b35b0 */
/* ADDRESS: GOLDDE 0x004c5230 */
void cm_SendCancelCharacterActions(int characterId)
{
	char buf[0x9c];

	buf[0] = 0x31;
	*(int*) (buf + 0x10) = characterId;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLDTL 0x004c5cb0 */
void cm_SendSetCharacterPosition(
	int entityId,
	CM_CHARACTER_POSITION_VEC3* firstPosition,
	CM_CHARACTER_POSITION_VEC3* secondPosition
)
{
	char buf[0x9c];

	buf[0] = 0x32;
	*(int*) (buf + 0x10) = entityId;
	if (firstPosition != 0) {
		*(CM_CHARACTER_POSITION_VEC3*) (buf + 0x14) = *firstPosition;
	}
	if (secondPosition != 0) {
		*(CM_CHARACTER_POSITION_VEC3*) (buf + 0x24) = *secondPosition;
	}
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5260 */
/* ADDRESS: GOLDTL 0x004c5d20 */
/* ADDRESS: GOLDDETL 0x004b35e0 */
/* ADDRESS: GOLDDE 0x004c5260 */
void cm_SendCreateAction0x38(int actor_id, int target_id)
{
	char buf[0x9c];

	buf[0] = 0x33;
	*(int*) (buf + 0x10) = actor_id;
	*(int*) (buf + 0x14) = target_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLDTL 0x004c5d60 */
/* ADDRESS: GOLD 0x004c52a0 */
/* ADDRESS: GOLDDETL 0x004b3620 */
/* ADDRESS: GOLDDE 0x004c52a0 */
void cm_RequestSpawnBuildingCharacter(int id, int type, int sub)
{
	char buf[0x9c];

	buf[0] = 0x34;
	*(int*) (buf + 0x10) = id;
	*(int*) (buf + 0x14) = type;
	*(int*) (buf + 0x18) = sub;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* SIZE 0x99 */
/* ADDRESS: GOLD 0x004c52e0 */
/* ADDRESS: GOLDTL 0x004c5da0 */
/* ADDRESS: GOLDDETL 0x004b3660 */
/* ADDRESS: GOLDDE 0x004c52e0 */
int ch_StartMovement(int who, int key, int target, char* name, int mode, char* text)
{
	CH_START_MOVEMENT_PACKET pkt;
	char* e;
	char* s;
	char* q;
	char c;

	pkt.type = 0x35;
	pkt.who = who;
	pkt.key = key;
	pkt.target = target;
	pkt.mode = mode;
	if (text != 0) {
		strncpy(pkt.text, text, 0x1f);
	}
	else {
		pkt.text[0] = 0;
	}
	if (name != 0) {
		s = name;
		do {
			c = *s;
			pkt.name[s - name] = c;
			s++;
		} while (c != 0);
	}
	else {
		pkt.name[0] = 0;
	}
	e = (char*) gm_LookupEntityRecordById(who);
	if (e != 0 && e[8] == 0) {
		return -1;
	}
	if (mode == 0 && target == -1) {
		s = (char*) gm_SearchTable67(key);
		if (s != 0) {
			if (gm_CheckEntityType(s) != 0) {
				q = (char*) gm_QueryEntities(*(int*) (s + 0x5d), 1, 0, 0xfd);
				if (q != 0) {
					pkt.target = *(int*) (q + 2);
					goto send;
				}
			}
			else {
				q = gm_SetupEntityQuery(s);
				if (q != 0) {
					pkt.target = *(int*) (q + 2);
					goto send;
				}
			}
		}
		pkt.mode = 1;
		pkt.target = -1;
	}
send:
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) &pkt);
}

/* ADDRESS: GOLD 0x004c5410 */
/* ADDRESS: GOLDTL 0x004c5ed0 */
/* ADDRESS: GOLDDETL 0x004b3790 */
/* ADDRESS: GOLDDE 0x004c5410 */
void cm_RequestPlayAnimation(int entity_id, int anim_name, char count)
{
	char buf[0x9c];

	*(int*) (buf + 0x10) = entity_id;
	buf[0] = 0x37;
	buf[0x44] = count;
	strncpy(buf + 0x14, (char*) anim_name, 0x2f);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5460 */
/* ADDRESS: GOLDTL 0x004c5f20 */
/* ADDRESS: GOLDDETL 0x004b37e0 */
/* ADDRESS: GOLDDE 0x004c5460 */
void cm_RequestUseGate(int actorId, int buildingId, int value)
{
	char buf[0x9c];

	buf[0] = 0x36;
	*(int*) (buf + 0x10) = actorId;
	*(int*) (buf + 0x14) = buildingId;
	*(int*) (buf + 0x18) = value;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c54a0 */
/* ADDRESS: GOLDTL 0x004c5f60 */
/* ADDRESS: GOLDDETL 0x004b3820 */
/* ADDRESS: GOLDDE 0x004c54a0 */
void cm_SendSetGebBesitzer(int building_id, int new_owner_id, int previous_owner_id)
{
	char buf[0x9c];
	CM_SET_GEB_BESITZER_CMD* packet = (CM_SET_GEB_BESITZER_CMD*) buf;

	packet->command_id = cmdt_SET_GEB_BESITZER;
	packet->building_id = building_id;
	packet->new_owner_id = new_owner_id;
	packet->previous_owner_id = previous_owner_id;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c54e0 */
/* ADDRESS: GOLDTL 0x004c5fa0 */
/* ADDRESS: GOLDDETL 0x004b3860 */
/* ADDRESS: GOLDDE 0x004c54e0 */
void cm_SendSetGebUpgrade(int building_id)
{
	char buf[0x9c];

	buf[0] = cmdt_SET_GEB_UPGRADE;
	*(int*) (buf + 0x10) = building_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5510 */
/* ADDRESS: GOLDTL 0x004c5fd0 */
/* ADDRESS: GOLDDETL 0x004b3890 */
/* ADDRESS: GOLDDE 0x004c5510 */
void cm_RequestDestroyBuilding(int value)
{
	char buf[0x9c];

	buf[0] = cmdt_DESTROY_BUILDING;
	*(int*) (buf + 0x10) = value;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5540 */
/* ADDRESS: GOLDTL 0x004c6000 */
/* ADDRESS: GOLDDETL 0x004b38c0 */
/* ADDRESS: GOLDDE 0x004c5540 */
void cm_RequestSetWohnsitz(int entity_id, int building_id)
{
	char buf[0x9c];
	CM_ASSIGN_RESIDENCE_CMD* buf_record = (CM_ASSIGN_RESIDENCE_CMD*) buf;

	buf_record->command_id = cmdt_SET_WOHNSITZ;
	buf_record->entity_id = entity_id;
	buf_record->building_id = building_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5580 */
/* ADDRESS: GOLDTL 0x004c6040 */
/* ADDRESS: GOLDDETL 0x004b3900 */
/* ADDRESS: GOLDDE 0x004c5580 */
void cm_RequestUpdateStraftatState(int actor_id, int target_id, int action_id, int mode)
{
	CM_EX_UPDATE_STRAFTAT_STATE_CMD packet;

	packet.pad_0[0] = 0x3c;
	packet.actor_id = actor_id;
	packet.target_id = target_id;
	packet.action_id = action_id;
	packet.mode = mode;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) &packet);
}

/* ADDRESS: GOLDTL 0x004c6090 */
/* ADDRESS: GOLDDETL 0x004b3950 */
/* ADDRESS: GOLDDE 0x004c55d0 */
int cm_RequestAssignWorker(int player, char assignment_flag, int role_id, int worker_kind)
{
	char buf[0x9c];
	CM_EMPLOY_WORKER_CMD* buf_record = (CM_EMPLOY_WORKER_CMD*) buf;
	char* available_residence;
	int worker_record;

	buf_record->command_id = cmdt_EMPLOY_WORKER;
	if (player == 0) {
		return -1;
	}
	worker_record = gm_FindAndReserveEntity(player, role_id, worker_kind);
	buf_record->player_id = *(int*) (player + 1);
	if (worker_record != 0) {
		buf_record->worker_id = *(int*) (worker_record + 4);
		if (*(int*) (worker_record + 0x170) == 0) {
			available_residence = gm_FindAvailableResidence(*(unsigned short*) worker_record, player);
		}
		else {
			goto skip;
		}
	}
	else {
		buf_record->worker_id = -1;
		available_residence = gm_FindAvailableResidence(0xffff, player);
	}
	if (available_residence != 0) {
		buf_record->residence_id = *(int*) (available_residence + 1);
	}
	else {
	skip:
		buf_record->residence_id = -1;
	}
	buf_record->assignment_flag.c = assignment_flag;
	buf_record->role_id = role_id;
	buf_record->worker_kind = worker_kind;
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5690 */
/* ADDRESS: GOLDTL 0x004c6150 */
/* ADDRESS: GOLDDETL 0x004b3a10 */
/* ADDRESS: GOLDDE 0x004c5690 */
void cm_SendSwapEntityModel(int entityId, char* modelName)
{
	char buf[0x9c];

	*(int*) (buf + 0x10) = entityId;
	buf[0] = 0x3e;
	strcpy(buf + 0x14, modelName);
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c56d0 */
/* ADDRESS: GOLDTL 0x004c6190 */
/* ADDRESS: GOLDDETL 0x004b3a50 */
/* ADDRESS: GOLDDE 0x004c56d0 */
void cm_SendUpdateSlot80(char* data, char slot_kind)
{
	char buf[0x9c];

	buf[0] = cmdt_EX_SET_MARKT_SLOT;
	buf[0x10] = slot_kind;
	memcpy(buf + 0x11, data, 0x80);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
/* ADDRESS: GOLD 0x004c5710 */
/* ADDRESS: GOLDTL 0x004c61d0 */
/* ADDRESS: GOLDDETL 0x004b3a90 */
/* ADDRESS: GOLDDE 0x004c5710 */
int cm_SendMarktSlotDelta(CM_MARKET_SLOT* source_slot, unsigned char town_index)
{
	CM_MARKET_SLOT slot_delta;
	CM_MARKET_SLOT_DELTA_PACKET packet;
	CM_MARKET_SLOT* current_slot;

	current_slot = (CM_MARKET_SLOT*) gm_FindSlotById(town_index, source_slot->slot_id);
	slot_delta = *source_slot;
	packet.command_type = 0x40;
	slot_delta.unknown_10 -= current_slot->unknown_10;
	slot_delta.unknown_14 -= current_slot->unknown_14;
	slot_delta.unknown_18 -= current_slot->unknown_18;
	slot_delta.basis_stock -= current_slot->basis_stock;
	slot_delta.price_factor -= current_slot->price_factor;
	slot_delta.unknown_2c -= current_slot->unknown_2c;
	slot_delta.market_price -= current_slot->market_price;
	packet.town_index = town_index;
	packet.slot_id = source_slot->slot_id;
	packet.unknown_10_delta = slot_delta.unknown_10;
	packet.unknown_14_delta = slot_delta.unknown_14;
	packet.unknown_18_delta = slot_delta.unknown_18;
	packet.basis_stock_delta = slot_delta.basis_stock;
	packet.price_factor_delta = slot_delta.price_factor;
	packet.unknown_2c_delta = slot_delta.unknown_2c;
	packet.market_price_delta = slot_delta.market_price;
	return cm_EnqueueClientPacket((struct pkt99*) &packet);
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004c5800 */
/* ADDRESS: GOLDTL 0x004c62c0 */
/* ADDRESS: GOLDDETL 0x004b3b80 */
/* ADDRESS: GOLDDE 0x004c5800 */
void cm_RequestUpdateEconomyStats(void* src)
{
	char buf[0x9c];
	CLIENT_QUEUED_PACKET* pkt;

	pkt = (CLIENT_QUEUED_PACKET*) buf;
	pkt->type = cmdt_UPDATE_ECONOMY_STATS;
	memcpy(pkt->data, src, 0x3a);
	cm_EnqueueClientPacket(pkt);
}

/* ADDRESS: GOLD 0x004c5840 */
/* ADDRESS: GOLDTL 0x004c6300 */
/* ADDRESS: GOLDDETL 0x004b3bc0 */
/* ADDRESS: GOLDDE 0x004c5840 */
void cm_RequestUpdateBuildingSmoke(int building_id)
{
	char buf[0x9c];

	buf[0] = 0x42;
	*(int*) (buf + 0x10) = building_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5870 */
/* ADDRESS: GOLDTL 0x004c6330 */
/* ADDRESS: GOLDDETL 0x004b3bf0 */
/* ADDRESS: GOLDDE 0x004c5870 */
void cm_RequestUpdateResidenceDecor(int entityId)
{
	char buf[0x9c];

	buf[0] = 0x43;
	*(int*) (buf + 0x10) = entityId;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c58a0 */
/* ADDRESS: GOLDTL 0x004c6360 */
/* ADDRESS: GOLDDETL 0x004b3c20 */
/* ADDRESS: GOLDDE 0x004c58a0 */
void cm_SendAssignOffice(CM_ASSIGN_OFFICE_BODY* body)
{
	char buf[0x9c];

	buf[0] = cmdt_ASSIGN_OFFICE;
	*(CM_ASSIGN_OFFICE_BODY*) (buf + 0x10) = *body;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLDTL 0x004c63a0 */
/* ADDRESS: GOLD 0x004c58e0 */
/* ADDRESS: GOLDDETL 0x004b3c60 */
/* ADDRESS: GOLDDE 0x004c58e0 */
int cm_SendExecuteOffice(char* data)
{
	char buf[0x9c];

	buf[0] = cmdt_EXECUTE_OFFICE;
	*(CM_EXECUTE_OFFICE_BODY*) (buf + 0x10) = *(CM_EXECUTE_OFFICE_BODY*) data;
	return cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c5930 */
/* ADDRESS: GOLDTL 0x004c63f0 */
/* ADDRESS: GOLDDETL 0x004b3cb0 */
/* ADDRESS: GOLDDE 0x004c5930 */
void cm_RequestSetLaw(CM_SET_LAW_BODY* body)
{
	char buf[0x9c];

	buf[0] = cmdt_SET_LAW;
	*(CM_SET_LAW_BODY*) (buf + 0x10) = *body;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5970 */
/* ADDRESS: GOLDTL 0x004c6430 */
/* ADDRESS: GOLDDETL 0x004b3cf0 */
/* ADDRESS: GOLDDE 0x004c5970 */
void cm_RequestChangePlayerHe(int entity_id, int kind, int unused)
{
	char buf[0x9c];

	buf[0] = 0x47;
	*(int*) (buf + 0x10) = entity_id;
	*(int*) (buf + 0x14) = kind;
	*(int*) (buf + 0x18) = unused;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c59b0 */
/* ADDRESS: GOLDTL 0x004c6470 */
/* ADDRESS: GOLDDETL 0x004b3d30 */
/* ADDRESS: GOLDDE 0x004c59b0 */
void cm_RequestSetEntityLevel(int entityId, char level)
{
	char buf[0x9c];
	CM_SET_ENTITY_LEVEL_CMD* packet;

	packet = (CM_SET_ENTITY_LEVEL_CMD*) buf;
	packet->command_id = cmdt_SET_ENTITY_LEVEL;
	packet->entity_id = entityId;
	packet->level = (unsigned char) level;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLDTL 0x004c64b0 */
/* ADDRESS: GOLD 0x004c59f0 */
/* ADDRESS: GOLDDETL 0x004b3d70 */
/* ADDRESS: GOLDDE 0x004c59f0 */
void cm_SendAllocCharacter(
	char entityType,
	int buildingId,
	int targetRecordId,
	char gender,
	char variant,
	char itemId,
	char* name
)
{
	char buf[0x9c];

	buf[0] = cmdt_ALLOC_CHARACTER;
	buf[0x14] = entityType;
	*(int*) (buf + 0x17) = buildingId;
	*(int*) (buf + 0x1b) = targetRecordId;
	buf[0x1f] = gender;
	buf[0x20] = variant;
	buf[0x21] = itemId;
	strcpy(buf + 0x26, name);
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c5a70 */
/* ADDRESS: GOLDTL 0x004c6530 */
/* ADDRESS: GOLDDETL 0x004b3df0 */
/* ADDRESS: GOLDDE 0x004c5a70 */
void cm_SendKillTransporter(int transporter_id)
{
	char buf[0x9c];

	buf[0] = cmdt_KILL_TRANSPORTER;
	*(int*) (buf + 0x10) = transporter_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5aa0 */
/* ADDRESS: GOLDTL 0x004c6560 */
/* ADDRESS: GOLDDETL 0x004b3e20 */
/* ADDRESS: GOLDDE 0x004c5aa0 */
void cm_RequestSendChat(char* src)
{
	char buf[0x9c];
	char* p;

	p = buf;
	*p = 0x4b;
	memcpy(p + 0x10, src, 0x80);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) p);
}

/* ADDRESS: GOLDDETL 0x004b3e60 */
/* ADDRESS: GOLD 0x004c5ae0 */
/* ADDRESS: GOLDTL 0x004c65a0 */
/* ADDRESS: GOLDDE 0x004c5ae0 */
int cm_RequestCreateGeb(int entity_id, int building_kind, float* position, FLOAT3_PACK* rotation)
{
	char packet[0x19c];

	packet[0] = cmdt_CREATE_GEB;
	if (building_kind == 0) {
		return -1;
	}
	*(int*) (packet + 0x10) = entity_id;
	packet[0x18] = building_kind;
	*(FLOAT4_PACK*) (packet + 0x19) = *(FLOAT4_PACK*) position;
	*(FLOAT3_PACK*) (packet + 0x29) = *rotation;
	sprintf(packet + 0x9c, "cm_RequestCreateGeb(): pos %f   %f   %f", position[0], position[1], position[2]);
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) packet);
}

/* ADDRESS: GOLD 0x004c5b90 */
/* ADDRESS: GOLDTL 0x004c6650 */
/* ADDRESS: GOLDDETL 0x004b3f10 */
/* ADDRESS: GOLDDE 0x004c5b90 */
void cm_RequestCancelEntityEvent(int entity_id)
{
	char buf[0x9c];

	buf[0] = 0x4d;
	*(int*) (buf + 0x10) = entity_id;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c5bc0 */
/* ADDRESS: GOLDTL 0x004c6680 */
/* ADDRESS: GOLDDETL 0x004b3f40 */
/* ADDRESS: GOLDDE 0x004c5bc0 */
int cm_RequestChTalkAction(char* actorName, int destX, int destY, char* targetName)
{
	char buf[0x9c];

	buf[0] = 0x4e;
	strcpy(buf + 0x10, actorName);
	*(int*) (buf + 0x28) = destX;
	*(int*) (buf + 0x2c) = destY;
	if (targetName != 0) {
		strcpy(buf + 0x30, targetName);
	}
	else {
		buf[0x30] = 0;
	}
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLDTL 0x004c6700 */
int cm_SendUpdateCharacterSubRecord(char* e)
{
	char tmp[2][2];
	char buf[0x9c];
	char* q;
	int pos;
	int end;
	int i;

	tmp[0][0] = 0;
	tmp[0][1] = 0;
	tmp[1][0] = 0;
	tmp[1][1] = 0;
	q = *(char**) (e + 0x128);
	pos = *(int*) (q + 0xf8);
	end = *(int*) (q + 0xf0);
	for (i = 0; pos + i < end && i < 2; i++) {
		tmp[i][0] = (*(char**) (q + 0xf4))[(pos + i) * 2];
		tmp[i][1] = (*(char**) (q + 0xf4))[(pos + i) * 2 + 1];
	}
	buf[0] = 0x4f;
	strcpy(buf + 0x10, *(char**) (e + 0x34));
	*(int*) (buf + 0x28) = pos;
	*(int*) (buf + 0x2c) = end;
	*(short*) (buf + 0x30) = *(short*) tmp[0];
	*(short*) (buf + 0x32) = *(short*) tmp[1];
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5c40 */
/* ADDRESS: GOLDTL 0x004c67c0 */
/* ADDRESS: GOLDDETL 0x004b3fc0 */
/* ADDRESS: GOLDDE 0x004c5c40 */
int cm_SendUpdateCutsceneEntitySlot(int slotId, void* payload)
{
	char buf[0x9c];

	buf[0] = 0x50;
	*(int*) (buf + 0x10) = slotId;
	*(int*) (buf + 0x40) = cut_ActiveCutscene != 0 ? *cut_ActiveCutscene : -1;
	memcpy(buf + 0x14, payload, 0x2c);
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5ca0 */
/* ADDRESS: GOLDTL 0x004c6820 */
/* ADDRESS: GOLDDETL 0x004b4020 */
/* ADDRESS: GOLDDE 0x004c5ca0 */
void cm_SendCutCommand51(int cutscene_id, void* payload)
{
	char buf[0x9c];

	buf[0] = 0x51;
	*(int*) (buf + 0x10) = cutscene_id;
	*(int*) (buf + 0x40) = cut_ActiveCutscene != 0 ? *cut_ActiveCutscene : -1;
	memcpy(buf + 0x14, payload, 0x2c);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5d00 */
/* ADDRESS: GOLDTL 0x004c6880 */
/* ADDRESS: GOLDDETL 0x004b4080 */
/* ADDRESS: GOLDDE 0x004c5d00 */
void cm_RequestReduceLifespan(int entityId, int amount, int flag)
{
	char buf[0x9c];

	buf[0] = 0x52;
	*(int*) (buf + 0x10) = entityId;
	*(int*) (buf + 0x14) = amount;
	*(int*) (buf + 0x18) = flag;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5d40 */
/* ADDRESS: GOLDTL 0x004c68c0 */
/* ADDRESS: GOLDDETL 0x004b40c0 */
/* ADDRESS: GOLDDE 0x004c5d40 */
void cm_RequestElectionOrTrade(CM_ELECTION_TRADE_BODY* body)
{
	char buf[0x9c];

	buf[0] = cmdt_ELECTION_OR_TRADE;
	*(CM_ELECTION_TRADE_BODY*) (buf + 0x10) = *body;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c5d80 */
/* ADDRESS: GOLDTL 0x004c6900 */
/* ADDRESS: GOLDDETL 0x004b4100 */
/* ADDRESS: GOLDDE 0x004c5d80 */
void cm_RequestJoinLeaveElection(CM_JOIN_LEAVE_ELECTION_BODY* data)
{
	char buf[0x9c];

	buf[0] = cmdt_JOIN_LEAVE_ELECTION;
	*(CM_JOIN_LEAVE_ELECTION_BODY*) (buf + 0x10) = *data;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5dc0 */
/* ADDRESS: GOLDTL 0x004c6940 */
/* ADDRESS: GOLDDETL 0x004b4140 */
/* ADDRESS: GOLDDE 0x004c5dc0 */
int cm_SendCutCommand55(void* entity, int kind, void* data)
{
	char buf[0x9c];
	CM_CUT_COMMAND55* buf_record;
	char* sceneObj;
	char* transform;
	ENTITY_SLOT* target;

	buf_record = (CM_CUT_COMMAND55*) buf;
	buf_record->cutscene_id = *cut_ActiveCutscene;
	buf_record->command_id = 0x55;
	buf_record->event_kind = kind;
	memcpy(buf + 0x35, data, 0x2c);
	if (entity != 0) {
		sceneObj = *(char**) ((char*) entity + 0x184);
		if (sceneObj != 0) {
			transform = *(char**) (sceneObj + 0x34);
			buf_record->position_x = *(int*) (transform + 0x4c);
			buf_record->position_y = *(int*) (transform + 0x50);
			buf_record->position_z = *(int*) (transform + 0x54);
			buf_record->rotation_x = *(int*) (transform + 0x84);
			buf_record->rotation_y = *(int*) (transform + 0x88);
			buf_record->rotation_z = *(int*) (transform + 0x8c);
			buf_record->f_31 = *(int*) ((char*) entity + 0x24);
			if (kind == 2) {
				target = gm_LookupEntityRecordIn32SlotTable(buf_record->target_entity_id);
				if (target != 0) {
					buf_record->f_5d = target->f_24;
				}
			}
		}
	}
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5e80 */
/* ADDRESS: GOLDTL 0x004c6a00 */
/* ADDRESS: GOLDDETL 0x004b4200 */
/* ADDRESS: GOLDDE 0x004c5e80 */
void cm_SendRandomEventState(SCHEDULER_STATE_CMD* body)
{
	char buf[0x9c];

	buf[0] = cmdt_COND_WRITE2;
	*(SCHEDULER_STATE_CMD*) (buf + 0x10) = *body;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLDDETL 0x004b4240 */
/* ADDRESS: GOLDDE 0x004c5ec0 */
void cm_SendEntityLookup(int entity_id)
{
	char buf[0x9c];

	buf[0] = 0x57;
	*(int*) (buf + 0x10) = entity_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5ef0 */
/* ADDRESS: GOLDTL 0x004c6a70 */
/* ADDRESS: GOLDDETL 0x004b4270 */
/* ADDRESS: GOLDDE 0x004c5ef0 */
void cm_RequestRemoveCutscene(int cutsceneId)
{
	char buf[0x9c];

	buf[0] = cmdt_REMOVE_CUTSCENE;
	*(int*) (buf + 0x10) = cutsceneId;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5f20 */
/* ADDRESS: GOLDTL 0x004c6aa0 */
/* ADDRESS: GOLDDETL 0x004b42a0 */
/* ADDRESS: GOLDDE 0x004c5f20 */
void cm_RequestCutsceneReady(CUTSCENE_READY_BODY* body)
{
	char buf[0x9c];

	buf[0] = cmdt_CUTSCENE_READY;
	*(CUTSCENE_READY_BODY*) (buf + 0x10) = *body;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5f60 */
/* ADDRESS: GOLDTL 0x004c6ae0 */
/* ADDRESS: GOLDDETL 0x004b42e0 */
/* ADDRESS: GOLDDE 0x004c5f60 */
void cm_RequestModifyHealth(int entityId, int delta)
{
	char buf[0x9c];
	CM_MODIFY_HEALTH_CMD* packet;

	packet = (CM_MODIFY_HEALTH_CMD*) buf;
	packet->command_id = cmdt_MODIFY_HEALTH;
	packet->entity_id = entityId;
	packet->health_delta = delta;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c5fa0 */
/* ADDRESS: GOLDTL 0x004c6b20 */
/* ADDRESS: GOLDDETL 0x004b4320 */
/* ADDRESS: GOLDDE 0x004c5fa0 */
void cm_SendBlockCharacter(int entityId, int delta, int vacateOffices)
{
	char buf[0x9c];

	buf[0] = cmdt_MODIFY_STAMINA;
	*(int*) (buf + 0x10) = entityId;
	*(int*) (buf + 0x14) = delta;
	*(int*) (buf + 0x18) = vacateOffices;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* SIZE 0xa */
/* ADDRESS: GOLD 0x004c5fe0 */
/* ADDRESS: GOLDTL 0x004c6b60 */
/* ADDRESS: GOLDDETL 0x004b4360 */
/* ADDRESS: GOLDDE 0x004c5fe0 */
void cm_SendSwapOfficeOccupants(OFFICE_SWAP_BODY* body)
{
	char buf[0x9c];
	CLIENT_QUEUED_PACKET* pkt;

	pkt = (CLIENT_QUEUED_PACKET*) buf;
	pkt->type = cmdt_SIM_COMMAND;
	*(OFFICE_SWAP_BODY*) pkt->data = *body;
	cm_EnqueueClientPacket(pkt);
}

/* ADDRESS: GOLDTL 0x004c6ba0 */
/* ADDRESS: GOLD 0x004c6020 */
/* ADDRESS: GOLDDETL 0x004b43a0 */
/* ADDRESS: GOLDDE 0x004c6020 */
void cm_RequestModifyEntityLevel(int entityId, int index, int delta)
{
	char buf[0x9c];
	CM_MODIFY_ENTITY_LEVEL_CMD* packet;

	packet = (CM_MODIFY_ENTITY_LEVEL_CMD*) buf;
	packet->command_id = cmdt_MODIFY_STAT;
	packet->entity_id = entityId;
	packet->stat_index = index;
	packet->stat_delta = delta;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c6060 */
/* ADDRESS: GOLDTL 0x004c6be0 */
/* ADDRESS: GOLDDETL 0x004b43e0 */
/* ADDRESS: GOLDDE 0x004c6060 */
void cm_RequestAllocWarEvent(BUILDING_RECORD* entity, char* src)
{
	char buf[0x9c];

	buf[0] = cmdt_ALLOC_WAR_EVENT;
	*(int*) (buf + 0x14) = entity->entity_id.s32;
	memcpy(buf + 0x18, src, 0x1c);
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c60b0 */
/* ADDRESS: GOLDDETL 0x004b4430 */
/* ADDRESS: GOLDDE 0x004c60b0 */
void gv_EnqueueSlotCommand(char* data)
{
	char buf[0x9c];

	buf[0] = 0x60;
	memcpy(buf + 0x10, data, 0x1f);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c60f0 */
/* ADDRESS: GOLDTL 0x004c6c70 */
/* ADDRESS: GOLDDETL 0x004b4470 */
/* ADDRESS: GOLDDE 0x004c60f0 */
void cm_RequestMoveSlot(char* source)
{
	char buf[0x9c];

	buf[0] = cmdt_MOVE_SLOT;
	memcpy(buf + 0x10, source, 0x19);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c6130 */
/* ADDRESS: GOLDTL 0x004c6cb0 */
/* ADDRESS: GOLDDETL 0x004b44b0 */
/* ADDRESS: GOLDDE 0x004c6130 */
void cm_SendAllocGraveyardWorker(char* source)
{
	char buf[0x9c];

	buf[0] = cmdt_ALLOC_GRAVEYARD_WORKER;
	memcpy(buf + 0x10, source, 0x19);
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLDDETL 0x004b44f0 */
/* ADDRESS: GOLDDE 0x004c6170 */
void cm_SendAllocAlchemist(CM_ALLOC_ALCHEMIST_BODY* source)
{
	char buf[0x9c];

	buf[0] = cmdt_ALLOC_ALCHEMIST;
	*(CM_ALLOC_ALCHEMIST_BODY*) (buf + 0x10) = *source;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c61b0 */
/* ADDRESS: GOLDTL 0x004c6d30 */
/* ADDRESS: GOLDDETL 0x004b4530 */
/* ADDRESS: GOLDDE 0x004c61b0 */
void cm_RequestAhmCommand(CM_AHM_COMMAND_BODY* source)
{
	char buf[0x9c];

	buf[0] = cmdt_SIM_SPECIAL_ACTION;
	*(CM_AHM_COMMAND_BODY*) (buf + 0x10) = *source;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c61f0 */
/* ADDRESS: GOLDTL 0x004c6d70 */
/* ADDRESS: GOLDDETL 0x004b4570 */
/* ADDRESS: GOLDDE 0x004c61f0 */
void cm_RequestSetCutsceneMaster(char* event, ENTITY_SLOT* entity)
{
	char buf[0x9c];

	buf[0] = 0x65;
	*(int*) (buf + 0x10) = *(int*) event;
	*(int*) (buf + 0x14) = entity->entity_id.s32;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c6230 */
/* ADDRESS: GOLDTL 0x004c6db0 */
/* ADDRESS: GOLDDETL 0x004b45b0 */
/* ADDRESS: GOLDDE 0x004c6230 */
void cm_RequestSlot170Command(int* values)
{
	char buf[0x9c];

	buf[0] = 0x66;
	*(int*) (buf + 0x10) = values[0];
	*(int*) (buf + 0x14) = values[1];
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c6260 */
/* ADDRESS: GOLDTL 0x004c6de0 */
/* ADDRESS: GOLDDETL 0x004b45e0 */
/* ADDRESS: GOLDDE 0x004c6260 */
void cm_SendAdjustResourceSlots(CM_ADJUST_RESOURCE_SLOTS_BODY* source)
{
	char buf[0x9c];

	buf[0] = 0x67;
	*(CM_ADJUST_RESOURCE_SLOTS_BODY*) (buf + 0x10) = *source;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c62a0 */
/* ADDRESS: GOLDTL 0x004c6e20 */
/* ADDRESS: GOLDDETL 0x004b4620 */
/* ADDRESS: GOLDDE 0x004c62a0 */
void cm_SendSetObjektRoute(char* record, char* head)
{
	char buf[0x9c];
	ROUTING_NODE items[8];
	int count;
	int i;
	ROUTING_NODE* point;

	point = (ROUTING_NODE*) head;
	count = rt_CountRoutePoints((char*) point);
	buf[0] = 0x68;
	*(int*) (buf + 0x10) = *(int*) (record + 2);
	*(int*) (buf + 0x14) = count;
	for (i = 0; i < count; i++) {
		items[i] = *point;
		point = point->next;
	}
	cm_StageRawPacketPayload(count << 6, (char*) items);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c6320 */
/* ADDRESS: GOLDTL 0x004c6ea0 */
/* ADDRESS: GOLDDETL 0x004b46a0 */
/* ADDRESS: GOLDDE 0x004c6320 */
void cm_SendClearObjektResources(char* source)
{
	char buf[0x9c];

	buf[0] = 0x69;
	*(int*) (buf + 0x10) = *(int*) (source + 2);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLDTL 0x004c6ed0 */
int cm_ExNoop(void)
{
	return 0;
}

#endif

#if defined(REBREW_SERVER)
/* Validation handler: resolves the credit source entity and checks
 * that it has enough funds for the requested transfer.  Returns 1 on
 * invalid entity or insufficient balance, 0 when the move is allowed.
 *
 * Byte-match note: same Finding 7-family allocator fixed-point (archived docs/
 * msvc6-allocator.md Finding 33): the reference hoists the arg3
 * address lea above the pre-resolve field store (esi-based, folded
 * `mov [esi+0x14],eax`); MSVC6 8168 emits the out-param leas after the
 * arg4 push and either reloads the param for the store or materializes
 * `lea esi,[eax+0x14]` with an extra push.  The -1 early return, the
 * entity selection, the raw-byte gm_QueryEntitySum call (unsigned-char
 * 2nd param stops zero-extension) and the sub/jns balance check all
 * match structurally. */
/* ADDRESS: SERVERDE 0x1000bde0 */
int cm_ChkMoveCredits(int cmd, char* result)
{
	void* entity_or_node;
	void* ent_c;
	int field;
	int resolved;
	int* sum_src;

	(void) result;

	if (*(int*) (cmd + 0x14) != -1) {
		field = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x14));
		*(int*) (cmd + 0x14) = field;
		if (gm_ResolveEntityById((void**) &resolved, &entity_or_node, &ent_c, field) == 0) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\command\\command.c",
				0x22f9,
				"cm_ChkMoveCredits(): Invalid 'quell_besitzer_id'",
				1
			);
			return 1;
		}
		if (resolved != 0) {
			sum_src = (int*) (resolved + 0x5d);
		}
		else if (entity_or_node != 0) {
			sum_src = (int*) ((char*) entity_or_node + 0x14);
		}
		else {
			sum_src = (int*) ((char*) ent_c + 0x178);
		}
		if (CM_QUERY_ENTITY_SUM(*sum_src, *(unsigned char*) (cmd + 0x1c)) - *(int*) (cmd + 0x1d) < 0) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\command\\command.c",
				0x231b,
				"cm_ChkMoveCredits(): Not enough money at source",
				1
			);
			return 1;
		}
	}
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004c6ee0 */
/* ADDRESS: GOLD 0x004c6350 */
/* ADDRESS: GOLDDETL 0x004b46d0 */
/* ADDRESS: GOLDDE 0x004c6350 */
int cm_ChkMoveCredits(char* x)
{
	char* e1;
	char* e2;
	char* e3;
	int* p;

	if (*(int*) (x + 0x14) != -1) {
		*(int*) (x + 0x14) = cm_ResolveSpecialEntityId((char*) x, *(int*) (x + 0x14));
		if (gm_ResolveEntityById((void**) (&e1), (void**) (&e2), (void**) (&e3), *(int*) (x + 0x14)) == 0) {
			return 1;
		}
		if (e1 != 0) {
			p = (int*) (e1 + 0x5d);
		}
		else if (e2 != 0) {
			p = (int*) (e2 + 0x14);
		}
		else {
			p = (int*) (e3 + 0x178);
		}
		if (CM_QUERY_ENTITY_SUM(*p, x[0x1c]) - *(int*) (x + 0x1d) < 0) {
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004c6f70 */
/* ADDRESS: GOLD 0x004c63e0 */
/* ADDRESS: GOLDDETL 0x004b4760 */
/* ADDRESS: GOLDDE 0x004c63e0 */
int cm_ChkClientSellObjekt(CM_SELL_OBJEKT_CMD* request)
{
	int owner_slot;
	int source_building;
	int target_building;
	int resolved_owner_id;
	int item_or_target_slot;
	int* source_inventory_head_ptr;
	unsigned short target_object_type;
	char* owner_object;

	if (request->source_owner_id != -1) {
		resolved_owner_id = cm_ResolveSpecialEntityId((char*) request, request->source_owner_id);
		request->source_owner_id = resolved_owner_id;
		if (gm_ResolveEntityById(
				(void**) &source_building,
				(void**) &owner_object,
				(void**) &owner_slot,
				resolved_owner_id
			) == 0) {
			return 1;
		}
		if (source_building != 0) {
			source_inventory_head_ptr = &((BUILDING_RECORD*) source_building)->object_list_head.s32;
		}
		else if (owner_object != 0) {
			source_inventory_head_ptr = &((OBJECT_INSTANCE*) owner_object)->children;
		}
		else {
			source_inventory_head_ptr = &((ENTITY_SLOT*) owner_slot)->linked_list_head;
		}
		item_or_target_slot = (int) gm_QueryEntities(*source_inventory_head_ptr, 1, 0, request->item_id);
		if (item_or_target_slot == 0) {
			return 1;
		}
		if (((OBJECT_INSTANCE*) item_or_target_slot)->quantity < request->amount) {
			return 1;
		}
	}
	if (request->target_owner_id != -1) {
		resolved_owner_id = cm_ResolveSpecialEntityId((char*) request, request->target_owner_id);
		request->target_owner_id = resolved_owner_id;
		if (gm_ResolveEntityById(
				(void**) &target_building,
				(void**) &owner_object,
				(void**) &owner_slot,
				resolved_owner_id
			) == 0) {
			return 1;
		}
		if (target_building != 0) {
			if (((BUILDING_RECORD*) target_building)->slot_index.u16 != 0xffff) {
				item_or_target_slot =
					((BUILDING_RECORD*) target_building)->slot_index.u16 * 0x21c + (int) &gm_EntitySlotTable;
			}
			else {
				item_or_target_slot = 0;
			}
		}
		else if (owner_object != 0) {
			target_object_type = ((OBJECT_INSTANCE*) owner_object)->type.u16;
			if ((target_object_type == 0x2a || target_object_type == 0x116 || target_object_type == 0x1dd) &&
				gm_eval_SlotVoll(owner_object, request->item_id, request->amount) < request->amount) {
				return 1;
			}
			item_or_target_slot = (int) gm_ResolveParentEntity((short*) owner_object);
		}
		else {
			if (gm_CheckInventoryCapacity((char*) owner_slot, request->item_id, request->amount) < request->amount) {
				return 1;
			}
			item_or_target_slot = owner_slot;
		}
		if (request->flags != 0 && item_or_target_slot != 0) {
			if (((int (*)(int, unsigned char)) gm_QueryEntitySum)(
					((ENTITY_SLOT*) item_or_target_slot)->linked_list_head,
					request->market_id.c
				) < request->amount * request->flags) {
				return 1;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004c7140 */
/* ADDRESS: GOLDDETL 0x004b4930 */
/* ADDRESS: GOLDDE 0x004c65b0 */
int cm_ValidateAttributeDelta(unsigned char* packet)
{
	char* stat;
	unsigned int k;
	char* dyn;
	char* exist;
	char* base;
	ENTITY_SLOT* e;
	unsigned char* p;
	char* addr;
	int size;
	unsigned int n;
	unsigned int j;

	*(int*) (packet + 0x10) = cm_ResolveSpecialEntityId((char*) packet, *(int*) (packet + 0x10));
	if (gm_ResolveEntityById((void**) (&dyn), (void**) (&exist), (void**) (&stat), *(int*) (packet + 0x10)) == 0) {
		return 1;
	}
	if (dyn != 0) {
		base = dyn;
	}
	else if (exist != 0) {
		base = exist;
	}
	else {
		base = stat;
	}
	p = packet + 0x15;
	for (k = 0; k < packet[0x14]; k++) {
		size = (signed char) *p++;
		n = (signed char) *p++;
		addr = base + *(unsigned short*) p;
		p += 2;
		if (stat != 0) {
			if (addr == stat + 4) {
				return 1;
			}
			if (addr == stat + 0x5c) {
				addr = (char*) *(int*) p;
				addr += ((ENTITY_SLOT*) stat)->spouse_entity_id;
				e = (ENTITY_SLOT*) gm_LookupEntityRecordById((int) addr);
				if (e == 0) {
					return 1;
				}
				if (e->spouse_entity_id != -1 && e->spouse_entity_id != ((ENTITY_SLOT*) stat)->entity_id.s32) {
					return 1;
				}
			}
		}
		switch (size) {
		case 1:
			for (j = 0; j < n; j++) {
				p++;
			}
			break;
		case 2:
			for (j = 0; j < n; j++) {
				p += 2;
			}
			break;
		case 4:
			for (j = 0; j < n; j++) {
				p += 4;
			}
			break;
		}
	}
	return 0;
}

#endif
#if defined(REBREW_SERVER)
int cm_ChkSellObjekt(char* cmd)
{
	char* t_a;
	char* t_b;
	char* t_c;
	char* t_d;
	char* query_result;
	char* list_head;
	unsigned short slot_index;

	if (*(int*) (cmd + 0x14) != -1) {
		*(int*) (cmd + 0x14) = cm_ResolveSpecialEntityId(cmd, *(int*) (cmd + 0x14));
		if (!gm_ResolveEntityById((void**) &t_b, (void**) &t_d, (void**) &t_a, *(int*) (cmd + 0x14))) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\command\\command.c",
				0x236b,
				"cm_ChkSellObjekt() Invalid 'quell_besitzer_id'",
				8
			);
			return 1;
		}
		list_head = t_b ? t_b + 0x5d : (t_d ? t_d + 0x14 : t_a + 0x178);
		query_result = (char*) gm_QueryEntities(*(int*) list_head, 1, 0, *(unsigned short*) (cmd + 0x18));
		if (query_result == 0) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\command\\command.c",
				0x2383,
				"cm_ChkSellObjekt() No Objekts at source",
				8
			);
			return 1;
		}
		if (*(int*) (query_result + 0xe) < *(int*) (cmd + 0x1f)) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\command\\command.c",
				0x238f,
				"cm_ChkSellObjekt() Not enough Objekts at source",
				8
			);
			return 1;
		}
	}
	if (*(int*) (cmd + 0x10) != -1) {
		*(int*) (cmd + 0x10) = cm_ResolveSpecialEntityId(cmd, *(int*) (cmd + 0x10));
		if (!gm_ResolveEntityById((void**) &t_c, (void**) &t_d, (void**) &t_a, *(int*) (cmd + 0x10))) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\command\\command.c",
				0x23ab,
				"cm_ChkSellObjekt() Invalid 'ziel_besitzer_id'",
				8
			);
			return 1;
		}
		if (t_c) {
			slot_index = *(unsigned short*) (t_c + 0x27);
			if (slot_index != 0xffff) {
				list_head = (char*) ((int) g_slot_table + slot_index * 0x21c);
			}
			else {
				list_head = 0;
			}
		}
		else if (t_d) {
			slot_index = *(unsigned short*) t_d;
			if (slot_index == 0x2a || slot_index == 0x116 || slot_index == 0x1dd) {
				if (gm_eval_SlotVoll(t_d, *(unsigned short*) (cmd + 0x18), *(int*) (cmd + 0x1f)) <
					*(int*) (cmd + 0x1f)) {
					LogMessageInternal(
						"D:\\Develop\\DieGildeAddOn\\command\\command.c",
						0x23cd,
						"cm_ChkSellObjekt() Lager voll",
						8
					);
					return 1;
				}
			}
			list_head = (char*) gm_ResolveParentEntity((short*) t_d);
		}
		else {
			if (gm_CheckInventoryCapacity(t_a, *(unsigned short*) (cmd + 0x18), *(int*) (cmd + 0x1f)) <
				*(int*) (cmd + 0x1f)) {
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOn\\command\\command.c",
					0x23e3,
					"cm_ChkSellObjekt() Inventory voll",
					8
				);
				return 1;
			}
			list_head = t_a;
		}
		if (*(int*) (cmd + 0x23) != 0 && list_head != 0) {
			if (((int (*)(int, unsigned char)) gm_QueryEntitySum)(
					*(int*) (list_head + 0x178),
					*(unsigned char*) (cmd + 0x1e)
				) < *(int*) (cmd + 0x1f) * *(int*) (cmd + 0x23)) {
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOn\\command\\command.c",
					0x23ff,
					"cm_ChkSellObjekt() Not enough Credits at destination",
					8
				);
				return 1;
			}
		}
	}
	return 0;
}
#endif

/* Round-532: ascending REF VA decl order (R521/R531 mid-pocket lever; abuts ChkSellObjekt). */
/* Validation handler: resolves entity by ID and validates each
 * attribute field descriptor (kind/value/offset) in the command
 * payload. Returns 1 on invalid entity ID. */
#if defined(REBREW_SERVER)
int cm_ChkChangeAttribute(int cmd, char* result)
{
	char* existing_record;
	char* dynamic_record;
	char* static_record;
	unsigned int descriptor_index;
	char* field_descriptor_cursor;
	char* target_record;
	int field_address;
	int value_width;
	int value_count;
	char* partner_entity_record;
	int partner_entity_id;

	*(int*) (cmd + 0x10) = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x10));
	if (!gm_ResolveEntityById(
			(void**) &dynamic_record,
			(void**) &existing_record,
			(void**) &static_record,
			*(int*) (cmd + 0x10)
		)) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x243d,
			"cm_ChkChangeAttribute() Invalid Id",
			1
		);
		return 1;
	}
	if (dynamic_record) {
		target_record = dynamic_record;
	}
	else if (existing_record) {
		target_record = existing_record;
	}
	else {
		target_record = static_record;
	}
	field_descriptor_cursor = (char*) cmd + 0x15;
	for (descriptor_index = 0; descriptor_index < *(unsigned char*) (cmd + 0x14); descriptor_index++) {
		value_width = *(signed char*) field_descriptor_cursor;
		field_descriptor_cursor++;
		value_count = *(signed char*) field_descriptor_cursor;
		field_descriptor_cursor++;
		field_address = *(unsigned short*) field_descriptor_cursor + (int) target_record;
		field_descriptor_cursor += 2;
		if (static_record != 0) {
			if (field_address == (int) static_record + 4) {
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOn\\command\\command.c",
					0x2479,
					"cm_ChkChangeAttribute() Invalid action on player <<Change ID>>",
					1
				);
				return 1;
			}
			if (field_address == (int) static_record + 0x5c) {
				partner_entity_id = *(int*) field_descriptor_cursor + *(int*) (static_record + 0x5c);
				partner_entity_record = (char*) gm_LookupEntityRecordById(partner_entity_id);
				if (partner_entity_record == 0) {
					LogMessageInternal(
						"D:\\Develop\\DieGildeAddOn\\command\\command.c",
						0x249b,
						"cm_ChkChangeAttribute() Invalid action on player <<ID does not exist>>",
						1
					);
					return 1;
				}
				if (*(int*) (partner_entity_record + 0x5c) != -1 &&
					*(int*) (partner_entity_record + 0x5c) != *(int*) (static_record + 4)) {
					LogMessageInternal(
						"D:\\Develop\\DieGildeAddOn\\command\\command.c",
						0x24a5,
						"cm_ChkChangeAttribute() Invalid action on player <<PartnerID already set>>",
						1
					);
					return 1;
				}
			}
		}
		switch (value_width) {
		case 1:
			if ((unsigned) value_count > 0) {
				field_descriptor_cursor += value_count;
			}
			break;
		case 2:
			if ((unsigned) value_count > 0) {
				field_descriptor_cursor += 2 * value_count;
			}
			break;
		case 4:
			if ((unsigned) value_count > 0) {
				field_descriptor_cursor += 4 * value_count;
			}
			break;
		}
	}
	return 0;
}
#endif

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000c150 */
int cm_ChkChangeBits(int cmd, char* result)
{
	void* ent_c;
	void* entity_or_node;
	void* ent_a;
	void* sel;
	int field;

	(void) result;
	field = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x10));
	*(int*) (cmd + 0x10) = field;
	if (gm_ResolveEntityById(&ent_a, &entity_or_node, &ent_c, field) == 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x250d,
			"cm_ChkChangeBits() Invalid Id",
			1
		);
		return 1;
	}
	sel = ent_a ? ent_a : (entity_or_node ? entity_or_node : ent_c);
	if (ent_c != 0 && *(int*) (cmd + 0x14) + (int) sel == (int) ent_c + 0x1c8 && (*(int*) (cmd + 0x1c) & 0x800000) &&
		(*(int*) ((char*) ent_c + 0x1c8) & 0x800000)) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x2533,
			"cm_ChkChangeBits() Invalid action on player flags <<pef_GELIEBTE already set>>",
			1
		);
		return 1;
	}
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004c7250 */
/* ADDRESS: GOLD 0x004c66c0 */
/* ADDRESS: GOLDDETL 0x004b4a40 */
/* ADDRESS: GOLDDE 0x004c66c0 */
int cm_ChkChangeBits(char* cmd)
{
	char* e1;
	char* e2;
	char* e3;
	char* target;

	*(int*) (cmd + 0x10) = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x10));
	if (gm_ResolveEntityById((void**) (&e1), (void**) (&e2), (void**) (&e3), *(int*) (cmd + 0x10)) == 0) {
		return 1;
	}
	target = e1 != 0 ? e1 : (e2 != 0 ? e2 : e3);
	if (e3 != 0 && target + *(int*) (cmd + 0x14) == e3 + 0x1c8 && (*(int*) (cmd + 0x1c) & 0x800000) != 0 &&
		(*(int*) (e3 + 0x1c8) & 0x800000) != 0) {
		return 1;
	}
	return 0;
}

#endif

#if defined(REBREW_SERVER)
/* Validation handler: checks if a building (Gebaeude) can have
 * its owner set. Verifies the entity exists and has bit 1 of
 * field 0x2d set. Logs error and returns 1 on failure. */
int cm_ChkSetGebBesitzer(char* obj)
{
	ushort* building;

	building = gm_StartFilteredEntitySearch(1, 1, *(int*) (obj + 0x10));
	if ((building != (ushort*) 0x0) && ((building[0x2d] & 2) != 0)) {
		return 0;
	}
	LogMessageInternal(
		"D:\\Develop\\DieGildeAddOn\\command\\command.c",
		0x256b,
		"cm_ChkSetGebBesitzer() Invalid Id or inavlid status",
		1
	);
	return 1;
}

#endif

#if !defined(REBREW_SERVER)
/* Validation handler: checks if a building (Gebaeude) can have
 * its owner set. Verifies the entity exists and has bit 1 of
 * field 0x2d set. Logs error and returns 1 on failure. */
/* ADDRESS: GOLDTL 0x004c72e0 */
/* ADDRESS: GOLD 0x004c6750 */
/* ADDRESS: GOLDDETL 0x004b4ad0 */
/* ADDRESS: GOLDDE 0x004c6750 */
int cm_ChkSetGebBesitzer(int* args)
{
	char* p;

	p = (char*) gm_StartFilteredEntitySearch(1, 1, args[4]);
	if (p != 0 && (p[0x5a] & 2) != 0) {
		return 0;
	}
	return 1;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004c6780 */
/* ADDRESS: GOLDDE 0x004c6780 */
int cm_ChkOfficeCandidateGold(void* cmd)
{
	return amt_ValidateOfficeCandidate((int*) ((char*) cmd + 0x10)) == 0;
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004c7310 */
/* ADDRESS: GOLDDETL 0x004b4b00 */
int cm_ValidateOfficeCandidateCmd(char* p)
{
	return amt_ValidateOfficeCandidate((int*) (p + 0x10)) == 0;
}

#endif
/* Validation handler: returns 1 when the entity described by the payload at offset 0x10 is eligible
 * for an office position, 0 otherwise. */
#if defined(REBREW_SERVER)
int cm_ChkOfficeCandidate(void* obj)
{
	return amt_ValidateOfficeCandidate((int*) obj + 4) == 0;
}
#endif

#if defined(REBREW_SERVER)
/* Validation handler: delegates to amt_ValidateCommand with the payload at cmd+0x10. Returns 1 if
 * validation failed, 0 on success. */
int cm_ValidateGeneric(void* cmd, char* result)
{
	int validate_result;

	(void) result;

	validate_result = amt_ValidateCommand((char*) ((int) cmd + 0x10));
	return validate_result == 0;
}

#endif

#if !defined(REBREW_SERVER)
/* Validation handler: delegates to amt_ValidateCommand with the payload at cmd+0x10. Returns 1 if
 * validation failed, 0 on success. */
/* ADDRESS: GOLDTL 0x004c7330 */
/* ADDRESS: GOLD 0x004c67a0 */
/* ADDRESS: GOLDDETL 0x004b4b20 */
/* ADDRESS: GOLDDE 0x004c67a0 */
int cm_ValidateGeneric(char* p)
{
	return amt_ValidateOfficeRequest(p + 0x10) == 0;
}

/* ADDRESS: GOLD 0x004c67c0 */
/* ADDRESS: GOLDTL 0x004c7350 */
/* ADDRESS: GOLDDETL 0x004b4b40 */
/* ADDRESS: GOLDDE 0x004c67c0 */
int cm_ChkClientElectionOrTrade(char* x)
{
	BUILDING_RECORD* e;
	char* r;
	int i;

	if (*(int*) (x + 0x10) == 0x636c6572) {
		e = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, *(int*) (x + 0x18));
		if (e == 0) {
			return 1;
		}
		r = (char*) gm_QueryEntities(e->object_list_head.s32, 2, 6, 0, 0x12c);
		if (r == 0) {
			return 1;
		}
		return (*(int*) &gm_GameTime) - *(int*) (r + 0x28) <= 1;
	}
	if (*(int*) (x + 0x10) == 0x62757920) {
		e = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, *(int*) (x + 0x18));
		if (e == 0) {
			return 1;
		}
		r = (char*) gm_QueryEntities(e->object_list_head.s32, 2, 6, 0, 0x12c);
		if (r == 0) {
			return 1;
		}
		for (i = 0; i < 3; i++) {
			if (*(int*) (r + 0x1c + i * 4) == *(int*) (x + 0x1c)) {
				return 0;
			}
		}
	}
	return 1;
}

#endif
/* Validation handler for election ('elec') and trade ('buy ') commands: resolves the entity and
 * verifies timing constraints against g_current_year. */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000c250 */
int cm_ChkElectionOrTrade(int cmd)
{
	ushort* entity;
	int idx;

	if (*(int*) (cmd + 0x10) == 0x636c6572) {
		entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (cmd + 0x18));
		if (entity != (ushort*) 0x0) {
			entity = gm_QueryEntities(*(int*) ((int) entity + 0x5d), 2, 6, 0, 300);
			if (entity != (ushort*) 0x0) {
				return (int) (gm_CurrentYear - *(int*) (entity + 0x14) <= 1);
			}
		}
	}
	else if (*(int*) (cmd + 0x10) == 0x62757920) {
		entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (cmd + 0x18));
		if (entity != (ushort*) 0x0) {
			entity = gm_QueryEntities(*(int*) ((int) entity + 0x5d), 2, 6, 0, 300);
			if (entity != (ushort*) 0x0) {
				cmd = *(int*) (cmd + 0x1c);
				idx = 0;
				while (idx < 3) {
					if (*(int*) ((int) entity + 0x1c) == cmd) {
						return 0;
					}
					idx = idx + 1;
					entity = entity + 2;
				}
			}
		}
	}
	return 1;
}
#endif

#if defined(REBREW_SERVER)
/* Validation handler: checks preconditions for joining or
 * leaving an election. For 'join', verifies player isn't already
 * in the election slots and an empty slot exists. For 'leav',
 * verifies the player is in a slot. */
/* ADDRESS: SERVERDE 0x1000c300 */
int cm_ChkJoinLeaveElection(int* cmd)
{
	int action;
	char* query_result;
	int player;
	int i;
	unsigned short slot_index;
	char* rec;

	action = *(int*) ((char*) cmd + 0x10);
	if (action == 0x6a6f696e) {
		query_result = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) ((char*) cmd + 0x18));
		if (query_result == 0) {
			return 1;
		}
		query_result = (char*) gm_QueryEntities(*(int*) (query_result + 0x5d), 2, 6, 0, 0x12d);
		if (query_result == 0) {
			return 1;
		}
		player = *(int*) ((char*) cmd + 0x14);
		for (i = 0; i < 4; i++) {
			if (*(int*) (query_result + 0x1c + i * 4) == player) {
				return 1;
			}
		}
		i = 0;
		while (i < 4 && *(int*) (query_result + 0x1c + i * 4) != -1) {
			i++;
		}
		if (i >= 4) {
			return 1;
		}
		return 0;
	}
	if (action == 0x6c656176) {
		query_result = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) ((char*) cmd + 0x18));
		if (query_result == 0) {
			return 1;
		}
		query_result = (char*) gm_QueryEntities(*(int*) (query_result + 0x5d), 2, 6, 0, 0x12d);
		if (query_result == 0) {
			return 1;
		}
		player = *(int*) ((char*) cmd + 0x14);
		for (i = 0; i < 4; i++) {
			if (*(int*) (query_result + 0x1c + i * 4) == player) {
				break;
			}
		}
		if (i >= 4) {
			return 1;
		}
		return 0;
	}
	if (action == 0x636c6572) {
		query_result = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) ((char*) cmd + 0x18));
		if (query_result == 0) {
			return 1;
		}
		slot_index = *(unsigned short*) (query_result + 0x27);
		if (slot_index != 0xffff) {
			rec = (char*) ((int) g_slot_table + slot_index * 0x21c);
			if (rec == 0) {
				goto cler_query;
			}
			if (rec == (char*) gm_CityEntity) {
				goto cler_query;
			}
			if (*(unsigned char*) (rec + 8) == 0) {
				goto cler_query;
			}
			if (*(unsigned char*) (rec + 2) != 0xf) {
				return 1;
			}
		}
		goto cler_query;
	}
	return 1;
cler_query:
	return gm_QueryEntities(*(int*) (query_result + 0x5d), 2, 6, 0, 0x12d) == 0;
}

#endif

#if !defined(REBREW_SERVER)
/* Validation handler: checks preconditions for joining or
 * leaving an election. For 'join', verifies player isn't already
 * in the election slots and an empty slot exists. For 'leav',
 * verifies the player is actually in a slot. */
/* ADDRESS: GOLDTL 0x004c7400 */
/* ADDRESS: GOLD 0x004c6870 */
/* ADDRESS: GOLDDETL 0x004b4bf0 */
/* ADDRESS: GOLDDE 0x004c6870 */
int cm_ChkJoinLeaveElection(int* cmd)
{
	int action;
	char* query_result;
	int player;
	int i;
	unsigned short slot_index;
	char* rec;

	action = *(int*) ((char*) cmd + 0x10);
	if (action == 0x6a6f696e) {
		query_result = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) ((char*) cmd + 0x18));
		if (query_result == 0) {
			return 1;
		}
		query_result = (char*) gm_QueryEntities(*(int*) (query_result + 0x5d), 2, 6, 0, 0x12d);
		if (query_result == 0) {
			return 1;
		}
		player = *(int*) ((char*) cmd + 0x14);
		for (i = 0; i < 4; i++) {
			if (*(int*) (query_result + 0x1c + i * 4) == player) {
				return 1;
			}
		}
		i = 0;
		while (i < 4 && *(int*) (query_result + 0x1c + i * 4) != -1) {
			i++;
		}
		if (i >= 4) {
			return 1;
		}
		return 0;
	}
	if (action == 0x6c656176) {
		query_result = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) ((char*) cmd + 0x18));
		if (query_result == 0) {
			return 1;
		}
		query_result = (char*) gm_QueryEntities(*(int*) (query_result + 0x5d), 2, 6, 0, 0x12d);
		if (query_result == 0) {
			return 1;
		}
		player = *(int*) ((char*) cmd + 0x14);
		for (i = 0; i < 4; i++) {
			if (*(int*) (query_result + 0x1c + i * 4) == player) {
				break;
			}
		}
		if (i >= 4) {
			return 1;
		}
		return 0;
	}
	if (action == 0x636c6572) {
		query_result = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) ((char*) cmd + 0x18));
		if (query_result == 0) {
			return 1;
		}
		slot_index = *(unsigned short*) (query_result + 0x27);
		if (slot_index != 0xffff) {
			rec = (char*) (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slot_index]));
			if (rec == 0) {
				goto cler_query;
			}
			if (rec == (char*) ((unsigned short*) (*(unsigned int*) &gm_CityEntity))) {
				goto cler_query;
			}
			if (*(unsigned char*) (rec + 8) == 0) {
				goto cler_query;
			}
			if (*(unsigned char*) (rec + 2) != 0xf) {
				return 1;
			}
		}
		goto cler_query;
	}
	return 1;
cler_query:
	return gm_QueryEntities(*(int*) (query_result + 0x5d), 2, 6, 0, 0x12d) == 0;
}

#endif

#if defined(REBREW_SERVER)
/* Validation handler: returns 0 when all of the up to 16 entities whose IDs are in the payload are
 * cutscene-ready (entity type 0x06 or 0x07), 1 if any is missing or not ready. */
/* ADDRESS: SERVERDE 0x1000c450 */
int cm_ChkCutsceneReady(char* obj)
{
	int entity_ptr;
	int* id_ptr;
	int i;

	if (*(int*) (obj + 0x10) == -1) {
		return 1;
	}
	for (i = 0, id_ptr = (int*) (obj + 0x14); i < 0x10; i++, id_ptr++) {
		entity_ptr = gm_LookupEntityRecordById(*id_ptr);
		if (entity_ptr != 0 && (*(char*) (entity_ptr + 2) == '\x06' || *(char*) (entity_ptr + 2) == '\a') &&
			*(int*) (entity_ptr + 0x20c) != -1 && *(int*) (entity_ptr + 0x20c) != *(int*) (obj + 0x10)) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\command\\command.c",
				0x26db,
				"cm_ChkCutsceneReady(): failed...",
				1
			);
			return 1;
		}
	}
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
/* Validation handler: returns 0 when all of the up to 16 entities whose IDs are in the payload are
 * cutscene-ready (entity type 0x06 or 0x07), 1 if any is missing or not ready. */
/* ADDRESS: GOLDDETL 0x004b4d40 */
/* ADDRESS: GOLDDE 0x004c69c0 */
int cm_ChkCutsceneReady(char* command)
{
	int i;
	ENTITY_SLOT* entity_slot;
	int active_cutscene_id;

	if (*(int*) (command + 0x10) == -1) {
		return 1;
	}
	for (i = 0; i < 0x10; i++) {
		entity_slot = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (command + 0x14 + i * 4));
		if (entity_slot != 0 && (entity_slot->entity_state.c == 6 || entity_slot->entity_state.c == 7)) {
			active_cutscene_id = entity_slot->cutscene_id;
			if (active_cutscene_id != -1 && active_cutscene_id != *(int*) (command + 0x10)) {
				return 1;
			}
		}
	}
	return 0;
}

#endif

#if defined(REBREW_SERVER)
/* Validation handler: checks that the first command byte is a valid command type (0x00, 0x05, 0x06,
 * or 0x07). Otherwise logs an error and returns 1. */
int cm_ChkCommandType(char* cmd, char* result)
{
	char cmd_type;

	cmd_type = *cmd;
	if ((((cmd_type != '\0') && (cmd_type != '\x05')) && (cmd_type != '\x06')) && (cmd_type != '\a')) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x270b,
			"Invalid Commandtype in Execution",
			1
		);
		printf("Invalid Commandtype in Execution");
		return 1;
	}
	if (result != (char*) 0x0) {
		*result = '\x01';
	}
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
/* Validation handler: checks that the first command byte is a valid command type (0x00, 0x05, 0x06,
 * or 0x07). Otherwise logs an error and returns 1. */
/* ADDRESS: GOLD 0x004c6a20 */
/* ADDRESS: GOLDTL 0x004c75b0 */
/* ADDRESS: GOLDDETL 0x004b4da0 */
/* ADDRESS: GOLDDE 0x004c6a20 */
int cm_ChkCommandType(char* p, char* out)
{
	char c;

	c = *p;
	if (c != 0 && c != 5 && c != 6 && c != 7) {
		return 1;
	}
	if (out != 0) {
		*out = 1;
	}
	return 0;
}

#endif

#if defined(REBREW_SERVERDE)
/* The German server defines this one before cm_MarkAndReturn (0x1000c4f0). */
/* ADDRESS: SERVERDE 0x1000c4f0 */
int cm_RejectCommand(void)
{
	return 1;
}

#endif
/* ADDRESS: GOLDDETL 0x004b4dd0 */
/* ADDRESS: SERVERDE 0x1000c500 */
/* ADDRESS: GOLDDE 0x004c6a50 */
int cm_MarkAndReturn(int cmd, char* result)
{
	(void) cmd;
	if (result != (char*) 0x0) {
		*result = '\x01';
	}
	return 0;
}

#if !defined(REBREW_SERVERDE)
/*
 * Ghidra decompilation reference:
 * /+ WARNING: Unknown calling convention -- yet parameter storage is locked * / * / *
 *    Origin: GAME
 *    Size: 6B
 *    CFlags:
 *    Symbol: _RejectCommand
 *    Files: DieGildeAddOn/command/command.c * /
 *
 * int cm_RejectCommand(void)
 *
 * {
 *   return 1;
 * }
 */
int cm_RejectCommand(void)
{
	return 1;
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004c6a60 */
/* ADDRESS: GOLDTL 0x004c7600 */
/* ADDRESS: GOLDDETL 0x004b4de0 */
/* ADDRESS: GOLDDE 0x004c6a60 */
int cm_OrCommandFlags(unsigned char* command, char* result)
{
	nt_NetSyncFlags |= command[0x10];
	if (result != 0) {
		*result = 1;
	}
	return 0;
}

char str_cm_LoadBuf[] = "cm_LoadBuf";

#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
/* ADDRESS: GOLD 0x004c6a90 */
/* ADDRESS: GOLDTL 0x004c7630 */
/* ADDRESS: GOLDDETL 0x004b4e10 */
/* ADDRESS: GOLDDE 0x004c6a90 */
int cm_AllocateLoadBuffer(void* packet, char* reply)
{
	int n;

	n = *(int*) ((char*) packet + 0x10);
	cm_LoadBufSize = n;
	cm_LoadBuf = (char*) m_alloc(n, CM_LOAD_TAG);
	cm_LoadBufOffset = 0;
	if (reply != 0) {
		*reply = 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004c7670 */
/* ADDRESS: GOLD 0x004c6ad0 */
/* ADDRESS: GOLDDETL 0x004b4e50 */
/* ADDRESS: GOLDDE 0x004c6ad0 */
int cm_AppendLoadChunk(char* src, char* out)
{
	memcpy(cm_LoadBuf + cm_LoadBufOffset, src + 0x10, 0x80);
	cm_LoadBufOffset += 0x80;
	if (out != 0) {
		*out = 1;
	}
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* ADDRESS: GOLD 0x004c6b20 */
/* ADDRESS: GOLDTL 0x004c76c0 */
/* ADDRESS: GOLDDETL 0x004b4ea0 */
/* ADDRESS: GOLDDE 0x004c6b20 */
int cm_CreateGebaeude(int cmd, char* result)
{
	char* building;
	int resolved_entity_id;
	int i;

	if (nt_ClientSocket != -1) {
		gm_NextEntityId = *(int*) (cmd + 0x10);
	}
	if (*(int*) (cmd + 0x16) == -1) {
		i = 0xffff;
	}
	else {
		resolved_entity_id = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x16));
		*(int*) (cmd + 0x16) = resolved_entity_id;
		i = 0;
		while ((unsigned short) i < 0x300) {
			if (*(unsigned short*) ((unsigned char*) &(
					(ENTITY_RECORD*) gm_EntitySlotTable
				)[(unsigned int) (unsigned short) i]) != (unsigned short) 0xffff &&
				*(int*) ((unsigned char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned int) (unsigned short) i] +
						 4) == resolved_entity_id) {
				break;
			}
			i = i + 1;
		}
		if ((unsigned short) i >= 0x300) {
			return 1;
		}
	}
	building = gm_AllocGebaeude(*(unsigned char*) (cmd + 0x14), i);
	if (building == (char*) 0) {
		return 1;
	}
	cm_LastBuildingId = ((BUILDING_RECORD*) building)->entity_id.s32;
	((BUILDING_RECORD*) building)->state_flags.u16 = *(unsigned short*) (cmd + 0x1a);
	if (*(int*) (cmd + 0x1c) != 0) {
		*(CM_GEB_BUILDING_INIT*) (building + 0x65) = *(CM_GEB_BUILDING_INIT*) (cmd + 0x20);
	}
	if (result != (char*) 0) {
		*result = '\x01';
		result[1] = '\x02';
		*(char**) (result + 6) = building;
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

#endif
#if defined(REBREW_SERVER)
int cm_ExAllocRaum(int cmd, char* result)
{
	char* building;
	int resolved_entity_id;
	int i;

	*(int*) (cmd + 0x10) = gm_NextEntityId;
	if (*(int*) (cmd + 0x16) == -1) {
		i = 0xffff;
	}
	else {
		resolved_entity_id = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x16));
		*(int*) (cmd + 0x16) = resolved_entity_id;
		i = 0;
		while ((ushort) i < 0x300) {
			if (*(ushort*) (g_slot_table + (uint) (ushort) i * 0x21c) != (ushort) 0xffff &&
				*(int*) (g_slot_table + (uint) (ushort) i * 0x21c + 4) == resolved_entity_id) {
				break;
			}
			i = i + 1;
		}
		if ((ushort) i >= 0x300) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\command\\command.c",
				0x280b,
				"Invalid 'eigentuemer_id' for cmdt_ALLOC_OBJEKT in cm_ExecCommand()",
				1
			);
			return 1;
		}
	}
	building = gm_AllocGebaeude(*(uchar*) (cmd + 0x14), i);
	if (building == (char*) 0) {
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\command.c", 0x2817, "gm_AllocGebaeude() failed", 1);
		return 1;
	}
	((player_slot*) srv_ConnectionSlots)[(uint) * (uchar*) (cmd + 3)].data = *(int*) (building + 1);
	*(ushort*) (building + 0x5a) = *(ushort*) (cmd + 0x1a);
	if (*(int*) (cmd + 0x1c) != 0) {
		*(copy_12_dwords*) (building + 0x65) = *(copy_12_dwords*) (cmd + 0x20);
	}
	if (result != (char*) 0) {
		*result = '\x01';
		result[1] = '\x02';
		*(char**) (result + 6) = building;
	}
	return 0;
}
#endif

#if defined(REBREW_SERVER)
/* Execution handler: allocates a new player entity (Spieler), sets structure defaults, links entity
 * records, and assigns the initial player state. */
int cm_ExAllocSpieler(int cmd, char* result)
{
	int seed;
	uint entity_index;
	int resolved_entity_id;
	char* entity_ptr;

	*(int*) (cmd + 0x10) = gm_NextEntityId;
	seed = rand();
	*(int*) (cmd + 0x26) = seed;
	srv_SeedRandom(seed);
	seed = *(int*) (cmd + 0x1f);
	if (seed == -1) {
		seed = 0;
	}
	else {
		resolved_entity_id = cm_ResolveSpecialEntityId((char*) cmd, seed);
		*(int*) (cmd + 0x1f) = resolved_entity_id;
		seed = (int) gm_StartFilteredEntitySearch(1, 1, resolved_entity_id);
		if (seed == 0) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\command\\command.c",
				0x2889,
				"Invalid 'GI_Id' for cmdt_ALLOC_SPIELER in cm_ExecCommand()",
				1
			);
			return 1;
		}
	}
	entity_index = gm_AllocSpieler(
		*(uchar*) (cmd + 0x14),
		*(int*) (cmd + 0x15),
		*(int*) (cmd + 0x19),
		*(ushort*) (cmd + 0x1d),
		seed,
		*(uchar*) (cmd + 0x23),
		*(uchar*) (cmd + 0x24),
		*(uchar*) (cmd + 0x25)
	);
	entity_index = entity_index & 0xffff;
	if (entity_index == 0xffff) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x2897,
			"cm_ExAllocSpieler():gm_AllocSpieler() failed",
			1
		);
		return 1;
	}
	*(int*) (srv_ConnectionSlots + (uint) * (uchar*) (cmd + 3) * 0x264264 + 0x264200) =
		*(int*) (g_slot_table + entity_index * 0x21c + 4);
	if (result != (char*) 0) {
		entity_ptr = g_slot_table + entity_index * 0x21c;
		*result = '\x01';
		result[1] = '\x01';
		*(char**) (result + 6) = entity_ptr;
	}
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* Execution handler: allocates a new player entity (Spieler), sets structure defaults, links entity
 * records, and assigns the initial player state. */
/* ADDRESS: GOLDTL 0x004c7790 */
/* ADDRESS: GOLDDETL 0x004b4f70 */
/* ADDRESS: GOLDDE 0x004c6bf0 */
/* ADDRESS: GOLD 0x004c6bf0 */
int cm_ExAllocSpieler(CM_ALLOC_SPIELER_CMD* packet, char* reply)
{
	int v;
	int r;
	int arg;

	if (nt_ClientSocket != -1) {
		gm_NextEntityId = packet->entity_id;
	}
	else {
		packet->random_seed = rand();
	}
	srv_SeedRandom(packet->random_seed);
	v = packet->location_id;
	if (v == -1) {
		arg = 0;
	}
	else {
		v = cm_ResolveSpecialEntityId((char*) packet, v);
		packet->location_id = v;
		arg = (int) gm_StartFilteredEntitySearch(1, 1, v);
		if (arg == 0) {
			return 1;
		}
	}
	r = (unsigned short) ((int (*)(int, int, int, unsigned short, int, int, int, int)) gm_AllocClientSpieler)(
		packet->player_type,
		packet->mother_id,
		packet->father_id,
		packet->parent_id,
		arg,
		packet->stat_a,
		packet->stat_b,
		packet->flags
	);
	if (r == 0xffff) {
		return 1;
	}
	r = r * 540;
	cm_LastEntityId = *(int*) (gm_EntitySlotTable + r + 4);
	if (reply != 0) {
		reply[0] = 1;
		reply[1] = 1;
		*(char**) (reply + 6) = gm_EntitySlotTable + r;
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

#endif

#if defined(REBREW_SERVER)
int cm_ExAllocClientSpieler(int cmd, char* result)
{
	unsigned int entity;
	short* entry;
	char* r2;
	int hash_index;
	int off;

	{
		char* c = (char*) cmd;
		unsigned int kind;
		*(int*) (c + 0x10) = gm_NextEntityId;
		*(int*) (c + 0x45) = rand();
		srv_SeedRandom(*(int*) (c + 0x22));
		if (result) {
			kind = 6;
		}
		else {
			kind = 7;
		}
		entity = gm_AllocSpieler(
			kind,
			*(int*) (c + 0x14),
			*(int*) (c + 0x18),
			*(unsigned short*) (c + 0x1c),
			0,
			(unsigned char) *(char*) (c + 0x1e),
			0,
			(unsigned char) *(char*) (c + 0x23)
		);
	}
	entity = entity & 0xffff;
	if (entity == 0xffff) {
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\command.c", 0x290f, "gm_AllocSpieler() failed", 1);
		return 1;
	}
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\command.c", 0x2917, "ClientSpieler erzeugt", 1);
	off = entity * 0x21c;
	hash_index = 0x99099 * (unsigned char) *(char*) (cmd + 3);
	*(int*) ((int) srv_ConnectionSlots + 0x264200 + hash_index * 4) = *(int*) (g_slot_table + off + 4);
	strncpy(g_slot_table + off + 0x30, (char*) cmd + 0x25, 0x10);
	entry = gm_GetEntityTableEntry(g_slot_table + off);
	if (entry != 0) {
		*(unsigned short*) entry = *(unsigned short*) (g_slot_table + off + 0x50);
		strncpy((char*) entry + 2, (char*) cmd + 0x35, 0x10);
		strncpy(g_slot_table + off + 0x40, (char*) cmd + 0x35, 0x10);
		r2 = (char*) gm_LookupEntityRecordById(*(int*) (g_slot_table + off + 0x60));
		if (r2 != 0) {
			strncpy(r2 + 0x40, (char*) cmd + 0x35, 0x10);
		}
	}
	*(int*) (g_slot_table + off + 0x54) = *(int*) (cmd + 0x1f);
	*(unsigned char*) (g_slot_table + off + 0xc) = *(unsigned char*) (cmd + 0x24);
	if (result != (char*) 0) {
		result[0] = 1;
		result[1] = 1;
		*(char**) (result + 6) = g_slot_table + off;
	}
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* ADDRESS: GOLD 0x004c6cd0 */
/* ADDRESS: GOLDTL 0x004c7870 */
/* ADDRESS: GOLDDETL 0x004b5050 */
/* ADDRESS: GOLDDE 0x004c6cd0 */
int cm_ExAllocClientSpieler(CM_ALLOC_CLIENT_SPIELER_CMD* cmd, char* result)
{
	unsigned int entity;
	ENTITY_TABLE_ENTRY* entry;
	char* r2;
	int off;
	CM_ALLOC_CLIENT_SPIELER_CMD* c;
	unsigned int kind;

	{
		c = cmd;

		if (nt_ClientSocket != -1) {
			gm_NextEntityId = c->entity_id;
		}
		else {
			c->f_45 = rand();
		}
		srv_SeedRandom(*(int*) (((char*) c) + 0x22));
		if (result) {
			kind = 6;
		}
		else {
			kind = 7;
		}
		entity = CM_ALLOC_CLIENT_SPIELER(
			kind,
			c->mother_id,
			c->father_id,
			c->look.u16,
			0,
			(unsigned char) c->face,
			0,
			(unsigned char) c->hair
		);
	}
	entity = entity & 0xffff;
	if (entity == 0xffff) {
		return 1;
	}
	off = entity * 0x21c;
	cm_LastEntityId = *(int*) (gm_EntitySlotTable + off + 4);
	strncpy(gm_EntitySlotTable + off + 0x30, cmd->name, sizeof(cmd->name));
	entry = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((gm_EntitySlotTable + off));
	if (entry != 0) {
		entry->f_0 = *(unsigned short*) (gm_EntitySlotTable + off + 0x50);
		strncpy((char*) entry + 2, cmd->family_name, sizeof(cmd->family_name));
		strncpy(gm_EntitySlotTable + off + 0x40, cmd->family_name, sizeof(cmd->family_name));
		r2 = (char*) gm_LookupEntityRecordById(*(int*) (gm_EntitySlotTable + off + 0x60));
		if (r2 != 0) {
			strncpy(r2 + 0x40, cmd->family_name, sizeof(cmd->family_name));
		}
		entry->f_88.f32 = -1.0f;
	}
	*(int*) (gm_EntitySlotTable + off + 0x54) = cmd->random_seed;
	*(unsigned char*) (gm_EntitySlotTable + off + 0xc) = cmd->body.u8;
	if (result != (char*) 0) {
		result[0] = 1;
		result[1] = 1;
		*(char**) (result + 6) = gm_EntitySlotTable + off;
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

#endif

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000c810 */
int cm_ExChangePlayerIdentity(int cmd, char* result)
{
	int impl_result;

	(void) result;

	impl_result = gm_ChangePlayerIdentityImpl(*(int*) (cmd + 0x10), *(int*) (cmd + 0x14));
	if (0 <= impl_result) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x299d,
			"cm_ExChangePlayerIdentity() executed",
			1
		);
		return 0;
	}
	LogMessageInternal(
		"D:\\Develop\\DieGildeAddOn\\command\\command.c",
		0x29a1,
		"cm_ExChangePlayerIdentity() failed",
		1
	);
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004c6e10 */
/* ADDRESS: GOLDTL 0x004c79b0 */
/* ADDRESS: GOLDDETL 0x004b5190 */
/* ADDRESS: GOLDDE 0x004c6e10 */
int cm_ExChangePlayerIdentity(char* cmd, char* result)
{
	int source_slot;
	int target_entity;
	int* graveyard_slot;

	source_slot = gm_TransferDynastyEstate(*(int*) (cmd + 0x10), *(int*) (cmd + 0x14));
	if (result != 0) {
		result[0] = 1;
		if (source_slot >= 0) {
			char* graveyard_building;

			target_entity = gm_LookupEntityRecordById(*(int*) (cmd + 0x14));
			if (gv_FindEntityGraveyardSlot(target_entity, &graveyard_building, &graveyard_slot) != 0) {
				gv_RequestAddCandidateToOfficePool(
					target_entity,
					graveyard_building,
					*graveyard_slot,
					((unsigned char (*)(int, int*))
						 gm_GetEntitySlotIndex)(*(int*) (graveyard_building + 0x65), graveyard_slot)
				);
			}
			result[1] = 1;
			*(ENTITY_RECORD_VIEW**) (result + 6) = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable) + source_slot;
		}
		else {
			result[1] = 0;
			*(int*) (result + 6) = 0;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x004c6ec0 */
/* ADDRESS: GOLDTL 0x004c7a60 */
/* ADDRESS: GOLDDETL 0x004b5240 */
/* ADDRESS: GOLDDE 0x004c6ec0 */
int cm_ExFreeEntity(void* e, char* flag)
{
	void* existing;
	void* stat;
	unsigned short id;

	id = cm_ResolveSpecialEntityId((char*) e, ((CM_FREE_ENTITY_CMD*) e)->entity_id);
	((CM_FREE_ENTITY_CMD*) e)->entity_id = id;
	if (!gm_ResolveEntityById(&e, &existing, &stat, id)) {
		return 1;
	}
	if (e != 0) {
		if (gm_FreeGebaeude(e)) {
			return 1;
		}
	}
	else {
		if (existing != 0) {
			return 1;
		}
		gm_KillSpieler(((ENTITY_SLOT*) stat)->entity_index.u16, 1);
	}
	if (flag != 0) {
		*flag = 1;
	}
	return 0;
}

#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* ADDRESS: GOLD 0x004c6f60 */
/* ADDRESS: GOLDTL 0x004c7b00 */
/* ADDRESS: GOLDDETL 0x004b52e0 */
/* ADDRESS: GOLDDE 0x004c6f60 */
int cm_ClientExMoveCredits(unsigned char* command, char* result)
{
	int v;

	if (nt_ClientSocket != -1) {
		gm_NextEntityId = *(int*) (command + 0x18);
	}
	if (*(int*) (command + 0x14) != -1) {
		v = cm_ResolveSpecialEntityId((char*) command, *(int*) (command + 0x14));
		*(int*) (command + 0x14) = v;
		if (gm_SubObjekt(v, *(unsigned short*) (gm_TownTable + command[0x1c] * 756 + 0x54), *(int*) (command + 0x1d)) ==
			0) {
			return 1;
		}
	}
	if (*(int*) (command + 0x10) != -1) {
		v = cm_ResolveSpecialEntityId((char*) command, *(int*) (command + 0x10));
		*(int*) (command + 0x10) = v;
		if ((int) gm_AddObjekt(
				v,
				*(unsigned short*) (gm_TownTable + command[0x1c] * 756 + 0x54),
				*(int*) (command + 0x1d)
			) == 0) {
			return 1;
		}
	}
	if (result != 0) {
		result[0] = 1;
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* ADDRESS: GOLDTL 0x004c7bb0 */
/* ADDRESS: GOLDDETL 0x004b5390 */
/* ADDRESS: GOLDDE 0x004c7010 */
/* ADDRESS: GOLD 0x004c7010 */
int cm_ExTransferCurrency(CM_TRANSFER_CURRENCY_CMD* packet, char* result)
{
	int entity_id;
	unsigned int object_type;

	if (*&nt_ClientSocket != -1) {
		gm_NextEntityId = packet->next_entity_id;
	}
	entity_id = packet->source_entity_id;
	if (entity_id != -1) {
		entity_id = cm_ResolveSpecialEntityId((char*) packet, entity_id);
		packet->source_entity_id = entity_id;
		object_type = *(unsigned short*) ((int) &gm_TownRegionTable + (unsigned int) packet->slot_kind * 0x2f4);
		gm_SubObjectNoKill(entity_id, object_type, packet->amount);
	}
	entity_id = packet->destination_entity_id;
	if (entity_id != -1) {
		entity_id = cm_ResolveSpecialEntityId((char*) packet, entity_id);
		packet->destination_entity_id = entity_id;
		object_type = *(unsigned short*) ((int) &gm_TownRegionTable + (unsigned int) packet->slot_kind * 0x2f4);
		gm_AddObjekt(entity_id, object_type, packet->amount);
	}
	if (result != 0) {
		*result = 1;
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

#endif
/* Execution handler: frees/deallocates a game entity. Resolves
 * entity by ID and removes it from the game world. Logs error
 * on invalid entity ID. */
#if defined(REBREW_SERVER)
int cm_ExFree(int cmd, char* result)
{
	void* dyn;
	void* exist;
	void* static_rec;
	int field;
	int rc;

	field = cm_ResolveSpecialEntityId((char*) cmd, (unsigned short) *(unsigned short*) (cmd + 0x10));
	*(unsigned short*) (cmd + 0x10) = (unsigned short) field;
	field &= 0xffff;
	rc = gm_ResolveEntityById(&dyn, &exist, &static_rec, field);
	if (rc == 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x2a09,
			"Invalid Id for cmdt_FREE in cm_ExecCommand()",
			1
		);
		return 1;
	}
	if (dyn != 0) {
		rc = gm_FreeGebaeude((unsigned char*) dyn);
		if (rc != 0) {
			return 1;
		}
	}
	else {
		if (exist != 0) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\command\\command.c",
				0x2a21,
				"cm_ExFree(): Can't free Objects",
				1
			);
			return 1;
		}
		gm_KillSpieler((unsigned short) *(unsigned short*) static_rec, 1);
	}
	if (result != 0) {
		*result = 1;
	}
	return 0;
}
#endif

/* Execution handler: transfers currency between two entities.
 * Subtracts from source (cmd+0x14) via gm_SubObjekt and adds
 * to destination (cmd+0x10) via gm_AddObjekt.
 * Currency type is indexed from g_entity_slot_table. Returns 1
 * if subtraction fails (insufficient funds). */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000c8d0 */
int cm_ExMoveCredits(int cmd, char* result)
{
	void* entity_ptr;
	int field_result;

	*(int*) (cmd + 0x18) = gm_NextEntityId;

	if (*(int*) (cmd + 0x14) != -1) {
		entity_ptr = (void*) cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x14));
		*(void**) (cmd + 0x14) = entity_ptr;
		field_result = gm_SubObjekt(
			(int) entity_ptr,
			(unsigned int) *(unsigned short*) ((char*) g_entity_slot_table +
											   (unsigned int) *(unsigned char*) (cmd + 0x1c) * 0x2f4),
			*(int*) (cmd + 0x1d)
		);
		if (field_result == 0) {
			return 1;
		}
	}

	if (*(int*) (cmd + 0x10) != -1) {
		field_result = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x10));
		*(int*) (cmd + 0x10) = field_result;
		entity_ptr = gm_AddObjekt(
			field_result,
			(unsigned int) *(unsigned short*) ((char*) g_entity_slot_table +
											   (unsigned int) *(unsigned char*) (cmd + 0x1c) * 0x2f4),
			*(int*) (cmd + 0x1d)
		);
		if (entity_ptr == (void*) 0x0) {
			return 1;
		}
	}

	if (result != (char*) 0x0) {
		*result = '\x01';
	}
	return 0;
}
#endif

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000c980 */
int cm_ExTransferCurrencyNoKill(int cmd, char* result)
{
	int field_result;

	*(int*) (cmd + 0x18) = gm_NextEntityId;
	if (*(int*) (cmd + 0x14) != -1) {
		field_result = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x14));
		*(int*) (cmd + 0x14) = field_result;
		gm_SubObjectNoKill(
			field_result,
			(unsigned int) (unsigned short) g_entity_slot_table[(unsigned int) *(unsigned char*) (cmd + 0x1c) * 189],
			*(int*) (cmd + 0x1d)
		);
	}
	if (*(int*) (cmd + 0x10) != -1) {
		field_result = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x10));
		*(int*) (cmd + 0x10) = field_result;
		gm_AddObjekt(
			field_result,
			(unsigned int) (unsigned short) g_entity_slot_table[(unsigned int) *(unsigned char*) (cmd + 0x1c) * 189],
			*(int*) (cmd + 0x1d)
		);
	}
	if (result != (char*) 0) {
		*result = '\x01';
	}
	return 0;
}
#endif

#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* Execution handler: sells an object (Objekt) from one entity to another.
 * Handles object type validation, inventory transfers, production slot
 * updates, and building ownership changes.
 *
 * Load-bearing shapes (each checked against an aligned listing of the
 * reference; changing one moves the linked residue):
 *  - Error sites call LogMessageInternal(...) and return 1 inline; msvc6
 *    tail-merges them into the reference's shared call tail at 0x1000e00e.
 *  - The dest gm_ResolveEntityById call reuses the source's
 *    resolved_dynamic out-param, so the dest block re-checks the DEST's
 *    dynamic entity (semantic: the other order fails symbolic proving).
 *  - The source-weight check is ONE expression with both calls in it.
 *    msvc6 evaluates the gm_GetStorageSlotCapacity product first and keeps it in a
 *    compiler temporary across the gm_GetMsgField call: that temporary is
 *    the 4-byte frame slot between the locals and log_buffer
 *    (`mov [esp+0x44],edx` / `mov ecx,[esp+0x44]`), and it is what makes
 *    the frame 0x228 with a plain `char[512]`.  Split into statements, the
 *    product becomes a colourer variable that takes edi and displaces
 *    source_dynamic_entity, which permutes every frame slot.
 *  - gm_QueryEntitySum is called through an `(int, unsigned char)` pointer
 *    cast: the reference passes the byte with a bare `mov al`/`mov cl`.
 *    The shared header declares `(int, int)`.
 *  - The source object count is stored and then re-read into `amount`
 *    (reference: `sub ecx,edx; mov eax,ecx; mov [ebx+0xe],ecx`).
 *  - The `= 0` initialisers follow the reference's store order.
 *  - dest-finalize works on dest_game_object itself, never copied into
 *    source_object: the reference loads it into ebx before the
 *    `cmd+0x10` test because the final `result+6` store reads it on
 *    both paths.
 *  - The gm_AllocRaum null check is success-first, which lays the three
 *    dest error tails out in the reference's order.
 *  - In the gm_AllocObjekt arm the category address is taken into
 *    capacity_check before the `+0xe` increment and dereferenced twice
 *    after it: the reference materialises the address (`add eax,edi`) and
 *    reuses edi for the increment.  Read inline, the address folds into
 *    `[eax+edi]`, edi stays live and the increment takes ebp, 1 byte short.
 *  - The dest SlotVoll check is gated on `dest_dynamic_entity != 0 ||
 *    entity_type == 0x1dd` after the store, not on a label shared with
 *    the store arm: dest_dynamic_entity is still 0 from its initialiser
 *    there, so msvc6 folds the test and emits the reference's layout
 *    (store falls through, `jmp` to the check, 0x1dd test falls into it).
 *
 * No local is volatile: the volatile reloads earlier rounds used to keep
 * dest_dynamic_entity and dest_owner_entity out of registers across the
 * dest join are byte-neutral or worse once the shapes above are in place.
 *
 * RELOC with /O2 /Gd (no /Ow).  Under /Ow the scheduler hoists two loads
 * above a store (0x1000e053, 0x1000e0f5) and swaps ecx/edx at 0x1000de2b.
 *
 * The two global message strings are the reference's: 0x2d79 logs
 * g_error_msg_sell_failed (0x1002cd48, "Verkaufslimit ueberschritten") and
 * 0x2def logs g_error_msg_sell_no_source (0x1002cd14).  0x2e45 is a
 * literal (the reference's 0x1002cc8c pooled string, codegen-walls 10).
 *
 * Semantically PROVEN equivalent (Z3, EAX) as of 2026-08-29; not
 * re-proven after the 2026-09-25 reshaping, whose edits keep every call,
 * load and store (the weight check relies on msvc6 evaluating the
 * gm_GetStorageSlotCapacity operand first, as the reference does). */
/* ADDRESS: GOLD 0x004c70b0 */
/* ADDRESS: GOLDTL 0x004c7c50 */
/* ADDRESS: GOLDDETL 0x004b5430 */
/* ADDRESS: GOLDDE 0x004c70b0 */
uint cm_ExSellObjekt(char* cmd, uchar* result)
{
#ifdef REBREW_SERVER
	int amount;
	int resolve_result;
	char* capacity_check;
	short* parent_check;
	ushort* source_object;
	short* source_owner_entity;
	int* linked_list_ptr;
	short* dest_owner_entity;
	short* resolved_dynamic;
	short* source_dynamic_entity;
	char* dest_existing_entity;
	short* dest_dynamic_entity;
	short* source_static_entity;
	char** source_container_ptr;
	ushort* dest_game_object;
	void* source_existing_entity;
	char log_buffer[512];
	short entity_type;
	char obj_category;

	source_owner_entity = (short*) 0;
	*(int*) (cmd + 0x1a) = gm_NextEntityId;
	dest_owner_entity = (short*) 0;
	resolved_dynamic = (short*) 0;
	dest_game_object = (ushort*) 0;
	source_dynamic_entity = (short*) 0;
	source_object = (ushort*) 0;
	dest_dynamic_entity = (short*) 0;
	source_container_ptr = (char**) 0;
	source_existing_entity = (void*) 0;
	dest_existing_entity = (char*) 0;
	source_static_entity = (short*) 0;
	if (*(int*) (cmd + 0x14) != -1) {
		resolve_result = cm_ResolveSpecialEntityId(cmd, *(int*) (cmd + 0x14));
		*(int*) (cmd + 0x14) = resolve_result;
		resolve_result = gm_ResolveEntityById(
			&source_existing_entity,
			(void**) &resolved_dynamic,
			(void**) &source_static_entity,
			resolve_result
		);
		if (resolve_result == 0) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\command\\command.c",
				0x2c05,
				"cm_ExSellObjekt() Invalid 'quell_besitzer_id'",
				8
			);
			return 1;
		}
		if (source_existing_entity != (void*) 0) {
			source_container_ptr = (char**) ((int) source_existing_entity + 0x5d);
			if (*(ushort*) ((int) source_existing_entity + 0x27) != 0xffff) {
				source_owner_entity =
					(short*) (g_slot_table + (uint) * (ushort*) ((int) source_existing_entity + 0x27) * 0x21c);
			}
			else {
				source_owner_entity = (short*) 0;
			}
		}
		else if (resolved_dynamic != (short*) 0) {
			entity_type = *resolved_dynamic;
			if (entity_type == 0x2a || entity_type == 0x1db || entity_type == 0x1dc || entity_type == 0x116 ||
				entity_type == 0x1dd) {
				source_dynamic_entity = resolved_dynamic;
			}
			source_container_ptr = (char**) (resolved_dynamic + 10);
			source_owner_entity = gm_ResolveParentEntity(resolved_dynamic);
			if (source_owner_entity == (short*) 0) {
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOn\\command\\command.c",
					0x2c2f,
					"cm_ExSellObjekt() Invalid 'gm_eval_ObjektBesitzer'",
					8
				);
				return 1;
			}
		}
		else {
			source_owner_entity = source_static_entity;
			source_container_ptr = (char**) (source_static_entity + 0xbc);
		}
		source_object = (ushort*) gm_QueryEntities((int) *source_container_ptr, 1, 0, (uint) * (ushort*) (cmd + 0x18));
		if (source_object == (ushort*) 0) {
			sprintf(
				log_buffer,
				"cm_ExSellObjekt(): Object not found: ObjProt:%i Menge:%i CmdCnt:",
				(uint) * (ushort*) (cmd + 0x18),
				*(int*) (cmd + 0x1f),
				*(int*) (cmd + 8)
			);
			LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\command.c", 0x2c53, log_buffer, 8);
			return 1;
		}
		if (source_dynamic_entity != (short*) 0) {
			resolve_result = *(int*) (cmd + 0x1f);
			amount = gm_GetMsgField((int) source_dynamic_entity, (int) source_object);
			if (amount < resolve_result) {
				sprintf(
					log_buffer,
					"cm_ExSellObjekt() Not enough Objekts at source: ObjProt:%i Menge:%i CmdCnt:%i",
					(uint) * (ushort*) (cmd + 0x18),
					resolve_result,
					*(int*) (cmd + 8)
				);
				LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\command.c", 0x2c75, log_buffer, 8);
				return 1;
			}
		}
		if (*(int*) (source_object + 7) < *(int*) (cmd + 0x1f)) {
			sprintf(
				log_buffer,
				"cm_ExSellObjekt() Not enough Objekts at source: ObjProt:%i Menge:%i CmdCnt:%i",
				(uint) * (ushort*) (cmd + 0x18),
				*(int*) (cmd + 0x1f),
				*(int*) (cmd + 8)
			);
			LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\command.c", 0x2c97, log_buffer, 8);
			return 1;
		}
		if (*(int*) (cmd + 0x23) != 0 && source_owner_entity != (short*) 0) {
			((int (*)(int, unsigned char)) gm_QueryEntitySum)(*(int*) (source_owner_entity + 0xbc), cmd[0x1e]);
		}
	}
	if (*(int*) (cmd + 0x10) != -1) {
		resolve_result = cm_ResolveSpecialEntityId(cmd, *(int*) (cmd + 0x10));
		*(int*) (cmd + 0x10) = resolve_result;
		resolve_result = gm_ResolveEntityById(
			(void**) &dest_existing_entity,
			(void**) &resolved_dynamic,
			(void**) &source_static_entity,
			resolve_result
		);
		if (resolve_result == 0) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\command\\command.c",
				0x2cdd,
				"cm_ExSellObjekt() Invalid 'ziel_besitzer_id'",
				8
			);
			return 1;
		}
		if (dest_existing_entity != (char*) 0) {
			linked_list_ptr = (int*) (dest_existing_entity + 0x5d);
			if (*(ushort*) (dest_existing_entity + 0x27) != 0xffff) {
				dest_owner_entity = (short*) (g_slot_table + (uint) * (ushort*) (dest_existing_entity + 0x27) * 0x21c);
			}
			else {
				dest_owner_entity = (short*) 0;
			}
		}
		else if (resolved_dynamic != (short*) 0) {
			entity_type = *resolved_dynamic;
			if (entity_type == 0x2a || entity_type == 0x1db || entity_type == 0x1dc || entity_type == 0x116) {
				dest_dynamic_entity = resolved_dynamic;
			}
			if (dest_dynamic_entity != (short*) 0 || entity_type == 0x1dd) {
				resolve_result =
					gm_eval_SlotVoll((char*) resolved_dynamic, (uint) * (ushort*) (cmd + 0x18), *(int*) (cmd + 0x1f));
				if (resolve_result < *(int*) (cmd + 0x1f)) {
					LogMessageInternal(
						"D:\\Develop\\DieGildeAddOn\\command\\command.c",
						0x2d1b,
						"cm_ExSellObjekt() Lager voll",
						8
					);
					return 1;
				}
			}
			linked_list_ptr = (int*) (resolved_dynamic + 10);
			dest_owner_entity = gm_ResolveParentEntity(resolved_dynamic);
		}
		else {
			linked_list_ptr = (int*) (source_static_entity + 0xbc);
			dest_owner_entity = source_static_entity;
		}
		if (*(g_item_def_table + (uint) * (ushort*) (cmd + 0x18) * 0x41) == '\x1d') {
			dest_game_object = (ushort*) 0;
		}
		else {
			dest_game_object = (ushort*) gm_QueryEntities(*linked_list_ptr, 1, 0, (uint) * (ushort*) (cmd + 0x18));
		}
		if (*(int*) (cmd + 0x23) != 0 && dest_owner_entity != (short*) 0) {
			resolve_result =
				((int (*)(int, unsigned char)) gm_QueryEntitySum)(*(int*) (dest_owner_entity + 0xbc), cmd[0x1e]);
			if (resolve_result < *(int*) (cmd + 0x1f) * *(int*) (cmd + 0x23)) {
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOn\\command\\command.c",
					0x2d4f,
					"cm_ExSellObjekt() Not enough Credits at destination",
					8
				);
				return 1;
			}
		}
	}
	if (source_dynamic_entity != (short*) 0) {
		if (dest_owner_entity != (short*) 0) {
			parent_check = gm_ResolveParentEntity((short*) source_object);
			if (parent_check != dest_owner_entity && *(int*) (source_object + 0xe) != 0) {
				if ((uint) gm_GetMsgField((int) source_dynamic_entity, (int) source_object) -
						((uint) (gm_GetStorageSlotCapacity(
									 (char*) source_dynamic_entity,
									 (int) *(ushort*) source_object
								 ) *
								 *(int*) (source_object + 0xe)) >>
						 2) <
					(uint) * (int*) (cmd + 0x1f)) {
					LogMessageInternal(
						"D:\\Develop\\DieGildeAddOn\\command\\command.c",
						0x2d79,
						"cm_ExSellObjekt() Verkaufslimit \374berschritten",
						8
					);
					return 1;
				}
			}
			goto finalize_transfer;
		}
	}
	else {
	finalize_transfer:
		if (dest_owner_entity != (short*) 0 && dest_existing_entity == (char*) 0 && dest_dynamic_entity == (short*) 0 &&
			resolved_dynamic == (short*) 0) {
			resolve_result = gm_CheckInventoryCapacity(
				(char*) dest_owner_entity,
				(uint) * (ushort*) (cmd + 0x18),
				*(int*) (cmd + 0x1f)
			);
			*(int*) (cmd + 0x1f) = resolve_result;
			if (resolve_result == 0) {
				return 1;
			}
		}
	}
	if (*(int*) (cmd + 0x23) != 0) {
		if (dest_dynamic_entity == (short*) 0 && resolved_dynamic != (short*) 0 && *resolved_dynamic == 0x1dd) {
			capacity_check = gm_FindSlotById((uint) gm_ActiveTownIndex, (uint) * (ushort*) (cmd + 0x18));
			if (capacity_check != (char*) 0) {
				*(int*) (capacity_check + 0x18) = *(int*) (capacity_check + 0x18) + *(int*) (cmd + 0x1f);
			}
		}
		if (source_dynamic_entity != (short*) 0 && *source_dynamic_entity == 0x1dd) {
			capacity_check = gm_FindSlotById((uint) gm_ActiveTownIndex, (uint) * (ushort*) (cmd + 0x18));
			if (capacity_check != (char*) 0) {
				*(int*) (capacity_check + 0x1c) = *(int*) (capacity_check + 0x1c) + *(int*) (cmd + 0x1f);
			}
		}
	}
	if (*(int*) (cmd + 0x14) != -1) {
		*(int*) (source_object + 7) = *(int*) (source_object + 7) - *(int*) (cmd + 0x1f);
		amount = *(int*) (source_object + 7);
		if (amount <= 0) {
			obj_category = *(g_item_def_table + (uint) * (ushort*) (cmd + 0x18) * 0x41);
			if (obj_category == '\x02' || obj_category == '\x06') {
				if (source_existing_entity != (void*) 0) {
					gm_RemoveObjectWrapper((int) source_existing_entity, (uint) * (ushort*) (cmd + 0x18));
				}
				else {
					LogMessageInternal(
						"D:\\Develop\\DieGildeAddOn\\command\\command.c",
						0x2def,
						"cm_ExSellObjekt(): Quell-Besitzer ist kein Geb\344ude",
						8
					);
					return 1;
				}
			}
			else {
				gm_RemoveObjectByType((void**) source_container_ptr, (uint) * (ushort*) (cmd + 0x18));
			}
		}
		if (*(int*) (cmd + 0x23) != 0) {
			gm_AddObjekt(
				*(int*) (source_owner_entity + 2),
				(uint) (unsigned short) g_entity_slot_table[(unsigned char) cmd[0x1e] * 189],
				*(int*) (cmd + 0x23) * *(int*) (cmd + 0x1f)
			);
			if (source_dynamic_entity != (short*) 0) {
				if (*source_dynamic_entity == 0x1db) {
					*(int*) (source_owner_entity + 0xd2) =
						*(int*) (source_owner_entity + 0xd2) + *(int*) (cmd + 0x23) * *(int*) (cmd + 0x1f);
				}
				else if (*source_dynamic_entity == 0x1dc) {
					*(int*) (source_owner_entity + 0xd0) =
						*(int*) (source_owner_entity + 0xd0) + *(int*) (cmd + 0x23) * *(int*) (cmd + 0x1f);
				}
				else {
					goto credit_default_sale_proceeds;
				}
			}
			else {
			credit_default_sale_proceeds:
				*(int*) (source_owner_entity + 0xce) =
					*(int*) (source_owner_entity + 0xce) + *(int*) (cmd + 0x23) * *(int*) (cmd + 0x1f);
			}
		}
	}
	if (*(int*) (cmd + 0x10) != -1) {
		if (dest_game_object != (ushort*) 0) {
			*(int*) (dest_game_object + 7) = *(int*) (dest_game_object + 7) + *(int*) (cmd + 0x1f);
		}
		else {
			obj_category = *(g_item_def_table + (uint) * (ushort*) (cmd + 0x18) * 0x41);
			if (obj_category == '\x02' || obj_category == '\x06') {
				if (dest_existing_entity != (char*) 0) {
					dest_game_object = (ushort*) gm_AllocRaum(dest_existing_entity, (uint) * (ushort*) (cmd + 0x18));
					if (dest_game_object == (ushort*) 0) {
						LogMessageInternal(
							"D:\\Develop\\DieGildeAddOn\\command\\command.c",
							0x2e39,
							"cm_ExSellObjekt(): gm_AllocRaum failed",
							8
						);
						return 1;
					}
				}
				else {
					LogMessageInternal(
						"D:\\Develop\\DieGildeAddOn\\command\\command.c",
						0x2e45,
						"cm_ExSellObjekt(): Ziel-Besitzer ist kein Geb\xe4ude",
						8
					);
					return 1;
				}
			}
			else {
				dest_game_object = (ushort*)
					gm_AllocObjekt(*(int*) (cmd + 0x10), (uint) * (ushort*) (cmd + 0x18), *(int*) (cmd + 0x1f));
				if (dest_game_object == (ushort*) 0) {
					LogMessageInternal(
						"D:\\Develop\\DieGildeAddOn\\command\\command.c",
						0x2e5d,
						"cm_ExSellObjekt(): gm_AllocObjekt failed",
						8
					);
					return 1;
				}
				if (dest_dynamic_entity != (short*) 0) {
					capacity_check = g_item_def_table + (uint) * (ushort*) (cmd + 0x18) * 0x41;
					*(int*) (dest_game_object + 7) = *(int*) (dest_game_object + 7) + 1;
					if ((*capacity_check == '\x17' || *capacity_check == '%') &&
						(*dest_dynamic_entity == 0x2a || *dest_dynamic_entity == 0x116) &&
						dest_owner_entity != (short*) 0 &&
						((char) dest_owner_entity[1] == '\x06' || (char) dest_owner_entity[1] == '\a')) {
						*(int*) (dest_game_object + 0xe) = 4;
					}
				}
			}
		}
		*(int*) (((PlayerSlot*) srv_ConnectionSlots)[(unsigned char) cmd[3]].data + 0x264200) =
			*(int*) (dest_game_object + 1);
		if (*(int*) (cmd + 0x23) != 0 && dest_owner_entity != (short*) 0) {
			gm_SubObjekt(
				*(int*) (dest_owner_entity + 2),
				(uint) (unsigned short) g_entity_slot_table[(unsigned char) cmd[0x1e] * 189],
				*(int*) (cmd + 0x23) * *(int*) (cmd + 0x1f)
			);
			if (dest_dynamic_entity != (short*) 0) {
				if (*dest_dynamic_entity == 0x1db) {
					*(int*) (dest_owner_entity + 0xd0) =
						*(int*) (dest_owner_entity + 0xd0) + *(int*) (cmd + 0x23) * *(int*) (cmd + 0x1f);
					goto write_sale_result;
				}
				if (*dest_dynamic_entity == 0x1dc) {
					*(int*) (dest_owner_entity + 0xd2) =
						*(int*) (dest_owner_entity + 0xd2) + *(int*) (cmd + 0x23) * *(int*) (cmd + 0x1f);
					goto write_sale_result;
				}
			}
			*(int*) (dest_owner_entity + 0xcc) =
				*(int*) (dest_owner_entity + 0xcc) + *(int*) (cmd + 0x23) * *(int*) (cmd + 0x1f);
		}
	}
write_sale_result:
	if (result != (uchar*) 0) {
		*result = 1;
		if (*(int*) (cmd + 0x10) != -1) {
			result[1] = 3;
			*(ushort**) (result + 6) = dest_game_object;
		}
	}
	return 0;
#else
	extern int gm_NextEntityId;
	extern unsigned short gm_LocalPlayerSlot;
	extern int cm_LastObjectId;
	extern void io_FormatTextBuffer(char*, int, ...);
	extern void d2_ShowStatusBanner(char*);
	extern int sb_PlayVoice();

	int target_id;
	short* lager;
	short* source_dynamic_entity;
	short* source_owner_entity;
	short* resolved_dynamic;
	short* dest_dynamic_entity;
	char* dest_existing_entity;
	short* source_static_entity;
	void* source_existing_entity;
	char** source_container_ptr;
	ushort* dest_game_object;
	short* dest_owner_entity;
	char* dest_container;
	char* capacity_check;
	ushort* source_object;
	short entity_type;
	int resolve_result;
	int amount;
	char obj_category;
	char log_buffer[512];
	resolve_result = nt_ClientSocket;
	source_object = (ushort*) 0;
	dest_owner_entity = (short*) 0;
	source_owner_entity = (short*) 0;
	resolved_dynamic = (short*) 0;
	dest_game_object = (ushort*) 0;
	source_dynamic_entity = (short*) 0;
	dest_dynamic_entity = (short*) 0;
	source_container_ptr = (char**) 0;
	source_existing_entity = (void*) 0;
	dest_existing_entity = (char*) 0;
	source_static_entity = (short*) 0;
	if (resolve_result != -1) {
		gm_NextEntityId = *(int*) (cmd + 0x1a);
	}
	if (*(int*) (cmd + 0x14) != -1) {
		resolve_result = cm_ResolveSpecialEntityId(cmd, *(int*) (cmd + 0x14));
		*(int*) (cmd + 0x14) = resolve_result;
		if (gm_ResolveEntityById(
				(void**) &source_existing_entity,
				(void**) &resolved_dynamic,
				(void**) &source_static_entity,
				resolve_result
			) == 0) {
			return 1;
		}
		if (source_existing_entity != (void*) 0) {
			source_container_ptr = (char**) ((int) source_existing_entity + 0x5d);
			if (*(ushort*) ((int) source_existing_entity + 0x27) != 0xffff) {
				source_owner_entity =
					(short*) (g_slot_table + (uint) * (ushort*) ((int) source_existing_entity + 0x27) * 0x21c);
			}
			else {
				source_owner_entity = (short*) 0;
			}
		}
		else if (resolved_dynamic != (short*) 0) {
			entity_type = *resolved_dynamic;
			if (entity_type == 0x2a || entity_type == 0x1db || entity_type == 0x1dc || entity_type == 0x116 ||
				entity_type == 0x1dd) {
				source_dynamic_entity = resolved_dynamic;
			}
			source_container_ptr = (char**) (resolved_dynamic + 10);
			source_owner_entity = gm_ResolveParentEntity(resolved_dynamic);
			if (source_owner_entity == (short*) 0) {
				return 1;
			}
		}
		else {
			source_owner_entity = source_static_entity;
			source_container_ptr = (char**) (source_static_entity + 0xbc);
		}
		source_object = (ushort*) gm_QueryEntities((int) *source_container_ptr, 1, 0, (uint) * (ushort*) (cmd + 0x18));
		if (source_object == (ushort*) 0) {
			sprintf(
				log_buffer,
				"cm_ExSellObjekt(): Object not found: ObjProt:%i Menge:%i CmdCnt:",
				*(ushort*) (cmd + 0x18),
				*(int*) (cmd + 0x1f),
				*(int*) (cmd + 8)
			);
			return 1;
		}
		if (source_dynamic_entity != (short*) 0) {
			if (gm_GetMsgField((int) source_dynamic_entity, (int) source_object) < *(int*) (cmd + 0x1f)) {
				sprintf(
					log_buffer,
					"cm_ExSellObjekt() Not enough Objekts at source: ObjProt:%i Menge:%i CmdCnt:%i",
					(uint) * (ushort*) (cmd + 0x18),
					*(int*) (cmd + 0x1f),
					*(int*) (cmd + 8)
				);
				return 1;
			}
		}
		if (*(int*) (source_object + 7) < *(int*) (cmd + 0x1f)) {
			sprintf(
				log_buffer,
				"cm_ExSellObjekt() Not enough Objekts at source: ObjProt:%i Menge:%i CmdCnt:%i",
				(uint) * (ushort*) (cmd + 0x18),
				*(int*) (cmd + 0x1f),
				*(int*) (cmd + 8)
			);
			return 1;
		}
		if (*(int*) (cmd + 0x23) != 0 && source_owner_entity != (short*) 0) {
			((int (*)(int, unsigned char)) gm_QueryEntitySum)(*(int*) (source_owner_entity + 0xbc), cmd[0x1e]);
		}
	}
	if (*(int*) (cmd + 0x10) != -1) {
		resolve_result = cm_ResolveSpecialEntityId(cmd, *(int*) (cmd + 0x10));
		*(int*) (cmd + 0x10) = resolve_result;
		if (gm_ResolveEntityById(
				(void**) &dest_existing_entity,
				(void**) &resolved_dynamic,
				(void**) &source_static_entity,
				resolve_result
			) == 0) {
			return 1;
		}
		if (dest_existing_entity != (char*) 0) {
			dest_container = (char*) (dest_existing_entity + 0x5d);
			if (*(ushort*) (dest_existing_entity + 0x27) != 0xffff) {
				dest_owner_entity = (short*) (g_slot_table + (uint) * (ushort*) (dest_existing_entity + 0x27) * 0x21c);
			}
			else {
				dest_owner_entity = (short*) 0;
			}
		}
		else if (resolved_dynamic != (short*) 0) {
			entity_type = *resolved_dynamic;
			if (entity_type == 0x2a || entity_type == 0x1db || entity_type == 0x1dc || entity_type == 0x116) {
				dest_dynamic_entity = resolved_dynamic;
			}
			if (dest_dynamic_entity != (short*) 0 || entity_type == 0x1dd) {
				if ((int) gm_eval_SlotVoll(
						(char*) resolved_dynamic,
						(uint) * (ushort*) (cmd + 0x18),
						*(int*) (cmd + 0x1f)
					) < *(int*) (cmd + 0x1f)) {
					return 1;
				}
			}
			dest_container = (char*) (resolved_dynamic + 10);
			dest_owner_entity = gm_ResolveParentEntity(resolved_dynamic);
		}
		else {
			dest_container = (char*) (source_static_entity + 0xbc);
			dest_owner_entity = source_static_entity;
		}
		if (*(g_item_def_table + (uint) * (ushort*) (cmd + 0x18) * 0x41) == '\x1d') {
			dest_game_object = (ushort*) 0;
		}
		else {
			dest_game_object =
				(ushort*) gm_QueryEntities(*(int*) dest_container, 1, 0, (uint) * (ushort*) (cmd + 0x18));
		}
		if (*(int*) (cmd + 0x23) != 0 && dest_owner_entity != (short*) 0) {
			if (((int (*)(int, unsigned char)) gm_QueryEntitySum)(*(int*) (dest_owner_entity + 0xbc), cmd[0x1e]) <
				*(int*) (cmd + 0x1f) * *(int*) (cmd + 0x23)) {
				return 1;
			}
		}
	}
	if (source_dynamic_entity != (short*) 0) {
		if (dest_owner_entity != (short*) 0) {
			if (gm_ResolveParentEntity((short*) source_object) != dest_owner_entity &&
				*(int*) (source_object + 0xe) != 0) {
				if ((uint) gm_GetMsgField((int) source_dynamic_entity, (int) source_object) -
						((uint) (gm_GetStorageSlotCapacity(
									 (char*) source_dynamic_entity,
									 (int) *(ushort*) source_object
								 ) *
								 *(int*) (source_object + 0xe)) >>
						 2) <
					(uint) * (int*) (cmd + 0x1f)) {
					return 1;
				}
			}
			goto finalize_transfer;
		}
	}
	else {
	finalize_transfer:
		if (dest_owner_entity != (short*) 0 && dest_existing_entity == (char*) 0 && dest_dynamic_entity == (short*) 0 &&
			resolved_dynamic == (short*) 0) {
			resolve_result = gm_CheckInventoryCapacity(
				(char*) dest_owner_entity,
				(uint) * (ushort*) (cmd + 0x18),
				*(int*) (cmd + 0x1f)
			);
			*(int*) (cmd + 0x1f) = resolve_result;
			if (resolve_result == 0) {
				return 1;
			}
		}
	}
	if (*(int*) (cmd + 0x23) != 0) {
		if (dest_dynamic_entity == (short*) 0 && resolved_dynamic != (short*) 0 && *resolved_dynamic == 0x1dd) {
			capacity_check = gm_FindSlotById((uint) gm_ActiveTownIndex, (uint) * (ushort*) (cmd + 0x18));
			if (capacity_check != (char*) 0) {
				*(int*) (capacity_check + 0x18) = *(int*) (capacity_check + 0x18) + *(int*) (cmd + 0x1f);
			}
		}
		if (source_dynamic_entity != (short*) 0 && *source_dynamic_entity == 0x1dd) {
			capacity_check = gm_FindSlotById((uint) gm_ActiveTownIndex, (uint) * (ushort*) (cmd + 0x18));
			if (capacity_check != (char*) 0) {
				*(int*) (capacity_check + 0x1c) = *(int*) (capacity_check + 0x1c) + *(int*) (cmd + 0x1f);
			}
		}
	}
	if (*(int*) (cmd + 0x14) != -1) {
		*(int*) (source_object + 7) = *(int*) (source_object + 7) - *(int*) (cmd + 0x1f);
		amount = *(int*) (source_object + 7);
		if (amount <= 0) {
			obj_category = *(g_item_def_table + (uint) * (ushort*) (cmd + 0x18) * 0x41);
			if (obj_category == '\x02' || obj_category == '\x06') {
				if (source_existing_entity != (void*) 0) {
					gm_RemoveObjectWrapper((int) source_existing_entity, (uint) * (ushort*) (cmd + 0x18));
				}
				else {
					return 1;
				}
			}
			else {
				gm_RemoveObjectByType((void**) source_container_ptr, (uint) * (ushort*) (cmd + 0x18));
			}
		}
		if (*(int*) (cmd + 0x23) != 0) {
			gm_AddObjekt(
				*(int*) (source_owner_entity + 2),
				(uint) (unsigned short) g_entity_slot_table[(unsigned char) cmd[0x1e] * 189],
				*(int*) (cmd + 0x1f) * *(int*) (cmd + 0x23)
			);
			if (source_dynamic_entity != (short*) 0) {
				if (*source_dynamic_entity == 0x1db) {
					*(int*) (source_owner_entity + 0xd2) =
						*(int*) (source_owner_entity + 0xd2) + *(int*) (cmd + 0x23) * *(int*) (cmd + 0x1f);
				}
				else if (*source_dynamic_entity == 0x1dc) {
					*(int*) (source_owner_entity + 0xd0) =
						*(int*) (source_owner_entity + 0xd0) + *(int*) (cmd + 0x23) * *(int*) (cmd + 0x1f);
				}
				else {
					goto credit_default_sale_proceeds;
				}
			}
			else {
			credit_default_sale_proceeds:
				*(int*) (source_owner_entity + 0xce) =
					*(int*) (source_owner_entity + 0xce) + *(int*) (cmd + 0x23) * *(int*) (cmd + 0x1f);
			}
		}
	}
	target_id = *(int*) (cmd + 0x10);
	if (target_id != -1) {
		if (dest_game_object != (ushort*) 0) {
			*(int*) (dest_game_object + 7) = *(int*) (dest_game_object + 7) + *(int*) (cmd + 0x1f);
		}
		else {
			int item_id = *(ushort*) (cmd + 0x18);
			char* new_object;
			obj_category = *(g_item_def_table + item_id * 0x41);
			if (obj_category == '\x02' || obj_category == '\x06') {
				if (dest_existing_entity != (char*) 0) {
					dest_game_object = (ushort*) gm_AllocRaum(dest_existing_entity, item_id);
					if (dest_game_object == (ushort*) 0) {
						return 1;
					}
				}
				else {
					return 1;
				}
			}
			else {
				amount = *(int*) (cmd + 0x1f);
				new_object = gm_AllocObjekt(target_id, item_id, amount);
				dest_game_object = (ushort*) new_object;
				if (new_object == (char*) 0) {
					return 1;
				}
				lager = dest_dynamic_entity;
				if (lager != (short*) 0) {
					/* SIZE 0x41 */
					typedef struct sell_item_def {
						char kind;
						char rest[0x40];
					} sell_item_def;
					sell_item_def* item_def = &((sell_item_def*) g_item_def_table)[*(ushort*) (cmd + 0x18)];
					(*(int*) (dest_game_object + 7))++;
					if ((item_def->kind == '\x17' || item_def->kind == '%') &&
						(*dest_dynamic_entity == 0x2a || *dest_dynamic_entity == 0x116) &&
						dest_owner_entity != (short*) 0 &&
						((char) dest_owner_entity[1] == '\x06' || (char) dest_owner_entity[1] == '\a')) {
						*(int*) (dest_game_object + 0xe) = 4;
					}
				}
			}
		}
		memcpy(&cm_LastObjectId, dest_game_object + 1, 4);
		if (*(int*) (cmd + 0x23) != 0 && dest_owner_entity != (short*) 0) {
			gm_SubObjekt(
				*(int*) (dest_owner_entity + 2),
				(uint) (unsigned short) g_entity_slot_table[(unsigned char) cmd[0x1e] * 189],
				*(int*) (cmd + 0x1f) * *(int*) (cmd + 0x23)
			);
			if (dest_dynamic_entity != (short*) 0) {
				if (*dest_dynamic_entity == 0x1db) {
					*(int*) (dest_owner_entity + 0xd0) =
						*(int*) (dest_owner_entity + 0xd0) + *(int*) (cmd + 0x23) * *(int*) (cmd + 0x1f);
					goto notify_local_seller;
				}
				if (*dest_dynamic_entity == 0x1dc) {
					*(int*) (dest_owner_entity + 0xd2) =
						*(int*) (dest_owner_entity + 0xd2) + *(int*) (cmd + 0x23) * *(int*) (cmd + 0x1f);
					goto notify_local_seller;
				}
			}
			*(int*) (dest_owner_entity + 0xcc) =
				*(int*) (dest_owner_entity + 0xcc) + *(int*) (cmd + 0x23) * *(int*) (cmd + 0x1f);
		}
	}
notify_local_seller:
	if (source_dynamic_entity != (short*) 0 && (*source_dynamic_entity == 0x2a || *source_dynamic_entity == 0x116) &&
		source_owner_entity != (short*) 0 && *(int*) (cmd + 0x23) != 0 &&
		*source_owner_entity == (short) gm_LocalPlayerSlot) {
		source_existing_entity = gm_SearchTable67(*(int*) (source_dynamic_entity + 3));
		if (source_existing_entity != (void*) 0) {
			io_FormatTextBuffer(
				log_buffer,
				0x7c,
				14 * (int) *(unsigned char*) source_existing_entity + 0x48e,
				*(int*) (cmd + 0x23)
			);
			d2_ShowStatusBanner(log_buffer);
			sb_PlayVoice(0, "RollenKurz_s_01", 1, 0x3f, 0x7f, 0, 0);
		}
	}
	if (result != (uchar*) 0) {
		*result = 1;
		if (*(int*) (cmd + 0x10) != -1) {
			result[1] = 3;
			*(ushort**) (result + 6) = dest_game_object;
		}
	}
	return 0;
#endif
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

#if defined(REBREW_SERVER)
/*
 * Ghidra decompilation reference:
 * /+
 *    Origin: GAME
 *    Size: 346B
 *    CFlags:
 *    Symbol: _ExMoveObject
 *    Files: DieGildeAddOn/command/command.c * / *
 * int __cdecl cm_ExMoveObjekt(int param_1,char *param_2)
 *
 * {
 *   int iVar1;
 *   int iVar2;
 *   int iVar3;
 *   int *piVar4;
 *   int *piVar5;
 *   uint line;
 *   char *msg;
 *   int iVar6;
 *   void *pvStack_8;
 *   void *pvStack_4;
 *
 *   iVar6 = param_1;
 *   iVar2 = cm_ResolveSpecialEntityId((char *)param_1,*(int *)(param_1 + 0x14));
 *   *(int *)(iVar6 + 0x14) = iVar2;
 *   iVar2 = gm_ResolveEntityById(&pvStack_8,(void **)&param_1,&pvStack_4,iVar2);
 *   if (iVar2 == 0) {
 *     iVar6 = 8;
 *     msg = s_cm_ExMoveObjekt___Invalid__quell_1002d024;
 *     line = 0x30a1;
 *   }
 *   else {
 *     if (pvStack_8 == (void *)0x0) {
 *       if (param_1 == 0) {
 *         piVar4 = (int *)((int)pvStack_4 + 0x178);
 *       }
 *       else {
 *         piVar4 = (int *)(param_1 + 0x14);
 *       }
 *     }
 *     else {
 *       piVar4 = (int *)((int)pvStack_8 + 0x5d);
 *     }
 *     iVar2 = cm_ResolveSpecialEntityId((char *)iVar6,*(int *)(iVar6 + 0x10));
 *     *(int *)(iVar6 + 0x10) = iVar2;
 *     iVar2 = gm_ResolveEntityById(&pvStack_8,(void **)&param_1,&pvStack_4,iVar2);
 *     if (iVar2 == 0) {
 *       iVar6 = 1;
 *       msg = s_cm_ExMoveObjekt___Invalid__ziel__1002cff4;
 *       line = 0x30bd;
 */
/* Round-534: ascending REF VA decl order (R521/R531/R532 mid-pocket lever). */
/* Execution handler: moves an object between inventory slots. Validates the source and destination
 * entities, then calls gm_SubObjekt + gm_AddObjekt. */
int cm_ExProdObjekt(int msg, char* result)
{
	int quantity;
	int loop_count;
	ushort* obj_entry;
	char* recipe;
	int production_cap;
	ushort* material_iter;
	long production_value;
	short* player_entry;
	short* lager;
	char* recipe_def;
	short* owner;
	char* recipe_shift;
	uint recipe_idx;

	*(int*) (msg + 0x1a) = gm_NextEntityId;
	quantity = cm_ResolveSpecialEntityId((char*) msg, *(int*) (msg + 0x10));
	*(int*) (msg + 0x10) = quantity;
	quantity = gm_ResolveEntityById((void**) 0, (void**) &lager, (void**) 0, quantity);
	if (quantity == 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x2f3b,
			"cm_ExProdObjekt() Invalid 'lager_id'",
			1
		);
		return 1;
	}
	if ((*lager != 0x2a) && (*lager != 0x116)) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x2f53,
			"cm_ExProdObjekt() Lager has wrong Type",
			1
		);
		return 1;
	}
	owner = gm_ResolveParentEntity(lager);
	if (owner == (short*) 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x2f6d,
			"cm_ExProdObjekt() Lager hat keinen Besitzer",
			1
		);
		return 1;
	}
	recipe_idx = (uint) * (ushort*) (msg + 0x14);
	quantity = *(int*) (msg + 0x16);
	recipe_shift = g_item_def_table + (recipe_idx << 6);
	recipe_def = recipe_shift + recipe_idx;
	material_iter = (ushort*) (recipe_def + 0x26);
	for (loop_count = 0; loop_count < 4; loop_count++) {
		if (material_iter[4] != 0) {
			obj_entry = (ushort*) gm_QueryEntities(*(int*) (lager + 10), 1, 0, (uint) material_iter[4]);
			if (obj_entry != (ushort*) 0) {
				recipe = (char*) gm_GetMsgField((int) lager, (int) obj_entry);
				if (quantity >= (int) recipe / (int) (uint) *material_iter) {
					recipe = (char*) gm_GetMsgField((int) lager, (int) obj_entry);
					quantity = (int) recipe / (int) (uint) *material_iter;
				}
			}
			else {
				quantity = 0;
			}
		}
		material_iter = material_iter + 1;
	}
	recipe = recipe_def;
	production_cap = gm_eval_SlotVoll(
		(char*) lager,
		(uint) * (ushort*) (msg + 0x14),
		(uint) * (ushort*) (recipe_def + 0x36) * quantity
	);
	production_cap = production_cap / (int) (uint) * (ushort*) (recipe + 0x36);
	if (quantity >= production_cap) {
		quantity = production_cap;
	}
	if (quantity == 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x2fb5,
			"cm_ExProdObjekt(): Nicht gen\374gend Rohstoffe",
			1
		);
		if (result != (char*) 0) {
			result[1] = '\b';
		}
		return 1;
	}
	production_cap = 0;
	material_iter = (ushort*) (recipe_def + 0x2e);
	for (; production_cap < 4; production_cap++, material_iter++) {
		if (*material_iter != 0) {
			obj_entry = (ushort*) gm_QueryEntities(*(int*) (lager + 10), 1, 0, (uint) *material_iter);
			if (obj_entry == (ushort*) 0) {
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOn\\command\\command.c",
					0x2fdd,
					"cm_ExProdObjekt() Rohstoff verschwunden",
					1
				);
				if (result != (char*) 0) {
					result[1] = '\b';
				}
				return 1;
			}
			*(uint*) (obj_entry + 7) = *(int*) (obj_entry + 7) - (uint) material_iter[-4] * quantity;
			recipe = gm_FindSlotById((uint) gm_ActiveTownIndex, (uint) *material_iter);
			if (recipe != (char*) 0) {
				*(uint*) (recipe + 0x14) = *(int*) (recipe + 0x14) + (uint) * (ushort*) (recipe_def + 0x36) * quantity;
			}
			if (*(int*) (obj_entry + 7) == 0) {
				gm_RemoveObjectByType((void**) (lager + 10), (uint) *material_iter);
			}
		}
	}
	material_iter = (ushort*) gm_QueryEntities(*(int*) (lager + 10), 1, 0, (uint) * (ushort*) (msg + 0x14));
	recipe = recipe_def;
	if (material_iter != (ushort*) 0) {
		*(uint*) (material_iter + 7) = *(int*) (material_iter + 7) + (uint) * (ushort*) (recipe_def + 0x36) * quantity;
	}
	else {
		material_iter = (ushort*) gm_AllocObjekt(
			*(int*) (lager + 1),
			(uint) * (ushort*) (msg + 0x14),
			(uint) * (ushort*) (recipe_def + 0x36) * quantity
		);
		if (material_iter == (ushort*) 0) {
			if (result != (char*) 0) {
				result[1] = '\x06';
			}
			return 1;
		}
		if (*lager == 0x2a) {
			*(int*) (material_iter + 7) = *(int*) (material_iter + 7) + 1;
		}
		if (((*recipe == '\x17') || (*recipe == '%')) && ((*lager == 0x2a || (*lager == 0x116))) &&
			(((char) owner[1] == '\x06' || ((char) owner[1] == '\a')))) {
			*(int*) (material_iter + 0xe) = 4;
		}
	}
	production_value = (long) (eval_ObjektPreis2Credits((uint) * (ushort*) (msg + 0x14), 100) * quantity);
	production_cap = gm_EntityAccumulate(lager);
	if (production_cap != 0) {
		*(int*) (production_cap + 0x4d) = *(int*) (production_cap + 0x4d) + (int) production_value;
	}
	recipe = gm_FindSlotById((uint) gm_ActiveTownIndex, (uint) * (ushort*) (msg + 0x14));
	if (recipe != (char*) 0) {
		*(uint*) (recipe + 0x10) = *(int*) (recipe + 0x10) + (uint) * (ushort*) (recipe_def + 0x36) * quantity;
	}
	player_entry = gm_GetEntityTableEntry((char*) owner);
	if (player_entry != (short*) 0) {
		*(int*) (player_entry + 0x12) = *(int*) (player_entry + 0x12) + (int) production_value;
	}
	if ((result != (char*) 0) && ((*result = '\x01', *(int*) (msg + 0x10) != -1))) {
		result[1] = '\x03';
		*(ushort**) (result + 6) = material_iter;
	}
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/*
 * Ghidra decompilation reference:
 * /+
 *    Origin: GAME
 *    Size: 346B
 *    CFlags:
 *    Symbol: _ExMoveObject
 *    Files: DieGildeAddOn/command/command.c * / *
 * int __cdecl cm_ExMoveObjekt(int param_1,char *param_2)
 *
 * {
 *   int iVar1;
 *   int iVar2;
 *   int iVar3;
 *   int *piVar4;
 *   int *piVar5;
 *   uint line;
 *   char *msg;
 *   int iVar6;
 *   void *pvStack_8;
 *   void *pvStack_4;
 *
 *   iVar6 = param_1;
 *   iVar2 = cm_ResolveSpecialEntityId((char *)param_1,*(int *)(param_1 + 0x14));
 *   *(int *)(iVar6 + 0x14) = iVar2;
 *   iVar2 = gm_ResolveEntityById(&pvStack_8,(void **)&param_1,&pvStack_4,iVar2);
 *   if (iVar2 == 0) {
 *     iVar6 = 8;
 *     msg = s_cm_ExMoveObjekt___Invalid__quell_1002d024;
 *     line = 0x30a1;
 *   }
 *   else {
 *     if (pvStack_8 == (void *)0x0) {
 *       if (param_1 == 0) {
 *         piVar4 = (int *)((int)pvStack_4 + 0x178);
 *       }
 *       else {
 *         piVar4 = (int *)(param_1 + 0x14);
 *       }
 *     }
 *     else {
 *       piVar4 = (int *)((int)pvStack_8 + 0x5d);
 *     }
 *     iVar2 = cm_ResolveSpecialEntityId((char *)iVar6,*(int *)(iVar6 + 0x10));
 *     *(int *)(iVar6 + 0x10) = iVar2;
 *     iVar2 = gm_ResolveEntityById(&pvStack_8,(void **)&param_1,&pvStack_4,iVar2);
 *     if (iVar2 == 0) {
 *       iVar6 = 1;
 *       msg = s_cm_ExMoveObjekt___Invalid__ziel__1002cff4;
 *       line = 0x30bd;
 */
/* Round-534: ascending REF VA decl order (R521/R531/R532 mid-pocket lever). */
/* Execution handler: moves an object between inventory slots. Validates the source and destination
 * entities, then calls gm_SubObjekt + gm_AddObjekt. */
/* ADDRESS: GOLD 0x004c78c0 */
/* ADDRESS: GOLDTL 0x004c8460 */
/* ADDRESS: GOLDDETL 0x004b5c40 */
/* ADDRESS: GOLDDE 0x004c78c0 */
int cm_ExProdObjekt(int msg, char* result)
{
	CM_PRODUCTION_ORDER_CMD* packet;
	int quantity;
	int loop_count;
	ushort* obj_entry;
	char* recipe;
	int production_cap;
	ushort* material_iter;
	long production_value;
	ENTITY_TABLE_ENTRY* player_entry;
	OBJECT_INSTANCE* lager;
	char* recipe_def;
	short* owner;
	char* recipe_shift;
	uint recipe_idx;

	packet = (CM_PRODUCTION_ORDER_CMD*) msg;
	if (nt_ClientSocket != -1) {
		gm_NextEntityId = packet->next_entity_id;
	}
	quantity = cm_ResolveSpecialEntityId((char*) msg, packet->building_id);
	packet->building_id = quantity;
	quantity = gm_ResolveEntityById((void**) 0, (void**) &lager, (void**) 0, quantity);
	if (quantity == 0) {
		return 1;
	}
	if ((lager->type.s16 != 0x2a) && (lager->type.s16 != 0x116)) {
		return 1;
	}
	owner = gm_ResolveParentEntity((short*) lager);
	if (owner == (short*) 0) {
		return 1;
	}
	recipe_idx = packet->item_id;
	quantity = packet->amount;
	recipe_shift = g_item_def_table + (recipe_idx << 6);
	recipe_def = recipe_shift + recipe_idx;
	material_iter = (ushort*) (recipe_def + 0x26);
	for (loop_count = 0; loop_count < 4; loop_count++) {
		if (material_iter[4] != 0) {
			obj_entry = (ushort*) gm_QueryEntities(lager->children, 1, 0, (uint) material_iter[4]);
			if (obj_entry != (ushort*) 0) {
				recipe = (char*) gm_GetMsgField((int) lager, (int) obj_entry);
				if (quantity >= (int) recipe / (int) (uint) *material_iter) {
					recipe = (char*) gm_GetMsgField((int) lager, (int) obj_entry);
					quantity = (int) recipe / (int) (uint) *material_iter;
				}
			}
			else {
				quantity = 0;
			}
		}
		material_iter = material_iter + 1;
	}
	recipe = recipe_def;
	production_cap =
		gm_eval_SlotVoll((char*) lager, (uint) packet->item_id, (uint) * (ushort*) (recipe_def + 0x36) * quantity);
	production_cap = production_cap / (int) (uint) * (ushort*) (recipe + 0x36);
	if (quantity >= production_cap) {
		quantity = production_cap;
	}
	if (quantity == 0) {
		if (result != (char*) 0) {
			result[1] = '\b';
		}
		return 1;
	}
	production_cap = 0;
	material_iter = (ushort*) (recipe_def + 0x2e);
	for (; production_cap < 4; production_cap++, material_iter++) {
		if (*material_iter != 0) {
			obj_entry = (ushort*) gm_QueryEntities(lager->children, 1, 0, (uint) *material_iter);
			if (obj_entry == (ushort*) 0) {
				if (result != (char*) 0) {
					result[1] = '\b';
				}
				return 1;
			}
			*(uint*) (obj_entry + 7) = *(int*) (obj_entry + 7) - (uint) material_iter[-4] * quantity;
			recipe = gm_FindSlotById(gm_ActiveTownIndex, *material_iter);
			if (recipe != (char*) 0) {
				*(uint*) (recipe + 0x14) = *(int*) (recipe + 0x14) + (uint) * (ushort*) (recipe_def + 0x36) * quantity;
			}
			if (*(int*) (obj_entry + 7) == 0) {
				gm_RemoveObjectByType((void**) (((short*) lager) + 10), *material_iter);
			}
		}
	}
	material_iter = (ushort*) gm_QueryEntities(lager->children, 1, 0, (uint) packet->item_id);
	recipe = recipe_def;
	if (material_iter != (ushort*) 0) {
		*(uint*) (material_iter + 7) = *(int*) (material_iter + 7) + (uint) * (ushort*) (recipe_def + 0x36) * quantity;
	}
	else {
		material_iter = (ushort*) gm_AllocObjekt(
			lager->entity_id.s32,
			(uint) packet->item_id,
			(uint) * (ushort*) (recipe_def + 0x36) * quantity
		);
		if (material_iter == (ushort*) 0) {
			if (result != (char*) 0) {
				result[1] = '\x06';
			}
			return 1;
		}
		if (lager->type.s16 == 0x2a) {
			*(int*) (material_iter + 7) = *(int*) (material_iter + 7) + 1;
		}
		if (((*recipe == '\x17') || (*recipe == '%')) && ((lager->type.s16 == 0x2a || (lager->type.s16 == 0x116))) &&
			(((char) owner[1] == '\x06' || ((char) owner[1] == '\a')))) {
			*(int*) (material_iter + 0xe) = 4;
		}
	}
	production_value = (eval_ObjektPreis2Credits((uint) packet->item_id, 100) * quantity);
	production_cap = gm_EntityAccumulate(lager);
	if (production_cap != 0) {
		*(int*) (production_cap + 0x4d) = *(int*) (production_cap + 0x4d) + (int) production_value;
	}
	recipe = gm_FindSlotById(gm_ActiveTownIndex, packet->item_id);
	if (recipe != (char*) 0) {
		*(uint*) (recipe + 0x10) = *(int*) (recipe + 0x10) + (uint) * (ushort*) (recipe_def + 0x36) * quantity;
	}
	player_entry = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) owner);
	if (player_entry != 0) {
		player_entry->f_24 = player_entry->f_24 + (int) production_value;
	}
	if ((result != (char*) 0) && ((*result = '\x01', packet->building_id != -1))) {
		result[1] = '\x03';
		*(ushort**) (result + 6) = material_iter;
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

#endif

#if defined(REBREW_SERVER)
int cm_ExMoveObjekt(int cmd, char* result)
{
	int object_id;
	void* ent_a;
	void* ent_c;
	int entity_or_node;
	int* src_list;
	int* dst_list;
	int prev;

	object_id = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x14));
	*(int*) (cmd + 0x14) = object_id;
	if (gm_ResolveEntityById(&ent_a, (void**) &entity_or_node, &ent_c, object_id) == 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x30a1,
			"cm_ExMoveObjekt() Invalid 'quell_besitzer_id'",
			8
		);
		return 1;
	}

	if (ent_a != (void*) 0x0) {
		src_list = (int*) ((char*) ent_a + 0x5d);
	}
	else if (entity_or_node != 0) {
		src_list = (int*) (entity_or_node + 0x14);
	}
	else {
		src_list = (int*) ((char*) ent_c + 0x178);
	}

	object_id = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x10));
	*(int*) (cmd + 0x10) = object_id;
	if (gm_ResolveEntityById(&ent_a, (void**) &entity_or_node, &ent_c, object_id) == 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x30bd,
			"cm_ExMoveObjekt() Invalid 'ziel_besitzer_id'",
			1
		);
		return 1;
	}

	if (ent_a != (void*) 0x0) {
		dst_list = (int*) ((char*) ent_a + 0x5d);
	}
	else if (entity_or_node != 0) {
		dst_list = (int*) (entity_or_node + 0x14);
	}
	else {
		dst_list = (int*) ((char*) ent_c + 0x178);
	}

	object_id = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x18));
	*(int*) (cmd + 0x18) = object_id;

	prev = 0;
	entity_or_node = *src_list;
	while (entity_or_node != 0) {
		if (*(int*) (entity_or_node + 2) == object_id) {
			if (prev == 0) {
				*src_list = *(int*) (entity_or_node + 0x3f);
			}
			else {
				*(int*) (prev + 0x3f) = *(int*) (entity_or_node + 0x3f);
			}
			break;
		}
		prev = entity_or_node;
		entity_or_node = *(int*) (entity_or_node + 0x3f);
	}

	if (entity_or_node == 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x30f9,
			"cm_ExMoveObjekt() Object not found at source",
			8
		);
		return 1;
	}

	*(int*) (entity_or_node + 6) = *(int*) (cmd + 0x10);
	*(int*) (entity_or_node + 0x3f) = *dst_list;
	*dst_list = entity_or_node;

	if (result != (char*) 0x0) {
		*result = '\x01';
	}

	return 0;
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004c7c30 */
/* ADDRESS: GOLDTL 0x004c87d0 */
/* ADDRESS: GOLDDETL 0x004b5fb0 */
/* ADDRESS: GOLDDE 0x004c7c30 */
int cm_ExMoveObjekt(CM_MOVE_OBJECT_CMD* command, char* result)
{
	char* dyn;
	char* stat;
	OBJECT_INSTANCE* exist;
	char** src;
	char** dst;
	OBJECT_INSTANCE* prev;
	int key;

	command->source_owner_id = cm_ResolveSpecialEntityId((char*) command, command->source_owner_id);
	if (gm_ResolveEntityById((void**) (&dyn), (void**) (&exist), (void**) (&stat), command->source_owner_id) == 0) {
		return 1;
	}
	if (dyn != 0) {
		src = (char**) (dyn + 0x5d);
	}
	else if (exist != 0) {
		src = (char**) &exist->children;
	}
	else {
		src = (char**) (stat + 0x178);
	}
	command->destination_owner_id = cm_ResolveSpecialEntityId((char*) command, command->destination_owner_id);
	if (gm_ResolveEntityById((void**) (&dyn), (void**) (&exist), (void**) (&stat), command->destination_owner_id) ==
		0) {
		return 1;
	}
	if (dyn != 0) {
		dst = (char**) (dyn + 0x5d);
	}
	else if (exist != 0) {
		dst = (char**) &exist->children;
	}
	else {
		dst = (char**) (stat + 0x178);
	}
	key = cm_ResolveSpecialEntityId((char*) command, command->object_id);
	command->object_id = key;
	prev = 0;
	for (exist = (OBJECT_INSTANCE*) *src; exist != 0; exist = (OBJECT_INSTANCE*) exist->next) {
		if (exist->entity_id.s32 == key) {
			if (prev == 0) {
				*src = exist->next;
			}
			else {
				prev->next = exist->next;
			}
			break;
		}
		prev = exist;
	}
	if (exist == 0) {
		return 1;
	}
	exist->parent_entity_id.s32 = command->destination_owner_id;
	exist->next = *dst;
	*dst = (char*) exist;
	if (result != 0) {
		result[0] = 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004c7d80 */
/* ADDRESS: GOLDTL 0x004c8920 */
/* ADDRESS: GOLDDETL 0x004b6100 */
/* ADDRESS: GOLDDE 0x004c7d80 */
int cm_ExClearStorageSlot(CM_CLEAR_STORAGE_SLOT_CMD* request, char* result)
{
	OBJECT_INSTANCE* container_object;
	OBJECT_INSTANCE* stored_object;

	request->entity_id = cm_ResolveSpecialEntityId((char*) request, request->entity_id);
	if (gm_ResolveEntityById(0, (void**) (&container_object), 0, request->entity_id) == 0) {
		return 1;
	}
	if (container_object->type.s16 != 0x2a && container_object->type.s16 != 0x116) {
		return 1;
	}
	stored_object = (OBJECT_INSTANCE*) gm_QueryEntities(container_object->children, 1, 0, request->item_id);
	if (stored_object == 0) {
		return 1;
	}
	if (stored_object->quantity != 1) {
		return 1;
	}
	gm_RemoveObjectByType((void**) &container_object->children, request->item_id);
	if (result != 0) {
		*result = 1;
	}
	return 0;
}

#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* ADDRESS: GOLDTL 0x004c89c0 */
/* ADDRESS: GOLDDETL 0x004b61a0 */
/* ADDRESS: GOLDDE 0x004c7e20 */
/* ADDRESS: GOLD 0x004c7e20 */
int cm_ExAllocObjektCmd(char* packet, char* response)
{
	char* object;
	int parentId;

	if (*&nt_ClientSocket != -1) {
		gm_NextEntityId = *(int*) (packet + 0x35);
	}
	parentId = cm_ResolveSpecialEntityId(packet, *(int*) (packet + 0x10));
	*(int*) (packet + 0x10) = parentId;
	object = gm_AllocObjekt(parentId, *(unsigned short*) (packet + 0x14), 1);
	if (object == 0) {
		return 1;
	}
	cm_LastObjectId = ((OBJECT_INSTANCE*) object)->entity_id.s32;
	memcpy(object + 0x1c, packet + 0x16, 0x1f);
	if (response != 0) {
		*response = 1;
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

/* ADDRESS: GOLDDETL 0x004b6210 */
/* ADDRESS: GOLD 0x004c7e90 */
/* ADDRESS: GOLDTL 0x004c8a30 */
/* ADDRESS: GOLDDE 0x004c7e90 */
int cm_ApplyFieldDeltaPacket(unsigned char* msg, char* done)
{
	char* object_record;
	char* entity_slot;
	int resolved_entity_id;
	unsigned int i;
	unsigned char* field_descriptor;
	char* base;
	char* destination;
	int type;
	int value_count;
	unsigned int value_index;
	unsigned int field_offset;

	resolved_entity_id = cm_ResolveSpecialEntityId((char*) msg, *(int*) (msg + 0x10));
	{
		char* building_record;

		if (gm_ResolveEntityById(
				(void**) (&building_record),
				(void**) (&object_record),
				(void**) (&entity_slot),
				resolved_entity_id
			) == 0) {
			return 1;
		}
		*(int*) (msg + 0x10) = resolved_entity_id;
		if (building_record != 0) {
			base = building_record;
		}
		else if (object_record != 0) {
			base = object_record;
		}
		else {
			base = entity_slot;
		}
	}
	field_descriptor = msg + 0x15;
	for (i = 0; i < msg[0x14]; i++) {
		type = (signed char) *field_descriptor++;
		value_count = (signed char) *field_descriptor++;
		field_offset = *(unsigned short*) field_descriptor;
		field_descriptor += 2;
		destination = base + field_offset;
		switch (type) {
		case 1:
			for (value_index = 0; value_index < (unsigned int) value_count; value_index++) {
				*destination += *field_descriptor;
				field_descriptor++;
				destination++;
			}
			break;
		case 2:
			for (value_index = 0; value_index < (unsigned int) value_count; value_index++) {
				*(short*) destination += *(short*) field_descriptor;
				field_descriptor += 2;
				destination += 2;
			}
			break;
		case 4:
			for (value_index = 0; value_index < (unsigned int) value_count; value_index++) {
				*(int*) destination += *(int*) field_descriptor;
				field_descriptor += 4;
				destination += 4;
			}
			break;
		}
	}
	if (done != 0) {
		*done = 1;
	}
	return 0;
}

#endif
/* Execution handler: clears an inventory slot of a warehouse-like
 * entity.  Resolves the entity, verifies the slot holds a movable
 * object type, then removes it via gm_RemoveObjectByType.
 *
 * Byte-match note: same Finding 7-family allocator fixed-point as the
 * other resolve-with-&cmd handlers; the reference keeps the short*
 * base in esi and folds `mov [esi+0x10],eax`, passing &cmd in the
 * middle of gm_ResolveEntityById(0, &cmd, 0, field); every C shape
 * either CSE-hoists `lea esi,[eax+0x10]` (extra edi push, archived docs/
 * msvc6-allocator.md Finding 42) or reloads the param from its home
 * slot for the store.  The remainder (type checks, query call,
 * remove call, result-byte store) matches structurally with cascaded
 * register-role swaps (dx/cx, eax/edx). */
#if defined(REBREW_SERVER)
int cm_ExClearLagerslot(short* cmd, uchar* result)
{
	int field;
	short* resolved;
	unsigned short* query_result;

	field = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 8));
	*(int*) (cmd + 8) = field;
	field = gm_ResolveEntityById(0, (void**) &resolved, 0, field);
	if (field == 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x314b,
			"cm_ExClearLagerslot() Invalid 'LagerId'",
			1
		);
		return 1;
	}
	if ((*resolved == 0x2a) || (*resolved == 0x116)) {
		query_result = gm_QueryEntities(*(int*) ((char*) resolved + 0x14), 1, 0, (uint) (ushort) cmd[0x14 / 2]);
		if (query_result == 0) {
			return 1;
		}
		if (*(int*) (query_result + 7) != 1) {
			return 1;
		}
		gm_RemoveObjectByType((void**) ((char*) resolved + 0x14), (uint) (ushort) cmd[0x14 / 2]);
		if (result != 0) {
			*result = 1;
		}
		return 0;
	}
	LogMessageInternal(
		"D:\\Develop\\DieGildeAddOn\\command\\command.c",
		0x3155,
		"cm_ExClearLagerslot() Lager has no reserved Slots",
		1
	);
	return 1;
}
#endif

/* Execution handler: allocates a new object in an entity's
 * inventory via gm_AllocObjekt. Takes entity ID from cmd+0x10
 * and object parameters from the command payload. */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000d710 */
int cm_ExAllocObjekt(int cmd, char* result)
{
	int resolved_entity_id;
	char* game_obj;
	char* entity;
	unsigned int slot_idx;

	*(int*) (cmd + 0x35) = gm_NextEntityId;
	resolved_entity_id = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x10));
	*(int*) (cmd + 0x10) = resolved_entity_id;
	game_obj = gm_AllocObjekt(resolved_entity_id, (unsigned int) *(unsigned short*) (cmd + 0x14), 1);
	if (game_obj == (char*) 0) {
		return 1;
	}
	slot_idx = (unsigned int) *(unsigned char*) (cmd + 3);
	*(int*) (srv_ConnectionSlots + slot_idx * 0x264264 + 0x264208) = *(int*) (game_obj + 2);
	entity = game_obj + 0x1c;
	memcpy(entity, (char*) cmd + 0x16, 0x1f);
	if (result != (char*) 0) {
		*result = '\x01';
	}
	return 0;
}
#endif

/* Execution handler: applies a batch of attribute deltas to an entity. Resolves the entity, then
 * walks the payload's field descriptors (kind/value-count/offset) and adds each value sequence to
 * the entity's memory at the given sizes (1/2/4).
 *
 * Byte-match note: the head matches the reference's resolved out-param pattern (a separate
 * `resolved` variable keeps cmd in the base register and folds the pre-resolve field store `mov
 * [ebp+0x10],esi`). Reading the descriptor with post-increments and a single `+= 2`, not an
 * interleaved `puVar5` alias, reproduces the reference's `inc/inc/mov cx,[reg]/add reg,2` schedule.
 *
 * The field offset decides the descriptor-cursor/destination register pair (eax/ecx): reading it
 * into `off`, bumping `src`, and only then forming `dst2 = entity + off` puts the cursor in eax and
 * the destination in ecx as in the original. Folding the offset load into `dst2 = entity +
 * *(unsigned short*) src` swaps them. */
#if defined(REBREW_SERVER)
int cm_ExChangeAttribute(int cmd, char* result)
{
	void* entity_or_node;
	void* ent_c;
	int resolved;
	char* entity;
	char* src;
	char* dst2;
	int base;
	int field;
	int ok;
	int size;
	unsigned int n;
	unsigned int i;
	unsigned int off;

	base = cmd;
	field = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x10));
	ok = gm_ResolveEntityById((void**) &resolved, &entity_or_node, &ent_c, field);
	if (ok == 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x31f7,
			"cm_ExChangeAttribute() Invalid Id",
			1
		);
		return 1;
	}
	*(int*) (base + 0x10) = field;
	if (resolved != 0) {
		entity = (char*) resolved;
	}
	else if (entity_or_node != 0) {
		entity = (char*) entity_or_node;
	}
	else {
		entity = (char*) ent_c;
	}
	src = (char*) (base + 0x15);
	i = 0;
	if (*(unsigned char*) (base + 0x14) > 0) {
		do {
			size = *(signed char*) src++;
			n = *(signed char*) src++;
			off = *(unsigned short*) src;
			src += 2;
			dst2 = entity + off;
			switch (size) {
			case 1:
				while (n > 0) {
					*dst2 += *src;
					src++;
					dst2++;
					n--;
				}
				break;
			case 2:
				while (n > 0) {
					*(short*) dst2 += *(short*) src;
					src += 2;
					dst2 += 2;
					n--;
				}
				break;
			case 4:
				while (n > 0) {
					*(int*) dst2 += *(int*) src;
					src += 4;
					dst2 += 4;
					n--;
				}
				break;
			}
			i++;
		} while (i < (unsigned int) *(unsigned char*) (base + 0x14));
	}
	if (result != 0) {
		*result = 1;
	}
	return 0;
}
#endif

#if defined(REBREW_SERVER)
/* Command handler: applies attribute updates to a game entity. Resolves the entity by the ID at
 * packet offset 0x10, then iterates over the field descriptors from offset 0x15. Each contains
 * fieldSize (1/2/4 bytes), count, and a 16-bit offset into the entity struct; 'count' elements of
 * that size are copied from the command buffer to that offset. Sets *param_2 = 1 on success (if
 * non-null). Returns 1 on invalid entity ID.
 *
 * Shape follows the byte-matching sibling cm_ExChangeAttribute (0x1000e7d0): a separate `resolved`
 * out-param variable keeps cmd in the base register, and the pre-resolve field store is emitted
 * after the resolve call. */
int cm_ExSetAttribute(int cmd, char* result)
{
	void* entity_or_node;
	void* ent_c;
	int resolved;
	char* entity;
	char* src;
	char* dst2;
	int base;
	int field;
	int ok;
	int size;
	unsigned int n;
	unsigned int i;
	unsigned int off;

	base = cmd;
	field = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x10));
	*(int*) (base + 0x10) = field;
	ok = gm_ResolveEntityById((void**) &resolved, &entity_or_node, &ent_c, field);
	if (ok == 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x32ed,
			"cm_ExSetAttribute() Invalid Id",
			1
		);
		return 1;
	}
	if (resolved != 0) {
		entity = (char*) resolved;
	}
	else if (entity_or_node != 0) {
		entity = (char*) entity_or_node;
	}
	else {
		entity = (char*) ent_c;
	}
	src = (char*) (base + 0x15);
	i = 0;
	if (*(unsigned char*) (base + 0x14) > 0) {
		do {
			size = *(signed char*) src++;
			n = *(signed char*) src++;
			off = *(unsigned short*) src;
			src += 2;
			dst2 = entity + off;
			switch (size) {
			case 1:
				while (n > 0) {
					*dst2 = *src;
					dst2++;
					src++;
					n--;
				}
				break;
			case 2:
				while (n > 0) {
					*(short*) dst2 = *(short*) src;
					src += 2;
					dst2 += 2;
					n--;
				}
				break;
			case 4:
				while (n > 0) {
					*(int*) dst2 = *(int*) src;
					src += 4;
					dst2 += 4;
					n--;
				}
				break;
			}
			i++;
		} while (i < (unsigned int) *(unsigned char*) (base + 0x14));
	}
	if (result != 0) {
		*result = 1;
	}
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
/* Command handler: applies attribute updates to a game entity. Resolves the entity by the ID at
 * packet offset 0x10, then iterates over the field descriptors from offset 0x15. Each contains
 * fieldSize (1/2/4 bytes), count, and a 16-bit offset into the entity struct; 'count' elements of
 * that size are copied from the command buffer to that offset. Sets *param_2 = 1 on success (if
 * non-null). Returns 1 on invalid entity ID.
 *
 * Shape follows the byte-matching sibling cm_ExChangeAttribute (0x1000e7d0): a separate `resolved`
 * out-param variable keeps cmd in the base register, and the pre-resolve field store is emitted
 * after the resolve call. */
/* ADDRESS: GOLDTL 0x004c8b10 */
/* ADDRESS: GOLD 0x004c7f70 */
/* ADDRESS: GOLDDETL 0x004b62f0 */
/* ADDRESS: GOLDDE 0x004c7f70 */
int cm_ExSetAttribute(char* x, char* out)
{
	char* e1;
	char* e2;
	char* e3;
	char* p;
	char* q;
	char* d;
	int v;
	unsigned int i;
	unsigned int j;
	int type;
	int n;

	v = cm_ResolveSpecialEntityId((char*) x, *(int*) (x + 0x10));
	*(int*) (x + 0x10) = v;
	if (gm_ResolveEntityById((void**) (&e1), (void**) (&e2), (void**) (&e3), v) == 0) {
		return 1;
	}
	p = e1 != 0 ? e1 : (e2 != 0 ? e2 : e3);
	q = x + 0x15;
	for (i = 0; i < (unsigned char) x[0x14]; i++) {
		type = *q++;
		n = *q++;
		d = p + *(unsigned short*) q;
		q += 2;
		switch (type) {
		case 1:
			for (j = 0; j < (unsigned int) n; j++) {
				*d = *q;
				d++;
				q++;
			}
			break;
		case 2:
			for (j = 0; j < (unsigned int) n; j++) {
				*(short*) d = *(short*) q;
				d += 2;
				q += 2;
			}
			break;
		case 4:
			for (j = 0; j < (unsigned int) n; j++) {
				*(int*) d = *(int*) q;
				d += 4;
				q += 4;
			}
			break;
		}
	}
	if (out != 0) {
		*out = 1;
	}
	return 0;
}

#endif

#if defined(REBREW_SERVER)
/* Execution handler: modifies a character's desire/need stat.
 * Resolves the entity, then adds each float delta from the command
 * payload to the corresponding stat slot, clamping to
 * [0.0, 1000.0].
 *
 * Byte-match note: RELOC, 214/214.  Four shapes are load-bearing:
 *   1. Address the slot by byte offset off `resolved` rather than
 *      caching a `float*`.  `resolved` is address-taken, so the target
 *      reloads it per use and addresses as [ecx+reg] with the scaled
 *      offset in ecx (`lea ecx,[eax+eax*2+0x24]` + `shl ecx,2`).
 *   2. Load the payload float into a local before computing the
 *      offset.  That emits `fld [edx]` ahead of `fadd [ecx+eax]`,
 *      matching the target; `STAT(off) += *(float*)src` inline instead
 *      emits `fld [slot]` + `fadds -4(src)` in the other order.
 *   3. Spell the clamp as an explicit goto chain over a `double` join
 *      temp, with the two early tests jumping forward to the shared
 *      min-recheck block and the max-const block placed between them
 *      and the store.  That is the target's own layout: it falls
 *      through the second test into the min recheck and reaches the
 *      1000.0 load only by the `je` taken from that test.
 *   4. Both early tests must branch to the same label.  Any expression
 *      form of the same predicate (`||` with a nested ternary, its De
 *      Morgan dual, `&&` with the bounds negated, `>=` compares,
 *      operand-swapped `||`, if/else with a `float` or `double` join
 *      temp, goto layouts placing the max block last) leaves msvc6 free
 *      to pick its own block order and lands on 188/214 at the exact
 *      214-byte size, with the two branch polarities inverted.  Only
 *      the goto chain below pins the order.
 *
 * Note the symbol names are reversed relative to their values: the
 * constant at 0x10025698 (0.0) is 0.0 and 0x10025690
 * (1000.0) is 1000.0. */
int cm_ExChangeDesire(uchar* cmd, uchar* result)
{
	int field;
	int ok;
	int resolved;
	int idx;
	int i;
	int off;
	uchar* src;
	float delta;
	double clamped;

	field = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x10));
	*(int*) (cmd + 0x10) = field;
	ok = gm_ResolveEntityById(0, 0, (void**) &resolved, field);
	if (ok == 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x33af,
			"cm_ExChangeDesire() Invalid Id",
			1
		);
		return 1;
	}
	src = (uchar*) (cmd + 0x15);
	i = 0;
	if (*(uchar*) (cmd + 0x14) > 0) {
		do {
			idx = *src;
			src++;
			delta = *(float*) src;
			off = (idx * 3 + 0x24) * 4;
			src += 4;
			STAT(off) += delta;
			if (STAT(off) < 0.0) {
				goto pick;
			}
			if (STAT(off) < 1000.0) {
				goto pick;
			}
			clamped = 1000.0;
			goto store;
		pick:
			if (STAT(off) < 0.0) {
				clamped = 0.0;
				goto store;
			}
			clamped = STAT(off);
		store:
			STAT(off) = (float) clamped;
			i++;
		} while (i < (unsigned int) *(uchar*) (cmd + 0x14));
	}
	if (result != 0) {
		*result = 1;
	}
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004c8bf0 */
/* ADDRESS: GOLD 0x004c8050 */
/* ADDRESS: GOLDDETL 0x004b63d0 */
/* ADDRESS: GOLDDE 0x004c8050 */
int cm_ExChangeDesire(char* x, char* out)
{
	char* e;
	unsigned char* q;
	int k;
	unsigned int i;

	*(int*) (x + 0x10) = cm_ResolveSpecialEntityId((char*) x, *(int*) (x + 0x10));
	if (gm_ResolveEntityById(0, 0, (void**) (&e), *(int*) (x + 0x10)) == 0) {
		return 1;
	}
	q = (unsigned char*) x + 0x15;
	for (i = 0; i < (unsigned char) x[0x14]; i++) {
		k = *q;
		q++;
		((tri12*) (e + 0x90))[k].a += *(float*) q;
		q += 4;
		((tri12*) (e + 0x90))[k].a = (float) (MIN(MAX(((tri12*) (e + 0x90))[k].a, 0.0), 1000.0));
	}
	if (out != 0) {
		*out = 1;
	}
	return 0;
}

/* command.h declares cm_ResolveSpecialEntityId(int, int) under
 * #ifndef REBREW_SERVER; this TU's (char*, int) view matches its call
 * site and stays valid for server compilation. */
/* ADDRESS: GOLD 0x004c8110 */
/* ADDRESS: GOLDTL 0x004c8cb0 */
/* ADDRESS: GOLDDETL 0x004b6490 */
/* ADDRESS: GOLDDE 0x004c8110 */
int cm_ExModifyEntityFieldBits(char* x, char* out)
{
	char* e1;
	char* e2;
	char* e3;
	char* p;

	*(int*) (x + 0x10) = cm_ResolveSpecialEntityId(x, *(int*) (x + 0x10));
	if (gm_ResolveEntityById((void**) (&e1), (void**) (&e2), (void**) (&e3), *(int*) (x + 0x10)) == 0) {
		return 1;
	}
	p = e1 != 0 ? e1 : (e2 != 0 ? e2 : e3);
	p += *(int*) (x + 0x14);
	switch (*(int*) (x + 0x18)) {
	case 1:
		*p &= ~x[0x20];
		*p |= x[0x1c];
		break;
	case 2:
		*(short*) p &= ~*(short*) (x + 0x20);
		*(short*) p |= *(short*) (x + 0x1c);
		break;
	case 4:
		*(int*) p &= ~*(int*) (x + 0x20);
		*(int*) p |= *(int*) (x + 0x1c);
		break;
	}
	if (out != 0) {
		*out = 1;
	}
	return 0;
}

#endif
/* Execution handler: modifies a bit-field on an entity. Resolves the entity, then sets/clears bits
 * at the command-specified offset with the given size (1/2/4 bytes), mask and value.
 *
 * Byte-match note (RELOC, 208/208): three shapes are load-bearing. The `+ [base+0x14]` add is
 * hoisted out of the three-way select and applied once at the merge, matching the target's single
 * `mov ecx,[esi+0x14]; add eax,ecx`. The select must assign puVar3 itself; a separate `char* sel`
 * local scored 202/208 with the pointer stuck in ecx instead of eax. The size-1 and size-4 blocks
 * re-read through the pointer for the `or`; caching the masked value in a local costs one
 * instruction each and scored 126/208. */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000da10 */
int cm_ExChangeBits(int cmd, char* result)
{
	void* ent_a;
	void* ent_c;
	int resolved;
	unsigned int* node_ptr;
	int base;
	int field;
	int size;

	base = cmd;
	field = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x10));
	*(int*) (cmd + 0x10) = field;
	field = gm_ResolveEntityById((void**) &resolved, &ent_a, &ent_c, field);
	if (field == 0) {
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\command.c", 0x340d, "cm_ExChangeBits() Invalid Id", 1);
		return 1;
	}
	/* The offset add is hoisted out of the select: the target picks the
	 * base pointer in eax, then adds [esi+0x14] once at the merge point. */
	if (resolved != 0) {
		node_ptr = (unsigned int*) resolved;
	}
	else if (ent_a != 0) {
		node_ptr = (unsigned int*) ent_a;
	}
	else {
		node_ptr = (unsigned int*) ent_c;
	}
	node_ptr = (unsigned int*) ((char*) node_ptr + *(int*) (base + 0x14));
	size = *(int*) (base + 0x18);
	switch (size) {
	case 1:
		*(unsigned char*) node_ptr = *(unsigned char*) node_ptr & (unsigned char) ~*(unsigned char*) (base + 0x20);
		*(unsigned char*) node_ptr = (unsigned char) (*(unsigned char*) (base + 0x1c) | *(unsigned char*) node_ptr);
		break;
	case 2:
		*(unsigned short*) node_ptr = *(unsigned short*) node_ptr & (unsigned short) ~*(unsigned short*) (base + 0x20);
		*(unsigned short*) node_ptr = (unsigned short) (*(unsigned short*) (base + 0x1c) | *(unsigned short*) node_ptr);
		break;
	case 4:
		*node_ptr = *node_ptr & ~*(unsigned int*) (base + 0x20);
		*node_ptr = *(unsigned int*) (base + 0x1c) | *node_ptr;
		break;
	}
	if (result != 0) {
		*result = 1;
	}
	return 0;
}
#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004c81d0 */
/* ADDRESS: GOLDTL 0x004c8d70 */
/* ADDRESS: GOLDDETL 0x004b6550 */
/* ADDRESS: GOLDDE 0x004c81d0 */
int cm_ClientExChangeFloat(char* m, char* out)
{
	void* dyn;
	void* ex;
	void* st;
	char* p;

	*(int*) (m + 0x10) = cm_ResolveSpecialEntityId((char*) m, *(int*) (m + 0x10));
	if (gm_ResolveEntityById(&dyn, &ex, &st, *(int*) (m + 0x10)) == 0) {
		return 1;
	}
	p = st;
	if (p == 0) {
		p = ex;
	}
	if (p == 0) {
		p = dyn;
	}
	p += *(int*) (m + 0x14);
	*(float*) p += *(float*) (m + 0x18);
	if (out != 0) {
		*out = 1;
	}
	return 0;
}

/* Updates one slot's relation matrix for the given update kind and mode.
 * Native body: 889 bytes at 0x004c8de0. */
/* ADDRESS: GOLD 0x004c8240 */
/* ADDRESS: GOLDTL 0x004c8de0 */
/* ADDRESS: GOLDDETL 0x004b65c0 */
/* ADDRESS: GOLDDE 0x004c8240 */
int cm_ExUpdateRelationMatrix(int* packet_words, unsigned char* changed)
{
	CM_RELATION_MATRIX_CMD* cmd;
	char* target_delta_cell;
	int row_index;
	int column_index;
	int source_entity_id;
	int target_entity_id;
	unsigned int lookup_slot_index;
	unsigned int target_slot_index;
	unsigned int mode;
	int kind;
	int excluded_entity_id;
	int relation_value;
	int upper_threshold;
	int lower_threshold;
	int upper_adjustment;
	int lower_adjustment;

	cmd = (CM_RELATION_MATRIX_CMD*) packet_words;
	source_entity_id = cm_ResolveSpecialEntityId((char*) cmd, cmd->source_id);
	cmd->source_id = source_entity_id;
	target_entity_id = cm_ResolveSpecialEntityId((char*) cmd, cmd->target_id);
	cmd->target_id = target_entity_id;
	kind = cmd->kind;

	if (kind == 4) {
		mode = (unsigned int) cmd->mode <= 0 ? 0 : (unsigned int) cmd->mode >= 4 ? 4 : cmd->mode;
		/* NOLINTNEXTLINE(bugprone-branch-clone): the native code has these equal branches */
		if (mode <= 0) {
			upper_threshold = 0x64;
			lower_threshold = -0x4b;
			upper_adjustment = -5;
			lower_adjustment = 0xb;
		}
		else if (mode == 4) {
			upper_threshold = 0x28;
			lower_threshold = -0x73;
			upper_adjustment = -0x14;
			lower_adjustment = 3;
		}
		else if (mode == 3) {
			upper_threshold = 0x37;
			lower_threshold = -0x69;
			upper_adjustment = -0x10;
			lower_adjustment = 5;
		}
		else if (mode == 2) {
			upper_threshold = 0x46;
			lower_threshold = -0x5f;
			upper_adjustment = -0xc;
			lower_adjustment = 7;
		}
		else if (mode == 1) {
			upper_threshold = 0x55;
			lower_threshold = -0x55;
			upper_adjustment = -8;
			lower_adjustment = 9;
		}
		else {
			upper_threshold = 0x64;
			lower_threshold = -0x4b;
			upper_adjustment = -5;
			lower_adjustment = 0xb;
		}
		for (row_index = 0; row_index < 0x300; row_index++) {
			for (column_index = 0; column_index < 0x300; column_index++) {
				relation_value = (signed char) gm_EntityRelationMatrix[row_index][column_index];
				if (row_index != column_index &&
					((ENTITY_RECORD*) gm_EntitySlotTable)[row_index].entity_index != 0xffff &&
					((ENTITY_RECORD*) gm_EntitySlotTable)[column_index].entity_index != 0xffff) {
					if (relation_value > upper_threshold) {
						relation_value += upper_adjustment;
					}
					else if (relation_value < lower_threshold) {
						relation_value += lower_adjustment;
					}
					relation_value = REL_MIN(REL_MAX(relation_value, -0x7f), 0x7f);
					gm_EntityRelationMatrix[row_index][column_index] = (signed char) relation_value;
				}
			}
		}
	}
	else {
		for (lookup_slot_index = 0; lookup_slot_index < 0x300; lookup_slot_index++) {
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[lookup_slot_index].entity_id == target_entity_id) {
				break;
			}
		}
		if (lookup_slot_index >= 0x300 ||
			((ENTITY_RECORD*) gm_EntitySlotTable)[lookup_slot_index].entity_index == 0xffff) {
			return 1;
		}
		if (kind == 3) {
			excluded_entity_id = ((ENTITY_RECORD*) gm_EntitySlotTable)[lookup_slot_index].relationship_id;
			for (row_index = 0; row_index < 0x300; row_index++) {
				if (((ENTITY_RECORD*) gm_EntitySlotTable)[row_index].entity_id != excluded_entity_id) {
					gm_RelationDeltaMatrix[row_index][lookup_slot_index] =
						(int) ((float) gm_RelationDeltaMatrix[row_index][lookup_slot_index] * cmd->factor);
				}
			}
		}
		else {
			target_slot_index = lookup_slot_index;
			for (lookup_slot_index = 0; lookup_slot_index < 0x300; lookup_slot_index++) {
				if (((ENTITY_RECORD*) gm_EntitySlotTable)[lookup_slot_index].entity_id == source_entity_id) {
					break;
				}
			}
			if (lookup_slot_index >= 0x300 ||
				((ENTITY_RECORD*) gm_EntitySlotTable)[lookup_slot_index].entity_index == 0xffff) {
				return 1;
			}
			if (kind == 2) {
				relation_value = (signed char) gm_EntityRelationMatrix[lookup_slot_index][target_slot_index];
				gm_RelationDeltaMatrix[lookup_slot_index][target_slot_index] = 0;
				relation_value += cmd->delta;
				relation_value = REL_MIN(REL_FLOOR(relation_value, -0x7f), 0x7f);
				gm_EntityRelationMatrix[lookup_slot_index][target_slot_index] = (signed char) relation_value;
			}
			else if (kind == 1) {
				relation_value =
					(signed char) gm_EntityRelationMatrix[lookup_slot_index][target_slot_index] + cmd->delta;
				relation_value = REL_MIN(REL_FLOOR(relation_value, -0x7f), 0x7f);
				gm_EntityRelationMatrix[lookup_slot_index][target_slot_index] = (signed char) relation_value;
				if (cmd->delta >= 0) {
					relation_value = relation_value / 2;
				}
				relation_value += (signed char) gm_RelationDeltaMatrix[lookup_slot_index][target_slot_index];
				gm_RelationDeltaMatrix[lookup_slot_index][target_slot_index] =
					(signed char) REL_MIN(REL_FLOOR(relation_value, -0x7f), 0x7f);
			}
			else if (kind == 0) {
				relation_value =
					(signed char) gm_EntityRelationMatrix[lookup_slot_index][target_slot_index] + cmd->delta;
				relation_value = REL_MIN(REL_FLOOR(relation_value, -0x7f), 0x7f);
				gm_EntityRelationMatrix[lookup_slot_index][target_slot_index] = (signed char) relation_value;
			}
		}
	}
	if (changed != 0) {
		*changed = 1;
	}
	return 0;
}

#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* ADDRESS: GOLDTL 0x004c9160 */
/* ADDRESS: GOLD 0x004c85c0 */
/* ADDRESS: GOLDDETL 0x004b6940 */
/* ADDRESS: GOLDDE 0x004c85c0 */
int cm_ExCreateEvent(char* packet, char* reply)
{
	CM_EVENT_REQUEST m;
	char* o;
	char* w;
	char* s2;

	m = *(CM_EVENT_REQUEST*) cm_IncomingPacketData;
	o = (char*) gm_LookupEntityRecordById(m.who);
	if (nt_ClientSocket != -1) {
		if (m.flags & 1) {
			if (o == 0) {
				return 1;
			}
			if (o[2] == 7 || (o[2] != 6 && reply == 0)) {
				return 1;
			}
		}
		if (reply == 0 && (m.flags & 2)) {
			m.flags &= ~2;
			m.flags |= 4;
		}
		he_NextEventSerial = *(int*) (packet + 0x10);
	}
	if (m.type == 0x11 && d2_IsPrivilegeMessageEnabled(m.f58) != 0) {
		return 0;
	}
	w = he_CreateEventFromRequest(&m);
	if (w == 0) {
		return 1;
	}
	if (*w == 0x11) {
		if (w[0xf0] & 0x10) {
			s2 = cm_MessageBoxText + strlen(cm_MessageBoxText) + 1;
			*(char**) (w + 0x7c) = (char*) m_alloc(strlen(s2) + strlen(cm_MessageBoxText) + 2, "messagebox");
			strcpy(*(char**) (w + 0x7c), cm_MessageBoxText);
			strcpy(*(char**) (w + 0x7c) + strlen(cm_MessageBoxText) + 1, s2);
			*(int*) (w + 0x80) = strlen(s2) + strlen(cm_MessageBoxText) + 2;
		}
		else {
			*(char**) (w + 0x7c) = (char*) m_alloc(strlen(cm_MessageBoxText) + 1, "messagebox");
			strcpy(*(char**) (w + 0x7c), cm_MessageBoxText);
			*(int*) (w + 0x80) = strlen(*(char**) (w + 0x7c)) + 1;
		}
	}
	if (reply != 0) {
		reply[0] = 1;
		reply[1] = 4;
		*(char**) (reply + 6) = w;
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

#endif
/* Execution handler: resolves an entity and adds the command's float delta to its floating-point
 * attribute at the given offset. */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000dad0 */
int cm_ExChangeFloat(int cmd, char* result)
{
	void* ent_a;
	void* ent_c;
	int resolved;
	int cmd_base;
	int object_id;
	int entity;

	cmd_base = cmd;
	object_id = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x10));
	*(int*) (cmd + 0x10) = object_id;
	object_id = gm_ResolveEntityById(&ent_c, &ent_a, (void**) &resolved, object_id);
	if (object_id == 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x347f,
			"cm_ExChangeFloat() Invalid Id",
			1
		);
		return 1;
	}
	entity = resolved;
	if (entity == 0) {
		entity = (int) ent_a;
	}
	if (entity == 0) {
		entity = (int) ent_c;
	}
	/* Folding the offset into entity before the load puts the offset temp in
	 * edx; re-reading it inside the store expression keeps it in ecx. */
	entity = entity + *(int*) (cmd_base + 0x14);
	*(float*) entity = *(float*) (cmd_base + 0x18) + *(float*) entity;
	if (result != (char*) 0x0) {
		*result = '\x01';
	}
	return 0;
}
#endif

/* Execution handler: applies a relationship update from the command payload
 * to the 0x300 x 0x300 relationship matrices.  Type 4 decays the whole
 * primary matrix by level-dependent thresholds; the other types resolve a
 * destination (and source) slot by id and adjust one cell.
 *
 * Two source shapes decide this function's layout:
 *
 *   - Every loop is an index loop, `for (i = 0; i < 0x300; i++)`.  msvc6
 *     replaces the index test with a compare on the strength-reduced
 *     pointer, which is why the reference compares pointers against
 *     0x1009aca4 / 0x1009aca0 / 0x10139820 with `jb` (uint index) or `jl`
 *     (int index).  Written as pointer loops, the slot scans grew an entry
 *     guard or a peeled first compare, the scan fallthroughs were merged
 *     into one shared `return 1`, and ebp was never loaded with 0xffff.
 *     As index loops the constant `0 < 0x300` entry test folds, each scan
 *     falls through into its own inline epilogue (the reference's three
 *     epilogues, codegen-walls sections 2 and 40-43), and the four slot
 *     guards share `mov ebp,0xffff` (shapes 62/85).  The matrix loop in
 *     index form also gives the reference's `[edx+ecx]` SIB order.
 *   - Every clamp assigns a SEPARATE variable in all three arms, including
 *     the in-range arm (`clamped = val`).  That emits the reference's empty
 *     in-range `jmp store` and materialises the constants in eax
 *     (`mov eax,0x7f`); clamping the input variable in place folds them
 *     into byte-immediate stores and moves the cold arms out of line.
 *
 * No `volatile` reads and no `#pragma optimize`: without /Oa the byte
 * stores may alias `cmd_ptr`, so each `cmd_ptr + 0x18` read is re-issued
 * where the reference re-reads it.  A volatile read in the type-2 arm was
 * byte-neutral there but moved the type-1 arm's src_slot scale from eax to
 * edx (3 linked bytes). */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000db40 */
int cm_ExCopyEntityData(char* cmd_ptr, char* response)
{
	int rel_value;
	int target_field;
	int ebx_type;
	uint src_slot;
	uint dst_slot;
	int threshold_high;
	int threshold_low;
	int decay_high;
	int decay_low;
	uint level;

	{
#if defined(REBREW_SERVERDE)
#define cmd cmd_ptr
#else
		char* cmd = (char*) cmd_ptr;
#endif
		rel_value = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x10));
		*(int*) (cmd + 0x10) = rel_value;
		target_field = cm_ResolveSpecialEntityId(cmd, *(int*) (cmd + 0x14));
		*(int*) (cmd + 0x14) = target_field;
		ebx_type = *(int*) (cmd + 0x1c);
#if defined(REBREW_SERVERDE)
#undef cmd
#endif
	}

	if (ebx_type == 4) {
		int outer_idx;
		int inner_idx;
		int val;
		int clamped;
		level = *(uint*) (cmd_ptr + 0x24);

		/* The reference keeps BOTH guard pairs at 0x1000ec37-0x1000ec4d: `test edi,edi; jbe
		 * default; cmp edi,ebx; jae set28` followed by an identical `test edi,edi; jbe default; cmp
		 * edi,ebx; jne lvl3`. MSVC6 collapses the second pair in every straightforward formulation
		 * (it proves `level` unchanged and the test subsumed). Re-reading `level` from cmd_ptr+0x24
		 * between the two pairs is opaque to that analysis, so both survive and the block matches
		 * the reference instruction for instruction. The re-read preserves behaviour: nothing
		 * between the guards writes cmd_ptr+0x24 or calls out. */
		if (level > 0) {
			if (level >= (uint) ebx_type) {
				goto set28;
			}
		}
		else {
			goto level_default;
		}
		level = *(uint*) (cmd_ptr + 0x24);
		if (level > 0) {
			if (level == (uint) ebx_type) {
				goto set28;
			}
		}
		else {
			goto level_default;
		}
		goto level_3;
	set28:
		threshold_high = 0x28;
		threshold_low = -115;
		decay_high = -20;
		decay_low = 3;
		goto level_done;
	level_3:
		if (level == 3) {
			threshold_high = 0x37;
			threshold_low = -105;
			decay_high = -16;
			decay_low = 5;
		}
		else if (level == 2) {
			threshold_high = 0x46;
			threshold_low = -95;
			decay_high = -12;
			decay_low = 7;
		}
		else if (level == 1) {
			threshold_high = 0x55;
			threshold_low = -85;
			decay_high = -8;
			decay_low = 9;
		}
		else {
		level_default:
			threshold_high = 0x64;
			threshold_low = -75;
			decay_high = -5;
			decay_low = 11;
		}
	level_done:

		for (outer_idx = 0; outer_idx < 0x300; outer_idx++) {
			for (inner_idx = 0; inner_idx < 0x300; inner_idx++) {
				val = (int) g_relationship_matrix_primary[outer_idx * 0x300 + inner_idx];
				if (outer_idx != inner_idx && *(ushort*) (g_slot_table + outer_idx * 0x21c) != (ushort) 0xffff &&
					*(ushort*) (g_slot_table + inner_idx * 0x21c) != (ushort) 0xffff) {
					if (val > threshold_high) {
						val = val + decay_high;
					}
					else if (val < threshold_low) {
						val = val + decay_low;
					}
					if (val > -0x7f && val < 0x7f) {
						clamped = val;
					}
					else if (val <= -0x7f) {
						clamped = -0x7f;
					}
					else {
						clamped = 0x7f;
					}
					g_relationship_matrix_primary[outer_idx * 0x300 + inner_idx] = (char) clamped;
				}
			}
		}
	}
	else {
		int owner_id;
		int idx;
		char* scan_ptr;
		int temp;
		int src_key;
		int clamped;
		for (dst_slot = 0; dst_slot < 0x300; dst_slot++) {
			if (*(int*) (g_slot_table + dst_slot * 0x21c + 4) == target_field) {
				break;
			}
		}
		if (dst_slot >= 0x300) {
			return 1;
		}
		if (((ushort*) g_slot_table)[dst_slot * 0x10e] == (ushort) 0xffff) {
			return 1;
		}
		if (ebx_type == 3) {
			owner_id = *(int*) (g_slot_table + dst_slot * 0x21c + 0x210);
			for (idx = 0; idx < 0x300; idx++) {
				if (*(int*) (g_slot_table + idx * 0x21c + 4) != owner_id) {
					temp = (int) g_relationship_matrix_secondary[idx * 0x300 + dst_slot];
					g_relationship_matrix_secondary[idx * 0x300 + dst_slot] =
						(char) (int) ((float) temp * *(float*) (cmd_ptr + 0x20));
				}
			}
		}
		else {
			src_key = *(int*) (cmd_ptr + 0x10);
			for (src_slot = 0; src_slot < 0x300; src_slot++) {
				if (*(int*) (g_slot_table + src_slot * 0x21c + 4) == src_key) {
					break;
				}
			}
			if (src_slot >= 0x300 || ((ushort*) g_slot_table)[src_slot * 0x10e] == (ushort) 0xffff) {
				return 1;
			}
			if (ebx_type == 2) {
				dst_slot = dst_slot + src_slot * 0x300;
				temp = (int) (signed char) g_relationship_matrix_primary[dst_slot];
				g_relationship_matrix_secondary[dst_slot] = 0;
				rel_value = *(int*) (cmd_ptr + 0x18) + temp;
				if (rel_value >= -0x7f && rel_value < 0x7f) {
					clamped = rel_value;
				}
				else if (rel_value < -0x7f) {
					clamped = -0x7f;
				}
				else {
					clamped = 0x7f;
				}
				g_relationship_matrix_primary[dst_slot] = (char) clamped;
			}
			else if (ebx_type == 1) {
				temp = *(int*) (cmd_ptr + 0x18);
				dst_slot = dst_slot + src_slot * 0x300;
				rel_value = (int) (signed char) g_relationship_matrix_primary[dst_slot] + temp;
				if (rel_value >= -0x7f && rel_value < 0x7f) {
					clamped = rel_value;
				}
				else if (rel_value < -0x7f) {
					clamped = -0x7f;
				}
				else {
					clamped = 0x7f;
				}
				g_relationship_matrix_primary[dst_slot] = (char) clamped;
				if (*(int*) (cmd_ptr + 0x18) >= 0) {
					clamped = clamped / 2;
				}
				clamped = clamped + (int) (signed char) g_relationship_matrix_secondary[dst_slot];
				if (clamped >= -0x7f && clamped < 0x7f) {
					rel_value = clamped;
				}
				else if (clamped < -0x7f) {
					rel_value = -0x7f;
				}
				else {
					rel_value = 0x7f;
				}
				g_relationship_matrix_secondary[dst_slot] = (char) rel_value;
			}
			else if (ebx_type == 0) {
				temp = (int) (signed char) g_relationship_matrix_primary[src_slot * 0x300 + dst_slot];
				scan_ptr = &g_relationship_matrix_primary[src_slot * 0x300 + dst_slot];
				temp = *(int*) (cmd_ptr + 0x18) + temp;
				if (temp >= -0x7f && temp < 0x7f) {
					rel_value = temp;
				}
				else if (temp < -0x7f) {
					rel_value = -0x7f;
				}
				else {
					rel_value = 0x7f;
				}
				*scan_ptr = (char) rel_value;
			}
		}
	}
	if (response != (char*) 0) {
		*response = '\x01';
	}
	return 0;
}
#endif

#if defined(REBREW_SERVER)
/* Chain handler: writes the next sequential chain ID at packet offset 0x10, then increments the global counter. */
/* ADDRESS: SERVERDE 0x1000dec0 */
int cm_ExSetHE(int cmd, char* result)
{
	(void) result;

	*(int*) (cmd + 0x10) = cm_NextActionChainId;
	cm_NextActionChainId = cm_NextActionChainId + 1;
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004c87a0 */
/* ADDRESS: GOLDTL 0x004c9340 */
/* ADDRESS: GOLDDETL 0x004b6b20 */
/* ADDRESS: GOLDDE 0x004c87a0 */
int cm_ExSetHE(char* cmd, char* result)
{
	char buf[0x100];
	char* p;

	if (result != 0) {
		result[0] = 2;
		result[1] = 4;
		*(int*) (result + 6) = 0;
	}
	p = (char*) he_StartHandlungSearch(1, 1, *(int*) (cmd + 0x10));
	if (p == 0) {
		sprintf(buf, "cm_ExSetHE(): He not found. id:%i name:%s", *(int*) (cmd + 0x10), cmd + 0x3f);
		return 1;
	}
	*(HE_HDR14*) (p + 0x44) = *(HE_HDR14*) (cmd + 0x14);
	*(HE_HDR14*) (p + 0x52) = *(HE_HDR14*) (cmd + 0x22);
	*(HE_HDR14*) (p + 0x60) = *(HE_HDR14*) (cmd + 0x30);
	((HE_ACTION_RECORD*) p)->action_state = *(signed char*) (cmd + 0x3e);
	memcpy(p + 0xac, (void*) &cm_IncomingPacketData, 0xa0);
	if (result != 0) {
		result[0] = 1;
		result[1] = 4;
		*(char**) (result + 6) = p;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004c88a0 */
/* ADDRESS: GOLDTL 0x004c9440 */
/* ADDRESS: GOLDDETL 0x004b6c20 */
/* ADDRESS: GOLDDE 0x004c88a0 */
int cm_ExAdvanceGameTick(char* packet, char* result)
{
	int slot_index;
	ENTITY_RECORD_VIEW* slot;

	if (gm_CompareGameTime(
			(pos14_7f4c00*) &(*(GAME_TIMESTAMP*) &gm_GameTime),
			(pos14_7f4c00*) (GAME_TIMESTAMP*) (packet + 0x10)
		) < 0) {
		(*(GAME_TIMESTAMP*) &gm_GameTime) = *(GAME_TIMESTAMP*) (packet + 0x10);
		if (he_ActionsTickEnabled != 0) {
			he_RunDueActions();
		}
		if (gm_PopulationTickEnabled != 0) {
			gm_StepCityPopulation();
			if ((*(GAME_TIMESTAMP*) &gm_GameTime).minute % 6 == 0) {
				gm_CollectPopulationStats();
			}
		}
		if (ai_TickEnabled != 0) {
			ai_UpdateAllEntityDrives();
		}
		memset(&ai_MeisterDebugState, 0, sizeof(ai_MeisterDebugState));
		if (ai_TickEnabled != 0) {
			ai_DispatchedTradeCount = 0;
			for (slot_index = 0; slot_index < 0x300; slot_index++) {
				slot = &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slot_index];
				if (slot->entity_index != 0xffff) {
					ai_EvaluateMeister((char*) slot);
				}
			}
			ai_StepEntityTurns();
		}
		gm_TickStampedItems();
		gm_UpdateGraveyardFlags();
	}
	if (result != 0) {
		*result = 1;
	}
	return 0;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004c8990 */
/* ADDRESS: GOLDDE 0x004c8990 */
int cm_ExExitToFrameLoop(int unused, char* result)
{
	(void) unused;
	main_ExitToFrameHandler((int) main_RunGameLoop);
	if (result != 0) {
		*result = 1;
	}
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004c9530 */
/* ADDRESS: GOLDDETL 0x004b6d10 */
int cm_ExExitToMainFrame(int unused, char* out)
{
	main_ExitToFrameHandler((int) main_RunGameLoop);
	if (out != 0) {
		*out = 1;
	}
	return 0;
}

#endif

#if defined(REBREW_SERVER)
/* Execution handler: sets synchronization flags on a player slot.
 * Handles three flag types: 0x01 (sets flag 0x20), 0x0e (sets
 * flag 0x40), 0x12 (sets game speed from cm_GameSpeedTickMs). */
/* ADDRESS: SERVERDE 0x1000dee0 */
int cm_ExSysMessage(int cmd, char* result)
{
	int speed_index;

	if (*(char*) (cmd + 0x10) == '\x01') {
		((player_slot*) srv_ConnectionSlots)[*(unsigned char*) (cmd + 3)].flags =
			((player_slot*) srv_ConnectionSlots)[*(unsigned char*) (cmd + 3)].flags | 0x20;
	}
	if (*(char*) (cmd + 0x10) == '\x0e') {
		((player_slot*) srv_ConnectionSlots)[*(unsigned char*) (cmd + 3)].flags =
			((player_slot*) srv_ConnectionSlots)[*(unsigned char*) (cmd + 3)].flags | 0x40;
	}
	if (*(char*) (cmd + 0x10) == '\x12') {
		speed_index = *(int*) (cmd + 0x11);
		if (4 <= speed_index) {
			speed_index = 4;
		}
		cm_SimulationTickIntervalMs = cm_GameSpeedTickMs[speed_index];
		cm_GameSpeedIndex = speed_index;
	}
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004c9550 */
/* ADDRESS: GOLDDETL 0x004b6d30 */
/* ADDRESS: GOLD 0x004c89b0 */
/* ADDRESS: GOLDDE 0x004c89b0 */
int cm_ExSysMessage(char* pkt, char* out)
{
#if defined(REBREW_GOLDDETL)
#define SYSMSG_ADDRESS(tl, de, gold) de
#elif defined(REBREW_GOLD)
#define SYSMSG_ADDRESS(tl, de, gold) gold
#else
#define SYSMSG_ADDRESS(tl, de, gold) tl
#endif
	int status;
	unsigned int cmd_masked;

	status = 1;
	{
		struct system_message {
			char header[0xf];
			LinkedNode body; /* packed: entity_id is the message value at +0x11 */
			char rest[0x47];
		} packet;
		int v;
		int saved;
		unsigned short* r;
		unsigned char* e;

		packet = *(struct system_message*) pkt;
		cmd_masked = *((unsigned char*) &packet + 0x10);
		switch (cmd_masked) {
		case 0: {
			Stamp t;

			memset(&t, 0, sizeof t);
			t.day = *(int*) ((char*) &packet + 0x11);
			srv_SeedRandom((unsigned int) *(int*) ((char*) &packet + 0x15));
			gm_UpdateWeatherAndSky(&t, 1);
			break;
		}
		case 2:
			ai_SysMessageRoundFlag = 1;
			if (*(int*) ((char*) &packet + 0x11) != 0) {
				nt_NetSyncFlags = (nt_NetSyncFlags & 0xffffffef) | 8;
			}
			else {
				nt_NetSyncFlags = (nt_NetSyncFlags & 0xfffffff7) | 0x10;
			}
			break;
		case 3:
			v = tb_IsCallbackPaused((void*) gm_AdvanceGameClock);
			if (v == 0) {
				tb_SetCallbackPaused((void*) gm_AdvanceGameClock, 1);
			}
			((GAME_TIMESTAMP*) &gm_GameTime)->unit_0 = *(int*) ((char*) &packet + 0x11);
			((GAME_TIMESTAMP*) &gm_GameTime)->second = *(int*) ((char*) &packet + 0x1b);
			((GAME_TIMESTAMP*) &gm_GameTime)->minute = *(int*) ((char*) &packet + 0x17);
			((GAME_TIMESTAMP*) &gm_GameTime)->hour = *(unsigned short*) ((char*) &packet + 0x15);
			gm_SyncGameTime = gm_GameTime;
			if (v == 0) {
				tb_SetCallbackPaused((void*) gm_AdvanceGameClock, 0);
			}
			break;
		case 4:
			e = (unsigned char*) gm_StartFilteredEntitySearch(1, 1, *(int*) ((char*) &packet + 0x11));
			if (e != 0) {
				r = gm_QueryEntities(*(int*) ((char*) e + 0x5d), 1, 1, *(int*) ((char*) &packet + 0x15));
				if (r != 0) {
					d3_UpdateBuildingView(e, *r);
				}
				else {
					d3_UpdateBuildingView(e, 0xfd);
				}
			}
			break;
		case 5:
			srv_SeedRandom((unsigned int) *(int*) ((char*) &packet + 0x11));
			hst_DueHistoryScrollActive = 0;
			break;
		case 7:
			*(int*) &nt_LocalShardIndex = *(int*) ((char*) &packet + 0x11);
			break;
		case 6:
			gm_PlayerCount = *((unsigned char*) &packet + 0x11);
			break;
		case 8:
			if (gm_ActiveMissionEntityId == -1) {
				if (gm_LookupEntityRecordById(packet.body.entity_id)) {
					gm_ActiveMissionEntityId = packet.body.entity_id;
					break;
				}
			}
			status = 2;
			break;
		case 9:
			gm_SelectedMissionIndex = *((signed char*) &packet + 0x11);
			*(unsigned int*) &gm_RandomSeed = *(unsigned int*) ((char*) &packet + 0x15);
			break;
		case 10:
			if (gm_ActiveMissionEntityId == *(int*) ((char*) &packet + 0x11)) {
				v = *(int*) ((char*) &packet + 0x21);
				gm_ActiveMissionEntityId = -1;
				if (v == 1) {
					main_ExitGameLoopFlag = 1;
				}
				if (gm_SelectedMissionIndex == 5) {
					gm_SetFirstMissionJob(
						*(int*) (SYSMSG_ADDRESS(gm_EntityIdField, ADDR_79CD44, ((int) gm_EntitySlotTable + 0x4)) +
								 (unsigned int) *(unsigned short*) SYSMSG_ADDRESS(
									 ((int) &gm_LocalPlayerSlot),
									 ADDR_71DA90,
									 ((int) &gm_LocalPlayerSlot)
								 ) * 0x21c),
						*(int*) ((char*) &packet + 0x31)
					);
				}
			}
			else {
				status = 2;
			}
			break;
		case 12:
			saved = *(int*) &d3_CurrentContextIndex;
			d3_SelectSceneContext(0, 1);
			d3sm_Rebuild(*(int*) (*(int*) &d3_ActiveScene + 0xb0), *(int*) &d3_CurrentFloor);
			d3_SelectSceneContext(saved, 1);
			*(char**) &ch_PathGridSceneCache = 0;
			break;
		case 13:
			d3_UpdateBuildingWimpelTextures(*(int*) ((char*) &packet + 0x11));
			break;
		case 15:
			*(int*) &ls_NetworkSaveRequest = *(int*) ((char*) &packet + 0x11);
			{
				int n;
				char c;

				n = 0;
				do {
					c = ((char*) &packet)[0x15 + n];
					g_774988[n] = c;
					n++;
				} while (c != 0);
			}
			break;
		case 16: {
			int n;
			int* arr;

			arr = (int*) ls_NetSavePeerChecksums;
			for (n = 0; n < 8; n++) {
				if (arr[n * 2] == -1) {
					arr[n * 2] = *(int*) ((char*) &packet + 0x11);
					arr[n * 2 + 1] = *(int*) ((char*) &packet + 0x15);
					break;
				}
			}
		} break;
		case 17:
			if (gm_LocalPlayerSlot != 0xffff && (*(int*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c + 0x20c) !=
													 *(int*) ((char*) &packet + 0x11) ||
												 *(int*) ((char*) &packet + 0x11) == -1)) {
				main_FrameCountdownTicks++;
			}
			break;
		case 18:
			cm_GameSpeedIndex = *(int*) (pkt + 0x11) < 4 ? *(int*) (pkt + 0x11) : 4;
			cm_SimulationTickIntervalMs = cm_GameSpeedTickMs[cm_GameSpeedIndex];
			d2_ShowStatusBanner(txt_TextEntries[0x1c82 + cm_GameSpeedIndex]);
			gm_ApplyGameSettings();
			break;
		case 19:
			*(int*) &cm_SessionQuitEntityId = *(int*) ((char*) &packet + 0x11);
			break;
		case 20:
			amt_SetSpecialOfficeIndex(*(int*) ((char*) &packet + 0x11));
			break;
		}
	}
	{
		char text[0x80];

		sprintf(text, "cm_ExSysMessage() type: %i", cmd_masked);
	}
	if (out != 0) {
		out[1] = 0;
		out[0] = (char) status;
		*(int*) (out + 6) = 0;
	}
	return 0;
#undef SYSMSG_ADDRESS
}

/* ADDRESS: GOLD 0x004c8de0 */
/* ADDRESS: GOLDTL 0x004c9980 */
/* ADDRESS: GOLDDETL 0x004b7160 */
/* ADDRESS: GOLDDE 0x004c8de0 */
int cm_ExRemoveSpieler(char* x, char* out)
{
	ENTITY_SLOT* e;
	int ok;

	ok = 0;
	if (out != 0) {
		*out = 2;
	}
	e = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (x + 0x10));
	if (e != 0) {
		ok = 1;
		he_AssignActionSlot(0, 0, e->entity_index.u16, 0);
		if (e->character_instance.p != 0 && *(int*) (e->character_instance.p + 0x28) != -1) {
			evt_RequestScriptExit(evt_FindScriptById(*(int*) (e->character_instance.p + 0x28)));
		}
		gm_KillSpieler(e->entity_index.u16, *(int*) (x + 0x14));
	}
	if (out != 0 && ok != 0) {
		*out = 1;
	}
	return 0;
}

#endif

#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
/* Execution handler: removes/kills a player entity (Spieler) and cleans up its resources. */
int cm_ExKillSpieler(int cmd)
{
	ushort* entity;

	entity = (ushort*) gm_LookupEntityRecordById(*(int*) (cmd + 0x10));
	if (entity != (ushort*) 0x0) {
		gm_KillSpieler((uint) *entity, *(int*) (cmd + 0x14));
		return 0;
	}
	LogMessageInternal(
		"D:\\Develop\\DieGildeAddOn\\command\\command.c",
		0x397d,
		"cm_ExKillSpieler():Could not find SpielerID!",
		1
	);
	return 0;
}

#endif

#if defined(REBREW_SERVER)
/* Writes the next sequential ID at packet offset 0x10, then increments the global counter. */
/* ADDRESS: SERVERDE 0x1000df90 */
int cm_ExAddStraftat(int cmd, char* result)
{
	(void) result;

	*(int*) (cmd + 0x10) = cm_NextCrimeId;
	cm_NextCrimeId = cm_NextCrimeId + 1;
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination boundary, then
 * dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler saves the ebx, esi and edi it
 * sees used. Asm because the original likely used an inline asm copy macro, and no MSVC 6 memcpy
 * spelling emits this sequence (docs/handwritten-asm.md). */
/* ADDRESS: GOLDTL 0x004c9a10 */
/* ADDRESS: GOLDDETL 0x004b71f0 */
/* ADDRESS: GOLD 0x004c8e70 */
/* ADDRESS: GOLDDE 0x004c8e70 */
int cm_ExAddStraftat(char* src, char* out)
{
	STRAFTAT_RECORD* rec;
	unsigned int grid_cell_x;
	unsigned int grid_cell_y;
	char* p;
	Straftat* ent;
	Area area;
	char msg[0x200];
	int taeter;
	int idx;
	int slot;

	if (nt_ClientSocket != -1) {
		cm_LastCrimeId = *(int*) (src + 0x10);
	}
	else {
		cm_LastCrimeId = cm_LastCrimeId + 1;
	}
	idx = cm_FindFreeCrimeSlot();
	if (idx != -1) {
		ent = (Straftat*) gm_LookupEntityRecordById(*(int*) (src + 0x26));
		if (ent != 0 && *(char*) ((char*) ent + 2) == 6) {
			gm_IncrementMissionActionCount((char*) ent, 0x17);
		}
		rec = &cm_CrimeRecords[idx];
		memcpy(rec, src + 0x10, 0x2d);
		rec->id = cm_LastCrimeId;
		sprintf(
			msg,
			"cm_ExAddStraftat(): Executed---- st_id = %i, taeter = %i, opfer = %i",
			cm_LastCrimeId,
			*(int*) (src + 0x26),
			*(int*) (src + 0x22)
		);
		taeter = *(int*) (src + 0x31);
		if (taeter == -1) {
			ent = (Straftat*) gm_LookupEntityRecordById(*(int*) (src + 0x22));
			if (ent != 0) {
				if (*(int*) ((char*) ent + 0x170) != 0) {
					taeter = *(int*) (*(char**) ((char*) ent + 0x170) + 1);
				}
				else if (*(int*) ((char*) ent + 0x16c) != 0) {
					taeter = *(int*) (*(char**) ((char*) ent + 0x16c) + 1);
				}
				else {
					srv_SeedRandom(*(int*) (src + 0x39));
				}
			}
			else {
				srv_SeedRandom(*(int*) (src + 0x39));
			}
		}
		gm_AddNeighborhoodLawEffect(taeter, *(char*) (src + 0x2c), &grid_cell_x, &grid_cell_y);
		gm_ResolveEntityById((void**) &p, 0, 0, taeter);
		if (p == 0) {
			cm_CrimeGridCellToWorld(grid_cell_x, grid_cell_y, &area);
		}
		else {
			if (*(int*) (p + 0x61) != 0) {
				area.a = *(unsigned int*) (*(char**) (p + 0x61) + 0x4c);
				area.b = *(unsigned int*) (*(char**) (p + 0x61) + 0x50);
				area.c = *(unsigned int*) (*(char**) (p + 0x61) + 0x54);
			}
		}
		for (ent = (Straftat*) he_StartHandlungSearch(1, 0, 0x18); ent != 0; ent = (Straftat*) he_fn_Handlung()) {
			if (*(int*) ((char*) ent + 0xc4) != cm_CrimeRecords[idx].target_id) {
				continue;
			}
			slot = *(unsigned short*) ((char*) ent + 8);
			if (gs_AddBeweis(rec->id, *(int*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slot].entity_id) == 0) {
				break;
			}
			if (out != 0) {
				char* px;

				px = (char*) gm_LookupEntityRecordById(*(int*) ((char*) ent + 0xc4));
				if (px != 0) {
					slot = *(unsigned short*) ((char*) ent + 8);
					he_NotifyCrimeRecorded(px, ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slot]));
				}
			}
		}
		if (out != 0) {
			out[0] = 1;
			out[1] = 6;
			*(STRAFTAT_RECORD**) (out + 6) = rec;
		}
		return 0;
	}
	return -1;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

/* ADDRESS: GOLD 0x004c9090 */
/* ADDRESS: GOLDTL 0x004c9c30 */
/* ADDRESS: GOLDDETL 0x004b7410 */
/* ADDRESS: GOLDDE 0x004c9090 */
int cm_ExRemoveStraftat(char* request, char* output)
{
	switch (gs_RemoveStraftat(*(int*) (request + 0x10), *(int*) (request + 0x14))) {
	case 1:
		return 1;
	case 2:
		return 2;
	case 3:
		return 3;
	}
	if (output != 0) {
		*output = 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004c90d0 */
/* ADDRESS: GOLDTL 0x004c9c70 */
/* ADDRESS: GOLDDETL 0x004b7450 */
/* ADDRESS: GOLDDE 0x004c90d0 */
int cm_ExLinkEvidence(CM_LINK_EVIDENCE_CMD* command, char* response)
{
	int index;

	index = gs_AllocEvidenceSlot(command->owner_id, command->key);
	if (index > -1) {
		cm_CrimeEvidenceLinks[index].owner = command->owner_id;
		cm_CrimeEvidenceLinks[index].key = command->key;
	}
	if (response != 0) {
		*response = 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004c9110 */
/* ADDRESS: GOLDTL 0x004c9cb0 */
/* ADDRESS: GOLDDETL 0x004b7490 */
/* ADDRESS: GOLDDE 0x004c9110 */
int cm_ExClearEvidenceLink(CM_CLEAR_EVIDENCE_LINK_CMD* command, char* response)
{
	int i;

	for (i = 0; i < 0x800; i++) {
		if (cm_CrimeEvidenceLinks[i].owner == command->owner_id && cm_CrimeEvidenceLinks[i].key == command->key) {
			cm_CrimeEvidenceLinks[i].owner = -1;
			cm_CrimeEvidenceLinks[i].key = -1;
			if (response != 0) {
				*response = 1;
			}
			return 0;
		}
	}
	return 1;
}

/* ADDRESS: GOLD 0x004c9170 */
/* ADDRESS: GOLDTL 0x004c9d10 */
/* ADDRESS: GOLDDETL 0x004b74f0 */
/* ADDRESS: GOLDDE 0x004c9170 */
int cm_ExSendCutInfo(char* cmd, char* out)
{
	char buf[0x100];
	int i;

	for (i = 0; i < 16; i++) {
		if (((struct cut_4c9d10*) cut_ParticipantSlots)[i].id == *(int*) (cmd + 0x10)) {
			if (cut_ActiveCutscene != 0 && *cut_ActiveCutscene == *(int*) (cmd + 0x14)) {
				((struct cut_4c9d10*) cut_ParticipantSlots)[i] = (*(struct cut_4c9d10*) cm_IncomingPacketData);
				((struct cut_4c9d10*) cut_ParticipantSlots)[i].fc = 0;
				sprintf(
					buf,
					"cm_ExSendCutInfo: PlayerId:%i Valid:%i  Ready:%i  Time:%i",
					((struct cut_4c9d10*) cut_ParticipantSlots)[i].id,
					((struct cut_4c9d10*) cut_ParticipantSlots)[i].ready,
					((struct cut_4c9d10*) cut_ParticipantSlots)[i].time,
					gm_GameTicks
				);
			}
			break;
		}
	}
	if (i >= 16) {
		if (cut_ActiveCutscene != 0 && *cut_ActiveCutscene == *(int*) (cmd + 0x14)) {
			sprintf(
				buf,
				"cm_ExSendCutInfo(): io-buffer has not been written, because player not found (player id %i)",
				*(int*) (cmd + 0x10)
			);
		}
		return 1;
	}
	if (out != 0) {
		out[0] = 1;
		out[1] = 8;
		*(struct cut_4c9d10**) (out + 6) = &((struct cut_4c9d10*) cut_ParticipantSlots)[i];
	}
	return 0;
}

#endif

#if defined(REBREW_SERVER)
/* Writes the next cutscene ID at packet offset 0x10
 * and the timestamp at 0x14, then advances the
 * server cutscene counter. */
/* ADDRESS: SERVERDE 0x1000dfb0 */
int cm_ExAllocCutscene(int cmd, char* result)
{
	DWORD timestamp;

	(void) result;

	*(int*) (cmd + 0x10) = cut_ServerNextCutsceneId;
	timestamp = timeGetTime();
	*(DWORD*) (cmd + 0x14) = timestamp;
	cut_ServerNextCutsceneId = cut_ServerNextCutsceneId + 1;
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* ADDRESS: GOLDTL 0x004c9e20 */
/* ADDRESS: GOLDDETL 0x004b7600 */
/* ADDRESS: GOLD 0x004c9280 */
/* ADDRESS: GOLDDE 0x004c9280 */
int cm_ExAllocCutscene(int* obj, char* result)
{
#if defined(REBREW_GOLDDETL)
#define gm_EntityIdField ((char*) ((char*) gm_EntitySlotTable + 0x4))
#endif
	unsigned int payload[69];
	char* entry;
	int ret;
	int idx;
	int socket;

	socket = nt_ClientSocket;
	ret = 0;
	memcpy(payload, cm_IncomingPacketData, sizeof(payload));
	if (socket != -1) {
		cut_NextCutsceneId = *(int*) ((char*) obj + 0x10);
	}
	entry = cut_AllocCutscene(payload);
	if (entry != 0) {
		if (gm_ClientModeFlags & 4) {
			*(unsigned char*) (entry + 0x26) |= 0x80;
		}
		*(int*) (entry + 0x78) = *(int*) ((char*) obj + 0x14);
	}
	else {
		ret = 1;
	}
	if (entry != 0 && result != 0) {
		result[0] = 1;
		result[1] = 9;
		*(char**) (result + 6) = entry;
	}
	if (*(unsigned char*) (entry + 8) == 5) {
		idx = (unsigned short) gm_LocalPlayerSlot;
		if (*(int*) (gm_EntityIdField + idx * 0x21c) != *(int*) (entry + 0x34)) {
			if (!(gm_ClientModeFlags & 4)) {
				*(unsigned char*) (entry + 0x26) &= 0x7f;
			}
		}
	}
	cut_NextCutsceneId++;
	return ret;
#if defined(REBREW_GOLDDETL)
#undef cm_IncomingPacketData
#undef gm_ClientModeFlags
#undef gm_LocalPlayerSlot
#undef gm_EntityIdField
#endif
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

/* Inferred name. */
/* ADDRESS: GOLDTL 0x004c9ee0 */
/* ADDRESS: GOLDDETL 0x004b76c0 */
/* ADDRESS: GOLDDE 0x004c9340 */
int cm_ExCreateCutsceneEntry(char* command, char* result)
{
	unsigned int payload[69];
	char* entry;

	(void) command;
	memcpy(payload, cm_IncomingPacketData, sizeof(payload));
	entry = cut_AllocCutscene(payload);
	if (entry == 0) {
		ReportMessage("cm_ExAllocCutscene(): Cutscene-Queue is full!");
		return 1;
	}
	if (gm_ClientModeFlags & 4) {
		entry[0x26] |= 0x80;
	}
	if (result != 0) {
		result[0] = 1;
		result[1] = 9;
		*(char**) (result + 6) = entry;
	}
	return 0;
}

/* Inferred name. */
/* ADDRESS: GOLD 0x004c93b0 */
/* ADDRESS: GOLDTL 0x004c9f50 */
/* ADDRESS: GOLDDETL 0x004b7730 */
/* ADDRESS: GOLDDE 0x004c93b0 */
int cm_ExAddCutsceneParticipant(char* command, char* result)
{
	if ((char*) cut_FindCutsceneById(*(int*) (command + 0x10)) == 0) {
		return 1;
	}
	if (!cut_AddParticipant(*(int*) (command + 0x10), *(int*) (command + 0x14))) {
		return 1;
	}
	if (result != 0) {
		result[0] = 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004c9400 */
/* ADDRESS: GOLDTL 0x004c9fa0 */
/* ADDRESS: GOLDDETL 0x004b7780 */
/* ADDRESS: GOLDDE 0x004c9400 */
int cm_ExRemoveCutsceneParticipant(CM_CUTSCENE_PARTICIPANT_CMD* request, char* output)
{
	if ((char*) cut_FindCutsceneById(request->cutscene_id) == 0) {
		return 1;
	}
	if (cut_RemoveParticipant(request->cutscene_id, request->participant_id) == 0) {
		return 1;
	}
	if (output != 0) {
		*output = 1;
	}
	return 0;
}

#endif
/* ADDRESS: GOLDDETL 0x004b77d0 */
/* ADDRESS: SERVERDE 0x1000dfe0 */
/* ADDRESS: GOLDDE 0x004c9450 */
int cm_ExRemoveLinkedObject(int cmd, char* status_ptr)
{
	char* statusOut;
	int result;
	void* dynEntity;

	/* The volatile read loads param_2 straight into edi at the top instead of staging it through
	 * eax, which makes the prologue push ecx/esi/edi before any load. */
	statusOut = *(char* volatile*) &status_ptr;
	if (statusOut != (char*) 0x0) {
		*statusOut = '\x02';
	}
	result = cmd;
	gm_ResolveEntityById((void**) &cmd, (void**) &status_ptr, &dynEntity, *(int*) (result + 0x10));
	/* Each arm spells out its own gm_RemoveLinkedNodeById call; the compiler tail-merges them onto
	 * the shared push/call, emitting the target's per-branch `push <nodeId>` followed by `jmp` into
	 * the merge point. A hand-written goto merge with a shared nodeId local parks the id in esi and
	 * sinks the push past the jmp. */
	if (cmd != 0) {
		if (*(int*) (result + 0x14) == -1) {
			result = gm_RemoveLinkedNodeById((int*) (cmd + 0x5d), *(int*) (result + 0x18));
		}
		else {
			status_ptr = (char*) gm_QueryEntities(*(int*) (cmd + 0x5d), 2, 6, 1, *(int*) (result + 0x14));
			/* Positive guard: the target falls through on success and keeps
			 * the -2 return out of line after it (`je` to the error block). */
			if (status_ptr != (char*) 0x0) {
				result = gm_RemoveLinkedNodeById((int*) ((int) status_ptr + 0x14), *(int*) (result + 0x18));
			}
			else {
				return -2;
			}
		}
	}
	else if (dynEntity != (void*) 0x0) {
		result = gm_RemoveLinkedNodeById((int*) ((int) dynEntity + 0x178), *(int*) (result + 0x18));
	}
	else if (status_ptr != (char*) 0x0) {
		/* This arm keeps its own push/call in the target instead of joining the other three at the
		 * merge point; checking result here, not at the common tail, stops the merge. The guard is
		 * positive so the -1 return sits out of line past the tail. */
		result = gm_RemoveLinkedNodeById((int*) ((int) status_ptr + 0x14), *(int*) (result + 0x18));
		if (result != 0) {
			return result;
		}
		goto ok;
	}
	else {
		return -1;
	}
	if (result != 0) {
		return result;
	}
ok:
	if (statusOut != (char*) 0x0) {
		*statusOut = '\x01';
	}
	return 0;
}

#if !defined(REBREW_SERVER)
#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* ADDRESS: GOLD 0x004c9520 */
/* ADDRESS: GOLDTL 0x004ca0c0 */
/* ADDRESS: GOLDDETL 0x004b78a0 */
/* ADDRESS: GOLDDE 0x004c9520 */
int plt_ExecutePlantSlotCommand(int cmd, char* result)
{
	char status;
	char* entity;
	char* rec;
	char* found;
	int needs_create;
	int saved;

	saved = g_633444;
	status = '\x02';
	found = (char*) 0x0;
	needs_create = 0;

	if (nt_ClientSocket != -1) {
		g_6f0748 = *(int*) (cmd + 0x10);
	}
	entity = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (cmd + 0x14));
	if (entity != 0) {
		rec = plt_FindPlantInfo((int) *(unsigned short*) (cmd + 0x1a));

		if ((rec == (char*) 0x0) || (*(unsigned char*) (cmd + 0x1c) != 0) ||
			(plt_CheckZoneAvailability(
				 (int) *(void**) (entity + 0x71),
				 *(unsigned char*) (cmd + 0x18),
				 *(unsigned char*) (cmd + 0x19),
				 (unsigned char) rec[0x42]
			 ) != 0)) {
			needs_create = 1;
		}

		if (*(unsigned char*) (cmd + 0x1c) != 0) {
			found = plt_FindRecord(
				(char*) *(void**) (entity + 0x71),
				*(unsigned char*) (cmd + 0x18),
				*(unsigned char*) (cmd + 0x19)
			);
			if ((found != (char*) 0x0) && (*(int*) (found + 0x10) != -1)) {
				return 1;
			}
		}
		else if (*(int*) (cmd + 0x1d) != -1) {
			found = plt_FindRecord(
				(char*) *(void**) (entity + 0x71),
				*(unsigned char*) (cmd + 0x18),
				*(unsigned char*) (cmd + 0x19)
			);
			if (found != (char*) 0x0 && *(int*) (found + 0x10) == *(int*) (cmd + 0x1d)) {
				d3_SelectSceneContext(
					(int) g_76fa60
						[((unsigned char*) g_7e3f30 + *(unsigned char*) entity)[*(unsigned char*) entity * 0x24c]],
					1
				);
				d3_DestroyObject((D3_OBJECT*) *(void**) (found + 0x14));
				*(void**) (found + 0x14) = 0;
				init_SetPflanzenMap(found, 0);
				*(int*) (found + 0x10) = -1;
				d3_SelectSceneContext(saved, 1);
			}
			if (result == (char*) 0x0) {
				return 0;
			}
			*(char**) (result + 6) = found;
			*result = '\x01';
			result[1] = '\x05';
			return 0;
		}

		if (needs_create != 0) {
			d3_SelectSceneContext(
				(int)
					g_76fa60[((unsigned char*) g_7e3f30 + *(unsigned char*) entity)[*(unsigned char*) entity * 0x24c]],
				1
			);
			found = plt_SetPlantMapSlot(
				*(void**) (entity + 0x71),
				*(unsigned char*) (cmd + 0x18),
				*(unsigned char*) (cmd + 0x19),
				*(unsigned short*) (cmd + 0x1a),
				*(unsigned char*) (cmd + 0x1c)
			);
			d3_SelectSceneContext(saved, 1);
		}

		if (found != (char*) 0x0) {
			status = '\x01';
			*(int*) (found + 4) = *(int*) (entity + 1);
			if (*(unsigned char*) (cmd + 0x1c) != 0) {
				*(int*) (found + 0x10) = *(int*) (cmd + 0x1d);
			}
		}
	}

	if (result != (char*) 0x0) {
		*(char**) (result + 6) = found;
		*result = status;
		result[1] = '\x05';
	}

	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

#endif
#if defined(REBREW_SERVER)
/* Chain handler: performs a record/zone lookup for a filtered entity.
 * Searches the plant record table, checks zone availability, and
 * optionally creates new plant map entries via plt_SetPlantMap.
 * Writes the found record pointer and status byte into *result. */
/* ADDRESS: SERVERDE 0x1000e0b0 */
int cm_ChainRecordLookup(int cmd, char* result)
{
	char status;
	void* entity;
	char* rec;
	char* found;
	int needs_create;

	status = '\x02';
	found = (char*) 0x0;
	needs_create = 0;

	*(int*) (cmd + 0x10) = plt_NextDynamicMapEntryId;
	entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (cmd + 0x14));
	if (entity != (void*) 0x0) {
		rec = plt_FindPlantInfo(*(unsigned short*) (cmd + 0x1a));

		if ((rec == (char*) 0x0) || (*(unsigned char*) (cmd + 0x1c) != 0) ||
			(plt_CheckZoneAvailability(
				 *(int*) ((char*) entity + 0x71),
				 *(unsigned char*) (cmd + 0x18),
				 *(unsigned char*) (cmd + 0x19),
				 (unsigned char) rec[0x42]
			 ) != 0)) {
			needs_create = 1;
		}

		if (*(unsigned char*) (cmd + 0x1c) != 0) {
			found = plt_FindRecord(
				*(void**) ((char*) entity + 0x71),
				*(unsigned char*) (cmd + 0x18),
				*(unsigned char*) (cmd + 0x19)
			);
			if ((found != (char*) 0x0) && (*(int*) (found + 0x10) != -1)) {
				return 1;
			}
		}
		else if (*(int*) (cmd + 0x1d) != -1) {
			found = plt_FindRecord(
				*(void**) ((char*) entity + 0x71),
				*(unsigned char*) (cmd + 0x18),
				*(unsigned char*) (cmd + 0x19)
			);
			if (result == (char*) 0x0) {
				return 0;
			}
			*(char**) (result + 6) = found;
			*result = '\x01';
			result[1] = '\x05';
			return 0;
		}

		if (needs_create != 0) {
			found = (char*) plt_SetPlantMap(
				*(int*) ((char*) entity + 0x71),
				*(unsigned char*) (cmd + 0x18),
				*(unsigned char*) (cmd + 0x19),
				*(unsigned short*) (cmd + 0x1a),
				*(unsigned char*) (cmd + 0x1c)
			);
		}

		if (found != (char*) 0x0) {
			status = '\x01';
			*(int*) (found + 4) = *(int*) ((char*) entity + 1);
			if (*(unsigned char*) (cmd + 0x1c) != 0) {
				*(int*) (found + 0x10) = *(int*) (cmd + 0x1d);
			}
		}
	}

	if (result != (char*) 0x0) {
		result[1] = '\x05';
		*result = status;
		*(char**) (result + 6) = found;
	}

	return 0;
}
#endif

#if defined(REBREW_SERVER)
/* Execution handler: allocates a sermon theme (Thema Predigt)
 * for a church/religious building entity. */
/* ADDRESS: SERVERDE 0x1000e200 */
int cm_ExAllocThemaPredigt(int cmd, char* result)
{
	int field;
	char* obj;
	char* dst;
	uint f;

	*(int*) (cmd + 0x10) = gm_NextEntityId;
	field = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x14));
	*(int*) (cmd + 0x14) = field;
	obj = gm_AllocObjekt(field, 0x1b5, 1);
	if (obj == 0) {
		return 1;
	}
#if defined(REBREW_SERVERDE)
	dst = obj + 0x1c;
	f = 0x99099 * (unsigned char) *(char*) (cmd + 3);
	*(int*) ((int) srv_ConnectionSlots + 0x264208 + f * 4) = *(int*) (obj + 2);
	obj[0x12] = 0x40;
	memcpy(dst, (const void*) (cmd + 0x18), 7);
#else
	f = 0x99099 * (unsigned char) *(char*) (cmd + 3);
	cmd += 0x18;
	dst = obj + 0x1c;
	*(int*) ((int) srv_ConnectionSlots + 0x264208 + f * 4) = *(int*) (obj + 2);
	obj[0x12] = 0x40;
	memcpy(dst, (const void*) cmd, 7);
#endif
	obj[0x22] = 0;
	LogMessageInternal(
		"D:\\Develop\\DieGildeAddOn\\command\\command.c",
		0x40db,
		"cm_ExAllocThemaPredigt(): Executed",
		1
	);
	if (result != 0) {
		*result = 1;
		result[1] = 3;
		*(char**) (result + 6) = obj;
	}
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* ADDRESS: GOLDTL 0x004ca2e0 */
/* ADDRESS: GOLD 0x004c9740 */
/* ADDRESS: GOLDDETL 0x004b7ac0 */
/* ADDRESS: GOLDDE 0x004c9740 */
int cm_ExAllocThemaPredigt(char* x, char* out)
{
	char* obj;
	char* dst;

	if (nt_ClientSocket != -1) {
		gm_NextEntityId = *(int*) (x + 0x10);
	}
	*(int*) (x + 0x14) = cm_ResolveSpecialEntityId((char*) x, *(int*) (x + 0x14));
	obj = gm_AllocObjekt(*(int*) (x + 0x14), 0x1b5, 1);
	if (obj == 0) {
		return 1;
	}
	cm_LastObjectId = *(int*) (obj + 2);
	obj[0x12] = 0x40;
	x += 0x18;
	dst = obj + 0x1c;
	memcpy(dst, x, 7);
	obj[0x22] = 0;
	if (out != 0) {
		out[0] = 1;
		out[1] = 3;
		*(char**) (out + 6) = obj;
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

/* ADDRESS: GOLDTL 0x004ca360 */
/* ADDRESS: GOLDDETL 0x004b7b40 */
/* ADDRESS: GOLDDE 0x004c97c0 */
/* ADDRESS: GOLD 0x004c97c0 */
int cm_ExWalkToDummyAction(void* cmd, char* out)
{
	char buf[0x80];
	int handle;

	sprintf(buf, "sp_%i", *(int*) ((char*) cmd + 0x10));
	handle = ch_FindCharacterByName(buf);
	if (handle == 0) {
		return 0;
	}
	ch_CreateAction(
		(char*) handle,
		0x2d,
		*(int*) ((char*) cmd + 0x14),
		*(int*) ((char*) cmd + 0x18),
		*(int*) ((char*) cmd + 0x1c)
	);
	if (out != 0) {
		out[0] = 2;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004c9830 */
/* ADDRESS: GOLDTL 0x004ca3d0 */
/* ADDRESS: GOLDDETL 0x004b7bb0 */
/* ADDRESS: GOLDDE 0x004c9830 */
int cm_ExChrWalkToDummy(char* command, char* result)
{
	int saved;
	char buf[0x80];
	char* character;
	char* s;
	char* r;
	char* dummy;
	char* queuedWalk;
	int k;

	s = 0;
	r = 0;
	sprintf(buf, "sp_%i", *(int*) (command + 0x10));
	character = (char*) ch_FindCharacterByName(buf);
	if (character == 0) {
		return 1;
	}
	if (*(int*) (command + 0x18) != -1) {
		s = (char*) gm_FindRecordById(*(int*) (command + 0x18));
	}
	else {
		r = (char*) gm_SearchTable67(*(int*) (command + 0x14));
	}
	saved = d3_CurrentContextIndex;
	if (*(int*) (command + 0x18) != -1) {
		k = init_EnsureObjektSceneContext(s);
	}
	else if (*(int*) (command + 0x14) != -1) {
		k = init_AllocateGebaeudeSceneSlot(r);
	}
	else {
		k = 0;
	}
	if (k == -1) {
		return 2;
	}
	if (ch_SceneBusyTable[k * CHR_DUMMY_SCENE_STRIDE] != 0) {
		return 3;
	}
	if (command[0x1c] != 0) {
		d3_SelectSceneContext(k, 1);
		dummy = d3_FindSceneObject(0, 0x160, 0, command + 0x1c);
		d3_SelectSceneContext(saved, 1);
		if (dummy == 0) {
			return 4;
		}
		ch_QueueStandUpAnimation(character, "sitzend/aufstehen");
		queuedWalk = ch_QueueWalkToDummy(character, dummy);
		if (queuedWalk != 0) {
			strcpy(queuedWalk + 0x70, "cm_ExChrWalkToDummy");
		}
	}
	else {
		ch_QueueStandUpAnimation(character, "sitzend/aufstehen");
		ch_CreateAction(character, 0x39, k);
	}
	if (result != 0) {
		result[0] = 1;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004c99b0 */
/* ADDRESS: GOLDTL 0x004ca560 */
/* ADDRESS: GOLDDETL 0x004b7d40 */
/* ADDRESS: GOLDDE 0x004c99b0 */
int cm_ExChrGotoSceneObject(char* x, char* out)
{
	char buf[0x80];
	char* o;
	int id;
	BUILDING_RECORD* s;
	OBJECT_INSTANCE* d;
	char* r;
	char* t;
	char* m;
	int k;
	int dk;
	int saved;

	s = 0;
	d = 0;
	id = -1;
	sprintf(buf, "sp_%i", *(int*) (x + 0x10));
	o = (char*) ch_FindCharacterByName(buf);
	if (o == 0) {
		return 1;
	}
	if (*(int*) (x + 0x14) != -1) {
		s = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, *(int*) (x + 0x14));
		if (s == 0) {
			return 2;
		}
	}
	if (*(int*) (x + 0x18) != -1) {
		d = (OBJECT_INSTANCE*) gm_QueryEntities(s->object_list_head.s32, 1, 1, *(int*) (x + 0x18));
		if (d == 0) {
			return 3;
		}
	}
	if (d != 0 && d->type.s16 != 0xfd) {
		k = init_EnsureObjektSceneContext((char*) d);
	}
	else if (s != 0 && gm_CheckEntityType((char*) s) != 0) {
		k = init_AllocateGebaeudeSceneSlot((char*) s);
		d = (OBJECT_INSTANCE*) gm_QueryEntities(s->object_list_head.s32, 1, 0, 0xfd);
	}
	else {
		k = 0;
	}
	if (k >= 0) {
		dk = -1;
		if (d != 0) {
			dk = d->entity_id.s32;
		}
		if (s != 0) {
			id = s->entity_id.s32;
		}
		if (k != 0) {
			t = (char*) gm_LookupEntityRecordById(*(int*) (x + 0x10));
			if (t != 0) {
				d3_UpdateEntityTextureVariant(t);
			}
		}
		ch_CreateAction(o, 0x38, 0);
		if (k != 0) {
			r = ch_CreateAction(o, 0x33, k, id, dk);
			if (r != 0) {
				strcpy(r + 0xf0, x + 0x1c);
			}
		}
		else if (s->scene_object.s32 != 0) {
			r = ch_CreateAction(o, 0x33, 0, -1, -1);
			if (r != 0) {
				saved = d3_CurrentContextIndex;
				d3_SelectSceneContext(0, 1);
				m = d3_FindSceneObject((char*) s->scene_object.s32, 0x100, 0, x + 0x1c);
				if (m != 0) {
					d3_TransformPoint(m, m + 0x4c, r + 0x180);
					r[0x17c] = 1;
				}
				else {
					strcpy(r + 0xf0, x + 0x1c);
				}
				d3_SelectSceneContext(saved, 1);
			}
		}
		ch_CreateAction(o, 0x38, 1);
	}
	if (out != 0) {
		out[0] = 2;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004c9c10 */
/* ADDRESS: GOLDTL 0x004ca7c0 */
/* ADDRESS: GOLDDETL 0x004b7fa0 */
/* ADDRESS: GOLDDE 0x004c9c10 */
int cm_ExCancelCharacterActions(CM_CANCEL_CHARACTER_ACTIONS_CMD* command, char* result)
{
	char buf[0x80];
	char* character;

	sprintf(buf, "sp_%i", command->character_id);
	character = (char*) ch_FindCharacterByName(buf);
	if (character == 0) {
		return 2;
	}
	ch_CancelActionQueue(character);
	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004c9c80 */
/* ADDRESS: GOLDTL 0x004ca830 */
/* ADDRESS: GOLDDETL 0x004b8010 */
/* ADDRESS: GOLDDE 0x004c9c80 */
int cm_SetCharacterPosition(char* packet, char* result)
{
	char character_name[0x80];
	char* character;

	sprintf(character_name, "sp_%i", *(int*) (packet + 0x10));
	character = (char*) ch_FindCharacterByName(character_name);
	if (character == 0) {
		return 1;
	}
	ch_SetPosition(character, (float*) (packet + 0x14), 1);
	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004c9d00 */
/* ADDRESS: GOLDTL 0x004ca8b0 */
/* ADDRESS: GOLDDETL 0x004b8090 */
/* ADDRESS: GOLDDE 0x004c9d00 */
int cm_ExCreateAction0x38(char* x, char* out)
{
	char buf[0x80];
	char* o;

	sprintf(buf, "sp_%i", *(int*) (x + 0x10));
	o = (char*) ch_FindCharacterByName(buf);
	if (o == 0) {
		return 1;
	}
	ch_CreateAction(o, 0x38, *(int*) (x + 0x14));
	if (out != 0) {
		out[0] = 2;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004c9d80 */
/* ADDRESS: GOLDTL 0x004ca930 */
/* ADDRESS: GOLDDETL 0x004b8110 */
/* ADDRESS: GOLDDE 0x004c9d80 */
int cm_ExSpawnBuildingCharacter(char* params, char* out)
{
	char* result;

	result =
		init_SpawnBuildingCharacter(*(int*) (params + 0x10), *(int*) (params + 0x14), *(int*) (params + 0x18), 0, 0);
	if (result == 0) {
		return 1;
	}
	if (out != 0) {
		out[0] = 2;
		out[1] = 7;
		*(char**) (out + 6) = result;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004ca970 */
/* ADDRESS: GOLDDETL 0x004b8150 */
/* ADDRESS: GOLDDE 0x004c9dc0 */
int cm_ExChrGotoBuilding(char* e, char* out)
{
	BUILDING_RECORD* C;
	int row;
	int col;
	float height;
	BUILDING_RECORD* B;
	float pos[4];
	int saved;
	BUILDING_RECORD* A;
	char buf[0x80];
	char buf2[0x80];
	char* o;
	char* u;
	OBJECT_INSTANCE* q;
	char* r;
	char* m;
	char* name;
	int k;

	C = 0;
	u = 0;
	/* The original's code shows that the compiler removed a loop somewhere in this function; what it did is unknown. */
	for (k = 0; k < 1; k++) {
	}
	sprintf(buf2, "sp_%i", *(int*) (e + 0x10));
	o = (char*) ch_FindCharacterByName(buf2);
	if (o == 0) {
		return 1;
	}
	A = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x44);
	if (*(int*) (e + 0x14) != -1) {
		B = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0x14));
		if (B == 0) {
			return 1;
		}
	}
	else {
		B = A;
	}
	if (((CH_CHARACTER_RECORD*) o)->f_2c != -1) {
		C = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((CH_CHARACTER_RECORD*) o)->f_2c);
	}

	saved = d3_CurrentContextIndex;
	if (C != 0 && gm_CheckEntityType((char*) C) != 0) {
		k = d3_GetContextIndex(((CH_CHARACTER_RECORD*) o)->f_88);
		d3_SelectSceneContext(k, 1);
		if (k < 0) {
			goto end;
		}
		if (((CH_CHARACTER_RECORD*) o)->f_30 != -1) {
			q = (OBJECT_INSTANCE*) gm_QueryEntities(C->object_list_head.s32, 1, 1, ((CH_CHARACTER_RECORD*) o)->f_30);
			if (q != 0 && q->type.u16 != 0xfd) {
				name = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[q->type.u16];
				sprintf(buf, "dummy_gate_ob_%s", strupr(name + 1));
				q = (OBJECT_INSTANCE*) gm_QueryEntities(C->object_list_head.s32, 1, 0, 0xfd);
				k = init_AllocateGebaeudeSceneSlot((char*) C);
				if (k >= 0 && q != 0) {
					ch_QueueStandUpAnimation(o, "sitzend/aufstehen");
					r = ch_UseGate(o, buf, "dummy_gate_ob_AUSSEN_RAUM", k, C->entity_id.s32, q->entity_id.s32);
					if (r != 0) {
						name = e + 0x3d;
						m = r + 0x70;
						while ((*m++ = *name++) != 0) {
						}
					}
				}
			}
		}

		if (B->entity_id.s32 != C->entity_id.s32) {
			k = init_AllocateGebaeudeSceneSlot((char*) C);
			if (k < 0) {
				goto end;
			}
			d3_SelectSceneContext(k, 1);
			u = d3_FindSceneObject(0, 0x100, 0, "dummy_TRANSPORTER_ENTRY");
			if (u != 0) {
				m = *(char**) (tp_ch_PathGrid + k * PATHGRID_STRIDE * 4);
				d3_TransformPoint(u, u + 0x4c, (char*) pos);
				if (d3sm_3D2SuperMap((float*) m, pos, &col, &row, &height) != 0) {
					r = ch_CreateAction(o, 0x2d, col, row, k);
					if (r != 0) {
						strcpy(r + 0x70, e + 0x3d);
					}
				}
			}

			ch_CreateAction(o, 0x38, 0);
			r = ch_CreateAction(o, 0x33, 0, -1, -1);
			ch_CreateAction(o, 0x38, 1);
			if (r == 0) {
				d3_SelectSceneContext(saved, 1);
				return 1;
			}
			strcpy(r + 0x70, e + 0x3d);
			if (C->scene_object.s32 != 0) {
				d3_SelectSceneContext(0, 1);
				u = d3_FindSceneObject((char*) C->scene_object.s32, 0x100, 0, "dummy_TUER");
				if (u == 0) {
					u = d3_FindSceneObjectByPtrOrName(B->scene_object.p, 0x100, 0, "dummy_TUER");
				}
				if (u != 0) {
					d3_TransformPoint(u, u + 0x4c, (char*) pos);
				}
				else {
					d3_TransformPoint(C->scene_object.p, C->scene_object.p + 0x4c, (char*) pos);
				}
				*(float*) (r + 0x180) = pos[0];
				*(float*) (r + 0x184) = pos[1];
				*(float*) (r + 0x188) = pos[2];
				r[0x17c] = 1;
			}
		}
	}
	else {
		if (((CH_CHARACTER_RECORD*) o)->f_2c != A->entity_id.s32 && ((CH_CHARACTER_RECORD*) o)->f_2c != -1) {
			k = d3_GetContextIndex(((CH_CHARACTER_RECORD*) o)->f_88);
			if (k < 0) {
				goto end;
			}
			d3_SelectSceneContext(k, 1);
			ch_QueueStandUpAnimation(o, "sitzend/aufstehen");
			u = d3_FindSceneObject(0, 0x100, 0, "dummy_EINGANG");
			if (u != 0) {
				m = *(char**) (tp_ch_PathGrid + k * PATHGRID_STRIDE * 4);
				d3_TransformPoint(u, u + 0x4c, (char*) pos);
				if (d3sm_3D2SuperMap((float*) m, pos, &col, &row, &height) != 0) {
					r = ch_CreateAction(o, 0x2d, col, row, k);
					if (r != 0) {
						name = e + 0x3d;
						m = r + 0x70;
						while ((*m++ = *name++) != 0) {
						}
					}
				}
			}

			ch_CreateAction(o, 0x38, 0);
			r = ch_CreateAction(o, 0x33, 0, -1, -1);
			ch_CreateAction(o, 0x38, 1);
			if (r != 0) {
				name = e + 0x3d;
				m = r + 0x70;
				while ((*m++ = *name++) != 0) {
				}
				strcpy(r + 0xf0, "dummy_TUER");
				if (C != 0) {
					u = d3_FindSceneObject((char*) C->scene_object.s32, 0x100, 0, "dummy_TUER");
					if (u != 0) {
						d3_TransformPoint(u, u + 0x4c, (char*) pos);
					}
					else if (C->scene_object.s32 != 0) {
						d3_TransformPoint(C->scene_object.p, C->scene_object.p + 0x4c, (char*) pos);
					}
					else {
						ReportMessage("cm_ExChrGotoBuilding(): start->D3Object is NULL!");
					}
					r[0x17c] = 1;
					*(float*) (r + 0x180) = pos[0];
					*(float*) (r + 0x184) = pos[1];
					*(float*) (r + 0x188) = pos[2];
				}
			}
		}
	}

	if (gm_CheckEntityType((char*) B) == 0) {
		d3_SelectSceneContext(0, 1);
		if (e[0x1d]) {
			u = d3_FindSceneObject(0, 0x100, 0, e + 0x1d);
		}
		else if (B->scene_object.s32 != 0) {
			if (((CH_CHARACTER_RECORD*) o)->f_124 != 0) {
				u = he_PickRandomTransporterDummy(B->scene_object.p);
			}
			else {
				u = d3_FindSceneObject((char*) B->scene_object.s32, 0x100, 0, "dummy_TUER");
				if (u == 0) {
					u = d3_FindSceneObjectByPtrOrName(B->scene_object.p, 0x100, 0, "dummy_TUER");
				}
			}
			if (u == 0) {
				u = B->scene_object.p;
			}
		}
		if (u != 0) {
			m = *(char**) tp_ch_PathGrid;
			d3_TransformPoint(u, u + 0x4c, (char*) pos);
			if (d3sm_3D2SuperMap((float*) m, pos, &col, &row, &height) != 0) {
				r = ch_CreateAction(o, 0x2d, col, row, 0);
				if (r != 0) {
					strcpy(r + 0x70, e + 0x3d);
				}
			}
		}

		if (e[0x1c] != 0) {
			goto saved_exit;
		}
		if (*(int*) (e + 0x18) != -1) {
			k = init_EnsureObjektSceneContext(
				(char*) gm_QueryEntities(B->object_list_head.s32, 1, 1, *(int*) (e + 0x18))
			);
		}
		else {
			k = 0;
		}
		if (k >= 0) {
			if (*(int*) (e + 0x18) == -1) {
				ReportMessage("cm_ExChrGotoBuilding(): invalid room-id (cm_ID_NONE)");
			}
			else if ((char*) gm_QueryEntities(B->object_list_head.s32, 1, 1, *(int*) (e + 0x18)) == 0) {
				ReportMessage("cm_ExChrGotoBuilding(): invalid room-id (raum==NULL)");
			}
			ch_CreateAction(o, 0x38, 0);
			r = ch_CreateAction(o, 0x33, k, B->entity_id.s32, *(int*) (e + 0x18));
			if (r != 0) {
				strcpy(r + 0x70, e + 0x3d);
			}
			ch_CreateAction(o, 0x38, 1);
		}
		else {
			ReportMessage("cm_ExChrGotoBuilding(): Could not find universe...");
		}
		r = ch_CreateAction(o, 0x39, k);
		if (r != 0) {
			strcpy(r + 0x70, e + 0x3d);
		}
	}
	else {
		if (B->entity_id.s32 != ((CH_CHARACTER_RECORD*) o)->f_2c) {
			d3_SelectSceneContext(0, 1);
			u = d3_FindSceneObject((char*) B->scene_object.s32, 0x100, 0, "dummy_TUER");
			if (u == 0) {
				u = d3_FindSceneObjectByPtrOrName(B->scene_object.p, 0x100, 0, "dummy_TUER");
			}
			if (u != 0) {
				m = *(char**) tp_ch_PathGrid;
				d3_TransformPoint(u, u + 0x4c, (char*) pos);
				if (d3sm_3D2SuperMap((float*) m, pos, &col, &row, &height) != 0) {
					r = ch_CreateAction(o, 0x2d, col, row, 0);
					if (r != 0) {
						strcpy(r + 0x70, e + 0x3d);
					}
				}
			}
		}
		if (e[0x1c] != 0) {
			goto saved_exit;
		}

		q = (OBJECT_INSTANCE*) gm_QueryEntities(B->object_list_head.s32, 1, 1, *(int*) (e + 0x18));
		if (q == 0) {
			q = (OBJECT_INSTANCE*) gm_QueryEntities(B->object_list_head.s32, 1, 0, 0xfd);
		}
		if (q == 0) {
			k = init_AllocateGebaeudeSceneSlot((char*) B);
			if (k < 0) {
				goto saved_exit;
			}
			ch_CreateAction(o, 0x38, 0);
			r = ch_CreateAction(o, 0x33, k, B->entity_id.s32, -1);
			if (r != 0) {
				strcpy(r + 0x70, e + 0x3d);
				strcpy(r + 0xf0, "dummy_TRANSPORTER");
			}
			ch_CreateAction(o, 0x38, 1);
		}
		else if (q->type.u16 == 0xfd) {
			if (B->entity_id.s32 == ((CH_CHARACTER_RECORD*) o)->f_2c) {
				goto saved_exit;
			}
			k = init_AllocateGebaeudeSceneSlot((char*) B);
			if (k < 0) {
				goto end;
			}
			ch_CreateAction(o, 0x38, 0);
			r = ch_CreateAction(o, 0x33, k, B->entity_id.s32, q->entity_id.s32);
			if (r != 0) {
				strcpy(r + 0x70, e + 0x3d);
				strcpy(r + 0xf0, "dummy_TRANSPORTER_ENTRY");
			}
			ch_CreateAction(o, 0x38, 1);
			d3_SelectSceneContext(k, 1);
			if (((CH_CHARACTER_RECORD*) o)->f_124 != 0) {
				u = d3_FindSceneObject(0, 0x100, 0, "dummy_TRANSPORTER");
			}
			else {
				u = d3_FindSceneObject(0, 0x100, 0, "dummy_EINGANG");
			}
			if (u == 0) {
				goto saved_exit;
			}
			m = *(char**) (tp_ch_PathGrid + k * PATHGRID_STRIDE * 4);
			d3_TransformPoint(u, u + 0x4c, (char*) pos);
			if (d3sm_3D2SuperMap((float*) m, pos, &col, &row, &height) != 0) {
				r = ch_CreateAction(o, 0x2d, col, row, k);
				if (r != 0) {
					strcpy(r + 0x70, e + 0x3d);
				}
			}
		}
		else {
			k = init_EnsureObjektSceneContext((char*) q);
			name = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[q->type.u16];
			sprintf(buf, "dummy_gate_ob_%s", strupr(name + 1));
			if (C != 0) {
				r = ch_UseGate(o, "dummy_EINGANG", buf, k, C->entity_id.s32, q->entity_id.s32);
				if (r != 0) {
					strcpy(r + 0x70, e + 0x3d);
				}
			}
		}
	}

saved_exit:
	d3_SelectSceneContext(saved, 1);
	if (out != 0) {
		out[0] = 1;
		out[1] = 7;
		*(char**) (out + 6) = o;
	}
end:
	return 0;
}

/* ADDRESS: GOLD 0x004ca8a0 */
/* ADDRESS: GOLDTL 0x004cb450 */
/* ADDRESS: GOLDDETL 0x004b8c30 */
/* ADDRESS: GOLDDE 0x004ca8a0 */
int cm_ExUseGate(char* command, char* result)
{
	char source_gate_name[0x80];
	char character_lookup_name[0x80];
	char destination_gate_name[0x80];
	char* character;
	BUILDING_RECORD* building;
	OBJECT_INSTANCE* destination_gate_object;
	OBJECT_INSTANCE* source_gate_object;
	char* prototype_record;
	int source_gate_entity_id;
	int destination_scene_index;
	sprintf(character_lookup_name, "sp_%i", *(int*) (command + 0x10));
	character = (char*) ch_FindCharacterByName(character_lookup_name);
	if (!character) {
		return 1;
	}
	building = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, *(int*) (command + 0x14));
	destination_gate_object =
		(OBJECT_INSTANCE*) gm_QueryEntities(building->object_list_head.s32, 1, 1, *(int*) (command + 0x18));
	source_gate_entity_id = ((CH_CHARACTER_RECORD*) character)->f_30;
	if (source_gate_entity_id != -1) {
		source_gate_object =
			(OBJECT_INSTANCE*) gm_QueryEntities(building->object_list_head.s32, 1, 1, source_gate_entity_id);
	}
	else {
		source_gate_object = (OBJECT_INSTANCE*) gm_QueryEntities(building->object_list_head.s32, 1, 0, 0xfd);
	}
	if (destination_gate_object->type.u16 == 0xfd) {
		destination_scene_index = init_AllocateGebaeudeSceneSlot((char*) building);
		sprintf(destination_gate_name, "dummy_gate_ob_AUSSEN_RAUM");
	}
	else {
		prototype_record = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[destination_gate_object->type.u16];
		destination_scene_index = init_EnsureObjektSceneContext((char*) destination_gate_object);
		sprintf(destination_gate_name, "dummy_gate_ob_%s", strupr(prototype_record + 1));
	}
	prototype_record = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[source_gate_object->type.u16];
	sprintf(source_gate_name, "dummy_gate_ob_%s", strupr(prototype_record + 1));
	if (destination_scene_index >= 0) {
		ch_UseGate(
			character,
			source_gate_name,
			destination_gate_name,
			destination_scene_index,
			building->entity_id.s32,
			destination_gate_object->entity_id.s32
		);
	}
	if (result) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004caa20 */
/* ADDRESS: GOLDTL 0x004cb5d0 */
/* ADDRESS: GOLDDETL 0x004b8db0 */
/* ADDRESS: GOLDDE 0x004caa20 */
int cm_ExPlayCharacterAnimation(void* s, char* out)
{
	char buf[0x80];
	int r;

	sprintf(buf, "sp_%i", *(int*) ((char*) s + 0x10));
	r = ch_FindCharacterByName(buf);
	if (r == 0) {
		return 2;
	}
	ch_QueuePlayAnimation(r, (char*) s + 0x14, ((unsigned char*) s)[0x44]);
	if (out != 0) {
		out[0] = 2;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}

#endif

#if !defined(REBREW_SERVERDE)
/*
 * Ghidra decompilation reference:
 * /+
 *    Origin: GAME
 *    Size: 3B
 *    CFlags:
 *    Symbol: _chain_handler_noop
 *    Files: DieGildeAddOn/command/command.c * / *
 * int __cdecl cm_ChainNoop(void)
 *
 * {
 *   return 0;
 * }
 */
/* Chain handler: no-op stub that always returns 0. */
/* ADDRESS: SERVER 0x1000f3a0 */
int cm_ChainNoop(void)
{
	return 0;
}

#endif
/* ADDRESS: GOLDTL 0x004cb650 */
/* ADDRESS: GOLD 0x004caaa0 */
/* ADDRESS: GOLDDETL 0x004b8e30 */
/* ADDRESS: SERVERDE 0x1000e290 */
/* ADDRESS: GOLDDE 0x004caaa0 */
int cm_ExSetGebBesitzer(int cmd, char* result)
{
	ushort* building;
	ushort* old_owner;
	ushort* new_owner;
	uint old_owner_value;
	uint new_owner_value;

	building = gm_StartFilteredEntitySearch(1, 1, *(int*) (cmd + 0x10));
	if (building == (ushort*) 0) {
#if defined(REBREW_SERVER) /* the clients do not log here; serverde_build.h compiles it out for SERVERDE */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x4972,
			"cm_ExSetGebBesitzer(): Could not find geb",
			1
		);
#endif
		return 1;
	}

	old_owner = (ushort*) gm_LookupEntityRecordById(*(int*) (cmd + 0x18));
	if ((old_owner == (ushort*) 0) && (*(int*) (cmd + 0x18) != -1)) {
#if defined(REBREW_SERVER) /* the clients do not log here; serverde_build.h compiles it out for SERVERDE */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x4980,
			"cm_ExSetGebBesitzer(): Could not find besitzer_id",
			1
		);
#endif
		return 1;
	}

	new_owner = (ushort*) gm_LookupEntityRecordById(*(int*) (cmd + 0x14));
	if ((new_owner == (ushort*) 0) && (*(int*) (cmd + 0x14) != -1)) {
#if defined(REBREW_SERVER) /* the clients do not log here; serverde_build.h compiles it out for SERVERDE */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x4990,
			"cm_ExSetGebBesitzer(): Could not find eigentuemer_id",
			1
		);
#endif
		return 2;
	}

	old_owner_value = *(ushort*) old_owner;
	new_owner_value = *(ushort*) new_owner;
	gm_AssignBuildingOwner((char*) building, new_owner_value, old_owner_value);

	if (result != (char*) 0) {
		*result = '\x02';
		result[1] = '\0';
		*(int*) (result + 6) = 0;
	}
	return 0;
}

#if !defined(REBREW_SERVER)
#if defined(REBREW_GOLD)
#define lpGebaeudePROT ((unsigned char*) g_entity_type_table)
#endif
/* ADDRESS: GOLD 0x004cab40 */
/* ADDRESS: GOLDTL 0x004cb6f0 */
/* ADDRESS: GOLDDETL 0x004b8ed0 */
/* ADDRESS: GOLDDE 0x004cab40 */
int cm_ExAssignResidence(CM_ASSIGN_RESIDENCE_CMD* request, char* result)
{
	struct BUILDING_SLOT_LIMITS slot_limits;
	unsigned char* new_building;
	unsigned char* previous_building;
	ENTITY_SLOT* resident_slot;

	new_building = (unsigned char*) gm_StartFilteredEntitySearch(1, 1, request->building_id);
	if (new_building == 0) {
		return 1;
	}
	resident_slot = (ENTITY_SLOT*) gm_LookupEntityRecordById(request->entity_id);
	if (resident_slot == 0 && request->entity_id != -1) {
		return 1;
	}
	if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[new_building[0]].category == 1) {
		gm_GetBuildingSlotLimits(new_building[0], (int*) &slot_limits);
		if (new_building[0x65] >= slot_limits.capacity) {
			return 1;
		}
		new_building[0x65]++;
	}
	previous_building = resident_slot->current_building.up;
	if (previous_building != 0 && ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[previous_building[0]].category == 1 &&
		previous_building[0x65] > 0) {
		previous_building[0x65]--;
	}
	resident_slot->current_building.up = new_building;
	if (result != 0) {
		result[0] = 1;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}
#if defined(REBREW_GOLD)
#undef lpGebaeudePROT
#endif

#endif

#if defined(REBREW_GOLD)
#define lpGebaeudePROT (*(char**) &lpGebaeudePROT)
/* Inferred command name; Gold additionally inflates and relights the replacement object. */
/* ADDRESS: GOLD 0x004cac40 */
/* ADDRESS: GOLDDE 0x004cac40 */
int cm_ExUpgradeBuilding(char* upgradeCmd, char* replyData)
{
	BUILDING_RECORD* upgradeBuilding;
	BUILDING_UPGRADE_PROTO* rec;
	char name[0x80];
	char path[0x104];
	char tmp[256];
	float vec[4];
	float direction[3];
	float angles[3];
	int saved;
	int h;
	int obj;
	int i;
	int res;

	if (nt_ClientSocket != -1) {
		gm_NextEntityId = *(int*) (upgradeCmd + 0x14);
	}
	upgradeBuilding = gm_StartFilteredEntitySearch(1, 1, *(int*) (upgradeCmd + 0x10));
	if (upgradeBuilding == 0) {
		return 1;
	}
	rec = &((BUILDING_UPGRADE_PROTO*) lpGebaeudePROT)[upgradeBuilding->type.u8];
	if (rec->level >= rec->max_level) {
		ReportMessage("cm_ExSetGebUpgrade(): already highest level");
		return 1;
	}
	upgradeBuilding->type.u8 = (upgradeBuilding->type.u8 + 1);
	upgradeBuilding->condition_percent.u8 =
		((100 - (int) (signed char) upgradeBuilding->condition_percent.u8) / 2 +
		 (signed char) upgradeBuilding->condition_percent.u8);
	gm_SetBuildingWorkerLimits((unsigned char*) upgradeBuilding);
	gm_InitBuildingStartingGoods((unsigned char*) upgradeBuilding);
	if (rec->kind == 0x1d) {
		gv_UpgradeField((unsigned char*) upgradeBuilding);
	}
	strcpy(name, "gb_");
	strcat(name, &((BUILDING_UPGRADE_PROTO*) lpGebaeudePROT)[upgradeBuilding->type.u8].name);
	strupr(name + 2);
	i = 0;
	for (;;) {
		if (rec->kind == 0x21) {
			if (*(g_slot_table + 9 + (upgradeBuilding->slot_index.u16) * 0x21c) == 1) {
				sprintf(path, "%sgebaeude/*%s_A.ogr", d3_GroupsPath, name);
			}
			else {
				sprintf(path, "%sgebaeude/*%s_B.ogr", d3_GroupsPath, name);
			}
		}
		else if (i != 0) {
			sprintf(path, "%sgebaeude/*%s_%c.ogr", d3_GroupsPath, name, (int) (char) (i + '@'));
		}
		else {
			sprintf(path, "%sgebaeude/*%s.ogr", d3_GroupsPath, name);
		}
		if (vfs_ResolvePath(path, ((int) vfs_RootDir), ((int) vfs_RootDir), tmp) != 0) {
			break;
		}
		i++;
		if (i >= 4) {
			goto done;
		}
	}
	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	h = upgradeBuilding->scene_object.s32;
	d3_TransformPoint((char*) h, (char*) (h + 0x4c), (int*) vec);
	obj = d3_LoadObjectFile(path, 0, 0);
	if (obj == 0) {
		sprintf(name, "cm_ExGebUpgrade(): Could not load 3D-Object-Group '%s'...", path);
		ReportMessage(name);
		goto restore;
	}
	else {
		float radius;

		d3_TransformDirection((char*) upgradeBuilding->scene_object.s32, d3_UnitAxisVectors, direction);
		angles[0] = 0;
		angles[1] = 0;
		angles[2] = 0;
		angles[1] = d3_SignedPlanarAngle(d3_UnitAxisVectors, direction);
		d3_SetNodePosition((char*) obj, (int*) vec);
		d3_SetObjectRotation((char*) obj, (int*) angles);
		d3_SetObjectGroundPosition((char*) obj, vec);
		if (d3_SceneCellTree != 0) {
			d3_RemoveSubTreeFromCellTree(upgradeBuilding->scene_object.s32, d3_SceneCellTree);
		}
		d3_DestroyObject((D3_OBJECT*) upgradeBuilding->scene_object.p);
		if (*(int*) (obj + 0x1cc) == 0) {
			d3_InflateObject((char*) obj);
		}
		if (*(int*) (obj + 0x1ec) != 0 &&
			d3_ComputeObjectBoundingSphere((char*) obj, (char*) ((int) d3_ActiveCamera), vec, &radius)) {
			res = (radius * 1.8);
			h = (int) evt_LoadGfxScript((int) "Effekte/geb_upgrade.esc");
			if (h != 0) {
				evt_CallScriptFunction((char*) h, 6, (int) vec[0], (int) vec[1], (int) vec[2], (int) radius, res, obj);
				*(int*) (h + 0x104) = 0;
			}
		}
		d3_BindEntitySceneObject((char*) obj, (unsigned char*) upgradeBuilding, 2);
		d3_CreateEntityFlagPennant(upgradeBuilding);
		h = upgradeBuilding->scene_object.s32;
		if (h != 0) {
			float f;

			res = gm_GetSeason((char*) &gm_CurrentYear);
			if (res ==
				1) { /* NOLINT(bugprone-branch-clone): The native comparison chain preserves the measured extent. */
				(*(unsigned char*) &d3_CurrentSeason) = res;
			}
			else if (res == 0) {
				(*(unsigned char*) &d3_CurrentSeason) = res;
			}
			else if (res == 2) {
				(*(unsigned char*) &d3_CurrentSeason) = res;
			}
			else if (res == 3) {
				(*(unsigned char*) &d3_CurrentSeason) = res;
			}
			d3_ApplySeasonTextureSet(upgradeBuilding->scene_object.s32);
			d3_TraverseSceneObjects(
				(char*) ((unsigned int) d3_ActiveScene),
				(char*) upgradeBuilding->scene_object.s32,
				0x2c0,
				(void (*)(char*)) d3_ReparentFackelLights
			);
			f = (float) d3_DaylightPhaseIndex + d3_DaylightPhaseFraction;
			d3_VisitSceneObjects(
				(char*) ((unsigned int) d3_ActiveScene),
				upgradeBuilding->scene_object.p,
				0x21e,
				(char (*)(char*, void*)) d3_InterpolateObjectSlotCallback,
				&f
			);
			d3_UpdateObjectHierarchyLighting((char*) upgradeBuilding->scene_object.s32);
			if (upgradeBuilding->smoke_script_id != -1) {
				obj = (int) evt_FindScriptById(upgradeBuilding->smoke_script_id);
				if (obj != 0) {
					evt_RequestScriptExit(obj);
				}
				upgradeBuilding->smoke_script_id = -1;
				gm_UpdateBuildingSmokeEffect((char*) upgradeBuilding);
			}
		}
	}
restore:
	d3_SelectSceneContext(saved, 1);
done:
	gm_ObjectsAvailble(gm_ActiveTownIndex);
	if (replyData != 0) {
		replyData[0] = 2;
		replyData[1] = 0;
		*(int*) (replyData + 6) = 0;
	}
	return 0;
}
#undef lpGebaeudePROT

#endif

#if !defined(REBREW_SERVER)
#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
#if defined(REBREW_GOLD)
#define lpGebaeudePROT ((unsigned char*) g_entity_type_table)
#endif
/* ADDRESS: GOLDTL 0x004cb7f0 */
/* ADDRESS: GOLDDETL 0x004b8fd0 */
int cm_ExGebUpgrade(char* upgradeCmd, char* replyData)
{
	BUILDING_RECORD* upgradeBuilding;
	BUILDING_UPGRADE_PROTO* rec;
	char name[0x80];
	char path[0x104];
	char tmp[256];
	float vec[4];
	float direction[3];
	float angles[3];
	int saved;
	int h;
	int obj;
	int i;
	int res;

	if (nt_ClientSocket != -1) {
		gm_NextEntityId = *(int*) (upgradeCmd + 0x14);
	}
	upgradeBuilding = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, *(int*) (upgradeCmd + 0x10));
	if (upgradeBuilding == 0) {
		return 1;
	}
	rec = &((BUILDING_UPGRADE_PROTO*) lpGebaeudePROT)[upgradeBuilding->type.u8];
	if (rec->level >= rec->max_level) {
		ReportMessage("cm_ExSetGebUpgrade(): already highest level");
		return 1;
	}
	upgradeBuilding->type.u8 = (upgradeBuilding->type.u8 + 1);
	upgradeBuilding->condition_percent.u8 =
		((100 - (int) (signed char) upgradeBuilding->condition_percent.u8) / 2 +
		 (signed char) upgradeBuilding->condition_percent.u8);
	gm_SetBuildingWorkerLimits((unsigned char*) upgradeBuilding);
	gm_InitBuildingStartingGoods((unsigned char*) upgradeBuilding);
	if (rec->kind == 0x1d) {
		gv_UpgradeField((unsigned char*) upgradeBuilding);
	}
	strcpy(name, "gb_");
	strcat(name, &((BUILDING_UPGRADE_PROTO*) lpGebaeudePROT)[upgradeBuilding->type.u8].name);
	strupr(name + 2);
	i = 0;
	for (;;) {
		if (rec->kind == 0x21) {
			if (*(gm_EntitySlotTable + 9 + (upgradeBuilding->slot_index.u16) * 0x21c) == 1) {
				sprintf(path, "%sgebaeude/*%s_A.ogr", d3_GroupsPath, name);
			}
			else {
				sprintf(path, "%sgebaeude/*%s_B.ogr", d3_GroupsPath, name);
			}
		}
		else if (i != 0) {
			sprintf(path, "%sgebaeude/*%s_%c.ogr", d3_GroupsPath, name, (int) (char) (i + '@'));
		}
		else {
			sprintf(path, "%sgebaeude/*%s.ogr", d3_GroupsPath, name);
		}
		if (vfs_ResolvePath(path, (int) vfs_RootDir, (int) vfs_RootDir, tmp) != 0) {
			break;
		}
		i++;
		if (i >= 4) {
			goto done;
		}
	}
	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	h = upgradeBuilding->scene_object.s32;
	d3_TransformPoint((char*) h, (char*) (h + 0x4c), (char*) (int*) vec);
	obj = d3_LoadObjectFile(path, 0, 0);
	if (obj == 0) {
		sprintf(name, "cm_ExGebUpgrade(): Could not load 3D-Object-Group '%s'...", path);
		ReportMessage(name);
		goto restore;
	}
	else {
		float radius;

		d3_TransformDirection((char*) upgradeBuilding->scene_object.s32, d3_UnitAxisVectors, direction);
		angles[0] = 0;
		angles[1] = 0;
		angles[2] = 0;
		angles[1] = d3_SignedPlanarAngle(d3_UnitAxisVectors, direction);
		d3_SetNodePosition((int) (char*) obj, (int*) vec);
		d3_SetObjectRotation((int) (char*) obj, (int*) angles);
		d3_SetObjectGroundPosition((char*) obj, vec);
		if (d3_SceneCellTree != 0) {
			d3_RemoveSubTreeFromCellTree(upgradeBuilding->scene_object.s32, (int*) d3_SceneCellTree);
		}
		d3_DestroyObject((D3_OBJECT*) upgradeBuilding->scene_object.p);
		if (*(int*) (obj + 0x1ec) != 0 &&
			d3_ComputeObjectBoundingSphere((char*) obj, (char*) d3_ActiveCamera, vec, &radius)) {
			res = (radius * 1.8);
			h = (int) evt_LoadGfxScript((int) "Effekte/geb_upgrade.esc");
			if (h != 0) {
				evt_CallScriptFunction((char*) h, 6, (int) vec[0], (int) vec[1], (int) vec[2], (int) radius, res, obj);
				*(int*) (h + 0x104) = 0;
			}
		}
		d3_BindEntitySceneObject((char*) obj, (unsigned char*) upgradeBuilding, 2);
		d3_CreateEntityFlagPennant(upgradeBuilding);
		h = upgradeBuilding->scene_object.s32;
		if (h != 0) {
			float f;

			res = gm_GetSeason((char*) &gm_CurrentYear);
			/* NOLINTNEXTLINE(bugprone-branch-clone): the native code has these equal branches */
			if (res == 1) {
				d3_CurrentSeason = res;
			}
			else if (res == 0) {
				d3_CurrentSeason = res;
			}
			else if (res == 2) {
				d3_CurrentSeason = res;
			}
			else if (res == 3) {
				d3_CurrentSeason = res;
			}
			d3_ApplySeasonTextureSet(upgradeBuilding->scene_object.s32);
			d3_TraverseSceneObjects(
				(char*) d3_ActiveScene,
				(char*) upgradeBuilding->scene_object.s32,
				0x2c0,
				(void (*)(char*)) d3_ReparentFackelLights
			);
			f = (float) d3_DaylightPhaseIndex + d3_DaylightPhaseFraction;
			d3_VisitSceneObjects(
				d3_ActiveScene,
				upgradeBuilding->scene_object.s32,
				0x21e,
				(int) d3_InterpolateObjectSlotCallback,
				&f
			);
			if (upgradeBuilding->smoke_script_id != -1) {
				obj = (int) evt_FindScriptById(upgradeBuilding->smoke_script_id);
				if (obj != 0) {
					evt_RequestScriptExit((char*) obj);
				}
				upgradeBuilding->smoke_script_id = -1;
				gm_UpdateBuildingSmokeEffect((char*) upgradeBuilding);
			}
		}
	}
restore:
	d3_SelectSceneContext(saved, 1);
done:
	gm_ObjectsAvailble(gm_ActiveTownIndex);
	if (replyData != 0) {
		replyData[0] = 2;
		replyData[1] = 0;
		*(int*) (replyData + 6) = 0;
	}
	return 0;
}
#if defined(REBREW_GOLD)
#undef lpGebaeudePROT
#endif
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

#endif
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000e330 */
int cm_ExSetWohnsitz(int cmd, char* result)
{
	ushort* building;
	int resident;
	uchar* old_home;
	uint type_id;
	ushort caps[4];

	building = gm_StartFilteredEntitySearch(1, 1, *(int*) (cmd + 0x10));
	if (building == (ushort*) 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x49de,
			"cm_ExSetWohnsitz(): Could not find geb",
			1
		);
		return 1;
	}

	resident = gm_LookupEntityRecordById(*(int*) (cmd + 0x14));
	if ((resident == 0) && (*(int*) (cmd + 0x14) != -1)) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x49ec,
			"cm_ExSetWohnsitz(): Could not find player_id",
			1
		);
		return 1;
	}

	type_id = (uint) * (uchar*) building;
	if (*(char*) (g_entity_type_table + type_id * 0x24d) == '\x01') {
		gm_GetBuildingSlotLimits(type_id, (int*) caps);
		if ((ushort) * (uchar*) ((int) building + 0x65) >= caps[0]) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\command\\command.c",
				0x4a08,
				"cm_ExSetWohnsitz(): Residence is full",
				1
			);
			return 1;
		}
		*(uchar*) ((int) building + 0x65) = (uchar) (*(uchar*) ((int) building + 0x65) + 1);
	}

	old_home = *(uchar**) (resident + 0x170);
	if ((old_home != (uchar*) 0) && (*(char*) (g_entity_type_table + (uint) *old_home * 0x24d) == '\x01') &&
		(old_home[0x65] > 0)) {
		old_home[0x65] = old_home[0x65] - 1;
	}

	*(ushort**) (resident + 0x170) = building;

	if (result != (char*) 0) {
		*result = '\x01';
		result[1] = '\0';
		*(int*) (result + 6) = 0;
	}

	return 0;
}
#endif

/* Execution handler: upgrades a building one tier. Increments the type byte, recalculates worker
 * limits via gm_SetBuildingWorkerLimits, and adjusts building quality. Returns 1 if already at max
 * upgrade level. */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000e430 */
int cm_ExSetGebUpgrade(int cmd, char* result)
{
	ushort* building;
	uint type_id;
	char* entry;

	*(int*) (cmd + 0x14) = gm_NextEntityId;
	building = gm_StartFilteredEntitySearch(1, 1, *(int*) (cmd + 0x10));
	if (building == (ushort*) 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x4a94,
			"cm_ExSetGebUpgrade(): Could not find geb",
			1
		);
		return 1;
	}

	type_id = (uint) * (uchar*) building;
	entry = (char*) (g_entity_type_table + type_id + type_id * 0x24c);
	if ((uchar) entry[0x247] >= (uchar) entry[0x248]) {
		ReportMessage("cm_ExSetGebUpgrade(): already highest level");
		return 1;
	}

	*(uchar*) building = (uchar) (*(uchar*) building + 1);
	*(char*) (building + 0x2e) = (char) ((100 - (char) building[0x2e]) / 2) + (char) building[0x2e];

	gm_SetBuildingWorkerLimits((uchar*) building);
	gm_AllocBuildingDefaults((uchar*) building);

	if (*entry == '\x1d') {
		gv_UpgradeField((uchar*) building);
	}

	gm_ObjectsAvailble((uint) gm_ActiveTownIndex);

	if (result != (char*) 0) {
		*result = '\x02';
		result[1] = '\0';
		*(int*) (result + 6) = 0;
	}

	return 0;
}
#endif

/* ADDRESS: GOLDDETL 0x004b9470 */
/* ADDRESS: SERVERDE 0x1000e510 */
/* ADDRESS: GOLDDE 0x004cb100 */
int cm_ExDestroyBuilding(int cmd, char* result)
{
#ifndef REBREW_SERVER
	int saved_mode;
#endif
	ushort* building;
	ushort* match;
	int* slot_scan;
#ifndef REBREW_SERVER
	void* handle;

	saved_mode = d3_CurrentContextIndex;
#endif

	building = gm_StartFilteredEntitySearch(1, 1, *(int*) (cmd + 0x10));
	if (building == (ushort*) 0x0) {
#ifdef REBREW_SERVER
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x4c32,
			"cm_ExSetGebUpgrade(): Could not find geb",
			1
		);
#endif
		return 1;
	}

#ifndef REBREW_SERVER
	if ((char*) building == d2_SelectedBuilding) {
		sv_ResetSelectionState();
	}
#endif

	match = gm_QueryEntities(0, 2, 7, 4, 0x1d);
	while (match != (ushort*) 0x0) {
		if (*(int*) (match + 0xe) == *(int*) ((int) building + 1)) {
#ifdef REBREW_SERVER
			gm_RemoveEntityLink((int) match);
#else
			gm_RemoveClientEntityLink((char*) match);
#endif
		}
		match = gm_NextEntityQueryMatch();
	}

	slot_scan = (int*) (g_slot_table + 0x16c);
	do {
		if ((ushort*) *slot_scan == building) {
			*slot_scan = 0;
		}
		slot_scan = slot_scan + 0x87;
	} while ((int) slot_scan < (int) (g_slot_table + 0x6556c));

#ifndef REBREW_SERVER
	d3_SelectSceneContext(0, 1);
	if (d3_SceneCellTree != 0) {
		d3_RemoveSubTreeFromCellTree(*(int*) ((char*) building + 0x61), (int*) d3_SceneCellTree);
	}
	d3_DestroyObject((D3_OBJECT*) (*(void**) ((char*) building + 0x61)));
	if (*(int*) ((char*) building + 0x95) != -1) {
		handle = evt_FindScriptById(*(int*) ((char*) building + 0x95));
		if (handle != 0) {
			evt_RequestScriptExit((char*) handle);
		}
		*(int*) ((char*) building + 0x95) = -1;
	}
	d3_SelectSceneContext(saved_mode, 1);
#endif
	gm_FreeGebaeude((uchar*) building);

	if (result != (char*) 0x0) {
		*result = '\x02';
		result[1] = '\0';
		*(int*) (result + 6) = 0;
	}
	return 0;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004cb210 */
/* ADDRESS: GOLDTL 0x004cbda0 */
/* ADDRESS: GOLDDETL 0x004b9580 */
/* ADDRESS: GOLDDE 0x004cb210 */
int cm_ExUpdateStraftatState(CM_EX_UPDATE_STRAFTAT_STATE_CMD* input, char* response)
{
	char b;

	b = 2;
	if (cm_UpdateStraftatState(input->actor_id, input->target_id, input->action_id, input->mode) > 0) {
		b = 1;
	}
	if (response != 0) {
		response[0] = b;
		response[1] = 0;
		*(int*) (response + 6) = 0;
	}
	return 0;
}

#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* ADDRESS: GOLDTL 0x004cbde0 */
/* ADDRESS: GOLDDETL 0x004b95c0 */
/* ADDRESS: GOLDDE 0x004cb250 */
int cm_ClientExEmployWorker(CM_EMPLOY_WORKER_CMD* cmd, char* result)
{
	ushort* building_entity;
	ENTITY_SLOT* citizen_entity;
	int* building_type_ptr;
	ushort* workplace_entity;
	char* q;
	char worker_role_id;

	workplace_entity = (ushort*) 0;
	if (nt_ClientSocket != -1) {
		gm_NextEntityId = cmd->new_entity_id;
	}
	else {
		cmd->random_seed = rand();
	}
	srv_SeedRandom(cmd->random_seed);
	building_entity = gm_StartFilteredEntitySearch(1, 1, cmd->player_id);
	if (building_entity == (ushort*) 0) {
		return 1;
	}
	citizen_entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(cmd->worker_id);
	if (cmd->residence_id != -1) {
		workplace_entity = gm_StartFilteredEntitySearch(1, 1, cmd->residence_id);
		if (workplace_entity == (ushort*) 0) {
			return 1;
		}
	}
	else {
		if (citizen_entity != 0) {
			workplace_entity = (ushort*) citizen_entity->current_building.p;
		}
	}

	if (citizen_entity == 0 || citizen_entity->home_building.s32 != 0) {
		citizen_entity = (ENTITY_SLOT*) sim_CreateCitizen(
			'\x06',
			(uint) cmd->assignment_flag.u8,
			0x12,
			(uchar) cmd->worker_kind,
			(uchar) cmd->role_id,
			workplace_entity
		);
	}

	if (citizen_entity == 0) {
		if (result != (char*) 0) {
			*result = '\x02';
			result[1] = '\x01';
			*(char**) (result + 6) = (char*) citizen_entity;
		}
		return 2;
	}
	if (cmd->role_id != '\0') {
		citizen_entity->role_id.c = cmd->role_id;
	}
	if (cmd->worker_kind != '\0') {
		citizen_entity->occupation_code.c = cmd->worker_kind;
	}
	else {
		citizen_entity->occupation_code.c = '\0';
	}
	citizen_entity->entity_state.c = cmd->assignment_flag.c;
	if (citizen_entity->character_instance.p == 0) {
		if (workplace_entity != (ushort*) 0) {
			q = (char*) sim_StartEntityQueryByType((uchar*) workplace_entity);
			if (q != 0 && *(int*) (q + 2) != -1) {
				init_SpawnBuildingCharacter(
					citizen_entity->entity_id.s32,
					*(int*) ((char*) workplace_entity + 1),
					*(int*) (q + 2),
					0,
					0
				);
			}
		}
		else {
			q = gm_FindBuildingPrimarySlot(building_entity);
			if (q != 0 && *(int*) (q + 2) != -1) {
				init_SpawnBuildingCharacter(
					citizen_entity->entity_id.s32,
					*(int*) ((char*) building_entity + 1),
					*(int*) (q + 2),
					0,
					0
				);
			}
		}
	}
	worker_role_id = cmd->role_id;
	if (worker_role_id == '\x02' || worker_role_id == '\x01' || worker_role_id == '\x10' || worker_role_id == '\x0f' ||
		worker_role_id == '\x14' || worker_role_id == '\x13') {
		building_type_ptr = gm_GetEquippedCombatGear((int) (char*) citizen_entity);
		if (*building_type_ptr == 0) {
			gm_AllocObjekt(citizen_entity->entity_id.s32, 0x154, 1);
			ch_UpdateHeldObjectAttachment((char*) citizen_entity);
		}
	}
	else {
		building_type_ptr = gm_GetEquippedCombatGear((int) (char*) citizen_entity);
		if (*building_type_ptr != 0) {
			gm_SubObjekt(citizen_entity->entity_id.s32, (uint) *building_type_ptr, 1);
			ch_UpdateHeldObjectAttachment((char*) citizen_entity);
		}
	}
	citizen_entity->home_building.u16p = building_entity;
	if (workplace_entity != (ushort*) 0) {
		sim_PriorityUpdate((char*) citizen_entity, (char*) workplace_entity);
	}
	*(int*) ((char*) citizen_entity + 0x174) = 0;
	citizen_entity->f_1c8.u32 = citizen_entity->f_1c8.u32 & 0xffffdfff;
	ahm_ResetEntityState((char*) citizen_entity);
	*(CM_WORKPLACE_COORDS*) ((char*) citizen_entity + 0x1b4) = *(CM_WORKPLACE_COORDS*) ((int) building_entity + 0x99);
	if (cmd->worker_kind != '\0') {
		citizen_entity->ai_spending_budget = *(int*) ((int) building_entity + 0x39);
	}
	if (result != (char*) 0) {
		*result = '\x01';
		result[1] = '\x01';
		*(char**) (result + 6) = (char*) citizen_entity;
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004cb4a0 */
/* ADDRESS: GOLDDE 0x004cb4a0 */
int cm_ExReplaceCharacterModel(char* cmd, char* result)
{
	ENTITY_SLOT* o;
	char* n;
	char* p;
	char* q;
	int saved;
	int keep;

	o = gm_LookupEntityRecordById(*(int*) (cmd + 0x10));
	if (o == 0 || o->character_instance.p == 0) {
		return 1;
	}
	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(d3_GetContextIndex(*(int*) (o->character_instance.p + 0x88)), 1);
	{
		float pos[4];
		float rot[3];

		pos[0] = *(float*) (*(char**) (o->character_instance.p + 0x34) + 0x4c);
		pos[1] = *(float*) (*(char**) (o->character_instance.p + 0x34) + 0x50);
		pos[2] = *(float*) (*(char**) (o->character_instance.p + 0x34) + 0x54);
		rot[0] = *(float*) (*(char**) (o->character_instance.p + 0x34) + 0x84);
		rot[1] = *(float*) (*(char**) (o->character_instance.p + 0x34) + 0x88);
		rot[2] = *(float*) (*(char**) (o->character_instance.p + 0x34) + 0x8c);
		keep = *(int*) (*(char**) (o->character_instance.p + 0x34) + 0x200);
		n = d3_CreateSceneModelObject(0, pos, rot, cmd + 0x14);
	}
	if (n != 0) {
		strcpy(n, *(char**) (o->character_instance.p + 0x34));
		strcpy(o->character_instance.p + 8, cmd + 0x14);
		d3_DestroyObject((D3_OBJECT*) (*(char**) (o->character_instance.p + 0x34)));
		*(char**) (o->character_instance.p + 0x34) = n;
		*(int*) (*(char**) (o->character_instance.p + 0x34) + 0x200) = keep;
		*(int*) (*(char**) (o->character_instance.p + 0x34) + 0x48) = 0x3000000;
		d3_UpdateObjectLighting(*(char**) (o->character_instance.p + 0x34));
		*(unsigned char*) (*(char**) (o->character_instance.p + 0x34) + 0x212) =
			*(unsigned char*) (*(char**) (o->character_instance.p + 0x34) + 0x212) & 0xf7 | 4;
		((D3_OBJECT*) *(char**) (o->character_instance.p + 0x34))->scene_kind = 2;
		{
			char buf[0x100];

			strcpy(buf, cmd + 0x14);
			p = strrchr(buf, '_');
			if (p != 0) {
				p++;
				q = strrchr(p, '_');
				if (q != 0) {
					*q = 0;
				}
				strcpy(o->character_instance.p + 0x130, p);
				p[-1] = 0;
				strcpy(o->character_instance.p + 0x170, buf);
			}
			else {
				*(o->character_instance.p + 0x130) = str_empty[0];
			}
		}
		d3_SelectSceneContext(saved, 1);
		if (result != 0) {
			result[0] = 2;
			result[1] = 1;
			*(char**) (result + 6) = (char*) o;
		}
		return 0;
	}
	d3_SelectSceneContext(saved, 1);
	return 1;
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004cc030 */
/* ADDRESS: GOLDDETL 0x004b9810 */
int cm_ExSwapEntityModel(char* cmd, char* result)
{
	ENTITY_SLOT* o;
	char* n;
	char* p;
	char* q;
	int saved;
	int keep;

	o = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (cmd + 0x10));
	if (o == 0 || o->character_instance.p == 0) {
		return 1;
	}
	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(d3_GetContextIndex(*(int*) (o->character_instance.p + 0x88)), 1);
	{
		float pos[4];
		float rot[3];

		pos[0] = *(float*) (*(char**) (o->character_instance.p + 0x34) + 0x4c);
		pos[1] = *(float*) (*(char**) (o->character_instance.p + 0x34) + 0x50);
		pos[2] = *(float*) (*(char**) (o->character_instance.p + 0x34) + 0x54);
		rot[0] = *(float*) (*(char**) (o->character_instance.p + 0x34) + 0x84);
		rot[1] = *(float*) (*(char**) (o->character_instance.p + 0x34) + 0x88);
		rot[2] = *(float*) (*(char**) (o->character_instance.p + 0x34) + 0x8c);
		keep = *(int*) (*(char**) (o->character_instance.p + 0x34) + 0x204);
		n = d3_CreateSceneModelObject(0, pos, rot, cmd + 0x14);
	}
	if (n != 0) {
		strcpy(n, *(char**) (o->character_instance.p + 0x34));
		strcpy(o->character_instance.p + 8, cmd + 0x14);
		d3_DestroyObject((D3_OBJECT*) (*(char**) (o->character_instance.p + 0x34)));
		*(char**) (o->character_instance.p + 0x34) = n;
		*(int*) (*(char**) (o->character_instance.p + 0x34) + 0x204) = keep;
		*(int*) (*(char**) (o->character_instance.p + 0x34) + 0x48) = 0x3000000;
		*(unsigned char*) (*(char**) (o->character_instance.p + 0x34) + 0x216) =
			*(unsigned char*) (*(char**) (o->character_instance.p + 0x34) + 0x216) & 0xfd | 1;
		((D3_OBJECT*) *(char**) (o->character_instance.p + 0x34))->scene_kind = 2;
		{
			char buf[0x100];

			strcpy(buf, cmd + 0x14);
			p = strrchr(buf, '_');
			if (p != 0) {
				p++;
				q = strrchr(p, '_');
				if (q != 0) {
					*q = 0;
				}
				strcpy(o->character_instance.p + 0x130, p);
				p[-1] = 0;
				strcpy(o->character_instance.p + 0x170, buf);
			}
			else {
				*(o->character_instance.p + 0x130) = str_empty[0];
			}
		}
		d3_SelectSceneContext(saved, 1);
		if (result != 0) {
			result[0] = 2;
			result[1] = 1;
			*(char**) (result + 6) = (char*) o;
		}
		return 0;
	}
	d3_SelectSceneContext(saved, 1);
	return 1;
}

/* ADDRESS: GOLD 0x004cb6e0 */
/* ADDRESS: GOLDTL 0x004cc260 */
/* ADDRESS: GOLDDETL 0x004b9a40 */
/* ADDRESS: GOLDDE 0x004cb6e0 */
int cm_ExSetMarktSlot(void* input, char* response)
{
	char* slot;

	slot = gm_FindSlotById(*(unsigned char*) ((char*) input + 0x10), *(unsigned short*) ((char*) input + 0x11));
	if (slot == 0) {
		return 1;
	}
	memcpy(slot, (char*) input + 0x11, 0x80);
	if (response != 0) {
		*response = 1;
		response[1] = 0;
		*(int*) (response + 6) = 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cb730 */
/* ADDRESS: GOLDTL 0x004cc2b0 */
/* ADDRESS: GOLDDETL 0x004b9a90 */
/* ADDRESS: GOLDDE 0x004cb730 */
int cm_ExMarktSlotDelta(char* x, char* out)
{
	CM_MARKET_SLOT* s;
	CM_MARKET_SLOT_DELTA_PACKET* packet;

	packet = (CM_MARKET_SLOT_DELTA_PACKET*) x;
	s = (CM_MARKET_SLOT*) gm_FindSlotById(packet->town_index, packet->slot_id);
	if (s == 0) {
		return 1;
	}
	s->unknown_10 += packet->unknown_10_delta;
	s->unknown_14 += packet->unknown_14_delta;
	s->unknown_18 += packet->unknown_18_delta;
	s->basis_stock += packet->basis_stock_delta;
	s->price_factor += packet->price_factor_delta;
	s->unknown_2c += packet->unknown_2c_delta;
	s->market_price += packet->market_price_delta;
	if (out != 0) {
		out[0] = 1;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cb7c0 */
/* ADDRESS: GOLDTL 0x004cc340 */
/* ADDRESS: GOLDDETL 0x004b9b20 */
/* ADDRESS: GOLDDE 0x004cb7c0 */
int cm_ExUpdateCityEconomy(char* p, char* out)
{
	gm_UpdateCityEconomyStats(p + 0x10);
	if (out != 0) {
		out[0] = 1;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cb7f0 */
/* ADDRESS: GOLDTL 0x004cc370 */
/* ADDRESS: GOLDDETL 0x004b9b50 */
/* ADDRESS: GOLDDE 0x004cb7f0 */
int cm_ExUpdateBuildingSmoke(char* packet, char* reply)
{
	char* building;

	building = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (packet + 0x10));
	if (building != 0 && ((BUILDING_RECORD*) building)->scene_object.s32 != 0 && gm_CheckEntityType(building) == 0) {
		gm_UpdateBuildingSmokeEffect(building);
	}
	if (reply != 0) {
		reply[0] = 1;
		reply[1] = 0;
		*(int*) (reply + 6) = 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cb850 */
/* ADDRESS: GOLDTL 0x004cc3d0 */
/* ADDRESS: GOLDDETL 0x004b9bb0 */
/* ADDRESS: GOLDDE 0x004cb850 */
int cm_ExUpdateResidenceDecor(CM_UPDATE_RESIDENCE_DECOR_CMD* command, char* result)
{
	ENTITY_SLOT* entity_slot;

	entity_slot = (ENTITY_SLOT*) gm_LookupEntityRecordById(command->entity_id);
	if (entity_slot != 0 && entity_slot->current_building.s32 != 0) {
		gm_UpdateResidenceOwnerDecor((unsigned char*) entity_slot->current_building.s32);
	}
	if (result != 0) {
		result[0] = 1;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}

#endif
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000e5b0 */
int cm_ExEmployWorker(int cmd, char* result)
{
	int random_seed;
	ushort* building_entity;
	char* citizen_entity;
	int* building_type_ptr;
	ushort* workplace_entity;
	char worker_role_id;

	workplace_entity = (ushort*) 0;
	*(int*) (cmd + 0x1f) = gm_NextEntityId;
	random_seed = rand();
	*(int*) (cmd + 0x23) = random_seed;
	srv_SeedRandom(random_seed);
	building_entity = (ushort*) gm_StartFilteredEntitySearch(1, 1, *(int*) (cmd + 0x10));
	if (building_entity == (ushort*) 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x4d3a,
			"cm_ExEmployWorker(): Illegal geb_id!",
			1
		);
		return 1;
	}
	citizen_entity = (char*) gm_LookupEntityRecordById(*(int*) (cmd + 0x19));
	if (*(int*) (cmd + 0x14) != -1) {
		workplace_entity = (ushort*) gm_StartFilteredEntitySearch(1, 1, *(int*) (cmd + 0x14));
		if (workplace_entity == (ushort*) 0) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\command\\command.c",
				0x4d50,
				"cm_ExEmployWorker(): Illegal gw_id!",
				1
			);
			return 1;
		}
	}
	else {
		if (citizen_entity != (char*) 0) {
			workplace_entity = *(ushort**) (citizen_entity + 0x170);
		}
	}

	if (citizen_entity == (char*) 0 || *(int*) (citizen_entity + 0x16c) != 0) {
		citizen_entity = sim_CreateCitizen(
			'\x06',
			(uint) * (unsigned char*) (cmd + 0x18),
			0x12,
			*(uchar*) (cmd + 0x1e),
			*(uchar*) (cmd + 0x1d),
			workplace_entity
		);
	}

	if (citizen_entity == (char*) 0) {
		if (result != (char*) 0) {
			*result = '\x02';
			result[1] = '\x01';
			*(char**) (result + 6) = citizen_entity;
		}
		return 2;
	}
	if (*(char*) (cmd + 0x1d) != '\0') {
		citizen_entity[0x165] = *(char*) (cmd + 0x1d);
	}
	if (*(char*) (cmd + 0x1e) != '\0') {
		citizen_entity[0x164] = *(char*) (cmd + 0x1e);
	}
	else {
		citizen_entity[0x164] = '\0';
	}
	citizen_entity[2] = *(char*) (cmd + 0x18);
	if (*(int*) (citizen_entity + 0x184) == 0 && workplace_entity != (ushort*) 0) {
		sim_StartEntityQueryByType((uchar*) workplace_entity);
	}
	worker_role_id = *(char*) (cmd + 0x1d);
	if (worker_role_id == '\x02' || worker_role_id == '\x01' || worker_role_id == '\x10' || worker_role_id == '\x0f' ||
		worker_role_id == '\x14' || worker_role_id == '\x13') {
		building_type_ptr = gm_GetEquippedCombatGear((int) citizen_entity);
		if (*building_type_ptr == 0) {
			gm_AllocObjekt(*(int*) (citizen_entity + 4), 0x154, 1);
		}
	}
	else {
		building_type_ptr = gm_GetEquippedCombatGear((int) citizen_entity);
		if (*building_type_ptr != 0) {
			gm_SubObjekt(*(int*) (citizen_entity + 4), (uint) *building_type_ptr, 1);
		}
	}
	*(ushort**) (citizen_entity + 0x16c) = building_entity;
	if (workplace_entity != (ushort*) 0) {
		sim_PriorityUpdate(citizen_entity, (char*) workplace_entity);
	}
	*(int*) (citizen_entity + 0x174) = 0;
	*(uint*) (citizen_entity + 0x1c8) = *(uint*) (citizen_entity + 0x1c8) & 0xffffdfff;
	ahm_ResetEntityState(citizen_entity);
	*(coords_16*) (citizen_entity + 0x1b4) = *(coords_16*) ((int) building_entity + 0x99);
	if (*(char*) (cmd + 0x1e) != '\0') {
		*(int*) (citizen_entity + 0x1b8) = *(int*) ((int) building_entity + 0x39);
	}
	if (result != (char*) 0) {
		*result = '\x01';
		result[1] = '\x01';
		*(char**) (result + 6) = citizen_entity;
	}
	return 0;
}
#endif

#if defined(REBREW_SERVER)
/* Execution handler: assigns the office described by the command
 * payload at offset 0x10 to the requesting player. Returns 1 on
 * success, 0 on failure. */
/* ADDRESS: SERVERDE 0x1000e7a0 */
int cm_ExAssignOffice(void* obj)
{
	return amt_ValidateAndAssignOffice((unsigned int*) obj + 4) == 0;
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004cb890 */
/* ADDRESS: GOLDTL 0x004cc410 */
/* ADDRESS: GOLDDETL 0x004b9bf0 */
/* ADDRESS: GOLDDE 0x004cb890 */
int cm_ExAssignOffice(char* command, char* result)
{
	CM_ASSIGN_OFFICE_BODY* body;
	int validation_result;

	body = (CM_ASSIGN_OFFICE_BODY*) (command + 0x10);
	validation_result = amt_ValidateOfficeApplication((unsigned char*) body);
	if (result != 0) {
		((CM_COMMAND_REPLY*) result)->code = (validation_result == 0) + 1;
		((CM_COMMAND_REPLY*) result)->subcode = 0;
		((CM_COMMAND_REPLY*) result)->result = 0;
	}
	return (validation_result == 0);
}

/* ADDRESS: GOLD 0x004cb8d0 */
/* ADDRESS: GOLDTL 0x004cc450 */
/* ADDRESS: GOLDDETL 0x004b9c30 */
/* ADDRESS: GOLDDE 0x004cb8d0 */
int cm_ClientExExecuteOffice(char* a, char* b)
{
	int r;
	r = amt_ApplyOfficeAssignment((char*) (a + 0x10));
	if (b != 0) {
		b[1] = 0;
		b[0] = ((r == 0) + 1);
		*(int*) (b + 6) = 0;
	}
	return r == 0;
}

/* Inferred name. Writes found ? 1 : 2 to result[0], clears result[1], [6..9]. */
/* ADDRESS: GOLD 0x004cb910 */
/* ADDRESS: GOLDDETL 0x004b9c70 */
/* ADDRESS: GOLDDE 0x004cb910 */
int cm_ExSetLaw(int cmd, char* result)
{
	int found;
	CM_SET_LAW_BODY* body;

	body = (CM_SET_LAW_BODY*) (cmd + 0x10);
	found = gm_ApplyLawChange((char*) body);
	if (result != (char*) 0x0) {
		result[1] = '\0';
		*result = ((found == 0) + 1);
		*(int*) (result + 6) = 0;
	}
	return 0;
}

/* Literal: invalid sp id message for ReportMessage. */
/* ADDRESS: GOLD 0x004cb940 */
/* ADDRESS: GOLDTL 0x004cc4c0 */
/* ADDRESS: GOLDDETL 0x004b9ca0 */
/* ADDRESS: GOLDDE 0x004cb940 */
int cm_ExChangePlayerHe(CM_CHANGE_PLAYER_HE_CMD* x, char* out)
{
	ENTITY_SLOT* e;

	e = (ENTITY_SLOT*) gm_LookupEntityRecordById(x->entity_id);
	if (e == 0) {
		ReportMessage("cm_ExChangePlayerHe(): invalid sp->id");
	}
	if (e->entity_index.u16 != 0xffff) {
		he_AssignActionSlot(
			(struct BUILDING_RECORD*) e->home_building.s32,
			(char*) x->scene_object,
			e->entity_index.u16,
			0
		);
	}
	if (out != 0) {
		out[0] = 1;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cb9b0 */
/* ADDRESS: GOLDTL 0x004cc530 */
/* ADDRESS: GOLDDETL 0x004b9d10 */
/* ADDRESS: GOLDDE 0x004cb9b0 */
int cm_ExSetEntityLevel(CM_SET_ENTITY_LEVEL_CMD* command, char* result)
{
	unsigned short* p;

	p = (unsigned short*) gm_LookupEntityRecordById(command->entity_id);
	if (p == 0) {
		return 1;
	}
	gm_SetEntityLevel(*p, command->level);
	ch_AssignHeadIcon(p);
	if (result != 0) {
		result[0] = 1;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}

#endif
/* Execution handler: executes an office action via amt_SwapOfficeHolders with the payload at
 * cmd+0x10. Returns 1 if the swap failed, 0 on success. */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000e7c0 */
int cm_ExExecuteOffice(void* cmd, char* result)
{
	int assignResult;

	(void) result;

	assignResult = amt_ApplyOfficeAssignment((char*) ((int) cmd + 0x10));
	return assignResult == 0;
}
#endif

#if defined(REBREW_SERVERDE)
/* The German server defines the chain no-op here; its 37 dispatch slots point to 0x1000e7e0. */
/* ADDRESS: SERVERDE 0x1000e7e0 */
int cm_ChainNoop(void)
{
	return 0;
}

#endif

#if defined(REBREW_SERVER) /* the clients link their own twin of this function */
/* Round-536: ascending REF VA decl order (R521/R531-R535 mid-pocket lever; 2-string cluster). */
/* ADDRESS: SERVERDE 0x1000e7f0 */
int cm_ExAllocCharacter(int cmd, char* result)
{
	int field;
	unsigned int entity;
	unsigned int idx;

	*(int*) (cmd + 0x10) = gm_NextEntityId;
	*(int*) (cmd + 0x22) = rand();
	if (result) {
		result[0] = 2;
		result[1] = 1;
		*(int*) (result + 6) = 0;
	}
	srv_SeedRandom(*(int*) (cmd + 0x22));
	if (*(int*) (cmd + 0x17) != -1) {
		field = cm_ResolveSpecialEntityId((char*) cmd, *(int*) (cmd + 0x17));
		*(int*) (cmd + 0x17) = field;
		if (gm_StartFilteredEntitySearch(1, 1, field) == 0) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\command\\command.c",
				0x5246,
				"Invalid 'GI_Id' for cmdt_ALLOC_CHARACTER in cm_ExecCommand()",
				1
			);
			return 1;
		}
	}
	entity = gm_AllocSpieler(
		*(unsigned char*) (cmd + 0x14),
		-1,
		-1,
		0x14,
		0,
		*(unsigned char*) (cmd + 0x1f),
		*(unsigned char*) (cmd + 0x20),
		0
	);
	entity = entity & 0xffff;
	if (entity == 0xffff) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x525a,
			"cm_ExAllocCharacter():gm_AllocSpieler() failed",
			1
		);
		return 1;
	}
	if (*(int*) (cmd + 0x1b) != -1) {
		gm_FindRecordById(*(int*) (cmd + 0x1b));
	}
	idx = entity * 0x21c;
	g_entity_records[entity * 0x87] = 0;
	gm_EntitySlotKind[idx] = 0xd;
	if (*(unsigned char*) (cmd + 0x21) != 0) {
		gm_AllocObjekt(*(unsigned int*) ((char*) &g_entity_id_field + idx), *(unsigned char*) (cmd + 0x21), 1);
	}
	*((unsigned int*) ((int) srv_ConnectionSlots + 0x264200 + (unsigned char) *(char*) (cmd + 3) * 0x264264)) =
		*(unsigned int*) ((char*) &g_entity_id_field + idx);
	if (result) {
		result[0] = 1;
		result[1] = 1;
		*(int*) (result + 6) = (int) (g_slot_table + idx);
	}
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* ADDRESS: GOLD 0x004cba10 */
/* ADDRESS: GOLDTL 0x004cc590 */
/* ADDRESS: GOLDDETL 0x004b9d70 */
/* ADDRESS: GOLDDE 0x004cba10 */
int cm_ExAllocCharacter(unsigned char* request, char* response)
{
	BUILDING_RECORD* e;
	OBJECT_INSTANCE* r;
	int id;

	if (nt_ClientSocket != -1) {
		gm_NextEntityId = *(int*) (request + 0x10);
	}
	else {
		*(int*) (request + 0x22) = timeGetTime();
	}
	if (response != 0) {
		response[0] = 2;
		response[1] = 1;
		*(int*) (response + 6) = 0;
	}
	srv_SeedRandom(*(int*) (request + 0x22));
	if (*(int*) (request + 0x17) == -1) {
		e = 0;
	}
	else {
		*(int*) (request + 0x17) = cm_ResolveSpecialEntityId((char*) request, *(int*) (request + 0x17));
		e = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, *(int*) (request + 0x17));
		if (e == 0) {
			return 1;
		}
	}
	id = gm_AllocClientSpieler(request[0x14], -1, -1, 0x14, 0, request[0x1f], request[0x20], 0);
	if (id == 0xffff) {
		return 1;
	}
	if (*(int*) (request + 0x1b) != -1 && (r = (OBJECT_INSTANCE*) gm_FindRecordById(*(int*) (request + 0x1b))) != 0) {
		init_SpawnBuildingCharacter(
			(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].entity_id),
			e->entity_id.s32,
			r->entity_id.s32,
			0,
			0
		);
	}
	else {
		init_SpawnBuildingCharacter(
			(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].entity_id),
			e->entity_id.s32,
			-1,
			0,
			0
		);
	}
	(*(int*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].ptr_16c) = 0;
	(*(char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].entity_type) = 0xd;
	if (request[0x21] != 0) {
		gm_AllocObjekt((*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].entity_id), request[0x21], 1);
		ch_UpdateHeldObjectAttachment((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id]);
	}
	cm_LastEntityId = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].entity_id);
	if (response != 0) {
		response[0] = 1;
		response[1] = 1;
		*(struct ALLOC_CHAR_RECORD**) (response + 6) =
			((struct ALLOC_CHAR_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id]);
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

#endif

#if defined(REBREW_SERVER)
/* Execution handler: resolves a transporter entity by ID and removes it from the game world. */
/* ADDRESS: SERVERDE 0x1000e930 */
int cm_ExKillTransporter(int cmd, char* result)
{
	void* record;

	record = gm_FindRecordById(*(int*) (cmd + 0x10));
	if (record == (void*) 0x0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x52d8,
			"cm_ExKillTransporter(): invalid trans->id",
			1
		);
		return 1;
	}
	gm_RemoveEntityLink((int) record);
	if (result != (char*) 0x0) {
		*result = '\x01';
		result[1] = '\0';
		*(int*) (result + 6) = 0;
	}
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
/* Execution handler: resolves a transporter entity by ID and removes it from the game world. */
/* ADDRESS: GOLDTL 0x004cc710 */
/* ADDRESS: GOLD 0x004cbb90 */
/* ADDRESS: GOLDDETL 0x004b9ef0 */
/* ADDRESS: GOLDDE 0x004cbb90 */
int cm_ExKillTransporter(char* input, char* response)
{
	char* p;

	p = gm_FindRecordById(*(int*) (input + 0x10));
	if (p == 0) {
		return 1;
	}
	gm_RemoveClientEntityLink(p);
	if (response != 0) {
		response[0] = 1;
		response[1] = 0;
		*(int*) (response + 6) = 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cbbd0 */
/* ADDRESS: GOLDTL 0x004cc750 */
/* ADDRESS: GOLDDETL 0x004b9f30 */
/* ADDRESS: GOLDDE 0x004cbbd0 */
int cm_ExBroadcastChatMessage(char* cmd, char* result)
{
	char* p;
	int n;
	int found;
	int i;

	n = 0;
	found = 0;
	p = strstr(lb_QuickChatBuffer, "$A");
	if (p != 0) {
		while (p != 0) {
			n++;
			p = strstr(p + 2, "$A");
		}
		if (n > 5) {
			lb_QuickChatBuffer[0] = 0;
		}
	}
	for (i = 0; i < 8; i++) {
		if (*(int*) (cmd + 0x10 + i * 4) == *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c)) {
			found = 1;
			break;
		}
	}
	if (result != 0 || found != 0) {
		strcat(lb_QuickChatBuffer, cmd + 0x30);
		d2_QuickChatLastTick = gm_GameTicks;
		if (result != 0) {
			result[0] = 1;
			result[1] = 0;
			*(int*) (result + 6) = 0;
		}
	}
	return 0;
}

#endif

#if defined(REBREW_SERVERDE)
/* The German server defines this one before cm_ExCreateGeb. */
/* ADDRESS: SERVERDE 0x1000e970 */
int cm_ExCondWrite(void* obj, char* buf)
{
	if (buf != (char*) 0) {
		*buf = 1;
		buf[1] = 0;
		*(int*) (buf + 6) = 0;
	}
	return 0;
}

#endif

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000e990 */
int cm_ExCreateGeb(int cmd, char* result)
{
	unsigned short* owner_record;
	char* building;

	owner_record = (unsigned short*) gm_LookupEntityRecordById(*(int*) (cmd + 0x10));
	if (owner_record == (unsigned short*) 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\command\\command.c",
			0x5386,
			"cm_ExCreateGeb(): Could not find player",
			1
		);
		return 1;
	}

	*(int*) (cmd + 0x14) = gm_NextEntityId;
	building = gm_AllocGebaeude(*(unsigned char*) (cmd + 0x18), *owner_record);
	if (building == (char*) 0) {
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\command.c", 0x539e, "cm_ExCreateGeb(): failed", 1);
		return 1;
	}

	((player_slot*) srv_ConnectionSlots)[(unsigned int) *(unsigned char*) (cmd + 3)].data = *(int*) (building + 1);
	if (result != (char*) 0) {
		*result = '\x01';
		result[1] = '\x02';
		*(char**) (result + 6) = building;
	}

	return 0;
}

#endif

#if !defined(REBREW_SERVER)
#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
#if defined(REBREW_GOLD)
#define lpGebaeudePROT ((unsigned char*) g_entity_type_table)
#endif
/* ADDRESS: GOLDTL 0x004cc820 */
/* ADDRESS: GOLDDETL 0x004ba000 */
/* ADDRESS: GOLD 0x004cbca0 */
/* ADDRESS: GOLDDE 0x004cbca0 */
int cm_ExCreateGeb(char* request, char* out)
{
#if defined(REBREW_GOLDDETL)
#define CREATE_GEB_DATA_ROOT ((int) d3_GroupsPath)
#elif defined(REBREW_GOLD)
#define CREATE_GEB_DATA_ROOT g_75dca0
#else
#define CREATE_GEB_DATA_ROOT g_7e1ae0
#endif
	char name[260];
	char tmp[128];
	char found[260];
	char path[260];
	char msg[256];
	char shortname[84];
	int pos[4];
	struct {
		int items[32];
		int count;
	} list;
	unsigned char* geb;
	unsigned char* model;
	int saved;
	int i;
	int handle;
	unsigned int kind;

	model = (unsigned char*) gm_LookupEntityRecordById(*(int*) (request + 0x10));
	if (model == 0) {
		return 1;
	}
	if (nt_ClientSocket != -1) {
		gm_NextEntityId = *(int*) (request + 0x14);
	}
	geb = (unsigned char*) gm_AllocGebaeude(*(char*) (request + 0x18), *(unsigned short*) model);
	if (geb == 0) {
		return 1;
	}
	cm_LastBuildingId = *(int*) (geb + 1);
	kind = *geb;
#if defined(REBREW_GOLD)
	strcpy(name, "gb_");
#else
	/* Prefix literal at native 0x6798d4. */
	strcpy(name, "gb_");
#endif
	strcat(name, ((char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[kind] + 1));
	strupr(name + 2);
	for (i = 0; i < 4; i++) {
		if (i != 0) {
			sprintf(path, "%sgebaeude/*%s_%c.ogr", (char*) CREATE_GEB_DATA_ROOT, name, (char) (i + '@'));
		}
		else {
			sprintf(path, "%sgebaeude/*%s.ogr", (char*) CREATE_GEB_DATA_ROOT, name);
		}
		if (vfs_ResolvePath(path, (int) vfs_RootDir, (int) vfs_RootDir, found) != 0) {
			goto load;
		}
	}
	goto done;
load:
	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	pos[0] = *(int*) (request + 0x19);
	pos[1] = *(int*) (request + 0x1d);
	pos[2] = *(int*) (request + 0x21);
	handle = d3_LoadObjectFile(path, 0, 0);
	if (handle == 0) {
		sprintf(name, "cm_ExCreateGeb(): Could not load 3D-Object-Group '%s'...", path);
		goto destroy;
	}
	memset(shortname, 0, sizeof shortname);
	d3_SetNodePosition(handle, &pos[0]);
	d3_SetObjectRotation(handle, request + 0x29);
	d3_SetObjectGroundPosition((char*) handle, (float*) pos);
	d3_BindEntitySceneObject((char*) handle, (unsigned char*) geb, 2);
	lc_GetBauplatzPrefix(*geb, tmp);
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	strcpy(shortname, tmp);
#else
	i = 0;
	do {
		shortname[i] = tmp[i];
	} while (tmp[i++] != 0);
#endif
	sprintf(name, "cm_ExCreateGeb(): bauplatze name:%s", tmp);
	if (lc_GetGebaeudeBauplatz(shortname, geb) != 0) {
		memset(&list, 0, sizeof list);
		d3_VisitSceneObjects(
			d3_ActiveScene,
			*(int*) (shortname + 0x50),
			0x2c0,
			(int) lc_CollectVegetationObjects,
			&list
		);
		for (i = 0; i < list.count; i++) {
			if (d3_SceneCellTree != 0) {
				d3_RemoveSubTreeFromCellTree(list.items[i], (int*) d3_SceneCellTree);
			}
			sprintf(msg, "cm_ExCreateGeb(): killing objectptr: %s", list.items[i]);
			sprintf(msg, "cm_ExCreateGeb(): killing objectname: %s", list.items[i]);
			d3_DestroyObject((D3_OBJECT*) list.items[i]);
		}
	}
	else {
		ReportMessage("cm_ExCreateGeb(): could not lc_GetGebaeudeBauplatz()...");
	}
	d3_CreateEntityFlagPennant(geb);
	rd_ConnectBuildingToSupermap(*(int*) (geb + 0x61), *geb);
destroy:
	d3_SelectSceneContext(saved, 1);
done:
	if (out != 0) {
		out[0] = 1;
		out[1] = 2;
		*(void**) (out + 6) = geb;
	}
	return 0;
#undef CREATE_GEB_DATA_ROOT
}
#if defined(REBREW_GOLD)
#undef lpGebaeudePROT
#endif
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

/* ADDRESS: GOLD 0x004cbff0 */
/* ADDRESS: GOLDTL 0x004ccb70 */
/* ADDRESS: GOLDDETL 0x004ba350 */
/* ADDRESS: GOLDDE 0x004cbff0 */
int cm_ExStopEntityScript(char* request, char* response)
{
	ENTITY_SLOT* entity;
	char* q;
	int v;

	entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (request + 0x10));
	if (entity == 0) {
		return 1;
	}
	q = entity->character_instance.p;
	if (q != 0) {
		v = *(int*) (q + 0x28);
		if (v != -1) {
			evt_RequestScriptExit(evt_FindScriptById(v));
		}
	}
	if (response != 0) {
		response[0] = 1;
		response[1] = 0;
		*(int*) (response + 6) = 0;
	}
	return 0;
}

/* No subsystem header declares these yet; kept TU-local. Definitions:
 * ch_FindCharacterByName (ch_character_lookup.c), d3_GetContextIndex
 * (d3_GetContextIndex.c), ch_CreateAction (ch_CreateAction.c, variadic). */
/* ADDRESS: GOLDDETL 0x004ba3b0 */
/* ADDRESS: GOLDDE 0x004cc050 */
int cm_ExCreateCutsceneCharAction(char* x, char* out)
{
	char* a;
	char* b;
	char* o;

	b = 0;
	a = (char*) ch_FindCharacterByName(x + 0x10);
	if (a == 0) {
		return 1;
	}
	if (x[0x10] != 0) {
		b = (char*) ch_FindCharacterByName(x + 0x30);
	}
	if (out != 0) {
		o = ch_CreateAction(
			a,
			0x2d,
			*(int*) (x + 0x28),
			*(int*) (x + 0x2c),
			d3_GetContextIndex(((CH_CHARACTER_RECORD*) a)->f_88)
		);
		((CH_ACTION_RECORD*) o)->f_160 |= 2;
		if (b != 0) {
			strcpy(o + 0x114, x + 0x30);
			((CH_ACTION_RECORD*) o)->f_160 |= 8;
		}
		out[0] = 1;
		out[1] = 0;
		*(int*) (out + 6) = 0;
		return 0;
	}
	ch_CreateAction(
		a,
		0x3a,
		*(int*) (x + 0x28),
		*(int*) (x + 0x2c),
		d3_GetContextIndex(((CH_CHARACTER_RECORD*) a)->f_88)
	);
	return 0;
}

/* ADDRESS: GOLD 0x004cc110 */
/* ADDRESS: GOLDTL 0x004ccc90 */
/* ADDRESS: GOLDDETL 0x004ba470 */
/* ADDRESS: GOLDDE 0x004cc110 */
int cm_ExUpdateCharacterSubRecord(char* x, char* out)
{
	char* a;
	CH_SUB_RECORD_VIEW* c;
	int i;
	int k;

	a = (char*) ch_FindCharacterByName(x + 0x10);
	if (a == 0) {
		return 1;
	}
	c = (CH_SUB_RECORD_VIEW*) ((CH_CHARACTER_RECORD*) a)->f_128.p;
	if (c == 0 || ((char*) c)[9] != 0x3a) {
		return 2;
	}
	i = 0;
	if (c->entries_f4 != 0) {
		c->count_f0 = *(int*) (x + 0x2c);
		for (k = *(int*) (x + 0x28); i < 2 && k < c->count_f0; i++, k++) {
			c->entries_f4[k * 2] = x[0x30 + i * 2];
			c->entries_f4[k * 2 + 1] = x[0x31 + i * 2];
		}
	}
	if (out != 0) {
		out[0] = 1;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cc1b0 */
/* ADDRESS: GOLDTL 0x004ccd30 */
/* ADDRESS: GOLDDETL 0x004ba510 */
/* ADDRESS: GOLDDE 0x004cc1b0 */
int cm_ExUpdateCutsceneEntitySlot(char* x, char* out)
{
	int i;
	char* e;
	int* d;
	char* rec;
	int* src;

	if (*(int*) (x + 0x40) != *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c + 0x208)) {
		return 1;
	}
	for (i = 0; i < 16; i++) {
		if (*(int*) (cut_ParticipantSlots + i * 0x35c + 0x10) == *(int*) (x + 0x10)) {
			rec = cut_ParticipantSlots + i * 0x35c;
			src = (int*) (x + 0x14);
			e = (char*) gm_LookupEntityRecordIn32SlotTable(*src);
			if (e == 0) {
				e = (char*) gm_LookupEntityRecordById(*src);
				if (e == 0) {
					break;
				}
			}
			d = gm_FindOrCreateEntitySlot(rec, e);
			memcpy(d, src, 0x2c);
			if (d[1] == 0) {
				d[0] = -1;
			}
			break;
		}
	}
	if (out != 0) {
		out[0] = 1;
		out[1] = 8;
		*(int*) (out + 6) = 0;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004ba5d0 */
/* ADDRESS: GOLD 0x004cc270 */
/* ADDRESS: GOLDTL 0x004ccdf0 */
/* ADDRESS: GOLDDE 0x004cc270 */
int cm_ExSendCutCommand51(char* x, char* out)
{
	int i;
	int* d;

	if (*(int*) (x + 0x40) != *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c + 0x208)) {
		return 1;
	}
	for (i = 0; i < 16; i++) {
		if (*(int*) (cut_ParticipantSlots + i * 0x35c + 0x10) == *(int*) (x + 0x10)) {
			d = gm_FindOrCreateEntitySlot(
				cut_ParticipantSlots + i * 0x35c,
				(char*) gm_LookupEntityRecordIn32SlotTable(*(int*) (x + 0x14))
			);
			if (d[1] == *(int*) (x + 0x18) && (d[1] != 2 || d[4] == *(int*) (x + 0x24))) {
				memcpy(d, x + 0x14, 0x2c);
			}
			break;
		}
	}
	if (out != 0) {
		out[0] = 1;
		out[1] = 8;
		*(int*) (out + 6) = 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cc330 */
/* ADDRESS: GOLDTL 0x004cceb0 */
/* ADDRESS: GOLDDETL 0x004ba690 */
/* ADDRESS: GOLDDE 0x004cc330 */
int cm_ExReduceLifespan(CM_REDUCE_LIFESPAN_CMD* request, char* output)
{
	char* target_entity;

	target_entity = (char*) gm_LookupEntityRecordIn32SlotTable(request->entity_id);
	if (target_entity != 0) {
		d3_ScheduleActionTimer(target_entity, request->amount, 0);
		((ENTITY_SLOT*) target_entity)->f_24 -= request->amount;
		target_entity[8] = request->flag;
	}
	if (output != 0) {
		((CM_COMMAND_REPLY*) output)->code = 1;
		((CM_COMMAND_REPLY*) output)->subcode = 8;
		((CM_COMMAND_REPLY*) output)->result = 0;
	}
	return 0;
}

/* definition takes unused 5th param; native caller pushes 4 */
/* ADDRESS: GOLD 0x004cc390 */
/* ADDRESS: GOLDTL 0x004ccf10 */
/* ADDRESS: GOLDDETL 0x004ba6f0 */
/* ADDRESS: GOLDDE 0x004cc390 */
int cm_ClientExElectionOrTrade(CM_ELECTION_TRADE_CMD* cmd, char* result)
{
	void* entity;
	BUILDING_RECORD* site;
	char* rec;
	int target;
	int i;

	if (result != (char*) 0x0) {
		*result = '\x02';
		result[1] = '\0';
		*(int*) (result + 6) = 0;
	}

	if (cmd->action == 0x636c6572) {
		entity = (void*) gm_StartFilteredEntitySearch(1, 1, cmd->building_id);
		if (entity == (void*) 0x0) {
			return 1;
		}
		entity = gm_QueryEntities(*(int*) ((char*) entity + 0x5d), 2, 6, 0, 0x12c);
		if (entity == (void*) 0x0) {
			return 1;
		}
		if ((*(int*) &gm_GameTime) - *(int*) ((char*) entity + 0x28) > 1) {
			*(int*) ((char*) entity + 0x1c) = -1;
			*(int*) ((char*) entity + 0x20) = -1;
			*(int*) ((char*) entity + 0x24) = -1;
			*(int*) ((char*) entity + 0x28) = (*(int*) &gm_GameTime) - 1;
		}
		else {
			return 1;
		}
	}
	else if (cmd->action == 0x62757920) {
		rec = (char*) gm_LookupEntityRecordById(cmd->buyer_id);
		if (rec == 0) {
			return 1;
		}

		site = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, cmd->building_id);
		if (site == 0) {
			return 1;
		}
		entity = gm_QueryEntities(site->object_list_head.s32, 2, 6, 0, 0x12c);
		if (entity == (void*) 0x0) {
			return 1;
		}

		target = cmd->good_id;
		for (i = 0; i < 3; i++) {
			if (*(int*) ((char*) entity + 0x1c + i * 4) == target) {
				break;
			}
		}
		if (i >= 3) {
			return 1;
		}
		*(int*) ((char*) entity + 0x1c + i * 4) = -1;
		if (gm_LocalPlayerSlot == site->slot_index.u16) {
			he_NotifyPlotSlotPurchase(
				(ENTITY_SLOT*) rec,
				(ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot],
				(int) site,
				cmd->amount
			);
		}
	}

	if (result != (char*) 0x0) {
		*result = '\x01';
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cc510 */
/* ADDRESS: GOLDTL 0x004cd090 */
/* ADDRESS: GOLDDETL 0x004ba870 */
/* ADDRESS: GOLDDE 0x004cc510 */
int cm_ClientExJoinLeaveElection(CM_JOIN_LEAVE_ELECTION_CMD* s, char* out)
{
	int h;
	int p;
	int i;
	int* q;

	if (out != 0) {
		out[0] = 2;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	if (s->action == 0x6a6f696e) {
		h = (int) gm_StartFilteredEntitySearch(1, 1, s->building_id);
		if (h == 0) {
			return 1;
		}
		p = (int) gm_QueryEntities(((BUILDING_RECORD*) h)->object_list_head.s32, 2, 6, 0, 0x12d);
		if (p == 0) {
			return 1;
		}
		for (i = 0; i < 4; i++) {
			if (*(int*) (p + 0x1c + i * 4) == s->character_id) {
				return 1;
			}
		}
		for (i = 0; i < 4; i++) {
			if (*(int*) (p + 0x1c + i * 4) == -1) {
				break;
			}
		}
		if (i >= 4) {
			return 1;
		}
		if (out != 0) {
			out[0] = 1;
			gm_HandleAllianceCommand(s->action, h, p, s->character_id);
		}
		*(int*) (p + 0x1c + i * 4) = s->character_id;
		return 0;
	}
	if (s->action == 0x6c656176) {
		h = (int) gm_StartFilteredEntitySearch(1, 1, s->building_id);
		if (h == 0) {
			return 1;
		}
		p = (int) gm_QueryEntities(((BUILDING_RECORD*) h)->object_list_head.s32, 2, 6, 0, 0x12d);
		if (p == 0) {
			return 1;
		}
		for (i = 0, q = (int*) (p + 0x1c); i < 4; i++, q++) {
			if (*q == s->character_id) {
				break;
			}
		}
		if (i >= 4) {
			return 1;
		}
		if (out != 0) {
			out[0] = 1;
			gm_HandleAllianceCommand(s->action, h, p, s->character_id);
		}
		*(int*) (p + 0x1c + i * 4) = -1;
		return 0;
	}
	if (s->action == 0x636c6572) {
		char* e;

		h = (int) gm_StartFilteredEntitySearch(1, 1, s->building_id);
		if (h == 0) {
			return 1;
		}
		if (((BUILDING_RECORD*) h)->slot_index.u16 != 0xffff) {
			e = ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((BUILDING_RECORD*) h)->slot_index.u16]);
			if (e != 0 && e != gm_CityEntity && e[8] != 0 && ((ENTITY_SLOT*) e)->entity_state.u8 != 0xf) {
				return 1;
			}
		}
		p = (int) gm_QueryEntities(((BUILDING_RECORD*) h)->object_list_head.s32, 2, 6, 0, 0x12d);
		if (p == 0) {
			return 1;
		}
		if (out != 0) {
			out[0] = 1;
			gm_HandleAllianceCommand(s->action, h, p, s->character_id);
		}
		q = (int*) (p + 0x1c);
		for (i = 4; i != 0; i--) {
			if (*q == s->character_id) {
				*q = -1;
			}
			q++;
		}
		return 0;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x004baa80 */
/* ADDRESS: GOLDDE 0x004cc720 */
void cut_SyncEntityTransform(ENTITY_SLOT* entity, float* pos, float* rot, int state)
{
	if (entity != 0 && entity->character_instance.p != 0) {
		if (CompareVector3WithinTolerance(
				(float*) (*(char**) (entity->character_instance.p + 0x34) + 0x4c),
				pos,
				8.0f
			) == 0) {
			d3_SetNodePosition((int) *(char**) (entity->character_instance.p + 0x34), pos);
		}
		if (CompareVector3WithinTolerance(
				(float*) (*(char**) (entity->character_instance.p + 0x34) + 0x84),
				rot,
				8.0f
			) == 0) {
			d3_SetObjectRotation((int) *(char**) (entity->character_instance.p + 0x34), rot);
		}
		entity->f_24 = state;
	}
}

/* ADDRESS: GOLD 0x004cc7b0 */
/* ADDRESS: GOLDTL 0x004cd330 */
/* ADDRESS: GOLDDETL 0x004bab10 */
/* ADDRESS: GOLDDE 0x004cc7b0 */
int cm_ExDispatchCutsceneAction(unsigned char* command, char* result)
{
	char* e;

	if (cut_ActiveCutscene == 0 || *cut_ActiveCutscene != *(int*) (command + 0x10)) {
		return 1;
	}
	e = (char*) gm_LookupEntityRecordIn32SlotTable(*(int*) (command + 0x35));
	switch (command[0x14]) {
	case cm_CUT_START_COMBAT_ATTACK:
		if (e[8] != 0) {
			cut_SyncEntityTransform(
				(ENTITY_SLOT*) e,
				(float*) (command + 0x15),
				(float*) (command + 0x25),
				*(int*) (command + 0x31)
			);
			cut_StartCombatAttack((int*) (command + 0x35));
		}
		break;
	case cm_CUT_CANCEL_ENTITY_ACTION_QUEUE:
		if (e[8] != 0) {
			cut_SyncEntityTransform(
				(ENTITY_SLOT*) e,
				(float*) (command + 0x15),
				(float*) (command + 0x25),
				*(int*) (command + 0x31)
			);
			gm_CancelEntityActionQueue((int*) (command + 0x35));
		}
		break;
	case cm_CUT_QUEUE_HIDE_CHARACTER:
		if (e[8] != 0) {
			cut_QueueHideCharacter((int*) (command + 0x35));
		}
		break;
	case cm_CUT_START_GROUND_COLLECT_ACTION:
		if (e[8] != 0) {
			gm_StartGroundCollectAction((int*) (command + 0x35));
		}
		break;
	case cm_CUT_START_GROUND_PICKUP_ANIMATION:
		if (e[8] != 0) {
			gm_StartGroundPickupAnimation((int*) (command + 0x35));
		}
		break;
	case cm_CUT_CANCEL_ACTOR_ACTIONS:
		cut_CancelActorActions((int*) (command + 0x35));
		break;
	case cm_CUT_UPDATE_CONQUER_FLAG:
		if (e[8] != 0) {
			cut_SyncEntityTransform(
				(ENTITY_SLOT*) e,
				(float*) (command + 0x15),
				(float*) (command + 0x25),
				*(int*) (command + 0x31)
			);
			d3_UpdateConquerFlag((int*) (command + 0x35));
		}
		break;
	}
	if (result != 0) {
		result[0] = 1;
		result[1] = 8;
		*(int*) (result + 6) = 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cc8e0 */
/* ADDRESS: GOLDTL 0x004cd460 */
/* ADDRESS: GOLDDETL 0x004bac40 */
/* ADDRESS: GOLDDE 0x004cc8e0 */
int cm_ExDisasterCommand(void* command, char* result)
{
	if (result != 0) {
		((CM_COMMAND_REPLY*) result)->code = 2;
		((CM_COMMAND_REPLY*) result)->subcode = 0;
		((CM_COMMAND_REPLY*) result)->result = 0;
	}
	if (gm_DispatchDisasterCommand(((char*) command + 0x10)) == 0) {
		return 1;
	}
	if (result != 0) {
		((CM_COMMAND_REPLY*) result)->code = 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cc920 */
/* ADDRESS: GOLDTL 0x004cd4a0 */
/* ADDRESS: GOLDDETL 0x004bac80 */
/* ADDRESS: GOLDDE 0x004cc920 */
int cm_ExDestroyEntityCharacter(char* packet, char* reply)
{
	ENTITY_SLOT* entity_slot;

	if (reply != 0) {
		reply[0] = 2;
		reply[1] = 0;
		*(int*) (reply + 6) = 0;
	}
	entity_slot = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (packet + 0x10));
	if (entity_slot != 0 && entity_slot->character_instance.p != 0) {
		ch_DestroyCharacter(entity_slot->character_instance.p);
		entity_slot->character_instance.p = 0;
		if (reply != 0) {
			reply[0] = 1;
		}
		return 0;
	}
	return 1;
}

/* Releases the record behind the command's 0x10 field: clears the back-pointer 0x20c of every
 * entity in the 0x34 count table, tears the record down and reports success in the result packet. */
/* ADDRESS: GOLDTL 0x004cd500 */
/* ADDRESS: GOLDDETL 0x004bace0 */
/* ADDRESS: GOLDDE 0x004cc980 */
int cut_RemoveCutsceneCommand(int* command, unsigned char* result)
{
	unsigned char* cutscene;
	int participant_id;
	ENTITY_SLOT* participant;
	int participant_index;

	cutscene = (void*) cut_FindCutsceneById(*(int*) ((char*) command + 0x10));
	if (cutscene == 0) {
		return 1;
	}
	for (participant_index = 0; participant_index < (int) cutscene[0x30]; participant_index++) {
		participant_id = *(int*) (cutscene + 0x34 + participant_index * 4);
		if (participant_id != -1) {
			participant = (ENTITY_SLOT*) gm_LookupEntityRecordById(participant_id);
			if (participant != 0 && participant->cutscene_id == *(int*) cutscene) {
				participant->cutscene_id = -1;
			}
		}
	}
	cut_FreeCutscene(*(int*) ((char*) command + 0x10));
	if (result != 0) {
		result[0] = 1;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}

#endif

#if !defined(REBREW_SERVERDE)
/*
 * Ghidra decompilation reference:
 * /+
 *    Origin: GAME
 *    Size: 22B
 *    CFlags:
 *    Symbol: _cond_write
 *    Files: DieGildeAddOn/command/command.c * / *
 * int __cdecl cm_ExCondWrite(void *obj,char *buf)
 *
 * {
 *   if (buf != (char *)0x0) {
 *     *buf = '\x01';
 *     buf[1] = '\0';
 *     buf[6] = '\0';
 *     buf[7] = '\0';
 *     buf[8] = '\0';
 *     buf[9] = '\0';
 *   }
 *   return 0;
 * }
 */
#if defined(REBREW_SERVER)
int cm_ExCondWrite(void* obj, char* buf)
{
	if (buf != (char*) 0) {
		*buf = 1;
		buf[1] = 0;
		*(int*) (buf + 6) = 0;
	}
	return 0;
}
#endif

#endif
/*
 * Ghidra decompilation reference:
 * /+
 *    Origin: GAME
 *    Size: 25B
 *    CFlags:
 *    Symbol: _InitDefaultResponse
 *    Files: DieGildeAddOn/command/command.c * / *
 * int __cdecl cm_InitDefaultResponse(int param_1,char *param_2)
 *
 * {
 *   if (param_2 != (char *)0x0) {
 *     *param_2 = '\x01';
 *     param_2[1] = '\b';
 *     param_2[6] = '\0';
 *     param_2[7] = '\0';
 *     param_2[8] = '\0';
 *     param_2[9] = '\0';
 *   }
 *   return 0;
 * }
 */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000ea10 */
int cm_InitDefaultResponse(int cmd, char* result)
{
	(void) cmd;
	if (result != (char*) 0) {
		*result = 1;
		result[1] = 8;
		*(int*) (result + 6) = 0;
	}
	return 0;
}
#endif

/* Execution handler: processes 'elec' (election) and 'buy ' (trade/purchase) commands with entity
 * resolution and state updates. */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000ea30 */
int cm_ExElectionOrTrade(int cmd, char* result)
{
	void* entity;
	int target;
	int i;

	if (result != (char*) 0x0) {
		*result = '\x02';
		result[1] = '\0';
		*(int*) (result + 6) = 0;
	}

	if (*(int*) (cmd + 0x10) == 0x636c6572) {
		entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (cmd + 0x18));
		if (entity == (void*) 0x0) {
			return 1;
		}
		entity = gm_QueryEntities(*(int*) ((char*) entity + 0x5d), 2, 6, 0, 0x12c);
		if (entity == (void*) 0x0) {
			return 1;
		}
		if (gm_CurrentYear - *(int*) ((char*) entity + 0x28) > 1) {
			*(int*) ((char*) entity + 0x1c) = -1;
			*(int*) ((char*) entity + 0x20) = -1;
			*(int*) ((char*) entity + 0x24) = -1;
			*(int*) ((char*) entity + 0x28) = gm_CurrentYear - 1;
		}
		else {
			return 1;
		}
	}
	else if (*(int*) (cmd + 0x10) == 0x62757920) {
		if (gm_LookupEntityRecordById(*(int*) (cmd + 0x14)) == 0) {
			return 1;
		}

		entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (cmd + 0x18));
		if (entity == (void*) 0x0) {
			return 1;
		}
		entity = gm_QueryEntities(*(int*) ((char*) entity + 0x5d), 2, 6, 0, 0x12c);
		if (entity == (void*) 0x0) {
			return 1;
		}

		target = *(int*) (cmd + 0x1c);
		for (i = 0; i < 3; i++) {
			if (*(int*) ((char*) entity + 0x1c + i * 4) == target) {
				break;
			}
		}
		if (i >= 3) {
			return 1;
		}
		*(int*) ((char*) entity + 0x1c + i * 4) = -1;
	}

	if (result != (char*) 0x0) {
		*result = '\x01';
	}
	return 0;
}
#endif

/* Execution handler: join/leave actions for elections. 'join' finds an empty election slot and
 * assigns the player; 'leav' finds the player's slot and clears it. */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000eb70 */
int cm_ExJoinLeaveElection(int cmd, char* result)
{
	int action;
	char* query_result;
	int player;
	int i;
	unsigned short slot_index;
	char* rec;

	if (result) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	action = *(int*) (cmd + 0x10);
	if (action == 0x6a6f696e) {
		query_result = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (cmd + 0x18));
		if (query_result == 0) {
			return 1;
		}
		query_result = (char*) gm_QueryEntities(*(int*) (query_result + 0x5d), 2, 6, 0, 0x12d);
		if (query_result == 0) {
			return 1;
		}
		player = *(int*) (cmd + 0x14);
		for (i = 0; i < 4; i++) {
			if (*(int*) (query_result + 0x1c + i * 4) == player) {
				return 1;
			}
		}
		for (i = 0; i < 4; i++) {
			if (*(int*) (query_result + 0x1c + i * 4) == -1) {
				break;
			}
		}
		if (i >= 4) {
			return 1;
		}
		if (result) {
			result[0] = 1;
		}
		*(int*) (query_result + 0x1c + i * 4) = *(int*) (cmd + 0x14);
		return 0;
	}
	if (action == 0x6c656176) {
		query_result = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (cmd + 0x18));
		if (query_result == 0) {
			return 1;
		}
		query_result = (char*) gm_QueryEntities(*(int*) (query_result + 0x5d), 2, 6, 0, 0x12d);
		if (query_result == 0) {
			return 1;
		}
		player = *(int*) (cmd + 0x14);
		for (i = 0; i < 4; i++) {
			if (*(int*) (query_result + 0x1c + i * 4) == player) {
				break;
			}
		}
		if (i >= 4) {
			return 1;
		}
		if (result) {
			result[0] = 1;
		}
		*(int*) (query_result + 0x1c + i * 4) = -1;
		return 0;
	}
	if (action == 0x636c6572) {
		query_result = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (cmd + 0x18));
		if (query_result == 0) {
			return 1;
		}
		slot_index = *(unsigned short*) (query_result + 0x27);
		if (slot_index != 0xffff) {
			rec = (char*) ((int) g_slot_table + slot_index * 0x21c);
			if (rec == 0) {
				goto cler_query;
			}
			if (rec == (char*) gm_CityEntity) {
				goto cler_query;
			}
			if (*(unsigned char*) (rec + 8) == 0) {
				goto cler_query;
			}
			if (*(unsigned char*) (rec + 2) != 0xf) {
				return 1;
			}
		}
		goto cler_query;
	}
	return 1;
cler_query:
	query_result = (char*) gm_QueryEntities(*(int*) (query_result + 0x5d), 2, 6, 0, 0x12d);
	if (query_result == 0) {
		return 1;
	}
	if (result) {
		result[0] = 1;
	}
	for (i = 0; i < 4; i++) {
		if (*(int*) (query_result + 0x1c + i * 4) == *(int*) (cmd + 0x14)) {
			*(int*) (query_result + 0x1c + i * 4) = -1;
		}
	}
	return 0;
}
#endif

/*
 * Ghidra decompilation reference:
 * /+
 *    Origin: GAME
 *    Size: 22B
 *    CFlags:
 *    Symbol: _cond_write2
 *    Files: DieGildeAddOn/command/command.c * / *
 * int __cdecl cm_ExCondWrite2(void *obj,char *buf)
 *
 * {
 *   if (buf != (char *)0x0) {
 *     buf[1] = '\0';
 *     buf[6] = '\0';
 *     buf[7] = '\0';
 *     buf[8] = '\0';
 *     buf[9] = '\0';
 *     *buf = '\x01';
 *   }
 *   return 0;
 * }
 */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000ed30 */
int cm_ExCondWrite2(void* obj, char* buf)
{
	if (buf != (char*) 0) {
		buf[1] = 0;
		*(int*) (buf + 6) = 0;
		*buf = 1;
	}
	return 0;
}
#endif

/* Validation handler: looks up an entity by ID from offset 0x10
 * of the command. Returns 1 (fail) if no entity found, 0 on
 * success. Clears param_2[1] if result buffer is non-null. */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000ed50 */
int cm_ChkEntityLookup(int cmd, char* result)
{
	int found;

	if (result != (char*) 0x0) {
		*result = '\x02';
		result[1] = '\0';
		*(int*) (result + 6) = 0;
	}
	found = gm_LookupEntityRecordById(*(int*) (cmd + 0x10));
	return (unsigned int) (found == 0);
}
#endif

#if defined(REBREW_SERVER)
/* Execution handler: updates cutscene state. Dispatches
 * cutscene-related commands for entity state transitions
 * during in-game cinematics. */
/* ADDRESS: SERVERDE 0x1000ed80 */
int cm_ExCutsceneReady(int cmd, char* result)
{
	int readyResult;
	int entityRecord;
	int* entityIdPtr;

	readyResult = cm_ChkCutsceneReady((char*) cmd);
	if (readyResult != 0) {
		if (result != (char*) 0x0) {
			*result = '\x02';
		}
		return 1;
	}
	entityIdPtr = (int*) (cmd + 0x14);
	readyResult = 0x10;
	do {
		entityRecord = gm_LookupEntityRecordById(*entityIdPtr);
		if (entityRecord != 0) {
			*(int*) (entityRecord + 0x20c) = *(int*) (cmd + 0x10);
		}
		entityIdPtr = entityIdPtr + 1;
		readyResult = readyResult + -1;
	} while (readyResult != 0);
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
/* Execution handler: updates cutscene state. Dispatches
 * cutscene-related commands for entity state transitions
 * during in-game cinematics. */
/* Rejects an already attached command; else links the record to up to 16 entities. */
/* ADDRESS: GOLD 0x004cca10 */
/* ADDRESS: GOLDTL 0x004cd590 */
/* ADDRESS: GOLDDETL 0x004bad70 */
/* ADDRESS: GOLDDE 0x004cca10 */
int cm_ExCutsceneReady(int* a, unsigned char* result)
{
	CUTSCENE_RECORD* rec;
	ENTITY_SLOT* e;
	int i;

	if ((void*) cm_ChkCutsceneReady((char*) a) != 0) {
		if (result != 0) {
			result[0] = 2;
		}
		return 1;
	}
	if (result != 0) {
		result[0] = 2;
	}
	rec = cut_FindCutsceneById(*(int*) ((char*) a + 0x10));
	if (rec != 0) {
		rec->f_28 = 1;
	}
	for (i = 0; i < 16; i++) {
		e = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) ((char*) a + 0x14 + i * 4));
		if (e != 0) {
			e->cutscene_id = *(int*) ((char*) a + 0x10);
		}
	}
	if (result != 0) {
		result[0] = 1;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}

#endif

#if defined(REBREW_SERVER)
/* Execution handler: applies the payload's health delta to the entity whose ID is at cmd+0x10. */
/* ADDRESS: SERVERDE 0x1000ede0 */
int cm_ExModifyHealth(int cmd)
{
	int entity;
	uint health;

	entity = gm_LookupEntityRecordById(*(int*) (cmd + 0x10));
	if (entity == 0) {
		return 1;
	}
	health = *(int*) (cmd + 0x14) + *(int*) (entity + 0x194);
	health = health & ((int) health < 0) - 1;
	if ((int) health >= 0x32) {
		health = 0x32;
	}
	*(uint*) (entity + 0x194) = health;
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004ccaa0 */
/* ADDRESS: GOLDTL 0x004cd620 */
/* ADDRESS: GOLDDETL 0x004bae00 */
/* ADDRESS: GOLDDE 0x004ccaa0 */
int cm_ExModifyHealth(CM_MODIFY_HEALTH_CMD* cmd, char* result)
{
	ENTITY_SLOT* entity_slot;
	int candidate_health;

	entity_slot = (ENTITY_SLOT*) gm_LookupEntityRecordById(cmd->entity_id);
	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	if (entity_slot == 0) {
		return 1;
	}
	candidate_health = cmd->health_delta + entity_slot->f_194.s32;
	entity_slot->f_194.s32 = MIN(MAX(candidate_health, 0), 0x32);
	if (result != 0) {
		result[0] = 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004ccb10 */
/* ADDRESS: GOLDTL 0x004cd690 */
/* ADDRESS: GOLDDETL 0x004bae70 */
/* ADDRESS: GOLDDE 0x004ccb10 */
int cm_ExBlockCharacter(CM_BLOCK_CHARACTER_CMD* command, char* result)
{
	ENTITY_SLOT* entity_slot;
	int updated_stamina;

	entity_slot = (ENTITY_SLOT*) gm_LookupEntityRecordById(command->entity_id);
	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	if (entity_slot == 0) {
		return 1;
	}
	updated_stamina = entity_slot->f_1b1.u8 + command->stamina_delta;
	entity_slot->f_1b1.u8 = MIN(MAX(updated_stamina, 0), 0xff);
	entity_slot->f_1b1.u8 = MAX(0, entity_slot->f_1b1.u8);
	if (entity_slot->entity_index.u16 == gm_LocalPlayerSlot && gm_InWorldHud != 0 && entity_slot->f_1b1.u8 > 0) {
		main_ExitToFrameHandler((int) d2_RunWorldHudLoop);
	}
	amt_ReleaseEntityOffices((int) (char*) entity_slot, command->vacate_offices);
	if (result != 0) {
		result[0] = 1;
	}
	return 0;
}

#endif
/* Execution handler: applies the payload's stamina delta to the entity whose ID is at cmd+0x10. */
#if defined(REBREW_SERVER)
int cm_ExModifyStamina(int cmd)
{
	int entity;
	unsigned int stamina;

	entity = gm_LookupEntityRecordById(*(int*) (cmd + 0x10));
	if (entity == 0) {
		return 1;
	}
	stamina = *(int*) (cmd + 0x14) + (unsigned int) *(unsigned char*) (entity + 0x1b1);
	stamina = stamina & ((int) stamina < 0) - 1;
	if ((int) stamina >= 0xff) {
		stamina = 0xff;
	}
	*(char*) (entity + 0x1b1) = (char) stamina;
	if ((unsigned char) stamina > '\0') {
		stamina = stamina & 0xff;
	}
	else {
		stamina = 0;
	}
	*(char*) (entity + 0x1b1) = (char) stamina;
	amt_ReleaseEntityOffices(entity, *(int*) (cmd + 0x18));
	return 0;
}
#endif

#if defined(REBREW_SERVER)
/* Execution handler: processes a simulation command via amt_SwapOfficeHolders. Returns 1 if the
 * swap failed (result == 0), 0 on success. */
int cm_ExSimCommand(void* cmd, char* result)
{
	int swap_result;

	(void) result;

	swap_result = amt_SwapOfficeHolders((int*) ((int) cmd + 0x10));
	return (unsigned int) (swap_result == 0);
}

#endif

#if !defined(REBREW_SERVER)
/* Execution handler: processes a simulation command via amt_SwapOfficeHolders. Returns 1 if the
 * swap failed (result == 0), 0 on success. */
/* ADDRESS: GOLD 0x004ccbd0 */
/* ADDRESS: GOLDTL 0x004cd750 */
/* ADDRESS: GOLDDETL 0x004baf30 */
/* ADDRESS: GOLDDE 0x004ccbd0 */
int cm_ExSimCommand(char* input, char* response)
{
	int r;

	if (response != 0) {
		response[0] = 2;
		response[1] = 0;
		*(int*) (response + 6) = 0;
	}
	r = amt_SwapOfficeOccupants(input + 0x10);
	if (response != 0 && r != 0) {
		*response = 1;
	}
	if (r != 0) {
		return 0;
	}
	return 1;
}

/* ADDRESS: GOLD 0x004ccc20 */
/* ADDRESS: GOLDTL 0x004cd7a0 */
/* ADDRESS: GOLDDETL 0x004baf80 */
/* ADDRESS: GOLDDE 0x004ccc20 */
int cm_ExModifyEntityLevel(CM_MODIFY_ENTITY_LEVEL_CMD* command, char* result)
{
	unsigned char* entity_bytes;
	int stat_index;
	int updated_stat;
	char* entity_record;

	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	entity_record = (char*) gm_LookupEntityRecordById(command->entity_id);
	entity_bytes = (unsigned char*) entity_record;
	if (entity_bytes == 0) {
		return 1;
	}
	stat_index = command->stat_index;
	if (stat_index < 0 || stat_index > 4) {
		return 1;
	}
	updated_stat = (entity_bytes[0x80 + stat_index] + command->stat_delta);
	entity_bytes[0x80 + stat_index] = (unsigned char) (int) MAXF(MINF(updated_stat, 252.0f), 0.0f);
	if (result != 0) {
		result[0] = 1;
	}
	return 0;
}

#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* ADDRESS: GOLD 0x004ccce0 */
/* ADDRESS: GOLDTL 0x004cd860 */
/* ADDRESS: GOLDDETL 0x004bb040 */
/* ADDRESS: GOLDDE 0x004ccce0 */
int cm_ExUpdateWarEvent(char* input, char* response)
{
	BUILDING_RECORD* e1;
	BUILDING_RECORD* e2;
	OBJECT_INSTANCE* q;

	if (nt_ClientSocket != -1) {
		gm_NextEntityId = *(int*) (input + 0x10);
	}
	if (response != 0) {
		response[0] = 2;
		response[1] = 0;
		*(int*) (response + 6) = 0;
	}
	e1 = (BUILDING_RECORD*) gm_SearchTable67(*(int*) (input + 0x26));
	if (e1 == 0) {
		return 1;
	}
	e2 = (BUILDING_RECORD*) gm_SearchTable67(*(int*) (input + 0x14));
	if (e2 == 0) {
		return 1;
	}
	for (q = (OBJECT_INSTANCE*) gm_QueryEntities(e2->object_list_head.s32, 1, 0, 0xca); q != 0;
		 q = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch()) {
		if (*(int*) (((char*) q) + 0x2a) == e1->entity_id.s32) {
			goto found;
		}
	}
	q = (OBJECT_INSTANCE*) gm_AllocObjekt(e2->entity_id.s32, 0xca, 1);
	if (q == 0) {
		return 1;
	}
	cm_LastObjectId = q->entity_id.s32;
found:
	*(CM_WAR_EVENT_STAMP*) (((char*) q) + 0x1c) = *(CM_WAR_EVENT_STAMP*) (input + 0x18);
	*(int*) (((char*) q) + 0x2a) = *(int*) (input + 0x26);
	*(int*) (((char*) q) + 0x32) = *(int*) (input + 0x2e);
	q->f_36.c = input[0x32];
	q->f_37 += input[0x33];
	q->f_37 = q->f_37 > 100 ? 100 : q->f_37;
	if (response != 0) {
		response[0] = 1;
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

/* ADDRESS: GOLDTL 0x004cd980 */
/* ADDRESS: GOLD 0x004cce00 */
/* ADDRESS: GOLDDETL 0x004bb160 */
/* ADDRESS: GOLDDE 0x004cce00 */
int lb_DispatchLobbyCommand(char* rec, char* out)
{
	return lb_ExLobbyClientCommand(rec, out);
}

#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* ADDRESS: GOLDTL 0x004cd990 */
/* ADDRESS: GOLDDETL 0x004bb170 */
/* ADDRESS: GOLDDE 0x004cce10 */
/* ADDRESS: GOLD 0x004cce10 */
int cm_DispatchGraveyardCommand(char* input, char* response)
{
	int r;
	char* p;

	if (response != 0) {
		response[0] = 2;
		response[1] = 0;
		*(int*) (response + 6) = 0;
	}
	if (*&nt_ClientSocket != -1) {
		gm_NextEntityId = *(int*) (input + 0x27);
	}
	else {
		*(int*) (input + 0x2b) = rand();
	}
	p = input + 0x10;
	switch (*(int*) p) {
	case 0:
		r = gv_BuryInGrave(p);
		break;
	case 1:
		r = gv_RentGravePlot(p);
		break;
	case 2:
		r = gv_ExtendProductionTime((uint32_t*) p);
		break;
	case 3:
		r = gv_SetGraveHolder(p);
		break;
	case 4:
		r = gv_ActivateSection((uchar*) p);
		break;
	case 5:
		r = gv_UpdateGraveCondition(p);
		break;
	case 6:
		r = gv_ValidateEntityAction(p);
		break;
	default:
		return -1;
	}
	if (response != 0 && r == 0) {
		response[0] = 1;
	}
	return r;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

/* cm_ChkGraveyardTransfer: set b header; r=gv_MoveSlotEntry(a+0x10); if(b&&!r) b[0]=1. */
/* ADDRESS: GOLD 0x004cced0 */
/* ADDRESS: GOLDTL 0x004cda50 */
/* ADDRESS: GOLDDETL 0x004bb230 */
/* ADDRESS: GOLDDE 0x004cced0 */
void cm_ChkGraveyardTransfer(char* a, char* b)
{
	int r;
	if (b != 0) {
		b[0] = 2;
		b[1] = 0;
		*(int*) (b + 6) = 0;
	}
	r = gv_MoveSlotEntry(a + 0x10);
	if (b != 0 && r == 0) {
		b[0] = 1;
	}
}

#endif
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000eec0 */
int cm_ExModifyStat(int* cmd)
{
	int stat_index;
	int entity_record;
	float new_stat_value;
#if defined(REBREW_SERVERDE)
	unsigned int current_stat;
	int delta;
#define CM_STAT_SUM (current_stat)
#else
#define CM_STAT_SUM (cmd[6] + (unsigned int) *(unsigned char*) (stat_index + 0x80 + entity_record))
#endif

	entity_record = gm_LookupEntityRecordById(cmd[4]);
	if ((entity_record == 0) || ((stat_index = cmd[5], stat_index < 0) || (4 < stat_index))) {
		return 1;
	}
#if defined(REBREW_SERVERDE)
	delta = cmd[6];
	current_stat = *(unsigned char*) (stat_index + 0x80 + entity_record);
	current_stat += (unsigned int) delta;
#endif
	if (!((float) (int) CM_STAT_SUM < gm_CharacterStatScale)) {
		goto retest;
	}
#if defined(REBREW_SERVERDE)
	/* `>` rather than `!(<=)`: the German compare is `and eax,0x4100` (NaN reaches use_min). */
	if ((float) (int) CM_STAT_SUM > g_const_0_0) {
		goto retest;
	}
#else
	if (!((float) (int) CM_STAT_SUM <= g_const_0_0)) {
		goto retest;
	}
#endif
	goto use_min;
retest:
	new_stat_value = (float) (int) CM_STAT_SUM;
	if (new_stat_value < gm_CharacterStatScale) {
		goto store;
	}
	*(char*) (stat_index + 0x80 + entity_record) = (char) (long) gm_CharacterStatScale;
	return 0;
use_min:
	new_stat_value = g_const_0_0;
store:
	*(char*) (stat_index + 0x80 + entity_record) = (char) (long) new_stat_value;
	return 0;
#undef CM_STAT_SUM
}
#endif

/* Execution handler: allocates a war/battle event entity. Resolves the attacker and target
 * entities, reuses a matching event if one is already queued, and initializes the event parameters.
 *
 * The clamp epilogue needs a 32-bit `clamped` temp assigned in both arms of the if/else and stored
 * once after the join. That emits the reference's `mov ecx,0x64` / `xor ecx,ecx; mov cl,[eax+0x37]`
 * register-width materialization; storing the constant or the reloaded byte at each return folds to
 * an immediate store. */
#if defined(REBREW_SERVER)
int cm_ExAllocWarEvent(int cmd, char* result)
{
	void* attacker;
	void* target;
	unsigned short* query_result;
	char* obj;
	unsigned int slot_idx;
	unsigned int clamped;

	(void) result;

	*(int*) (cmd + 0x10) = gm_NextEntityId;
	attacker = gm_SearchTable67(*(int*) (cmd + 0x26));
	if (attacker == 0) {
		return 1;
	}
	target = gm_SearchTable67(*(int*) (cmd + 0x14));
	if (target == 0) {
		return 1;
	}
	query_result = gm_QueryEntities(*(int*) ((char*) target + 0x5d), 1, 0, 0xca);
	while (query_result != 0) {
		if (*(int*) ((char*) query_result + 0x2a) == *(int*) ((char*) attacker + 1)) {
			break;
		}
		query_result = gm_NextEntityQueryMatch();
	}
	if (query_result == 0) {
		obj = gm_AllocObjekt(*(int*) ((char*) target + 1), 0xca, 1);
		if (obj == 0) {
			return 1;
		}
		slot_idx = (unsigned int) *(unsigned char*) (cmd + 3);
		*(int*) (srv_ConnectionSlots + slot_idx * 0x264264 + 0x264208) = *(int*) (obj + 2);
	}
	else {
		obj = (char*) query_result;
	}
	{
		*(war_event_fields*) ((char*) obj + 0x1c) = *(war_event_fields*) ((char*) cmd + 0x18);
	}
	*(int*) (obj + 0x2a) = *(int*) (cmd + 0x26);
	*(int*) (obj + 0x32) = *(int*) (cmd + 0x2e);
	*(unsigned char*) (obj + 0x36) = *(unsigned char*) (cmd + 0x32);
	*(unsigned char*) (obj + 0x37) = (unsigned char) (*(unsigned char*) (obj + 0x37) + *(unsigned char*) (cmd + 0x33));
	if (*(unsigned char*) (obj + 0x37) > 100) {
		clamped = 100;
	}
	else {
		clamped = *(unsigned char*) (obj + 0x37);
	}
	*(unsigned char*) (obj + 0x37) = (unsigned char) clamped;
	return 0;
}
#endif

/* Dispatch handler: routes production commands by the sub-command type at cmd+0x10:
 * 0=AssignProductionSlot, 1=gv_HireProductionWorker,
 * 2=gv_ExtendProductionTime, 3=gv_ReplaceProductionWorker,
 * 4=gv_ActivateSection, 5=gv_UpdateProductionProgress,
 * 6=gv_ValidateEntityAction. Stamps timestamp and random seed. */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000f090 */
int cm_DispatchProduction(int cmd, char* result)
{
	uint32_t* data_ptr;
	int rc;
	unsigned int status;

	(void) result;

	*(int*) (cmd + 0x27) = gm_NextEntityId;
	rc = rand();
	*(int*) (cmd + 0x2b) = rc;
	data_ptr = (uint32_t*) (cmd + 0x10);
	switch (*(int*) (cmd + 0x10)) {
	case 0:
		status = AssignProductionSlot(data_ptr);
		return status;
	case 1:
		status = gv_HireProductionWorker((int) data_ptr);
		return status;
	case 2:
		status = gv_ExtendProductionTime(data_ptr);
		return status;
	case 3:
		rc = gv_SetGraveHolder(data_ptr);
		return rc;
	case 4:
		rc = gv_ActivateSection((uchar*) data_ptr);
		return rc;
	case 5:
		rc = gv_UpdateGraveCondition(data_ptr);
		return rc;
	case 6:
		rc = gv_ValidateEntityAction(data_ptr);
		return rc;
	default:
		return -1;
	}
}
#endif

/* Dispatch handler: forwards the command payload at offset 0x10 to
 * gv_MoveSlotEntry, which relocates an entity between inventory slots. */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000f120 */
int cm_DispatchMoveSlot(void* cmd, char* result_buf)
{
	(void) result_buf;

	return gv_MoveSlotEntry((char*) cmd + 0x10);
}
#endif

#if defined(REBREW_SERVER)
/* Execution handler: allocates a graveyard worker entity via gv_ExAllocGraveyardWorker. */
/* ADDRESS: SERVERDE 0x1000f140 */
int cm_ExAllocGraveyardWorker(int cmd, char* result)
{
	int val;
	uint alloc_id;

	(void) result;

	*(int*) (cmd + 0x14) = gm_NextEntityId;
	val = rand();
	*(int*) (cmd + 0x10) = val;
	srv_SeedRandom(val);
	alloc_id = gv_ExAllocGraveyardWorker((void*) (cmd + 0x10));
	alloc_id = alloc_id - 0xffff;
	return (alloc_id != 0) - 1;
}

#endif

#if !defined(REBREW_SERVER)
#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* Execution handler: allocates a graveyard worker entity via gv_ExAllocGraveyardWorker. */
/* ADDRESS: GOLDDETL 0x004bb270 */
/* ADDRESS: GOLD 0x004ccf10 */
/* ADDRESS: GOLDDE 0x004ccf10 */
int cm_ExAllocGraveyardWorker(int cmd, char* result)
{
	int id;

	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	if (nt_ClientSocket != -1) {
		gm_NextEntityId = *(int*) (cmd + 0x14);
	}
	else {
		*(int*) (cmd + 0x10) = rand();
	}
	srv_SeedRandom(*(int*) (cmd + 0x10));
	id = gv_ExAllocGraveyardWorker((void*) (cmd + 0x10));
	if (id == 0xffff) {
		return -1;
	}
	if (result != 0) {
		result[0] = 1;
		result[1] = 1;
		*(int*) (result + 6) = (int) gm_EntitySlotTable + id * 0x21c;
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* ADDRESS: GOLDTL 0x004cdb10 */
/* ADDRESS: GOLDDETL 0x004bb2f0 */
/* ADDRESS: GOLDDE 0x004ccf90 */
/* ADDRESS: GOLD 0x004ccf90 */
int cm_ClientExAllocAlchemist(int* p, unsigned char* out)
{
	int v;

	if (out) {
		out[0] = 2;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	if (*&nt_ClientSocket != -1) {
		gm_NextEntityId = p[5];
	}
	else {
		p[4] = rand();
	}
	srv_SeedRandom(p[4]);
	v = ahm_ExAllocAlchemist(&p[4]);
	if (v == 0xffff) {
		return -1;
	}
	if (out) {
		out[0] = 1;
		out[1] = 1;
		*(int*) (out + 6) = 540 * v + (int) &gm_EntitySlotTable;
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

/* ADDRESS: GOLD 0x004cd010 */
/* ADDRESS: GOLDTL 0x004cdb90 */
/* ADDRESS: GOLDDETL 0x004bb370 */
/* ADDRESS: GOLDDE 0x004cd010 */
int ahm_DispatchCommand(char* cfg, char* out)
{
	ENTITY_SLOT* s;
	int r;

	if (out) {
		out[0] = 2;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	s = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (cfg + 0x14));
	if (!s) {
		return -1;
	}
	if (!ahm_CheckFlag((char*) s)) {
		return -2;
	}

	switch (*(unsigned int*) (cfg + 0x10)) {
	case ahm_SET_MATCHING_SLOT_VALUE:
		r = ahm_SetMatchingSlotValue((int*) (cfg + 0x10), *(char**) (s->home_building.p + 0x65));
		break;
	case ahm_APPLY_COLOR_COMPONENT:
		r = ahm_ApplyColorComponent(cfg + 0x10, (char*) *(int*) (s->home_building.p + 0x65));
		break;
	case ahm_FIRE:
		r = ahm_HandleFireCommand((int) (cfg + 0x10), *(int**) (s->home_building.p + 0x65), s->home_building.p);
		break;
	case ahm_ACCUMULATE_CLAMPED_VALUE:
		r = ahm_AccumulateClampedValue(cfg + 0x10, *(void**) (s->home_building.p + 0x65));
		break;
	case ahm_SLOT_CLEAR_MATCH:
		r = ahm_SlotClearMatch(cfg + 0x10, *(char**) (s->home_building.p + 0x65), s->home_building.p);
		break;
	case ahm_ALLOCATE_ENTITY_SLOT:
		r = ahm_AllocateEntitySlot((int) (cfg + 0x10), *(int*) (s->home_building.p + 0x65), (int) s->home_building.p);
		break;
	default:
		return -3;
	}

	if (out && r) {
		out[0] = 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cd130 */
/* ADDRESS: GOLDTL 0x004cdcb0 */
/* ADDRESS: GOLDDETL 0x004bb490 */
/* ADDRESS: GOLDDE 0x004cd130 */
int cm_ExSetCutsceneState(char* request, char* result)
{
	CUTSCENE_RECORD* cutscene_record;

	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	cutscene_record = cut_FindCutsceneById(*(int*) (request + 0x10));
	if (cutscene_record == 0) {
		return 1;
	}
	cutscene_record->f_c = *(int*) (request + 0x14);
	if (result != 0) {
		*result = 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cd180 */
/* ADDRESS: GOLDTL 0x004cdd00 */
/* ADDRESS: GOLDDETL 0x004bb4e0 */
/* ADDRESS: GOLDDE 0x004cd180 */
int cm_ExDispatchSlotNCt(char* request, char* response)
{
	int result;
	int code;

	if (response != 0) {
		response[0] = 2;
		response[1] = 0;
		*(int*) (response + 6) = 0;
	}
	code = *(int*) (request + 0x10);
	if (code == 0x6154436e) {
		result = d3_AcquireSlot170(*(int*) (request + 0x14));
	}
	else if (code == 0x6454436e) {
		result = d3_ReleaseSlot170(*(int*) (request + 0x14));
	}
	else {
		return -1;
	}
	if (response != 0 && result != 0) {
		*response = 1;
	}
	if (result == 0) {
		return -1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cd1e0 */
/* ADDRESS: GOLDTL 0x004cdd60 */
/* ADDRESS: GOLDDETL 0x004bb540 */
/* ADDRESS: GOLDDE 0x004cd1e0 */
int cm_ExAdjustResourceSlots(char* command, char* result)
{
	int execution_result;

	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	execution_result = gm_ExecCannonFire((int*) (command + 0x10), (int) result);
	if (result != 0 && execution_result != 0) {
		result[0] = 1;
	}
	if (execution_result != 0) {
		return 0;
	}
	return -1;
}

/* ADDRESS: GOLDTL 0x004cdda0 */
/* ADDRESS: GOLDDETL 0x004bb580 */
/* ADDRESS: GOLDDE 0x004cd220 */
/* ADDRESS: GOLD 0x004cd220 */
int cm_ExSetEntityRoute(char* command, unsigned char* response, unsigned char* unused)
{
	char route_buffer[0x240];
	OBJECT_INSTANCE* object_record;
	ROUTING_NODE* previous_point = 0;
	ROUTING_NODE* route_point;
	int route_point_count;
	int route_point_index;

	if (response != 0) {
		response[0] = 2;
		response[1] = 0;
		*(int*) (response + 6) = 0;
	}
	object_record = gm_FindRecordById(*(int*) (command + 0x10));
	if (object_record == 0) {
		return -1;
	}
	if (object_record->route_points.s32 != 0) {
		rt_FreeRoutePoints(object_record->route_points.vp);
		object_record->route_points.s32 = 0;
	}
	route_point_count = *(int*) (command + 0x14);
	memcpy(route_buffer, cm_IncomingPacketData, route_point_count * sizeof(*route_point));
	route_point = (ROUTING_NODE*) route_buffer;

	for (route_point_index = 0; route_point_index < route_point_count; route_point_index++) {
		route_point->prev = previous_point;
		route_point->next = route_point + 1;
		previous_point = route_point;
		route_point++;
	}
	*(int*) (route_buffer + route_point_index * sizeof(*route_point) - 4) = 0;
	object_record->route_points.vp = rt_CloneRoutePoints((ROUTING_NODE*) route_buffer);
	if (response != 0) {
		response[0] = 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cd2f0 */
/* ADDRESS: GOLDTL 0x004cde70 */
/* ADDRESS: GOLDDETL 0x004bb650 */
/* ADDRESS: GOLDDE 0x004cd2f0 */
int cm_ExClearObjektResources(char* packet, char* reply)
{
	OBJECT_INSTANCE* node;
	void* record;

	if (reply != 0) {
		reply[0] = 2;
		reply[1] = 0;
		*(int*) (reply + 6) = 0;
	}
	record = gm_FindRecordById(*(int*) (packet + 0x10));
	node = (OBJECT_INSTANCE*) record;
	if (node == 0) {
		return -1;
	}
	if (node->route_points.s32 != 0) {
		rt_FreeRoutePoints(node->route_points.p);
		node->route_points.s32 = 0;
	}
	if (reply != 0) {
		*reply = 1;
	}
	return 0;
}

#endif

#if defined(REBREW_SERVER)
/* Execution handler: allocates an alchemist entity via ahm_ExAllocAlchemist. */
/* ADDRESS: SERVERDE 0x1000f180 */
int cm_ExAllocAlchemist(int cmd, char* result)
{
	uint alloc_id;
	int val;

	(void) result;

	*(int*) (cmd + 0x14) = gm_NextEntityId;
	val = rand();
	*(int*) (cmd + 0x10) = val;
	srv_SeedRandom(val);
	alloc_id = ahm_ExAllocAlchemist((void*) (cmd + 0x10));
	alloc_id = alloc_id - 0xffff;
	return (alloc_id != 0) - 1;
}

#endif

#if !defined(REBREW_SERVER)
#if defined(REBREW_SERVERDE)
#define nt_ClientSocket nt_Socket
#endif
/* Execution handler: allocates an alchemist entity via ahm_ExAllocAlchemist. */
int cm_ExAllocAlchemist(int cmd, char* result)
{
	int id;

	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	if (nt_ClientSocket != -1) {
		gm_NextEntityId = *(int*) (cmd + 0x14);
	}
	else {
		*(int*) (cmd + 0x10) = rand();
	}
	srv_SeedRandom(*(int*) (cmd + 0x10));
	id = ahm_ExAllocAlchemist((void*) (cmd + 0x10));
	if (id == 0xffff) {
		return -1;
	}
	if (result != 0) {
		result[0] = 1;
		result[1] = 1;
		*(int*) (result + 6) = ((int) gm_EntitySlotTable) + id * 0x21c;
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef nt_ClientSocket
#endif

#endif

#if defined(REBREW_SERVER)
/* returns 1 on slot found, 0 otherwise (alchemistry_logic2.c:81) */
/* Execution handler: dispatches special simulation actions by a 4-byte action type code: alchemy
 * search (aSRc), alchemy clamp (aSmS), fire entity (FirE), and other alchemist-related operations. */
/* ADDRESS: SERVERDE 0x1000f1c0 */
int cm_ExSimSpecialAction(int cmd, char* result)
{
	char* record;
	uint action_type;
	char* src;

	record = (char*) gm_LookupEntityRecordById(*(int*) (cmd + 0x14));
	if (record == (char*) 0) {
		return -1;
	}
	if (ahm_CheckFlag(record) == 0) {
		return -2;
	}
	action_type = *(uint*) (cmd + 0x10);
	src = (char*) (cmd + 0x10);
	switch (action_type) {
	case 0x61535263:
		ahm_SearchAndSet(src, *(char**) (*(int*) (record + 0x16c) + 0x65));
		return 0;
	case 0x61536d53:
		ahm_ClampFloatValue(src, *(char**) (*(int*) (record + 0x16c) + 0x65));
		return 0;
	case 0x46697245:
		ahm_FireEntityAndCleanup(src, *(char**) (*(int*) (record + 0x16c) + 0x65), *(char**) (record + 0x16c));
		return 0;
	case 0x61437353:
		ahm_ApplyColorComponent(src, *(char**) (*(int*) (record + 0x16c) + 0x65));
		return 0;
	case 0x61616452:
		ahm_AllocateEntitySlot((int) src, *(int*) (*(int*) (record + 0x16c) + 0x65), *(int*) (record + 0x16c));
		return 0;
	case 0x61736452:
		ahm_SlotClearMatch(src, *(char**) (*(int*) (record + 0x16c) + 0x65), *(char**) (record + 0x16c));
		return 0;
	default:
		return -3;
	}
}

#endif

#if !defined(REBREW_SERVER)
/* returns 1 on slot found, 0 otherwise (alchemistry_logic2.c:81) */
/* Execution handler: dispatches special simulation actions by a 4-byte action type code: alchemy
 * search (aSRc), alchemy clamp (aSmS), fire entity (FirE), and other alchemist-related operations. */
int cm_ExSimSpecialAction(int cmd, char* result)
{
	char* record;
	uint action_type;
	char* src;
	int flag_ok;

#if defined(REBREW_SERVER)
	(void) result;
#else
	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
#endif
	record = (char*) gm_LookupEntityRecordById(*(int*) (cmd + 0x14));
	if (record == (char*) 0) {
		return -1;
	}
	flag_ok = ahm_CheckFlag(record);
	if (flag_ok == 0) {
		return -2;
	}
	action_type = *(uint*) (cmd + 0x10);
	src = (char*) (cmd + 0x10);
	switch (action_type) {
	case 0x61535263:
		ahm_SearchAndSet(src, *(char**) (*(int*) (record + 0x16c) + 0x65));
		return 0;
	case 0x61536d53:
		ahm_ClampFloatValue(src, *(char**) (*(int*) (record + 0x16c) + 0x65));
		return 0;
	case 0x46697245:
		ahm_FireEntityAndCleanup(src, *(char**) (*(int*) (record + 0x16c) + 0x65), *(char**) (record + 0x16c));
		return 0;
	case 0x61437353:
		ahm_ApplyColorComponent(src, *(char**) (*(int*) (record + 0x16c) + 0x65));
		return 0;
	case 0x61616452:
		ahm_AllocateEntitySlot((int) src, *(int*) (*(int*) (record + 0x16c) + 0x65), *(int*) (record + 0x16c));
		return 0;
	case 0x61736452:
		ahm_SlotClearMatch(src, *(char**) (*(int*) (record + 0x16c) + 0x65), *(char**) (record + 0x16c));
		return 0;
	default:
		return -3;
	}
}

#endif
