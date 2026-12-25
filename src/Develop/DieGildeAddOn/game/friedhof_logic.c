/* clang-format off */

#if !defined(REBREW_SERVER)
#define flt_inv_255 flt_inv_255_in_header
#endif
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
#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#endif

#if !defined(REBREW_SERVER)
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
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"

#if !defined(REBREW_SERVER)
#include <math.h>
#endif
#include "Develop/DieGildeAddOn/game/gv_slot_entry.h"

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#endif
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/net/net.h"

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
#include "Develop/client_types.h"
#include <stdlib.h>
#endif

#if !defined(REBREW_SERVER)
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#endif
#include <string.h>
#include "Develop/DieGildeAddOn/auxillary/plant.h"
#include "Develop/DieGildeAddOn/game/friedhof_logic.h"

#if !defined(REBREW_SERVER)
#undef flt_inv_255
#endif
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
/* The servers link these constants by name; the clients hold them as literals. */
#define g_const_42_0 42.0f
#endif

#if defined(REBREW_SERVER)
#define gv_BuildingStatCount(e) cm_GetBuildingStatCount((unsigned char*) (e))
#endif

#if !defined(REBREW_SERVER)
#define gv_BuildingStatCount(e) cm_GetBuildingSlotCount((unsigned char*) (e))
#endif
#define gv_SlotWorkerCount(worktype, index) (g_field_worker_count_wt##worktype[(index)])

#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
#define gv_SlotTable (g_slot_table)
#define gv_SlotTableEnd ((char*) gm_CityEntity)
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
#define gv_SlotTable (gm_EntitySlotTable)
#define gv_SlotTableEnd (gm_CityEntity)
#endif

#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
/* 189 4-byte entries per object type; only the low word of each entry is read. */
/* Extends a production slot's remaining time: resolves the building's
 * entity, verifies the grave slot, then adds the building's production
 * time to the slot and accumulates the produced goods. */
#define gv_ExtendValidGrave(grave_id) ((char*) &g_slot_table + (grave_id) * 0x21c != (char*) gm_CityEntity)
#define gv_ExtendType(field_id) (g_entity_type_table[(field_id) + (field_id) * 588])
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
#define gv_ExtendValidGrave(grave_id) (gm_EntitySlotTable + (grave_id) * 0x21c != gm_CityEntity)
#define gv_ExtendType(field_id) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(field_id)].category)
#endif

#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
#define gv_ValidateValidGrave(grave_id) ((char*) &g_slot_table + (grave_id) * 0x21c != (char*) gm_CityEntity)
#define gv_ValidateType(field_id) (g_entity_type_table[(field_id) + (field_id) * 588])
#endif

#if defined(REBREW_SERVER)
#define gv_ValidateDispatch(entity, cmd) gv_SpawnEntities((entity), *(int*) ((char*) (cmd) + 0x13))
#endif

#if !defined(REBREW_SERVER)
#define gv_ValidateDispatch(entity, cmd) gm_AssignBuildingResidents((entity), *(int*) ((char*) (cmd) + 0x13))
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
#define gv_ValidateValidGrave(grave_id) (gm_EntitySlotTable + (grave_id) * 0x21c != gm_CityEntity)
#define gv_ValidateType(field_id) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(field_id)].category)
#define GV_ADDON_CLIENT 1
#endif

#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
#define GV_ADDON_CLIENT 0
#endif

#if defined(REBREW_SERVERDE)
/* The German server compiles it too; LINK counts its relocations. */
#define flt_0_0 0.0f
#endif

#if !defined(REBREW_SERVER)
#define MAXV(a, b) (((a) > (b)) ? (a) : (b))
#define MINV(a, b) (((a) < (b)) ? (a) : (b))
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

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct {
	int id;
	char pad4[0x20];
	unsigned char b[5];
	char pad29[0x1b];
} Rec44;

typedef struct SCORED_RECORD {
	int id;
	char pad[0x20];
	unsigned char score_components[5];
	char tail[0x1b];
} SCORED_RECORD;

#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
/* SIZE 0x44 */
typedef struct {
	int id;
	char pad[0x40];
} GV_FIELD_WORKER;

#endif
#pragma pack(push, 1)

#if !defined(REBREW_SERVER)
/* Slot command, dispatched by its first field: 0 bury, 1 rent, 2 extend,
 * 3 set holder, 4 activate a section, 5 change the condition, 6 add residents. */
/* SIZE 0x20 */
typedef struct {
	int command;     /* 0x00 */
	int entity_id;   /* 0x04 */
	int building_id; /* 0x08 */
	int slot_type;   /* 0x0c */
	char slot_index; /* 0x10 */
	short duration;  /* 0x11 */
	int value;       /* 0x13: price, condition change or count */
	char pad[9];     /* 0x17 */
} GV_SLOT_COMMAND_MSG;

/* SIZE 0x1c */
typedef struct {
	int payer_id;         /* 0x00 */
	int building_id;      /* 0x04 */
	int source_type;      /* 0x08 */
	char source_index;    /* 0x0c */
	int destination_type; /* 0x0d */
	int cost;             /* 0x11 */
	char pad[7];          /* 0x15 */
} GV_MOVE_SLOT_MSG;

/* SIZE 0x1c */
typedef struct {
	int h0;
	int h4;
	int id;
	int x0c;
	char x10;
	int x11;
	int x15;
	char pad[3];
} GV_WORKER_ALLOC_MSG;

typedef struct PoolEntry5 {
	int a;
	char b;
} PoolEntry5;

#endif
/* 4-byte value plus its trailing flag byte, copied as one 5-byte unit. */
/* SIZE 0x5 */
struct slot_tail {
	int value;
	char flag;
};

#pragma pack(pop)

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
struct Figure;

#endif

unsigned short* gm_QueryEntities(int, int, int, ...);
extern int ls_NetworkSaveRequest;
extern char* txt_TextEntries[];
ushort gm_AllocSpieler(uint, int, int, ushort, int, uint, uint, uint);
char* gm_AllocGebaeude(uchar, unsigned short);
void* gm_AddObjekt(int, unsigned int, int);
double eval_ObjektPreis2Credits(uint, int);
int gm_EntityAccumulate(void*);
void gm_SubObjectNoKill(unsigned int, unsigned int, unsigned int);
int gm_RemoveLinkedNodeById(int*, int);
ushort* sim_StartEntityQueryByType(uchar*);
int* gm_GetEquippedCombatGear(int);
int sim_PriorityUpdate(char*, char*);
int ahm_ResetEntityState(char*);
extern int gm_eval_SlotVoll(char*, int, int);
int gm_ChangePlayerIdentityImpl(int, int);
int gm_GetStorageSlotCapacity(char*, int);
int gm_RemoveObjectWrapper(int, uint);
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
int cm_ChkCutsceneReady(char*);
uint gv_ExAllocGraveyardWorker(void*);
void ahm_SearchAndSet(void*, void*);
void ahm_FireEntityAndCleanup(void*, void*, void*);
void ahm_ClampFloatValue(void*, void*);

#if !defined(REBREW_SERVER)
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

#if !defined(REBREW_SERVERDE)
extern unsigned char ahm_AvatarTable[0x1e84];
#endif

#if defined(REBREW_SERVERDE)
extern unsigned char ahm_AvatarTable[0x1e80];
#endif
extern unsigned char ahm_CombatActionRecords[920];
extern float cut_CombatDamageScale;
extern int cut_CombatActive;
extern dispatch_fn cm_CommandChainHandlerTable[106];
extern int (*cm_CommandDispatchTable[106])(unsigned char* pkt, int param);
extern int cm_SimulationTickIntervalMs;

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
extern unsigned int cm_CommandSyncEnd;
extern unsigned int cm_LoadBufSize;
extern int cm_StagedRawPacketLen;
extern int* cm_SecondaryPacketSource;
extern char* cm_LoadBuf;
extern unsigned int cm_CommandSyncStart;
extern unsigned int cm_LoadBufOffset;
#endif

#if !defined(REBREW_SERVER)
extern char str_cm_LoadBuf[];
#endif
extern const int g_field_worker_count_wt1[4];
extern const int g_field_worker_count_wt2[4];

#if defined(REBREW_SERVER)
extern int cm_GetBuildingStatCount(unsigned char* entity);
#endif
void* gv_FindSlotEntryFiltered(void* filter_arg, void* entity, void* cursor, void* filter, int type);
int gm_RandomMod(unsigned short range);
int gv_eval_SlotFrei(void* unused, int* entry);

#if !defined(REBREW_SERVER)
char* gm_FindOrAllocHeadSet(int gender, int age);
int gv_EnqueueSlotCommand(void*);
void cm_RequestMoveSlot(void*);
int cm_SendAllocGraveyardWorker(GV_WORKER_ALLOC_MSG* m);
void he_NotifyFriedhofEvent08(char*, void*, void*, int, int, int);
#endif
/* Frees a 3-field slot: releases the two tracked pointers at
 * +0x1c and +0x20 (if set), then the slot itself. */
extern void* gv_GetSlotEntry(void* worker, int worktype, unsigned char job);

#if defined(REBREW_SERVER)
extern int gv_SpawnEntities(void* building, int count);
#endif
extern float gm_RandomFloat01(void);

#if !defined(REBREW_SERVER)
/* Sends a new worker to a graveyard that has room for one. */
int gv_CanHireGraveyardWorker(unsigned char* building, int* count);
#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
/* The German server compiles it too; LINK counts its relocations. */
void cm_RequestChangeFloat(int id, int kind, float v);
#endif
int vfs_fwrite(void* buf, int elementSize, int elementCount, void* streamCtx);
int ls_ReadVfsDataChecked(void* outBuffer, int elementSize, int elementCount, void* streamCtx);

#if !defined(REBREW_SERVER)
extern float flt_0_44;
extern const float gv_GravePlotProgressDecayByType[4];
extern int cm_ExecCommand(void);
extern int gv_SendSetGraveOwner(int* a, char* b, int c, int d);
extern int cm_RequestCopyEntityData(unsigned int targetId, unsigned int sourceId, int value, int mode);
extern int gv_SendExtendProductionTime(
	ENTITY_SLOT* slot,
	int building,
	int worktype,
	int slotIndex,
	short duration,
	int cost
);
extern int gm_GetSeasonTreasury(char* entity, char season);
extern int cm_SendCopyEntityData(void* msg);
extern int gv_SendSpawnEntities(int building, int count);
extern int gm_IsSlotEntryValid();
int gm_AmountToUnits(int a, unsigned char k);
int gm_ConvertUnitsToAmount(int a, unsigned char k);
#endif

#if defined(REBREW_GOLD)
extern unsigned char* lpGebaeudeINST;
#endif

#if !defined(REBREW_SERVER)
int gm_SameEntityId(int* wanted, int* entry);
int gv_UpgradeField(unsigned char* field);
#endif

#if defined(REBREW_SERVER)
void d3sm_Destroy(int* slot);
#endif

#if !defined(REBREW_SERVER)
int gv_ActivateSection(void* cmd);
#endif
float gv_CalcDecayReduction(char* graveyard);

#if defined(REBREW_SERVER)
int cm_GetBuildingStatCount(uchar* cmd)
{
	int upgrade_data;
	int stat_count;
	uchar entity_type;
	char* type_entry;

	entity_type = *cmd;
	type_entry = g_entity_type_table + (uint) entity_type * 0x24d;
	upgrade_data = *(int*) (cmd + 0x65);
	/* Reading the tier byte in each test rather than into a local makes the
	 * record address a common subexpression, so msvc6 materialises it with
	 * `lea eax,[esi+eax*4]` and reads `[eax+0x247]` instead of folding the
	 * displacement into the scaled load, and it still hoists `mov dl,1`
	 * ahead of the leas.  A volatile load also splits the address but fences
	 * the constant behind it (121/135). */
	if (type_entry[0x247] == '\x01') {
		stat_count = 8;
		if (*(uchar*) (upgrade_data + 0x19) == (uchar) 1) {
			return 0xc;
		}
	}
	else if (type_entry[0x247] == '\x02') {
		stat_count = 0xc;
		if (*(uchar*) (upgrade_data + 0x19) == (uchar) 1) {
			stat_count = 0x12;
		}
		if (*(uchar*) (upgrade_data + 0x1a) == (uchar) 1) {
			return stat_count + 2;
		}
	}
	else {
		stat_count = 0x10;
		if (*(uchar*) (upgrade_data + 0x19) == (uchar) 1) {
			stat_count = 0x18;
		}
		if (*(uchar*) (upgrade_data + 0x1a) == (uchar) 1) {
			stat_count = stat_count + 4;
		}
		if (*(uchar*) (upgrade_data + 0x1b) == (uchar) 1) {
			stat_count = stat_count + 2;
		}
	}
	return stat_count;
}

#endif

#if !defined(REBREW_SERVER)
/* cm_GetBuildingStatCount - client (GOLDTL/GOLD) variant.
 * Field spans differ from the server build: the client's stat_count literals
 * are 0x10/0x18/0x20 with +0x10/+8, the server's 0xc/0x12/0x18 with +4/+2.
 * Same shape, different constants -> twin file, not a shared marker. */
/* ADDRESS: GOLDTL 0x004f1320 */
/* ADDRESS: GOLD 0x004ef3c0 */
/* ADDRESS: GOLDDETL 0x004dd590 */
/* ADDRESS: GOLDDE 0x004ef3c0 */
int cm_GetBuildingStatCount(uchar* cmd)
{
	int upgrade_data;
	int stat_count;
	uchar entity_type;
	char* type_entry;

	entity_type = *cmd;
	type_entry = g_entity_type_table + (uint) entity_type * 0x24d;
	upgrade_data = *(int*) (cmd + 0x65);
	/* Reading the tier byte in each test rather than into a local makes the
	 * record address a common subexpression, so msvc6 materialises it with
	 * `lea eax,[esi+eax*4]` and reads `[eax+0x247]` instead of folding the
	 * displacement into the scaled load, and it still hoists `mov dl,1`
	 * ahead of the leas.  A volatile load also splits the address but fences
	 * the constant behind it (121/135). */
	if (type_entry[0x247] == '\x01') {
		stat_count = 8;
		if (*(uchar*) (upgrade_data + 0x19) == (uchar) 1) {
			return 0x10;
		}
	}
	else if (type_entry[0x247] == '\x02') {
		stat_count = 0xc;
		if (*(uchar*) (upgrade_data + 0x19) == (uchar) 1) {
			stat_count = 0x18;
		}
		if (*(uchar*) (upgrade_data + 0x1a) == (uchar) 1) {
			return stat_count + 8;
		}
	}
	else {
		stat_count = 0x10;
		if (*(uchar*) (upgrade_data + 0x19) == (uchar) 1) {
			stat_count = 0x20;
		}
		if (*(uchar*) (upgrade_data + 0x1a) == (uchar) 1) {
			stat_count = stat_count + 0x10;
		}
		if (*(uchar*) (upgrade_data + 0x1b) == (uchar) 1) {
			stat_count = stat_count + 8;
		}
	}
	return stat_count;
}

/* ADDRESS: GOLD 0x004ef440 */
/* ADDRESS: GOLDTL 0x004f13a0 */
/* ADDRESS: GOLDDETL 0x004dd610 */
/* ADDRESS: GOLDDE 0x004ef440 */
int cm_CountOccupiedBuildingStats(char* building)
{
	int stat_count;
	int occupied_count;
	char* stat_entry;

	stat_count = cm_GetBuildingStatCount(building);
	occupied_count = 0;
	if (stat_count == 0) {
		return 0;
	}
	if (stat_count > 0) {
		stat_entry = *(char**) (*(char**) (building + 0x65) + 0x20);
		do {
			if (*(int*) stat_entry != -1) {
				occupied_count++;
			}
			stat_entry += 0x44;
		} while (--stat_count != 0);
	}
	return occupied_count;
}

/* Second copy of the server cm_GetBuildingStatCount body (server 0x100104a0); the client's own
 * cm_GetBuildingStatCount at 0x4f1320 has different constants. */
/* ADDRESS: GOLDDETL 0x004dd640 */
/* ADDRESS: GOLDDE 0x004ef470 */
int cm_GetBuildingSlotCount(unsigned char* cmd)
{
	int upgrade_data;
	int stat_count;
	unsigned char entity_type;
	char* type_entry;

	entity_type = *cmd;
	type_entry = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned int) entity_type];
	upgrade_data = *(int*) (cmd + 0x65);
	/* Reading the tier byte in each test rather than into a local makes the
	 * record address a common subexpression, so msvc6 materialises it with
	 * `lea eax,[esi+eax*4]` and reads `[eax+0x247]` instead of folding the
	 * displacement into the scaled load, and it still hoists `mov dl,1`
	 * ahead of the leas.  A volatile load also splits the address but fences
	 * the constant behind it (121/135). */
	if (((char) (((BUILDING_PROTOTYPE*) type_entry)->level)) == '\x01') {
		stat_count = 8;
		if (*(unsigned char*) (upgrade_data + 0x19) == (unsigned char) 1) {
			return 0xc;
		}
	}
	else if (((char) (((BUILDING_PROTOTYPE*) type_entry)->level)) == '\x02') {
		stat_count = 0xc;
		if (*(unsigned char*) (upgrade_data + 0x19) == (unsigned char) 1) {
			stat_count = 0x12;
		}
		if (*(unsigned char*) (upgrade_data + 0x1a) == (unsigned char) 1) {
			return stat_count + 2;
		}
	}
	else {
		stat_count = 0x10;
		if (*(unsigned char*) (upgrade_data + 0x19) == (unsigned char) 1) {
			stat_count = 0x18;
		}
		if (*(unsigned char*) (upgrade_data + 0x1a) == (unsigned char) 1) {
			stat_count = stat_count + 4;
		}
		if (*(unsigned char*) (upgrade_data + 0x1b) == (unsigned char) 1) {
			stat_count = stat_count + 2;
		}
	}
	return stat_count;
}

#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* SIZE 0x44 */
int gv_PickMaxFieldEntry(Rec44* arr, int n)
{
	Rec44* best;
	int bestsum;
	int sum;
	int i;
	int j;
	int result;

	result = -1;
	best = 0;
	bestsum = 0;
	for (i = 0; i < n; i++) {
		if (arr[i].id != -1) {
			if (best == 0) {
				best = &arr[i];
				for (j = 0; j < 5; j++) {
					bestsum += arr[i].b[j];
				}
			}
			else {
				sum = 0;
				for (j = 0; j < 5; j++) {
					sum += arr[i].b[j];
				}
				if (sum > bestsum) {
					best = &arr[i];
					bestsum = sum;
				}
			}
		}
	}
	if (best != 0) {
		result = best->id;
	}
	return result;
}

/* ADDRESS: GOLDTL 0x004f14c0 */
int gm_CompareRecordArraysMaxSum(
	SCORED_RECORD* first_records,
	int first_record_count,
	SCORED_RECORD* second_records,
	int second_record_count
)
{
	SCORED_RECORD* best_first_record;
	SCORED_RECORD* best_second_record;
	int best_first_score_sum;
	int best_second_score_sum;
	int candidate_score_sum;
	int score_component_index;
	int record_index;

	best_first_score_sum = 0;
	best_second_score_sum = 0;
	best_first_record = 0;
	best_second_record = 0;
	for (record_index = 0; record_index < first_record_count; record_index++) {
		if (first_records[record_index].id == -1) {
			continue;
		}
		if (best_first_record == 0) {
			best_first_record = first_records + record_index;
			for (score_component_index = 0; score_component_index < 5; score_component_index++) {
				best_first_score_sum += first_records[record_index].score_components[score_component_index];
			}
		}
		else {
			candidate_score_sum = 0;
			for (score_component_index = 0; score_component_index < 5; score_component_index++) {
				candidate_score_sum += first_records[record_index].score_components[score_component_index];
			}
			if (candidate_score_sum > best_first_score_sum) {
				best_first_record = first_records + record_index;
				best_first_score_sum = candidate_score_sum;
			}
		}
	}
	for (record_index = 0; record_index < second_record_count; record_index++) {
		if (second_records[record_index].id == -1) {
			continue;
		}
		if (best_second_record == 0) {
			best_second_record = second_records + record_index;
			for (score_component_index = 0; score_component_index < 5; score_component_index++) {
				best_second_score_sum += second_records[record_index].score_components[score_component_index];
			}
		}
		else {
			candidate_score_sum = 0;
			for (score_component_index = 0; score_component_index < 5; score_component_index++) {
				candidate_score_sum += second_records[record_index].score_components[score_component_index];
			}
			if (candidate_score_sum > best_second_score_sum) {
				best_second_record = second_records + record_index;
				best_second_score_sum = candidate_score_sum;
			}
		}
	}
	if (best_first_record == 0) {
		if (best_second_record != 0) {
			goto second_records_preferred;
		}
		return -2;
	}
	if (best_second_record == 0) {
		return -1;
	}
	if (best_second_score_sum > best_first_score_sum) {
		goto second_records_preferred;
	}
	return (best_second_score_sum >= best_first_score_sum) - 1;
second_records_preferred:
	return 1;
}

#endif
/* ADDRESS: GOLDDETL 0x004dd6c0 */
/* ADDRESS: SERVERDE 0x1000f350 */
/* ADDRESS: GOLDDE 0x004ef4f0 */
int gv_CheckSlotActive(void* slot, int type)
{
	if (type == 0) {
		if (*(int*) ((char*) slot + 8) != 0 && *(unsigned char*) ((char*) slot + 0x18) != 0) {
			return 1;
		}
		return 0;
	}
	if (type == 1) {
		if (*(int*) ((char*) slot + 0xc) != 0 && *(unsigned char*) ((char*) slot + 0x19) != 0) {
			return 1;
		}
		return 0;
	}
	if (type == 2) {
		if (*(int*) ((char*) slot + 0x10) != 0 && *(unsigned char*) ((char*) slot + 0x1a) != 0) {
			return 1;
		}
		return 0;
	}
	if (type == 3) {
		if (*(int*) ((char*) slot + 0x14) != 0 && *(unsigned char*) ((char*) slot + 0x1b) != 0) {
			return 1;
		}
		return 0;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x004dd740 */
/* ADDRESS: SERVERDE 0x1000f3d0 */
/* ADDRESS: GOLDDE 0x004ef570 */
void* gv_GetSlotEntry(void* worker, int worktype, unsigned char job)
{
	if (*(int*) ((char*) worker + 4) < 1 || *(int*) ((char*) worker + 4) > 3) {
		return 0;
	}
	if (worktype == 0) {
		if (!gv_CheckSlotActive(worker, 0)) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 1 && job >= 8) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 2 && job >= 0xc) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 3 && job >= 0x10) {
			return 0;
		}
		return (char*) *(void**) ((char*) worker + 8) + (unsigned int) job * 20;
	}
	if (worktype == 1) {
		if (!gv_CheckSlotActive(worker, 1)) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 1 && job >= 4) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 2 && job >= 6) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 3 && job >= 8) {
			return 0;
		}
		return (char*) *(void**) ((char*) worker + 0xc) + (unsigned int) job * 20;
	}
	if (worktype == 2) {
		if (!gv_CheckSlotActive(worker, 2)) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 1) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 2 && job >= 2) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 3 && job >= 4) {
			return 0;
		}
		return (char*) *(void**) ((char*) worker + 0x10) + (unsigned int) job * 20;
	}
	if (worktype == 3) {
		if (!gv_CheckSlotActive(worker, 3)) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 1 || *(int*) ((char*) worker + 4) == 2) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 3 && job >= 2) {
			return 0;
		}
		return (char*) *(void**) ((char*) worker + 0x14) + (unsigned int) job * 20;
	}
	return 0;
}

/* Slot helpers.  Except for gv_eval_SlotFrei no server function calls them, so
 * /OPT:REF discards them in the servers; their absolute fixups still count toward
 * LINK's .reloc reservation. */
/* Index of a 20-byte entry within the owner's array for its kind
 * (owner + 8 + kind * 4 holds the four array bases); -1 for other kinds. */
/* ADDRESS: GOLDTL 0x004f1790 */
/* ADDRESS: GOLD 0x004ef6b0 */
/* ADDRESS: GOLDDETL 0x004dd880 */
/* ADDRESS: GOLDDE 0x004ef6b0 */
int gm_GetEntitySlotIndex(int owner, void* item)
{
	if (((GV_SLOT_ENTRY*) item)->f_0 == 0) {
		return (GV_SLOT_ENTRY*) item - *(GV_SLOT_ENTRY**) (owner + 8);
	}
	if (((GV_SLOT_ENTRY*) item)->f_0 == 1) {
		return (GV_SLOT_ENTRY*) item - *(GV_SLOT_ENTRY**) (owner + 0xc);
	}
	if (((GV_SLOT_ENTRY*) item)->f_0 == 2) {
		return (GV_SLOT_ENTRY*) item - *(GV_SLOT_ENTRY**) (owner + 0x10);
	}
	if (((GV_SLOT_ENTRY*) item)->f_0 == 3) {
		return (GV_SLOT_ENTRY*) item - *(GV_SLOT_ENTRY**) (owner + 0x14);
	}
	return -1;
}

/* ADDRESS: GOLDTL 0x004f17f0 */
/* ADDRESS: GOLD 0x004ef710 */
/* ADDRESS: GOLDDETL 0x004dd8e0 */
/* ADDRESS: GOLDDE 0x004ef710 */
int gv_MatchEntityGraveyardSlot(void* entity_record, void* grave_slot)
{
	unsigned short entity_slot_index;

	entity_slot_index = *(unsigned short*) ((char*) entity_record + 0x50);
	if (*(unsigned short*) ((char*) grave_slot + 8) == entity_slot_index && entity_slot_index != 0x7fff) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004f1820 */
/* ADDRESS: GOLD 0x004ef740 */
/* ADDRESS: GOLDDETL 0x004dd910 */
/* ADDRESS: GOLDDE 0x004ef740 */
int gm_SameEntityId(int* wanted, int* entry)
{
	return entry[1] == wanted[1];
}

/* gv_eval_SlotFrei -- 14 bytes at 0x10010700, between this function and gv_FindSlotEntryFiltered,
 * in the same translation unit in the reference. The 7 bytes of `nop` between the two are msvc6's
 * 16-byte intra-section function alignment.
 *
 * It is a filter CALLBACK, not an unreferenced helper. It has three callers, none of them a `call`
 * instruction: all three pass its ADDRESS as the fourth argument of gv_FindSlotEntryFiltered --
 * gv_SpawnEntities.c:41, gv_HireProductionWorker.c:55 and gv_MoveSlotEntry.c:121. That is why the
 * catalogue has no name for it and why the callee invokes it indirectly:
 *
 *     if (((int (__cdecl*) (void*, void*)) filter)(filter_arg, cursor)) { ... }
 *
 * `filter(arg, entry)` returns non-zero to accept `entry`. This one accepts an entry whose owner id
 * is -1, i.e. one with no owner assigned.
 *
 * Named for that. `_eval_` is this tree's predicate idiom (`gm_eval_SlotVoll`,
 * `gm_eval_ObjektBesitzer`); German `frei` parallels that name's `Voll`, and the +4 field is the
 * owner id -- gv_ReplaceProductionWorker tests the same dword with `!= -1` before resolving it
 * through gm_ResolveEntityById and storing it into `slot + 4`. */
/* ADDRESS: SERVERDE 0x1000f510 */
/* ADDRESS: GOLD 0x004ef760 */
/* ADDRESS: GOLDTL 0x004f1840 */
/* ADDRESS: GOLDDETL 0x004dd930 */
/* ADDRESS: GOLDDE 0x004ef760 */
int gv_eval_SlotFrei(void* unused, int* entry)
{
	(void) unused;
	return *(int*) ((char*) entry + 4) == -1;
}

/* ADDRESS: GOLDTL 0x004f1850 */
/* ADDRESS: GOLD 0x004ef770 */
/* ADDRESS: GOLDDETL 0x004dd940 */
/* ADDRESS: GOLDDE 0x004ef770 */
int gm_IsSlotEntryValid(int a1, char* slot_entry)
{
	return *(int*) (slot_entry + 4) != -1;
}

/* Reports whether one of the slot's 0x44-byte worker records is in use. */
/* ADDRESS: GOLDTL 0x004f1860 */
int gm_HasActiveCandidateSlot(void* unused, int* slot)
{
	int worker_index;
	int worker_count;
	int* worker;

	(void) unused;
	worker_index = 0;
	worker_count = gm_PowerOfTwoMasks[*slot];
	if (worker_count <= 0) {
		return 0;
	}
	worker = (int*) slot[4];
	do {
		if (*worker != -1) {
			return 1;
		}
		worker_index++;
		worker += 0x11;
	} while (worker_index < worker_count);
	return 0;
}

/* ADDRESS: GOLDTL 0x004f1890 */
/* ADDRESS: GOLD 0x004ef780 */
/* ADDRESS: GOLDDETL 0x004dd950 */
/* ADDRESS: GOLDDE 0x004ef780 */
int gm_MatchSlotEntryId(int* worker_id, int* slot)
{
	int worker_count;
	int worker_index;

	worker_index = 0;
	worker_count = gm_PowerOfTwoMasks[*slot];
	for (; worker_index < worker_count; worker_index++) {
		if (*(int*) ((char*) slot[4] + worker_index * 0x44) == *worker_id) {
			return 1;
		}
	}
	return 0;
}

#if !defined(REBREW_GOLD)
/* Scans a graveyard slot list for an entry matching the filter callback.
 * The slot list is selected by type (0..3) or derived from the building
 * stats for type 0xff.  Returns the first slot for which the filter
 * returns non-zero, or NULL. */
/* ADDRESS: GOLDDETL 0x004dd990 */
/* ADDRESS: SERVERDE 0x1000f520 */
void* gv_FindSlotEntryFiltered(void* filter_arg, void* entity, void* cursor, void* filter, int type)
{
	unsigned char* entry;
	unsigned char* limit;
	void* workers;

	/* The walk reuses the `cursor` parameter, not a separate local. That fixes the register
	 * assignment: with a distinct `cur` local msvc6 gives type/workers/entry edi/esi/ebx where the
	 * target uses ebx/edi/esi, scoring 263/320 (38 register and 6 structural diffs, the latter a
	 * prologue reschedule that sinks the type load below the entity load). Writing the walker back
	 * into the parameter shortens the cursor value's live range so the dispatch result inherits esi
	 * and `limit` inherits ebp, reproducing the target exactly. Permuting or retyping the locals,
	 * splitting the guard, hoisting the slot index, volatile pins and the CFLAGS sweep all leave
	 * the cycle in place.
	 *
	 * Now 320/320 RELOC for the server and 319/319 for the T&L client; the reloc bytes are the four
	 * g_10025* tables, g_entity_type_table and the two calls, so RELOC is the ceiling. */

	entry = (unsigned char*) ((g_entity_type_table + *(unsigned char*) entity) + *(unsigned char*) entity * 588);
	workers = *(void**) ((char*) entity + 0x65);
	if (type != 0xff && !gv_CheckSlotActive(workers, type)) {
		return 0;
	}
	if (type == 0) {
		limit = (unsigned char*) *(int*) ((char*) workers + 8) +
				gv_SlotWorkerCount(0, *(unsigned char*) (entry + 0x247)) * 20;
	}
	else if (type == 1) {
		limit = (unsigned char*) *(int*) ((char*) workers + 0xc) +
				gv_SlotWorkerCount(1, *(unsigned char*) (entry + 0x247)) * 20;
	}
	else if (type == 2) {
		limit = (unsigned char*) *(int*) ((char*) workers + 0x10) +
				gv_SlotWorkerCount(2, *(unsigned char*) (entry + 0x247)) * 20;
	}
	else if (type == 3) {
		limit = (unsigned char*) *(int*) ((char*) workers + 0x14) +
				gv_SlotWorkerCount(3, *(unsigned char*) (entry + 0x247)) * 20;
	}
	else if (type == 0xff) {
		limit = (unsigned char*) *(int*) ((char*) workers + 0x1c) + gv_BuildingStatCount(entity) * 20;
	}
	else {
		return 0;
	}
	if (!cursor) {
		if (type == 0) {
			cursor = *(void**) ((char*) workers + 8);
		}
		else if (type == 1) {
			cursor = *(void**) ((char*) workers + 0xc);
		}
		else if (type == 2) {
			cursor = *(void**) ((char*) workers + 0x10);
		}
		else if (type == 3) {
			cursor = *(void**) ((char*) workers + 0x14);
		}
		else {
			cursor = *(void**) ((char*) workers + 0x1c);
		}
	}
	else {
		cursor = (char*) cursor + 0x14;
	}
	while ((unsigned char*) cursor < limit) {
		if (!filter) {
			return cursor;
		}
		if (((int (*)(void*, void*)) filter)(filter_arg, cursor)) {
			return cursor;
		}
		cursor = (char*) cursor + 0x14;
	}
	return 0;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004ef7c0 */
/* ADDRESS: GOLDDE 0x004ef7c0 */
void* gv_FindSlotEntryFiltered(
	void* predicate_context,
	void* building_record,
	void* slot_cursor,
	void* filter,
	int kind
)
{
	unsigned char* type;
	char* group;
	unsigned char* end;

	type = (unsigned char*) ((g_entity_type_table + *(unsigned char*) building_record) +
							 *(unsigned char*) building_record * 588);
	group = *(char**) ((char*) building_record + 0x65);
	if (kind != 0xff && !gv_CheckSlotActive(group, kind)) {
		return 0;
	}
	if (kind == 0) {
		end = (unsigned char*) *(int*) (group + 8) + g_field_worker_count_wt0[type[0x247]] * 20;
	}
	else if (kind == 1) {
		end = (unsigned char*) *(int*) (group + 0xc) + g_field_worker_count_wt1[type[0x247]] * 20;
	}
	else if (kind == 2) {
		end = (unsigned char*) *(int*) (group + 0x10) + g_field_worker_count_wt2[type[0x247]] * 20;
	}
	else if (kind == 3) {
		end = (unsigned char*) *(int*) (group + 0x14) + g_field_worker_count_wt3[type[0x247]] * 20;
	}
	else if (kind == 0xff) {
		end = (unsigned char*) *(int*) (group + 0x1c) + cm_GetBuildingSlotCount(building_record) * 20;
	}
	else {
		return 0;
	}
	if (!slot_cursor) {
		if (kind == 0) {
			slot_cursor = *(void**) (group + 8);
		}
		else if (kind == 1) {
			slot_cursor = *(void**) (group + 0xc);
		}
		else if (kind == 2) {
			slot_cursor = *(void**) (group + 0x10);
		}
		else if (kind == 3) {
			slot_cursor = *(void**) (group + 0x14);
		}
		else {
			slot_cursor = *(void**) (group + 0x1c);
		}
	}
	else {
		slot_cursor = (char*) slot_cursor + 0x14;
	}
	while ((unsigned char*) slot_cursor < end) {
		if (!filter) {
			return slot_cursor;
		}
		if (((int (*)(void*, void*)) filter)(predicate_context, slot_cursor)) {
			return slot_cursor;
		}
		slot_cursor = (char*) slot_cursor + 0x14;
	}
	return 0;
}

#endif
/* The first slot of the building holding worker `entity`. */
/* ADDRESS: GOLDTL 0x004f1a10 */
/* ADDRESS: GOLD 0x004ef900 */
/* ADDRESS: GOLDDETL 0x004ddad0 */
/* ADDRESS: GOLDDE 0x004ef900 */
void* gv_LookupWorkerSlot(void* building, int* entity)
{
	if (entity == 0 || *entity == -1) {
		return 0;
	}
	return gv_FindSlotEntryFiltered(entity, building, 0, (void*) gm_MatchSlotEntryId, 0xff);
}

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
#if defined(REBREW_SERVERDE)
#define lpGebaeudePROT g_entity_type_table
#endif
/* ADDRESS: GOLDTL 0x004f1a40 */
/* ADDRESS: GOLD 0x004ef930 */
/* ADDRESS: GOLDDETL 0x004ddb00 */
/* ADDRESS: GOLDDE 0x004ef930 */
void* gv_PickRandomFieldEntry(unsigned char* e)
{
	BUILDING_PROTOTYPE* ent;
	char* d;
	GV_FIELD_WORKER* recs;
	int n;
	int k;
	int idx;

	ent = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e];
	d = *(char**) (e + 0x65);
	if (ent->category == 0x1d && ent->level >= 1 && ent->level <= 3) {
		n = cm_GetBuildingStatCount(e);
		idx = (unsigned short) gm_RandomMod((unsigned short) n);
		k = n;
		if (k != 0) {
			recs = *(GV_FIELD_WORKER**) (d + 0x20);
			while (k != 0) {
				if (recs[idx].id != -1) {
					return &recs[idx];
				}
				k--;
				idx = (idx + 1) % n;
			}
		}
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef lpGebaeudePROT
#endif

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004f1ad0 */
/* ADDRESS: GOLD 0x004ef9c0 */
/* ADDRESS: GOLDDETL 0x004ddb90 */
/* ADDRESS: GOLDDE 0x004ef9c0 */
int gm_AssignBuildingResidents(BUILDING_RECORD* building, int count)
{
	GV_SLOT_ENTRY* hit;
	char* tbl;
	int i;
	int j;
	int idx;

	idx = (unsigned char) building->type.c;
	tbl = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[idx];
	if (*tbl != 0x1d) {
		return 0;
	}
	if ((unsigned char) tbl[0x247] < 1 || (unsigned char) tbl[0x247] > 3) {
		return 0;
	}
	i = 0;

	for (; i < count; i++) {
		hit = gv_FindSlotEntryFiltered(0, building, 0, (void*) gv_eval_SlotFrei, 0);
		if (hit == 0) {
			return i;
		}
		*(int*) hit->f_10 = gm_NextEntityId;
		gm_NextEntityId = gm_NextEntityId + 1;
		hit->f_4 = *(int*) hit->f_10;
		hit->f_8.u16 = 0x7fff;
		hit->f_a.u16 = (gm_CurrentYear + 5);
		hit->f_c = 0xff;
		for (j = 0; j < 5; j++) {
			*(hit->f_10 + j + 0x24) = ((float) (gm_RandomMod(8) & 0xffff) * 21.0f + 42.0f);
		}
		*(int*) (hit->f_10 + 0x2c) = (gm_RandomMod(9) & 0xffff) + 1;
		*(int*) (hit->f_10 + 0x30) = (gm_RandomMod(2) & 0xffff) + 1;
		*(int*) (hit->f_10 + 0x34) = (gm_RandomMod(0x5e) & 0xffff) + 1;
		*(int*) (hit->f_10 + 0x40) = gm_CurrentYear - (gm_RandomMod(4) & 0xffff) - 1;
		*(int*) (hit->f_10 + 0x38) = gm_RandomMod(2) & 0xffff;
		strncpy(hit->f_10 + 0x14, txt_TextEntries[1006 + (gm_RandomMod(0x95) & 0xffff)], 0xf);
		tbl = gm_FindOrAllocHeadSet(*(int*) (hit->f_10 + 0x38), *(int*) (hit->f_10 + 0x34));
		*(int*) (hit->f_10 + 0x3c) = 0xff;
		idx = gm_RandomMod(4) & 0xffff;
		j = 4;
		while (j != 0) {
			if (*(int*) (tbl + idx * 4 + 0x34) != 0xff) {
				*(int*) (hit->f_10 + 0x3c) = *(int*) (tbl + idx * 4 + 0x34) + 0x639;
				break;
			}
			j--;
			idx = (idx + 1) % 4;
		}
		if (*(int*) (hit->f_10 + 0x38) == 0) {
			strncpy(hit->f_10 + 4, txt_TextEntries[679 + (gm_RandomMod(0xbf) & 0xffff)], 0xf);
		}
		else {
			strncpy(hit->f_10 + 4, txt_TextEntries[TXT_FEMALE_NAMES + (gm_RandomMod(0x70) & 0xffff)], 0xf);
		}
	}
	return i;
}

#endif
/* Spawns up to *count* graveyard workers for the entity. Validates the entity type (0x1d) and
 * maturity level (1..3), then gives each spawned slot a fresh object id, random stats and random
 * role values. Returns the number of slots spawned. */
/* Byte-match note: RELOC 370/370.  The spawn loop must be a bare
 * `while (spawned < count)`; wrapping it in a redundant `if (count > 0)`
 * left the stat loop's store as `mov [edi+ecx+0x23],al` against the
 * reference's `mov [ecx+edi+0x23],al` (369/370).  The extra guard raises
 * register pressure enough to swap the SIB base and index roles.  The
 * addressing expression itself is not the lever: twelve spellings of the
 * store address (subscript, pointer walk, split index, addend order,
 * hoisted base) all emit identical bytes. */
/* ADDRESS: SERVERDE 0x1000f660 */
int gv_SpawnEntities(void* entity, int count)
{
	unsigned char type;
	unsigned char* taddr;
	void* slot;
	int attribute_index;
	int random_value;
	int spawned;

	type = *(unsigned char*) entity;
	taddr = (unsigned char*) (g_entity_type_table + type + type * 0x24c);
	if ((*taddr == 0x1d) && (*(taddr + 0x247) >= 1) && (*(taddr + 0x247) <= 3)) {
		spawned = 0;
		while (spawned < count) {
			slot = gv_FindSlotEntryFiltered(0, entity, 0, (void*) gv_eval_SlotFrei, 0);
			if (slot == 0) {
				break;
			}
			*(int*) *(int*) ((char*) slot + 0x10) = gm_NextEntityId;
			gm_NextEntityId++;
			*(int*) ((char*) slot + 4) = *(int*) *(int*) ((char*) slot + 0x10);
			*(unsigned short*) ((char*) slot + 8) = 0x7fff;
			*(unsigned short*) ((char*) slot + 0xa) = (unsigned short) (gm_CurrentYear + 5);
			*(unsigned char*) ((char*) slot + 0xc) = 0xff;
			for (attribute_index = 0; attribute_index < 5; attribute_index++) {
				random_value = gm_RandomMod(8) & 0xffff;
				*(unsigned char*) (attribute_index + *(int*) ((char*) slot + 0x10) + 0x24) =
					(unsigned char) ((float) random_value * gv_WorkerStatSeedStep + g_const_42_0);
			}
			*(int*) (*(int*) ((char*) slot + 0x10) + 0x2c) = (gm_RandomMod(9) & 0xffff) + 1;
			*(int*) (*(int*) ((char*) slot + 0x10) + 0x30) = (gm_RandomMod(2) & 0xffff) + 1;
			*(int*) (*(int*) ((char*) slot + 0x10) + 0x34) = (gm_RandomMod(0x5e) & 0xffff) + 1;
			*(int*) (*(int*) ((char*) slot + 0x10) + 0x40) = gm_CurrentYear - (gm_RandomMod(4) & 0xffff) - 1;
			*(int*) (*(int*) ((char*) slot + 0x10) + 0x38) = gm_RandomMod(2) & 0xffff;
			gm_RandomMod(0x10);
			gm_RandomMod(0x10);
			gm_RandomMod(0x10);
			spawned++;
		}
	}
	else {
		spawned = 0;
	}
	return spawned;
}

/* Allocates a graveyard field slot: verifies the field type, allocates
 * the slot plus its worker table and slot-entry table, initializes the
 * production slots for the field type, and links the slot to the field. */
/* ADDRESS: GOLDDETL 0x004ddde0 */
/* ADDRESS: SERVERDE 0x1000f7e0 */
/* ADDRESS: GOLDDE 0x004efc10 */
int gv_AllocGraveyardField(unsigned char* field)
{
	unsigned char* entry;
	void* slot;
	char* entity_cursor;
	char* record_cursor;
	int entry_index;

	entry = (unsigned char*) (g_entity_type_table + field[0] + field[0] * 588);
	if (entry[0] != 0x1d) {
		return 0;
	}
	if (entry[0x247] < 1 || entry[0x247] > 3) {
		return 0;
	}
	slot = m_alloc(0x24, "gv_AllocGraveyardField");
	if (!slot) {
		return 0;
	}
	memset(slot, 0, 0x24);
	*(int*) slot = *(int*) (field + 1);
	*(int*) ((char*) slot + 4) = entry[0x247];
	*(void**) ((char*) slot + 0x1c) =
		(char*) m_alloc(gv_FieldWorkerCapacity[entry[0x247]] * 20, "gv_Alloc:_all_graves");
	if (!*(void**) ((char*) slot + 0x1c)) {
		goto cleanup;
	}
	memset(*(void**) ((char*) slot + 0x1c), 0, gv_FieldWorkerCapacity[entry[0x247]] * 20);
	*(void**) ((char*) slot + 0x20) =
		(char*) m_alloc(gv_FieldEntryCapacity[entry[0x247]] * 68, "gv_Alloc:_all_zombies");
	if (*(void**) ((char*) slot + 0x20) == 0) {
	cleanup:
		if (*(void**) ((char*) slot + 0x1c)) {
			m_FreeTracked(*(void**) ((char*) slot + 0x1c));
			*(void**) ((char*) slot + 0x1c) = 0;
		}
		if (*(void**) ((char*) slot + 0x20)) {
			m_FreeTracked(*(void**) ((char*) slot + 0x20));
			*(void**) ((char*) slot + 0x20) = 0;
		}
		m_FreeTracked(slot);
		return 0;
	}
	memset(*(void**) ((char*) slot + 0x20), 0, gv_FieldEntryCapacity[entry[0x247]] * 68);
	for (entry_index = 0; entry_index < gv_FieldEntryCapacity[entry[0x247]]; entry_index++) {
		*(unsigned*) ((char*) *(void**) ((char*) slot + 0x20) + entry_index * 0x44) = 0xFFFFFFFFu;
	}
	*(void**) ((char*) slot + 8) = *(void**) ((char*) slot + 0x1c);
	*(char*) ((char*) slot + 0x18) = 1;
	*(char*) ((char*) slot + 0x19) = 0;
	*(char*) ((char*) slot + 0x1a) = 0;
	*(char*) ((char*) slot + 0x1b) = 0;
	entity_cursor = (char*) *(void**) ((char*) slot + 0x1c);
	record_cursor = (char*) *(void**) ((char*) slot + 0x20);
	if (*(int*) ((char*) slot + 4) == 1) {
		*(void**) ((char*) slot + 0x10) = 0;
		*(void**) ((char*) slot + 0xc) = entity_cursor + 0xa0;
		*(void**) ((char*) slot + 0x14) = 0;
		for (entry_index = 0; entry_index < 8; entry_index++) {
			*(int*) entity_cursor = 0;
			*(void**) (entity_cursor + 0x10) = record_cursor;
			*(unsigned*) (entity_cursor + 4) = 0xFFFFFFFFu;
			*(unsigned short*) (entity_cursor + 8) = 0xFFFFu;
			record_cursor += 0x44;
			entity_cursor += 0x14;
		}
		for (entry_index = 0; entry_index < 4; entry_index++) {
			*(int*) entity_cursor = 1;
			*(void**) (entity_cursor + 0x10) = record_cursor;
			*(unsigned*) (entity_cursor + 4) = 0xFFFFFFFFu;
			*(unsigned short*) (entity_cursor + 8) = 0xFFFFu;
			record_cursor += 0x88;
			entity_cursor += 0x14;
		}
	}
	else if (*(int*) ((char*) slot + 4) == 2) {
		*(void**) ((char*) slot + 0x14) = 0;
		*(void**) ((char*) slot + 0xc) = entity_cursor + 0xf0;
		*(void**) ((char*) slot + 0x10) = entity_cursor + 0x168;
		for (entry_index = 0; entry_index < 0xc; entry_index++) {
			*(int*) entity_cursor = 0;
			*(void**) (entity_cursor + 0x10) = record_cursor;
			*(unsigned*) (entity_cursor + 4) = 0xFFFFFFFFu;
			*(unsigned short*) (entity_cursor + 8) = 0xFFFFu;
			record_cursor += 0x44;
			entity_cursor += 0x14;
		}
		for (entry_index = 0; entry_index < 6; entry_index++) {
			*(int*) entity_cursor = 1;
			*(void**) (entity_cursor + 0x10) = record_cursor;
			*(unsigned*) (entity_cursor + 4) = 0xFFFFFFFFu;
			*(unsigned short*) (entity_cursor + 8) = 0xFFFFu;
			record_cursor += 0x88;
			entity_cursor += 0x14;
		}
		for (entry_index = 0; entry_index < 2; entry_index++) {
			*(int*) entity_cursor = 2;
			*(void**) (entity_cursor + 0x10) = record_cursor;
			*(unsigned*) (entity_cursor + 4) = 0xFFFFFFFFu;
			*(unsigned short*) (entity_cursor + 8) = 0xFFFFu;
			record_cursor += 0x110;
			entity_cursor += 0x14;
		}
	}
	else {
		*(void**) ((char*) slot + 0xc) = entity_cursor + 0x140;
		*(void**) ((char*) slot + 0x10) = entity_cursor + 0x1e0;
		*(void**) ((char*) slot + 0x14) = entity_cursor + 0x230;
		for (entry_index = 0; entry_index < 0x10; entry_index++) {
			*(int*) entity_cursor = 0;
			*(void**) (entity_cursor + 0x10) = record_cursor;
			*(unsigned*) (entity_cursor + 4) = 0xFFFFFFFFu;
			*(unsigned short*) (entity_cursor + 8) = 0xFFFFu;
			record_cursor += 0x44;
			entity_cursor += 0x14;
		}
		for (entry_index = 0; entry_index < 8; entry_index++) {
			*(int*) entity_cursor = 1;
			*(void**) (entity_cursor + 0x10) = record_cursor;
			*(unsigned*) (entity_cursor + 4) = 0xFFFFFFFFu;
			*(unsigned short*) (entity_cursor + 8) = 0xFFFFu;
			record_cursor += 0x88;
			entity_cursor += 0x14;
		}
		for (entry_index = 0; entry_index < 4; entry_index++) {
			*(int*) entity_cursor = 2;
			*(void**) (entity_cursor + 0x10) = record_cursor;
			*(unsigned*) (entity_cursor + 4) = 0xFFFFFFFFu;
			*(unsigned short*) (entity_cursor + 8) = 0xFFFFu;
			record_cursor += 0x110;
			entity_cursor += 0x14;
		}
		for (entry_index = 0; entry_index < 2; entry_index++) {
			*(int*) entity_cursor = 3;
			*(void**) (entity_cursor + 0x10) = record_cursor;
			*(unsigned*) (entity_cursor + 4) = 0xFFFFFFFFu;
			*(unsigned short*) (entity_cursor + 8) = 0xFFFFu;
			record_cursor += 0x220;
			entity_cursor += 0x14;
		}
	}
	*(void**) (field + 0x65) = slot;
	return (int) slot;
}

#if defined(REBREW_SERVER)
#if !defined(REBREW_SERVER)
#define d3sm_Destroy ((void (*)(int*)) d3sm_Destroy)
#endif
/* Upgrades a graveyard field to the next maturity level: allocates a new field slot via
 * gv_AllocGraveyardField, copies the worker data across, then frees the old allocation. Returns the
 * new field data pointer.
 *
 * RELOC, 570/570. Four shapes were needed together; each is noted at its site below:
 *   - the old_alloc read hoisted above the entry-type guard, which pushes edi with the other
 *     callee-saves and puts the guard zero in it,
 *   - the third counter homed in a plain (not volatile) 4-dword array, which reserves the target's
 *     `sub esp,0x10` frame and leaves the store reorderable into the first memcpy's setup,
 *   - the shared 0x88 element count of the last memcpy named in a local, which stops a tail merge
 *     that folded 8 bytes out of the two arms,
 *   - the copy loops written as `while` over a row counter with an explicit `* 0x14`, which fixes
 *     the SIB base/index roles and the order of the preheader's two initializations. */
int gv_UpgradeField(unsigned char* field)
{
	unsigned char* entry;
	void* old_alloc;
	void* new_alloc;
	int maturity;
	int level;
	int type;
	int count8;
	int countc;
	/* The third counter is homed in memory, not a register: the target stores
	 * it to [esp+0x18] (0x10010d8c / 0x10010dc0) and reloads it once at
	 * 0x10010ec2. Taking the address of a 4-dword array forces the home and
	 * reserves the target's `sub esp,0x10` frame; a lone `volatile int` homes
	 * the value but reserves only one dword, and with the do/while copy loops
	 * register pressure is low enough that the frame then collapses to
	 * `push ecx`. Element [2] lands at [esp+0x18] under the four callee-save
	 * pushes.
	 *
	 * Plain, not volatile: volatile also pins the ordering, which blocks the
	 * scheduler from interleaving the store into the first memcpy's setup and
	 * forces a second load for the third loop's guard (LCS 177 against 185). */
	int slot[4];
	int* count10;
	int n10;
	int last_n;
	int i;
	int row;

	/* All four guard failures and the failed-alloc path share one epilogue in the target
	 * (0x10010d70), so they share one `goto fail` here.
	 *
	 * The old_alloc read is hoisted above the entry-type guard and the type byte is named: that
	 * puts `mov ebx,[ebp+0x65]` next to `mov cl,[ebp]` at 0x10010d23 and pushes edi with the other
	 * callee-saves, so the constant 0 lands in edi (0x10010d40). */
	count10 = &slot[2];
	type = field[0];
	old_alloc = *(void**) (field + 0x65);
	entry = (unsigned char*) (g_entity_type_table + type + type * 588);
	if (entry[0] != 0x1d) {
		goto fail;
	}
	if (old_alloc == 0) {
		goto fail;
	}
	level = *(int*) ((char*) old_alloc + 4);
	if (level >= 3) {
		goto fail;
	}
	maturity = entry[0x247];
	if (maturity - level != 1) {
		goto fail;
	}
	*(void**) (field + 0x65) = 0;
	new_alloc = (void*) gv_AllocGraveyardField(field);
	if (new_alloc == 0) {
		*(void**) (field + 0x65) = old_alloc;
		goto fail;
	}
	/* Re-read rather than reuse `maturity`: the target loads
	 * [esi+0x247] a second time at 0x10010d7a. */
	/* Both arms end in the same four instructions
	 * (`mov ecx,0x88` / two pointer loads / `rep movsd`), but the target
	 * cross-jumps only the last two, joining at 0x10010dfc and keeping
	 * `mov ecx,0x88` and one pointer load duplicated per arm. Naming the
	 * shared 0x88 element count in a local stops the deeper tail merge that
	 * otherwise folds all four and costs 8 bytes. */
	last_n = 0x88;
	if (entry[0x247] == 2) {
		count8 = 8;
		countc = 4;
		*count10 = 0;
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 8) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 8) + 0x10),
			0x88 * 4
		);
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 0xc) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 0xc) + 0x10),
			last_n * 4
		);
	}
	else {
		count8 = 0xc;
		countc = 6;
		*count10 = 2;
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 8) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 8) + 0x10),
			0xcc * 4
		);
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 0xc) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 0xc) + 0x10),
			0xcc * 4
		);
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 0x10) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 0x10) + 0x10),
			last_n * 4
		);
	}
	/* Byte-offset stride with a separate count decremented to zero, not `i * 0x14` off a signed
	 * compare: that emits the target's `add esi,0x14` / `dec edi` / `jne` back edge at 0x10010e58. */
	if (((char**) old_alloc)[2] != 0 && count8 > 0) {
		row = 0;
		i = count8;
		while (i != 0) {
			*(int*) (((char**) new_alloc)[2] + row * 0x14) = *(int*) (((char**) old_alloc)[2] + row * 0x14);
			*(int*) (((char**) new_alloc)[2] + row * 0x14 + 4) = *(int*) (((char**) old_alloc)[2] + row * 0x14 + 4);
			*(unsigned short*) (((char**) new_alloc)[2] + row * 0x14 + 8) =
				*(unsigned short*) (((char**) old_alloc)[2] + row * 0x14 + 8);
			*(unsigned short*) (((char**) new_alloc)[2] + row * 0x14 + 0xa) =
				*(unsigned short*) (((char**) old_alloc)[2] + row * 0x14 + 0xa);
			*(unsigned char*) (((char**) new_alloc)[2] + row * 0x14 + 0xc) =
				*(unsigned char*) (((char**) old_alloc)[2] + row * 0x14 + 0xc);
			row++;
			i--;
		}
	}
	if (((char**) old_alloc)[3] != 0 && countc > 0) {
		row = 0;
		i = countc;
		while (i != 0) {
			*(int*) (((char**) new_alloc)[3] + row * 0x14) = *(int*) (((char**) old_alloc)[3] + row * 0x14);
			*(int*) (((char**) new_alloc)[3] + row * 0x14 + 4) = *(int*) (((char**) old_alloc)[3] + row * 0x14 + 4);
			*(unsigned short*) (((char**) new_alloc)[3] + row * 0x14 + 8) =
				*(unsigned short*) (((char**) old_alloc)[3] + row * 0x14 + 8);
			*(unsigned short*) (((char**) new_alloc)[3] + row * 0x14 + 0xa) =
				*(unsigned short*) (((char**) old_alloc)[3] + row * 0x14 + 0xa);
			*(unsigned char*) (((char**) new_alloc)[3] + row * 0x14 + 0xc) =
				*(unsigned char*) (((char**) old_alloc)[3] + row * 0x14 + 0xc);
			row++;
			i--;
		}
	}
	/* One read, not two: the target loads the home into edi at 0x10010ec2 and
	 * uses that single value for both the guard and the loop counter. */
	n10 = *count10;
	if (((char**) old_alloc)[4] != 0 && n10 > 0) {
		row = 0;
		i = n10;
		while (i != 0) {
			*(int*) (((char**) new_alloc)[4] + row * 0x14) = *(int*) (((char**) old_alloc)[4] + row * 0x14);
			*(int*) (((char**) new_alloc)[4] + row * 0x14 + 4) = *(int*) (((char**) old_alloc)[4] + row * 0x14 + 4);
			*(unsigned short*) (((char**) new_alloc)[4] + row * 0x14 + 8) =
				*(unsigned short*) (((char**) old_alloc)[4] + row * 0x14 + 8);
			*(unsigned short*) (((char**) new_alloc)[4] + row * 0x14 + 0xa) =
				*(unsigned short*) (((char**) old_alloc)[4] + row * 0x14 + 0xa);
			*(unsigned char*) (((char**) new_alloc)[4] + row * 0x14 + 0xc) =
				*(unsigned char*) (((char**) old_alloc)[4] + row * 0x14 + 0xc);
			row++;
			i--;
		}
	}
	((char*) new_alloc)[0x18] = ((char*) old_alloc)[0x18];
	((char*) new_alloc)[0x19] = ((char*) old_alloc)[0x19];
	((char*) new_alloc)[0x1a] = ((char*) old_alloc)[0x1a];
	((char*) new_alloc)[0x1b] = ((char*) old_alloc)[0x1b];
	d3sm_Destroy((int*) old_alloc);
	return *(int*) (field + 0x65);

fail:
	return 0;
}
#if !defined(REBREW_SERVER)
#undef d3sm_Destroy
#endif

#endif

#if !defined(REBREW_SERVER)
/* Upgrades a graveyard field to the next maturity level: allocates a new field slot via
 * gv_AllocGraveyardField, copies the worker data across, then frees the old allocation. Returns the
 * new field data pointer.
 *
 * RELOC, 570/570. Four shapes were needed together; each is noted at its site below:
 *   - the old_alloc read hoisted above the entry-type guard, which pushes edi with the other
 *     callee-saves and puts the guard zero in it,
 *   - the third counter homed in a plain (not volatile) 4-dword array, which reserves the target's
 *     `sub esp,0x10` frame and leaves the store reorderable into the first memcpy's setup,
 *   - the shared 0x88 element count of the last memcpy named in a local, which stops a tail merge
 *     that folded 8 bytes out of the two arms,
 *   - the copy loops written as `while` over a row counter with an explicit `* 0x14`, which fixes
 *     the SIB base/index roles and the order of the preheader's two initializations. */
/* Client (GOLDTL/GOLD) twin: same shape as the server build, but the old field
 * allocation is released by gv_FreeFieldAllocs (0x4f2290, frees +0x1c/+0x20),
 * not by d3sm_Destroy (0x45b790, frees +0x24/+0x28).
 */
/* ADDRESS: GOLDTL 0x004f2060 */
/* ADDRESS: GOLD 0x004eff50 */
/* ADDRESS: GOLDDETL 0x004de120 */
/* ADDRESS: GOLDDE 0x004eff50 */
int gv_UpgradeField(unsigned char* field)
{
	unsigned char* entry;
	void* old_alloc;
	void* new_alloc;
	int maturity;
	int level;
	int type;
	int count8;
	int countc;
	int slot[4];
	int* count10;
	int n10;
	int last_n;
	int i;
	int row;

	count10 = &slot[2];
	type = field[0];
	old_alloc = *(void**) (field + 0x65);
	entry = (unsigned char*) (g_entity_type_table + type + type * 588);
	if (entry[0] != 0x1d) {
		goto fail;
	}
	if (old_alloc == 0) {
		goto fail;
	}
	level = *(int*) ((char*) old_alloc + 4);
	if (level >= 3) {
		goto fail;
	}
	maturity = entry[0x247];
	if (maturity - level != 1) {
		goto fail;
	}
	*(void**) (field + 0x65) = 0;
	new_alloc = (void*) gv_AllocGraveyardField(field);
	if (new_alloc == 0) {
		*(void**) (field + 0x65) = old_alloc;
		goto fail;
	}
	last_n = 0x88;
	if (entry[0x247] == 2) {
		count8 = 8;
		countc = 4;
		*count10 = 0;
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 8) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 8) + 0x10),
			0x88 * 4
		);
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 0xc) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 0xc) + 0x10),
			last_n * 4
		);
	}
	else {
		count8 = 0xc;
		countc = 6;
		*count10 = 2;
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 8) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 8) + 0x10),
			0xcc * 4
		);
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 0xc) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 0xc) + 0x10),
			0xcc * 4
		);
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 0x10) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 0x10) + 0x10),
			last_n * 4
		);
	}
	if (((char**) old_alloc)[2] != 0 && count8 > 0) {
		row = 0;
		i = count8;
		while (i != 0) {
			*(int*) (((char**) new_alloc)[2] + row * 0x14) = *(int*) (((char**) old_alloc)[2] + row * 0x14);
			*(int*) (((char**) new_alloc)[2] + row * 0x14 + 4) = *(int*) (((char**) old_alloc)[2] + row * 0x14 + 4);
			*(unsigned short*) (((char**) new_alloc)[2] + row * 0x14 + 8) =
				*(unsigned short*) (((char**) old_alloc)[2] + row * 0x14 + 8);
			*(unsigned short*) (((char**) new_alloc)[2] + row * 0x14 + 0xa) =
				*(unsigned short*) (((char**) old_alloc)[2] + row * 0x14 + 0xa);
			*(unsigned char*) (((char**) new_alloc)[2] + row * 0x14 + 0xc) =
				*(unsigned char*) (((char**) old_alloc)[2] + row * 0x14 + 0xc);
			row++;
			i--;
		}
	}
	if (((char**) old_alloc)[3] != 0 && countc > 0) {
		row = 0;
		i = countc;
		while (i != 0) {
			*(int*) (((char**) new_alloc)[3] + row * 0x14) = *(int*) (((char**) old_alloc)[3] + row * 0x14);
			*(int*) (((char**) new_alloc)[3] + row * 0x14 + 4) = *(int*) (((char**) old_alloc)[3] + row * 0x14 + 4);
			*(unsigned short*) (((char**) new_alloc)[3] + row * 0x14 + 8) =
				*(unsigned short*) (((char**) old_alloc)[3] + row * 0x14 + 8);
			*(unsigned short*) (((char**) new_alloc)[3] + row * 0x14 + 0xa) =
				*(unsigned short*) (((char**) old_alloc)[3] + row * 0x14 + 0xa);
			*(unsigned char*) (((char**) new_alloc)[3] + row * 0x14 + 0xc) =
				*(unsigned char*) (((char**) old_alloc)[3] + row * 0x14 + 0xc);
			row++;
			i--;
		}
	}
	n10 = *count10;
	if (((char**) old_alloc)[4] != 0 && n10 > 0) {
		row = 0;
		i = n10;
		while (i != 0) {
			*(int*) (((char**) new_alloc)[4] + row * 0x14) = *(int*) (((char**) old_alloc)[4] + row * 0x14);
			*(int*) (((char**) new_alloc)[4] + row * 0x14 + 4) = *(int*) (((char**) old_alloc)[4] + row * 0x14 + 4);
			*(unsigned short*) (((char**) new_alloc)[4] + row * 0x14 + 8) =
				*(unsigned short*) (((char**) old_alloc)[4] + row * 0x14 + 8);
			*(unsigned short*) (((char**) new_alloc)[4] + row * 0x14 + 0xa) =
				*(unsigned short*) (((char**) old_alloc)[4] + row * 0x14 + 0xa);
			*(unsigned char*) (((char**) new_alloc)[4] + row * 0x14 + 0xc) =
				*(unsigned char*) (((char**) old_alloc)[4] + row * 0x14 + 0xc);
			row++;
			i--;
		}
	}
	((char*) new_alloc)[0x18] = ((char*) old_alloc)[0x18];
	((char*) new_alloc)[0x19] = ((char*) old_alloc)[0x19];
	((char*) new_alloc)[0x1a] = ((char*) old_alloc)[0x1a];
	((char*) new_alloc)[0x1b] = ((char*) old_alloc)[0x1b];
	gv_FreeFieldAllocs((int*) old_alloc);
	return *(int*) (field + 0x65);

fail:
	return 0;
}

/* Frees a field's worker table, its entry table, then the field itself. */
/* ADDRESS: GOLDTL 0x004f2290 */
/* ADDRESS: GOLD 0x004f0180 */
/* ADDRESS: GOLDDETL 0x004de350 */
/* ADDRESS: GOLDDE 0x004f0180 */
void gv_FreeFieldAllocs(int* slot)
{
	if (slot == 0) {
		return;
	}
	if (slot[7] != 0) {
		m_FreeTracked((void*) slot[7]);
		slot[7] = 0;
	}
	if (slot[8] != 0) {
		m_FreeTracked((void*) slot[8]);
		slot[8] = 0;
	}
	m_FreeTracked(slot);
}

/* ADDRESS: GOLDTL 0x004f22e0 */
/* ADDRESS: GOLD 0x004f01d0 */
/* ADDRESS: GOLDDETL 0x004de3a0 */
/* ADDRESS: GOLDDE 0x004f01d0 */
int gv_RequestAddCandidateToOfficePool(int candidate, BUILDING_RECORD* building, int slot_type, int slot_index)
{
	GV_SLOT_COMMAND_MSG msg;

	if (candidate == 0 || building == 0 || slot_index == -1) {
		return -1;
	}
	msg.command = 0;
	msg.entity_id = *(int*) ((char*) candidate + 4);
	msg.building_id = building->entity_id.s32;
	msg.slot_type = slot_type;
	msg.slot_index = slot_index;
	msg.duration = 0;
	msg.value = 0;
	return gv_EnqueueSlotCommand(&msg);
}

/* ADDRESS: GOLD 0x004f0240 */
/* ADDRESS: GOLDTL 0x004f2350 */
/* ADDRESS: GOLDDETL 0x004de410 */
/* ADDRESS: GOLDDE 0x004f0240 */
int gv_BuryInGrave(char* e)
{
	BUILDING_RECORD* p;
	ENTITY_SLOT* q;
	ENTITY_SLOT* r;
	char* ent;
	GV_SLOT_ENTRY* slot;
	int* base;
	int* best;
	int* cur;
	int i;
	int n;
	int kind;
	int slot_index;

	gm_ResolveEntityById((void**) &p, 0, 0, *(int*) (e + 8));
	if (p == 0 || p->slot_index.u16 == 0xffff ||
		((unsigned short*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[p->slot_index.u16]) == gm_CityEntity) {
		return -1;
	}
	kind = p->type.u8;
	if (((char) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[kind].category)) != 0x1d) {
		return -2;
	}
	ent = p->f_65.p;
	if (ent == 0) {
		return -3;
	}
	if (gv_CheckSlotActive(ent, *(int*) (e + 0xc)) == 0) {
		return -4;
	}
	gm_ResolveEntityById(0, 0, (void**) &q, *(int*) (e + 4));
	if (q == 0) {
		return -6;
	}
	r = q;
	slot = gv_GetSlotEntry(ent, slot_index = *(int*) (e + 0xc), e[0x10]);
	if (slot == 0 || slot->f_8.s16 != r->max_hp.s16) {
		return -7;
	}
	base = (int*) slot->f_10;
	n = gm_PowerOfTwoMasks[slot_index];
	best = base;
	i = 0;
	if (i < n) {
		cur = base;
		for (; i < n; i++, cur += 0x11) {
			if (*best == -1) {
				break;
			}
			if (*cur == -1) {
				best = base + i * 0x11;
				break;
			}
			if (best[0x10] > cur[0x10]) {
				best = cur;
			}
		}
	}
	*best = r->entity_id.s32;
	strcpy((char*) best + 4, ((char*) q) + 0x30);
	strcpy((char*) best + 0x14, ((char*) q) + 0x40);
	*(PoolEntry5*) ((char*) best + 0x24) = *(PoolEntry5*) (((char*) q) + 0x80);
	*(int*) ((char*) best + 0x2c) = q->f_167.u8;
	*(int*) ((char*) best + 0x30) = q->is_active.u8;
	*(int*) ((char*) best + 0x34) = q->occupation_code.u8;
	*(int*) ((char*) best + 0x38) = q->gender.u8;
	*(int*) ((char*) best + 0x40) = *(int*) &gm_GameTime;
	*(int*) ((char*) best + 0x3c) = q->target_id;
	return 0;
}

/* ADDRESS: GOLDTL 0x004f2540 */
/* ADDRESS: GOLD 0x004f0430 */
/* ADDRESS: GOLDDETL 0x004de600 */
/* ADDRESS: GOLDDE 0x004f0430 */
int gv_RequestRentGrave(int entity, BUILDING_RECORD* graveyard, int slotType, short duration, int price)
{
	GV_SLOT_COMMAND_MSG msg;

	if (entity == 0 || graveyard == 0) {
		return -1;
	}
	msg.command = 1;
	msg.entity_id = *(int*) ((char*) entity + 4);
	msg.building_id = graveyard->entity_id.s32;
	msg.slot_type = slotType;
	msg.slot_index = 0xff;
	msg.duration = duration;
	msg.value = price;
	return gv_EnqueueSlotCommand(&msg);
}

#if !defined(REBREW_SERVER)
#define gm_SubObjectNoKill ((int (*)(int, int, int)) gm_SubObjectNoKill)
#endif
#if !defined(REBREW_SERVER)
#define gm_AddObjekt ((int (*)(int, int, int)) gm_AddObjekt)
#endif
/* ADDRESS: GOLDTL 0x004f25a0 */
/* ADDRESS: GOLD 0x004f0490 */
/* ADDRESS: GOLDDETL 0x004de660 */
/* ADDRESS: GOLDDE 0x004f0490 */
int gv_RentGravePlot(char* req)
{
	BUILDING_RECORD* entity1;
	ENTITY_SLOT* entity2;
	void* workers;
	GV_SLOT_ENTRY* slot;
	char* player;
	int type;
	int j;
	int off;

	gm_ResolveEntityById((void**) (&entity1), 0, 0, *(int*) (req + 8));
	if (entity1 == 0 || entity1->slot_index.u16 == 0xffff ||
		(char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity1->slot_index.u16] == gm_CityEntity) {
		return -1;
	}
	type = entity1->type.u8;
	if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[type].category != 0x1d) {
		return -2;
	}
	workers = entity1->f_65.vp;
	if (workers == 0) {
		return -3;
	}
	if (!gv_CheckSlotActive(workers, *(int*) (req + 0xc))) {
		return -4;
	}
	gm_ResolveEntityById(0, 0, (void**) (&entity2), *(int*) (req + 4));
	if (entity2 == 0) {
		return -6;
	}
	if (*(int*) (req + 0xc) < 0 || *(int*) (req + 0xc) > 3) {
		return -5;
	}
	slot = gv_FindSlotEntryFiltered(entity2, entity1, 0, (void*) gv_eval_SlotFrei, *(int*) (req + 0xc));
	if (slot == 0) {
		return -7;
	}
	slot->f_4 = entity2->entity_id.s32;
	slot->f_8.u16 = entity2->max_hp.u16;
	slot->f_a.u16 = *(unsigned short*) (req + 0x11) + (unsigned short) gm_GameTime.a;
	slot->f_c = 0xff;
	for (j = 0; j < gm_PowerOfTwoMasks[*(int*) (req + 0xc)]; j++) {
		*(int*) (slot->f_10 + j * 0x44) = -1;
	}
	if (*(int*) (req + 0x13) > 0) {
		gm_SubObjectNoKill(
			entity2->entity_id.s32,
			(unsigned short) ((int*) gm_TownRegionTable)[gm_ActiveTownIndex * 189],
			*(int*) (req + 0x13)
		);
		gm_AddObjekt(
			*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity1->slot_index.u16] + 4),
			(unsigned short) ((int*) gm_TownRegionTable)[gm_ActiveTownIndex * 189],
			(int) (*(int*) (req + 0x13) * gv_GraveOwnerShare[*(int*) (req + 0xc)])
		);
		off = entity1->slot_index.u16 * (int) sizeof(ENTITY_RECORD);
		player = gm_EntitySlotTable + off;
		if ((char*) entity2 != player && gm_EntitySlotTable[off + 2] == 6) {
			he_NotifyFriedhofEvent08(
				player,
				entity2,
				entity1,
				*(int*) (req + 0xc),
				*(int*) (req + 0x13),
				(*(int*) (req + 0x13) * gv_GraveOwnerShare[*(int*) (req + 0xc)])
			);
		}
	}
	return 0;
}
#if !defined(REBREW_SERVER)
#undef gm_AddObjekt
#endif
#if !defined(REBREW_SERVER)
#undef gm_SubObjectNoKill
#endif

/* ADDRESS: GOLDTL 0x004f2810 */
/* ADDRESS: GOLD 0x004f0700 */
/* ADDRESS: GOLDDETL 0x004de8d0 */
/* ADDRESS: GOLDDE 0x004f0700 */
int gv_SendExtendProductionTime(ENTITY_SLOT* slot, int building, int worktype, int slotIndex, short duration, int cost)
{
	GV_SLOT_COMMAND_MSG msg;

	if (slot == 0 || building == 0 || slotIndex == -1) {
		return -1;
	}
	msg.command = 2;
	msg.entity_id = slot->entity_id.s32;
	msg.building_id = *(int*) ((char*) building + 1);
	msg.slot_type = worktype;
	msg.slot_index = slotIndex;
	msg.duration = duration;
	msg.value = cost;
	return gv_EnqueueSlotCommand(&msg);
}

#endif

#if defined(REBREW_SERVER)
/* Frees a 3-field slot: releases the two tracked pointers at
 * +0x1c and +0x20 (if set), then the slot itself. */
/* ADDRESS: SERVERDE 0x1000fd50 */
void d3sm_Destroy(int* slot)
{
	if (slot == 0) {
		return;
	}
	if (slot[7] != 0) {
		m_FreeTracked((void*) slot[7]);
		slot[7] = 0;
	}
	if (slot[8] != 0) {
		m_FreeTracked((void*) slot[8]);
		slot[8] = 0;
	}
	m_FreeTracked((void*) slot);
}

#endif
/* ADDRESS: SERVERDE 0x1000fda0 */
int AssignProductionSlot(void* req)
{
	void* building;
	void* owner;
	void* workers;
	void* slot;
	int* entries;
	int* selected;
	int* walk;
	int count;
	int i;

	gm_ResolveEntityById(&building, 0, 0, *(int*) ((char*) req + 8));
	if (!building || *(unsigned short*) ((char*) building + 0x27) == 0xffff ||
		(char*) &g_slot_table + *(unsigned short*) ((char*) building + 0x27) * 0x21c == (char*) gm_CityEntity) {
		return -1;
	}
	if (g_entity_type_table[*(unsigned char*) building + *(unsigned char*) building * 588] != 0x1d) {
		return -2;
	}
	workers = *(void**) ((char*) building + 0x65);
	if (!workers) {
		return -3;
	}
	if (!gv_CheckSlotActive(workers, *(int*) ((char*) req + 0xc))) {
		return -4;
	}
	gm_ResolveEntityById(0, 0, &owner, *(int*) ((char*) req + 4));
	if (!owner) {
		return -6;
	}
	slot = gv_GetSlotEntry(workers, *(int*) ((char*) req + 0xc), *(unsigned char*) ((char*) req + 0x10));
	if (!slot || *(unsigned short*) ((char*) slot + 8) != *(unsigned short*) ((char*) owner + 0x50)) {
		return -7;
	}

	i = 0;
	entries = *(int**) ((char*) slot + 0x10);
	selected = entries;
	count = gm_PowerOfTwoMasks[*(int*) ((char*) req + 0xc)];
	for (; i < count; i++) {
		walk = (int*) ((char*) entries + i * 0x44);
		if (*selected == -1) {
			break;
		}
		if (*walk == -1) {
			selected = &entries[i * 17];
			break;
		}
		if (*(int*) ((char*) selected + 0x40) > *(int*) ((char*) walk + 0x40)) {
			selected = walk;
		}
	}

	*selected = *(int*) ((char*) owner + 4);
	strcpy((char*) selected + 4, (char*) owner + 0x30);
	strcpy((char*) selected + 0x14, (char*) owner + 0x40);
	*(struct slot_tail*) ((char*) selected + 0x24) = *(struct slot_tail*) ((char*) owner + 0x80);
	*(int*) ((char*) selected + 0x2c) = (unsigned char) *((char*) owner + 0x167);
	*(int*) ((char*) selected + 0x30) = (unsigned char) *((char*) owner + 0xd);
	*(int*) ((char*) selected + 0x34) = (unsigned char) *((char*) owner + 0x164);
	*(int*) ((char*) selected + 0x38) = (unsigned char) *((char*) owner + 9);
	*(int*) ((char*) selected + 0x40) = gm_CurrentYear;
	*(int*) ((char*) selected + 0x3c) = *(int*) ((char*) owner + 0x18c);
	return 0;
}

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
#define g_entity_slot_table ((unsigned int*) (gm_TownTable + 0x54))
#endif
#if !defined(REBREW_SERVER)
#define gm_SubObjectNoKill ((int (*)(int, int, int)) gm_SubObjectNoKill)
#endif
#if !defined(REBREW_SERVER)
#define gm_AddObjekt ((int (*)(int, int, int)) gm_AddObjekt)
#endif
#if defined(REBREW_SERVER)
#define gm_SubObjectNoKill ((int (*)(int, int, int)) gm_SubObjectNoKill)
#endif
#if defined(REBREW_SERVER)
#define gm_AddObjekt ((int (*)(int, int, int)) gm_AddObjekt)
#endif
/* ADDRESS: SERVERDE 0x1000ff90 */
int gv_HireProductionWorker(void* req)
{
	void* entity1;
	void* entity2;
	void* workers;
	void* slot;
	unsigned char field_id;
	unsigned short word1;
	unsigned short word2;
	int ftol_val;
	int j;

	gm_ResolveEntityById(&entity1, 0, 0, *(int*) ((char*) req + 8));
	if (!entity1 || *(unsigned short*) ((char*) entity1 + 0x27) == 0xffff ||
		(char*) &g_slot_table + *(unsigned short*) ((char*) entity1 + 0x27) * 0x21c == (char*) gm_CityEntity) {
		return -1;
	}
	field_id = *(unsigned char*) entity1;
	if (g_entity_type_table[field_id + field_id * 588] != 0x1d) {
		return -2;
	}
	workers = *(void**) ((char*) entity1 + 0x65);
	if (!workers) {
		return -3;
	}
	if (!gv_CheckSlotActive(workers, *(int*) ((char*) req + 0xc))) {
		return -4;
	}
	gm_ResolveEntityById(0, 0, &entity2, *(int*) ((char*) req + 4));
	if (!entity2) {
		return -6;
	}
	if (*(int*) ((char*) req + 0xc) < 0 || *(int*) ((char*) req + 0xc) > 3) {
		return -5;
	}
	slot = gv_FindSlotEntryFiltered(entity2, entity1, 0, (void*) gv_eval_SlotFrei, *(int*) ((char*) req + 0xc));
	if (!slot) {
		return -7;
	}
	*(int*) ((char*) slot + 4) = *(int*) ((char*) entity2 + 4);
	*(unsigned short*) ((char*) slot + 8) = *(unsigned short*) ((char*) entity2 + 0x50);
	*(unsigned short*) ((char*) slot + 0xa) =
		*(unsigned short*) ((char*) req + 0x11) + *(unsigned short*) ((char*) &gm_CurrentYear);
	*(unsigned char*) ((char*) slot + 0xc) = 0xff;
	for (j = 0; j < gm_PowerOfTwoMasks[*(int*) ((char*) req + 0xc)]; j++) {
		*(int*) ((char*) *(void**) ((char*) slot + 0x10) + j * 0x44) = -1;
	}
	if (*(int*) ((char*) req + 0x13) > 0) {
		word1 = (unsigned short) g_entity_slot_table[(unsigned int) *(unsigned char*) &gm_ActiveTownIndex * 189];
		gm_SubObjectNoKill(*(int*) ((char*) entity2 + 4), word1, *(int*) ((char*) req + 0x13));
		word2 = (unsigned short) g_entity_slot_table[(unsigned int) *(unsigned char*) &gm_ActiveTownIndex * 189];
		ftol_val = (int) (*(int*) ((char*) req + 0x13) * gv_GraveOwnerShare[*(int*) ((char*) req + 0xc)]);
		gm_AddObjekt(
			*(int*) ((char*) &g_entity_id_field + *(unsigned short*) ((char*) entity1 + 0x27) * 0x21c),
			word2,
			ftol_val
		);
	}
	return 0;
}
#if defined(REBREW_SERVER)
#undef gm_AddObjekt
#endif
#if defined(REBREW_SERVER)
#undef gm_SubObjectNoKill
#endif
#if !defined(REBREW_SERVER)
#undef gm_AddObjekt
#endif
#if !defined(REBREW_SERVER)
#undef gm_SubObjectNoKill
#endif
#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
#undef g_entity_slot_table
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
#define g_entity_slot_table ((unsigned int*) (gm_TownTable + 0x54))
#endif
#if !defined(REBREW_SERVER)
#define gm_SubObjectNoKill ((int (*)(int, int, int)) gm_SubObjectNoKill)
#endif
#if !defined(REBREW_SERVER)
#define gm_AddObjekt ((int (*)(int, int, int)) gm_AddObjekt)
#endif
#if defined(REBREW_SERVER)
#define gm_SubObjectNoKill ((int (*)(int, int, int)) gm_SubObjectNoKill)
#endif
#if defined(REBREW_SERVER)
#define gm_AddObjekt ((int (*)(int, int, int)) gm_AddObjekt)
#endif
/* ADDRESS: SERVERDE 0x10010190 */
/* ADDRESS: GOLDTL 0x004f2880 */
/* ADDRESS: GOLDDETL 0x004de940 */
/* ADDRESS: GOLDDE 0x004f0770 */
unsigned int gv_ExtendProductionTime(uint32_t* building)
{
	void* entity;
	void* workers;
	void* object;
	void* slot;
	unsigned short grave_id;
	unsigned char field_id;
	unsigned short word1;
	unsigned short word2;
	int obj4;
	int ftol_val;

	gm_ResolveEntityById(&entity, 0, 0, *(int*) ((char*) building + 8));
	if (entity) {
		grave_id = *(unsigned short*) ((char*) entity + 0x27);
		if (grave_id != 0xffff) {
			if (gv_ExtendValidGrave(grave_id)) {
				field_id = *(unsigned char*) entity;
				if (gv_ExtendType(field_id) != 0x1d) {
					return -2;
				}
				workers = *(void**) ((char*) entity + 0x65);
				if (!workers) {
					return -3;
				}
				if (!gv_CheckSlotActive(workers, *(int*) ((char*) building + 0xc))) {
					return -4;
				}
				gm_ResolveEntityById(0, 0, &object, *(int*) ((char*) building + 4));
				if (!object) {
					return -6;
				}
				slot = gv_GetSlotEntry(
					workers,
					*(int*) ((char*) building + 0xc),
					*(unsigned char*) ((char*) building + 0x10)
				);
				if (!slot) {
					return -7;
				}
				*(short*) ((char*) slot + 0xa) += *(short*) ((char*) building + 0x11);
				if (*(int*) ((char*) building + 0x13) > 0) {
					obj4 = *(int*) ((char*) object + 4);
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
					word1 = (unsigned short)
						g_entity_slot_table[(unsigned int) *(unsigned char*) &gm_ActiveTownIndex * 189];
					gm_SubObjectNoKill(obj4, word1, *(int*) ((char*) building + 0x13));
					word2 = (unsigned short)
						g_entity_slot_table[(unsigned int) *(unsigned char*) &gm_ActiveTownIndex * 189];
					ftol_val = (int) (*(int*) ((char*) building + 0x13) *
									  gv_GraveOwnerShare[*(int*) ((char*) building + 0xc)]);
					gm_AddObjekt(
						*(int*) ((char*) &g_entity_id_field + *(unsigned short*) ((char*) entity + 0x27) * 0x21c),
						word2,
						ftol_val
					);
#else
					word1 = (unsigned short) g_entity_slot_table[(unsigned int) gm_ActiveTownIndex * 189];
					gm_SubObjectNoKill(obj4, word1, *(int*) ((char*) building + 0x13));
					word2 = (unsigned short) g_entity_slot_table[(unsigned int) gm_ActiveTownIndex * 189];
					ftol_val = (int) (*(int*) ((char*) building + 0x13) *
									  gv_GraveOwnerShare[*(int*) ((char*) building + 0xc)]);
					gm_AddObjekt(
						*(int*) (gm_EntitySlotTable + 4 + *(unsigned short*) ((char*) entity + 0x27) * 0x21c),
						word2,
						ftol_val
					);
#endif
				}
				return 0;
			}
		}
	}
	return -1;
}
#if defined(REBREW_SERVER)
#undef gm_AddObjekt
#endif
#if defined(REBREW_SERVER)
#undef gm_SubObjectNoKill
#endif
#if !defined(REBREW_SERVER)
#undef gm_AddObjekt
#endif
#if !defined(REBREW_SERVER)
#undef gm_SubObjectNoKill
#endif
#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
#undef g_entity_slot_table
#endif

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x10010320 */
int gv_SetGraveHolder(void* a)
{
	void* rec;
	void* rec2;
	void* slot;
	unsigned short slot_off;
	unsigned short limit;
	int owner_id;
	int worker;
	int type;

	owner_id = -1;
	limit = 0xffff;
	slot_off = limit;
	gm_ResolveEntityById(&rec, 0, 0, *(int*) ((char*) a + 8));
	if (rec == 0 || *(unsigned short*) ((char*) rec + 0x27) == limit ||
		(unsigned int) g_slot_table + (unsigned int) (*(unsigned short*) ((char*) rec + 0x27) & limit) * 540 ==
			gm_CityEntity) {
		return -1;
	}
	type = *(unsigned char*) rec;
	if (*(unsigned char*) (g_entity_type_table + type + type * 0x24c) != 0x1d) {
		return -2;
	}
	worker = *(int*) ((char*) rec + 0x65);
	if (worker == 0) {
		return -3;
	}
	if (!gv_CheckSlotActive((void*) worker, *(int*) ((char*) a + 0xc))) {
		return -4;
	}
	if (*(int*) ((char*) a + 4) != -1) {
		gm_ResolveEntityById(0, 0, &rec2, *(int*) ((char*) a + 4));
		if (rec2 == 0) {
			return -6;
		}
		owner_id = *(int*) ((char*) a + 4);
		slot_off = *(unsigned short*) ((char*) rec2 + 0x50);
	}
	slot = gv_GetSlotEntry((void*) worker, *(int*) ((char*) a + 0xc), *(unsigned char*) ((char*) a + 0x10));
	if (slot == 0) {
		return -7;
	}
	*(unsigned short*) ((char*) slot + 8) = slot_off;
	*(int*) ((char*) slot + 4) = owner_id;
	return 0;
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004f2a10 */
/* ADDRESS: GOLD 0x004f0900 */
/* ADDRESS: GOLDDETL 0x004dead0 */
/* ADDRESS: GOLDDE 0x004f0900 */
int gv_SendSetGraveOwner(int* a, char* b, int c, int d)
{
	GV_SLOT_COMMAND_MSG msg;
	int t;

	if (b == 0 || d == -1) {
		return -1;
	}
	if (a == 0) {
		t = -1;
	}
	else {
		t = a[1];
	}
	msg.entity_id = t;
	msg.building_id = *(int*) (b + 1);
	msg.command = 3;
	msg.slot_type = c;
	msg.slot_index = d;
	msg.duration = 0;
	msg.value = 0;
	return gv_EnqueueSlotCommand(&msg);
}

/* ADDRESS: GOLDTL 0x004f2a80 */
/* ADDRESS: GOLD 0x004f0970 */
/* ADDRESS: GOLDDETL 0x004deb40 */
/* ADDRESS: GOLDDE 0x004f0970 */
int gv_SetGraveHolder(void* a)
{
	void* rec;
	void* rec2;
	void* slot;
	unsigned short slot_off;
	unsigned short limit;
	int owner_id;
	int worker;
	int type;

	owner_id = -1;
	limit = 0xffff;
	slot_off = limit;
	gm_ResolveEntityById(&rec, 0, 0, *(int*) ((char*) a + 8));
	if (rec == 0 || *(unsigned short*) ((char*) rec + 0x27) == limit ||
		gm_EntitySlotTable + (unsigned int) (*(unsigned short*) ((char*) rec + 0x27) & limit) * 540 == gm_CityEntity) {
		return -1;
	}
	type = *(unsigned char*) rec;
	if (*(unsigned char*) (((unsigned char*) g_entity_type_table) + type + type * 0x24c) != 0x1d) {
		return -2;
	}
	worker = *(int*) ((char*) rec + 0x65);
	if (worker == 0) {
		return -3;
	}
	if (!gv_CheckSlotActive((void*) worker, *(int*) ((char*) a + 0xc))) {
		return -4;
	}
	if (*(int*) ((char*) a + 4) != -1) {
		gm_ResolveEntityById(0, 0, &rec2, *(int*) ((char*) a + 4));
		if (rec2 == 0) {
			return -6;
		}
		owner_id = *(int*) ((char*) a + 4);
		slot_off = *(unsigned short*) ((char*) rec2 + 0x50);
	}
	slot = gv_GetSlotEntry((void*) worker, *(int*) ((char*) a + 0xc), *(unsigned char*) ((char*) a + 0x10));
	if (slot == 0) {
		return -7;
	}
	*(unsigned short*) ((char*) slot + 8) = slot_off;
	*(int*) ((char*) slot + 4) = owner_id;
	return 0;
}

#endif

#if defined(REBREW_SERVER)
/* Validates and activates a graveyard section: resolves the section's
 * entity, checks the grave slot is a free graveyard field, then enables
 * the production slots of the worker array for the section's field type. */
/* ADDRESS: SERVERDE 0x10010440 */
int gv_ActivateSection(void* cmd)
{
	void* entity;
	void* workers;
	void* resolved;
	unsigned short grave_id;
	unsigned char field_id;
	int field_type;

	gm_ResolveEntityById(&entity, 0, 0, *(int*) ((char*) cmd + 8));
	if (entity) {
		grave_id = *(unsigned short*) ((char*) entity + 0x27);
		if (grave_id != 0xffff) {
			if ((char*) &g_slot_table + grave_id * 0x21c != (char*) gm_CityEntity) {
				field_id = *(unsigned char*) entity;
				if (g_entity_type_table[field_id + field_id * 588] != 0x1d) {
					return -2;
				}
				workers = *(void**) ((char*) entity + 0x65);
				if (!workers) {
					return -3;
				}
				gm_ResolveEntityById(0, 0, &resolved, *(int*) ((char*) cmd + 4));
				if (!resolved) {
					return -6;
				}
				field_type = *(int*) ((char*) cmd + 0xc);
				if (field_type == 3) {
					if (*(int*) ((char*) workers + 0x14) && *(int*) ((char*) workers + 4) >= 3) {
						*(char*) ((char*) workers + 0x1b) = 1;
						*(char*) ((char*) workers + 0x1a) = 1;
						*(char*) ((char*) workers + 0x19) = 1;
						return 0;
					}
					return -7;
				}
				if (field_type == 2) {
					if (*(int*) ((char*) workers + 0x10) != 0) {
						if (*(int*) ((char*) workers + 4) >= 2) {
							*(char*) ((char*) workers + 0x1a) = 1;
							*(char*) ((char*) workers + 0x19) = 1;
							return 0;
						}
					}
					return -7;
				}
				if (field_type == 1) {
					if (*(int*) ((char*) workers + 0xc) == 0) {
						return -7;
					}
					*(char*) ((char*) workers + 0x19) = 1;
					return 0;
				}
				return -8;
			}
		}
	}
	return -1;
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004f2ba0 */
/* ADDRESS: GOLD 0x004f0a90 */
/* ADDRESS: GOLDDETL 0x004dec60 */
/* ADDRESS: GOLDDE 0x004f0a90 */
int gv_RequestActivateSection(char* owner, char* entity, int fieldType)
{
	GV_SLOT_COMMAND_MSG msg;
	int value;

	if (entity == 0) {
		return -1;
	}
	if (owner == 0) {
		value = -1;
	}
	else {
		value = ((ENTITY_SLOT*) owner)->entity_id.s32;
	}
	msg.entity_id = value;
	msg.building_id = ((BUILDING_RECORD*) entity)->entity_id.s32;
	msg.command = 4;
	msg.slot_type = fieldType;
	msg.slot_index = 0;
	msg.duration = 0;
	msg.value = 0;
	return gv_EnqueueSlotCommand(&msg);
}

/* ADDRESS: GOLDTL 0x004f2c00 */
/* ADDRESS: GOLD 0x004f0af0 */
/* ADDRESS: GOLDDETL 0x004decc0 */
/* ADDRESS: GOLDDE 0x004f0af0 */
int gv_ActivateSection(void* cmd)
{
	void* entity;
	void* workers;
	void* resolved;
	unsigned short grave_id;
	unsigned char field_id;
	int field_type;

	gm_ResolveEntityById(&entity, 0, 0, *(int*) ((char*) cmd + 8));
	if (entity) {
		grave_id = *(unsigned short*) ((char*) entity + 0x27);
		if (grave_id != 0xffff) {
			if (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[grave_id]) != (char*) gm_CityEntity) {
				field_id = *(unsigned char*) entity;
				if (((unsigned char*) g_entity_type_table)[field_id + field_id * 588] != 0x1d) {
					return -2;
				}
				workers = *(void**) ((char*) entity + 0x65);
				if (!workers) {
					return -3;
				}
				gm_ResolveEntityById(0, 0, &resolved, *(int*) ((char*) cmd + 4));
				if (!resolved) {
					return -6;
				}
				field_type = *(int*) ((char*) cmd + 0xc);
				if (field_type == 3) {
					if (*(int*) ((char*) workers + 0x14) && *(int*) ((char*) workers + 4) >= 3) {
						*(char*) ((char*) workers + 0x1b) = 1;
						*(char*) ((char*) workers + 0x1a) = 1;
						*(char*) ((char*) workers + 0x19) = 1;
						return 0;
					}
					return -7;
				}
				if (field_type == 2) {
					if (*(int*) ((char*) workers + 0x10) != 0) {
						if (*(int*) ((char*) workers + 4) >= 2) {
							*(char*) ((char*) workers + 0x1a) = 1;
							*(char*) ((char*) workers + 0x19) = 1;
							return 0;
						}
					}
					return -7;
				}
				if (field_type == 1) {
					if (*(int*) ((char*) workers + 0xc) == 0) {
						return -7;
					}
					*(char*) ((char*) workers + 0x19) = 1;
					return 0;
				}
				return -8;
			}
		}
	}
	return -1;
}

/* ADDRESS: GOLDTL 0x004f2d30 */
/* ADDRESS: GOLD 0x004f0c20 */
/* ADDRESS: GOLDDETL 0x004dedf0 */
/* ADDRESS: GOLDDE 0x004f0c20 */
int gv_RequestUpdateProductionProgress(int building, int slot_type, int slot_index, int delta)
{
	GV_SLOT_COMMAND_MSG msg;

	if (building == 0 || slot_index == -1) {
		return -1;
	}
	msg.command = 5;
	msg.entity_id = -1;
	msg.building_id = *(int*) ((char*) building + 1);
	msg.slot_type = slot_type;
	msg.slot_index = slot_index;
	msg.duration = 0;
	msg.value = delta;
	return gv_EnqueueSlotCommand(&msg);
}

#endif
/* ADDRESS: GOLDDETL 0x004dee50 */
/* ADDRESS: GOLDDE 0x004f0c80 */
int gv_UpdateGraveCondition(void* building)
{
	void* entity;
	unsigned short grave_id;
	unsigned char field_id;
	void* workers;
	void* slot;
	int sum;
	int neg;

	gm_ResolveEntityById(&entity, 0, 0, *(int*) ((char*) building + 8));
	if (entity) {
		grave_id = *(unsigned short*) ((char*) entity + 0x27);
		if (grave_id != 0xffff) {
			if (gv_SlotTable + grave_id * 0x21c != gv_SlotTableEnd) {
				field_id = *(unsigned char*) entity;
				if (g_entity_type_table[field_id + field_id * 588] != 0x1d) {
					return -2;
				}
				workers = *(void**) ((char*) entity + 0x65);
				if (!workers) {
					return -3;
				}
				if (!gv_CheckSlotActive(workers, *(int*) ((char*) building + 0xc))) {
					return -4;
				}
				slot = gv_GetSlotEntry(
					workers,
					*(int*) ((char*) building + 0xc),
					*(unsigned char*) ((char*) building + 0x10)
				);
				if (!slot) {
					return -7;
				}
				sum = *(unsigned char*) ((char*) slot + 0xc);
				sum = *(int*) ((char*) building + 0x13) + sum;
				/* Spelling the negative clamp as an explicit setle/dec/and mask, not a ternary,
				 * emits the target's byte-load-then-copy pair ahead of the add. */
				neg = (sum <= 0) ? 1 : 0;
				sum &= neg - 1;
				if (sum >= 0xff) {
					sum = 0xff;
				}
				*(unsigned char*) ((char*) slot + 0xc) = (unsigned char) sum;
				return 0;
			}
		}
	}
	return -1;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004f2e80 */
/* ADDRESS: GOLD 0x004f0d70 */
/* ADDRESS: GOLDDETL 0x004def40 */
/* ADDRESS: GOLDDE 0x004f0d70 */
int gv_SendSpawnEntities(int building, int count)
{
	GV_SLOT_COMMAND_MSG msg;

	if (building == 0) {
		return -1;
	}
	msg.command = 6;
	msg.entity_id = -1;
	msg.building_id = *(int*) ((char*) building + 1);
	msg.slot_type = 0;
	msg.slot_index = 0;
	msg.duration = 0;
	msg.value = count;
	return gv_EnqueueSlotCommand(&msg);
}

#endif
/* ADDRESS: GOLDTL 0x004f2ee0 */
/* ADDRESS: GOLDDETL 0x004defa0 */
/* ADDRESS: GOLDDE 0x004f0dd0 */
int gv_ValidateEntityAction(void* cmd)
{
	void* entity;
	unsigned short grave_id;
	unsigned char field_id;
#if !defined(REBREW_SERVER)
	int v;
#endif

	gm_ResolveEntityById(&entity, 0, 0, *(int*) ((char*) cmd + 8));
	if (entity) {
		grave_id = *(unsigned short*) ((char*) entity + 0x27);
		if (grave_id != 0xffff) {
			if (gv_ValidateValidGrave(grave_id)) {
				field_id = *(unsigned char*) entity;
				if (gv_ValidateType(field_id) != 0x1d) {
					return -2;
				}
				if (*(void**) ((char*) entity + 0x65) == 0) {
					return -3;
				}
#if defined(REBREW_SERVER)
				return gv_SpawnEntities(entity, *(int*) ((char*) cmd + 0x13)) > 0 ? 0 : -4;
#else
				v = gv_ValidateDispatch(entity, cmd);
				return v <= 0 ? -4 : 0;
#endif
			}
		}
	}
	return -1;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004f2f90 */
/* ADDRESS: GOLD 0x004f0e80 */
/* ADDRESS: GOLDDETL 0x004df050 */
/* ADDRESS: GOLDDE 0x004f0e80 */
void gv_SendMoveSlotEntry(
	int payer,
	int dstWorktype,
	BUILDING_RECORD* building,
	int srcWorktype,
	char srcSlotIndex,
	int cost
)
{
	GV_MOVE_SLOT_MSG message;

	message.payer_id = *(int*) ((char*) payer + 4);
	message.building_id = building->entity_id.s32;
	message.source_type = srcWorktype;
	message.source_index = srcSlotIndex;
	message.destination_type = dstWorktype;
	message.cost = cost;
	cm_RequestMoveSlot(&message);
}

#endif
#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
#define g_entity_slot_table ((unsigned int*) (gm_TownTable + 0x54))
#endif
#if !defined(REBREW_SERVER)
#define gm_SubObjectNoKill ((int (*)(int, int, int)) gm_SubObjectNoKill)
#endif
#if !defined(REBREW_SERVER)
#define gm_AddObjekt ((int (*)(int, int, int)) gm_AddObjekt)
#endif
#if defined(REBREW_SERVER)
#define gm_SubObjectNoKill ((int (*)(int, int, int)) gm_SubObjectNoKill)
#endif
#if defined(REBREW_SERVER)
#define gm_AddObjekt ((int (*)(int, int, int)) gm_AddObjekt)
#endif
/* Moves a graveyard worker's slot entry into the field it currently works in:
 * resolve the command's entity and the worker entity, reject the empty or
 * inactive slot, find the free destination entry, migrate the source entry
 * (0x44 bytes, 17 dwords), clear the source, then account the produced goods
 * for the current season. */
/* ADDRESS: SERVER 0x10011940 */
/* ADDRESS: SERVERDE 0x10010710 */
/* ADDRESS: GOLDDETL 0x004df0a0 */
/* ADDRESS: GOLDDE 0x004f0ed0 */
int gv_MoveSlotEntry(void* a)
{
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
	void* cmd;
	void* rec2;
	void* slot;
	void* found2;
	void* found;
	int* src_entry;
	int* dst_entry;
	int* dst_end;
	int* src_end;
	int src_count;
	int clear;
	int count;
	int i;

	cmd = a;
	gm_ResolveEntityById(0, 0, &a, *(int*) a);
	if (a == 0) {
		return -6;
	}
	gm_ResolveEntityById(&rec2, 0, 0, *(int*) ((char*) cmd + 4));
	/* The three -1 exits share one epilogue in the target (0x10011bd8),
	 * reached by a far jump from each guard. */
	if (rec2 == 0 || *(unsigned short*) ((char*) rec2 + 0x27) == 0xffff ||
		(unsigned int) g_slot_table + (*(unsigned short*) ((char*) rec2 + 0x27) & 0xffff) * 540 ==
			(char*) gm_CityEntity) {
		return -1;
	}
	if (*(unsigned char*) (g_entity_type_table + *(unsigned char*) rec2 + *(unsigned char*) rec2 * 588) != 0x1d) {
		return -2;
	}
	slot = *(void**) ((char*) rec2 + 0x65);
	if (slot == 0) {
		return -3;
	}
	if (!gv_CheckSlotActive(slot, *(int*) ((char*) cmd + 8))) {
		return -4;
	}
	found = gv_GetSlotEntry(slot, *(int*) ((char*) cmd + 8), *(unsigned char*) ((char*) cmd + 0xc));
	/* One -7 epilogue in the target at 0x10011a7b, shared by all three
	 * guards. */
	if (found == 0) {
		goto fail7;
	}
	if (*(unsigned short*) ((char*) found + 8) != *(unsigned short*) ((char*) a + 0x50)) {
		goto fail7;
	}

	src_entry = *(int**) ((char*) found + 0x10);
	/* The source bound is computed before the call (0x10011a4d) and spilled
	 * to [esp+0x10]. */
	src_count = gm_PowerOfTwoMasks[*(int*) ((char*) cmd + 8)];
	found2 = gv_FindSlotEntryFiltered(a, rec2, 0, (void*) gv_eval_SlotFrei, *(int*) ((char*) cmd + 0xd));
	if (found2 == 0) {
		goto fail7;
	}
	dst_entry = *(int**) ((char*) found2 + 0x10);
	dst_end = dst_entry + gm_PowerOfTwoMasks[*(int*) ((char*) cmd + 0xd)] * 17;
	src_end = src_entry + src_count * 17;

	if (dst_entry < dst_end) {
		for (;;) {
			if (*dst_entry == -1) {
				/* Skip occupied source entries by walking src, not dst;
				 * both bounds are the ends, not each other (0x10011ac0).
				 * The copy lives INSIDE the skip loop, exited by `break`:
				 * that is what emits the target's bare `jmp 0x10011ac4`
				 * back edge instead of a duplicated `cmp [ebx],-1`/`je`. */
				while (src_entry < src_end) {
					if (*src_entry != -1) {
						memcpy(dst_entry, src_entry, 0x44);
						memset(src_entry, 0, 0x44);
						*src_entry = -1;
						break;
					}
					src_entry += 0x11;
				}
				if (src_entry >= src_end) {
					goto done;
				}
			}
			dst_entry += 0x11;
			if (dst_entry < dst_end) {
				continue;
			}
			break;
		}
	}
done:

	/* The move clears the source entry (found) and fills the destination
	 * (found2): 0x10011b0d-0x10011b3e. */
	*(int*) ((char*) found2 + 4) = *(int*) ((char*) found + 4);
	*(int*) ((char*) found + 4) = -1;
	*(unsigned short*) ((char*) found2 + 8) = *(unsigned short*) ((char*) found + 8);
	*(unsigned short*) ((char*) found + 8) = 0xffff;
	/* 0xff is materialized once in a 32-bit register (0x10011b32) and reused
	 * by both the byte and the word store. */
	clear = 0xff;
	*(unsigned short*) ((char*) found2 + 0xa) = (unsigned short) (gm_CurrentYear + 0xa);
	*(unsigned char*) ((char*) found2 + 0xc) = (unsigned char) clear;
	*(unsigned short*) ((char*) found + 0xa) = (unsigned short) clear;
	*(int*) ((char*) cmd + 0x15) = gm_NextEntityId;

	count = *(int*) ((char*) cmd + 0x11);
	if (count > 0) {
		gm_SubObjectNoKill(
			*(int*) ((char*) a + 4),
			(unsigned int) *(unsigned short*) ((char*) g_entity_slot_table + gm_ActiveTownIndex * 756),
			count
		);
		/* fild re-reads the field (0x10011b7c) instead of the register, and
		 * the conversion is an implicit cast, not a pushed double. */
		i = (int) ((float) *(int*) ((char*) cmd + 0x11) * gv_GraveOwnerShare[*(int*) ((char*) cmd + 0xd)]);
		gm_AddObjekt(
			*(int*) ((int) g_slot_table + 4 + (unsigned short) *(unsigned short*) ((char*) rec2 + 0x27) * 540),
			(unsigned int) *(unsigned short*) ((char*) g_entity_slot_table + gm_ActiveTownIndex * 756),
			i
		);
	}
	return 0;

fail7:
	return -7;

fail1:
	return -1;
#elif defined(REBREW_SERVERDE)
	void* entity;
	void* rec2;
	void* slot;
	void* found2;
	void* found;
	int* src_entry;
	int* dst_entry;
	int* dst_end;
	int* src_end;
	int src_count;
	int clear;
	int count;
	int i;

	gm_ResolveEntityById(0, 0, &entity, *(int*) a);
	if (entity == 0) {
		return -6;
	}
	gm_ResolveEntityById(&rec2, 0, 0, *(int*) ((char*) a + 4));
	if (rec2 == 0 || *(unsigned short*) ((char*) rec2 + 0x27) == 0xffff ||
		(unsigned int) g_slot_table + (*(unsigned short*) ((char*) rec2 + 0x27) & 0xffff) * 540 ==
			(char*) gm_CityEntity) {
		goto fail1;
	}
	if (*(unsigned char*) (g_entity_type_table + *(unsigned char*) rec2 + *(unsigned char*) rec2 * 588) != 0x1d) {
		return -2;
	}
	slot = *(void**) ((char*) rec2 + 0x65);
	if (slot == 0) {
		return -3;
	}
	if (!gv_CheckSlotActive(slot, *(int*) ((char*) a + 8))) {
		return -4;
	}
	found = gv_GetSlotEntry(slot, *(int*) ((char*) a + 8), *(unsigned char*) ((char*) a + 0xc));
	if (found == 0) {
		goto fail7;
	}
	if (*(unsigned short*) ((char*) found + 8) != *(unsigned short*) ((char*) entity + 0x50)) {
		goto fail7;
	}

	src_entry = *(int**) ((char*) found + 0x10);
	src_count = gm_PowerOfTwoMasks[*(int*) ((char*) a + 8)];
	found2 = gv_FindSlotEntryFiltered(entity, rec2, 0, (void*) gv_eval_SlotFrei, *(int*) ((char*) a + 0xd));
	if (found2 == 0) {
		goto fail7;
	}
	dst_entry = *(int**) ((char*) found2 + 0x10);
	dst_end = dst_entry + gm_PowerOfTwoMasks[*(int*) ((char*) a + 0xd)] * 17;
	src_end = src_entry + src_count * 17;

	if (dst_entry < dst_end) {
		for (;;) {
			if (*dst_entry == -1) {
				while (src_entry < src_end) {
					if (*src_entry != -1) {
						memcpy(dst_entry, src_entry, 0x44);
						memset(src_entry, 0, 0x44);
						*src_entry = -1;
						break;
					}
					src_entry += 0x11;
				}
				if (src_entry >= src_end) {
					goto done;
				}
			}
			dst_entry += 0x11;
			if (dst_entry < dst_end) {
				continue;
			}
			break;
		}
	}
done:

	*(int*) ((char*) found2 + 4) = *(int*) ((char*) found + 4);
	*(int*) ((char*) found + 4) = -1;
	*(unsigned short*) ((char*) found2 + 8) = *(unsigned short*) ((char*) found + 8);
	*(unsigned short*) ((char*) found + 8) = 0xffff;
	clear = 0xff;
	*(unsigned short*) ((char*) found2 + 0xa) = (unsigned short) (gm_CurrentYear + 0xa);
	*(unsigned char*) ((char*) found2 + 0xc) = (unsigned char) clear;
	*(unsigned short*) ((char*) found + 0xa) = (unsigned short) clear;
	*(int*) ((char*) a + 0x15) = gm_NextEntityId;

	count = *(int*) ((char*) a + 0x11);
	if (count > 0) {
		gm_SubObjectNoKill(
			*(int*) ((char*) entity + 4),
			(unsigned int) *(unsigned short*) ((char*) g_entity_slot_table + gm_ActiveTownIndex * 756),
			count
		);
		i = (int) ((float) *(int*) ((char*) a + 0x11) * gv_GraveOwnerShare[*(int*) ((char*) a + 0xd)]);
		gm_AddObjekt(
			*(int*) ((int) g_slot_table + 4 + (unsigned short) *(unsigned short*) ((char*) rec2 + 0x27) * 540),
			(unsigned int) *(unsigned short*) ((char*) g_entity_slot_table + gm_ActiveTownIndex * 756),
			i
		);
	}
	return 0;

fail7:
	return -7;

fail1:
	return -1;
#else
	void* cmd;
	void* entity;
	void* rec2;
	void* slot;
	void* found2;
	void* found;
	int* src_entry;
	int* dst_entry;
	int* dst_end;
	int* src_end;
	int src_count;
	int count;

	cmd = a;
	gm_ResolveEntityById(0, 0, &entity, *(int*) a);
	if (entity == 0) {
		return -6;
	}
	gm_ResolveEntityById(&rec2, 0, 0, *(int*) ((char*) cmd + 4));
	if (rec2 == 0 || *(unsigned short*) ((char*) rec2 + 0x27) == 0xffff ||
		(char*) g_slot_table + (*(unsigned short*) ((char*) rec2 + 0x27)) * 540 == (char*) gm_CityEntity) {
		return -1;
	}
	if (*(unsigned char*) (g_entity_type_table + *(unsigned char*) rec2 + *(unsigned char*) rec2 * 588) != 0x1d) {
		return -2;
	}
	slot = *(void**) ((char*) rec2 + 0x65);
	if (slot == 0) {
		return -3;
	}
	if (!gv_CheckSlotActive(slot, *(int*) ((char*) cmd + 8))) {
		return -4;
	}
	found = gv_GetSlotEntry(slot, *(int*) ((char*) cmd + 8), *(unsigned char*) ((char*) cmd + 0xc));
	if (found == 0) {
		goto fail7;
	}
	if (*(unsigned short*) ((char*) found + 8) != *(unsigned short*) ((char*) entity + 0x50)) {
		goto fail7;
	}

	src_entry = *(int**) ((char*) found + 0x10);
	src_count = gm_PowerOfTwoMasks[*(int*) ((char*) cmd + 8)];
	found2 = gv_FindSlotEntryFiltered(entity, rec2, 0, (void*) gv_eval_SlotFrei, *(int*) ((char*) cmd + 0xd));
	if (found2 == 0) {
		goto fail7;
	}
	dst_entry = *(int**) ((char*) found2 + 0x10);
	dst_end = dst_entry + gm_PowerOfTwoMasks[*(int*) ((char*) cmd + 0xd)] * 17;
	src_end = src_entry + src_count * 17;

	if (dst_entry < dst_end) {
		for (;;) {
			if (*dst_entry == -1) {
				while (src_entry < src_end) {
					if (*src_entry != -1) {
						memcpy(dst_entry, src_entry, 0x44);
						memset(src_entry, 0, 0x44);
						*src_entry = -1;
						break;
					}
					src_entry += 0x11;
				}
				if (src_entry >= src_end) {
					goto done;
				}
			}
			dst_entry += 0x11;
			if (dst_entry < dst_end) {
				continue;
			}
			break;
		}
	}
done:

	*(int*) ((char*) found2 + 4) = *(int*) ((char*) found + 4);
	*(int*) ((char*) found + 4) = -1;
	*(unsigned short*) ((char*) found2 + 8) = *(unsigned short*) ((char*) found + 8);
	*(unsigned short*) ((char*) found + 8) = 0xffff;
	*(unsigned short*) ((char*) found2 + 0xa) = (unsigned short) (gm_CurrentYear + 0xa);
	*(unsigned char*) ((char*) found2 + 0xc) = 0xff;
	*(unsigned short*) ((char*) found + 0xa) = 0xff;
	if (nt_ClientSocket != -1) {
		gm_NextEntityId = *(int*) ((char*) cmd + 0x15);
	}

	count = *(int*) ((char*) cmd + 0x11);
	if (count > 0) {
		gm_SubObjectNoKill(
			*(int*) ((char*) entity + 4),
			*(unsigned short*) (gm_TownTable + (unsigned char) gm_ActiveTownIndex * 756 + 0x54),
			count
		);
		gm_AddObjekt(
			*(int*) ((char*) g_slot_table + 4 + *(unsigned short*) ((char*) rec2 + 0x27) * 540),
			*(unsigned short*) (gm_TownTable + (unsigned char) gm_ActiveTownIndex * 756 + 0x54),
			(int) ((float) *(int*) ((char*) cmd + 0x11) * gv_GraveOwnerShare[*(int*) ((char*) cmd + 0xd)])
		);
	}
	return 0;

fail7:
	return -7;
#endif
}
#if defined(REBREW_SERVER)
#undef gm_AddObjekt
#endif
#if defined(REBREW_SERVER)
#undef gm_SubObjectNoKill
#endif
#if !defined(REBREW_SERVER)
#undef gm_AddObjekt
#endif
#if !defined(REBREW_SERVER)
#undef gm_SubObjectNoKill
#endif
#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
#undef g_entity_slot_table
#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004f3280 */
/* ADDRESS: GOLD 0x004f1170 */
/* ADDRESS: GOLDDETL 0x004df340 */
/* ADDRESS: GOLDDE 0x004f1170 */
int gv_SendAllocGraveyardWorker(char* obj, int fieldId, int slotIndex, int workerId, int actionKind)
{
	GV_WORKER_ALLOC_MSG m;

	if (*(unsigned short*) (obj + 0x27) == 0xffff ||
		*(unsigned short*) (obj + 0x27) == *((unsigned short*) gm_CityEntity) || slotIndex == -1) {
		return -1;
	}
	m.id = *(int*) (obj + 1);
	m.x0c = fieldId;
	m.x10 = slotIndex;
	m.x11 = workerId;
	m.x15 = actionKind;
	gm_TryRecordCrime(
		0x1b,
		1,
		((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (obj + 0x27)].entity_id,
		-1,
		*(int*) (obj + 1)
	);
	return cm_SendAllocGraveyardWorker(&m);
}

#endif
#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
#define ch_AssignHeadIcon ((void (*)(struct Figure*)) ch_AssignHeadIcon)
#endif
/* ADDRESS: GOLD 0x004f1200 */
/* ADDRESS: GOLDDETL 0x004df3d0 */
/* ADDRESS: SERVERDE 0x100109b0 */
/* ADDRESS: GOLDDE 0x004f1200 */
uint gv_ExAllocGraveyardWorker(void* req)
{
	/* The Gold client has the add-on client body too: no log call, and the
	 * spawn and head-icon calls at 0x4f1556 and 0x4f155c. */
#if defined(REBREW_GOLD)
#undef GV_ADDON_CLIENT
#define GV_ADDON_CLIENT 1
	struct Figure;
	char* init_SpawnBuildingCharacter(int, int, int, int, int);
	void ch_AssignHeadIcon(struct Figure*);
#endif
	void* entry;
	void* entity;
	void* slot;
	void* workers;
	void* slot_ptr;
	int grave_cursor;
	char* grave;
	int chosen;
	int worker_entry_index;
	int count;
	int job_id;
	unsigned char field_id;
	int off;

	if (*(int*) ((char*) req + 0x15) != 0x1b && *(int*) ((char*) req + 0x15) != 0x1c) {
		return -6;
	}
	gm_ResolveEntityById(&entity, 0, 0, *(int*) ((char*) req + 8));
	if (!entity || *(unsigned short*) ((char*) entity + 0x27) == 0xffff ||
		(char*) g_slot_table + *(unsigned short*) ((char*) entity + 0x27) * 0x21c == (char*) gm_CityEntity) {
		return -1;
	}
	field_id = *(unsigned char*) entity;
	if (g_entity_type_table[field_id + field_id * 588] != 0x1d) {
		return -2;
	}
	workers = *(void**) ((char*) entity + 0x65);
	if (!workers) {
		return -3;
	}
	if (!gv_CheckSlotActive(workers, *(int*) ((char*) req + 0xc))) {
		return -4;
	}
	slot = gv_GetSlotEntry(workers, *(int*) ((char*) req + 0xc), *(unsigned char*) ((char*) req + 0x10));
	if (!slot) {
		return 0xffff;
	}
	slot_ptr = *(void**) ((char*) slot + 0x10);
	worker_entry_index = 0;
	count = gm_PowerOfTwoMasks[*(int*) ((char*) req + 0xc)];
	if (worker_entry_index >= count) {
		goto fail_ffff;
	}
	job_id = *(int*) ((char*) req + 0x11);
	{
		char* q = (char*) slot_ptr;
		for (; worker_entry_index < count; worker_entry_index++, q = q + 0x44) {
			entry = q;
			if (*(int*) q == job_id) {
				break;
			}
		}
		slot_ptr = q;
	}
#if GV_ADDON_CLIENT || defined(REBREW_SERVERDE)
	if (*(int*) entry != job_id) {
		goto fail_ffff;
	}
#else
	if (!entry || *(int*) entry != job_id) {
		goto fail_ffff;
	}
#endif
	chosen = 0;
	grave_cursor = (int) g_slot_table;
	while (grave_cursor < (int) ((char*) g_slot_table + 0x65400)) {
		if (*(unsigned short*) grave_cursor == 0xffff) {
			break;
		}
		grave_cursor += 0x21c;
		chosen++;
	}
	if (chosen == 0x300) {
		chosen = 0;
		grave_cursor = (int) ((char*) g_slot_table + 2);
		while (grave_cursor < (int) ((char*) g_slot_table + 0x65402)) {
			if (*(unsigned char*) grave_cursor == 0xf) {
				break;
			}
			grave_cursor += 0x21c;
			chosen++;
		}
		if (chosen == 0x300) {
#if !GV_ADDON_CLIENT
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\game\\friedhof_logic.c",
				0x6ef,
				"gv_ExAllocGraveyardWorker: array overflow...",
				1
			);
#endif
#if GV_ADDON_CLIENT || defined(REBREW_SERVERDE)
		fail_ffff:
#endif
			return 0xffff;
		}
	}
	if (*(unsigned char*) ((char*) g_slot_table + 2 + chosen * 0x21c) == 0xf) {
		gm_ActiveCharacterCount--;
	}
	off = chosen * 0x21c;
	grave = (char*) g_slot_table + off;
	memset(grave, 0, 0x21c);
	/* The 0xffff store goes through `grave` and the +4 store through the
	 * symbol: c2 cannot prove the two disjoint, so the +4 store depends on
	 * this one, giving the reference's `or eax,-1; mov word ptr [ebp],0xffff`
	 * at 0x10011db0.  The later slot-index store goes through the symbol,
	 * not `grave`, or msvc6 drops this store as dead. */
#if !GV_ADDON_CLIENT && !defined(REBREW_SERVERDE)
	*(unsigned short*) grave = 0xffff;
#endif
	*(int*) ((char*) g_slot_table + 4 + off) = -1;
	/* A loop, not memset: msvc6 turns it into the same rep stosd, but the destination stays its own
	 * register (`lea edx,[edx+...]; mov edi,edx` at 0x10011dbf) where memset computes it straight
	 * into edi, 5 bytes short (shapes 197). Through the g_slot_table symbol it is a `lea`; through
	 * the raw address, `add edx,0x100358fc`. */
#if defined(REBREW_SERVERDE)
	*(volatile unsigned short*) grave = 0xffff;
	for (worker_entry_index = 0; worker_entry_index < 8; worker_entry_index++) {
		*(int*) (g_slot_table + 0x5c + off + worker_entry_index * 4) = -1;
	}
#else
#if GV_ADDON_CLIENT
	*(unsigned short*) grave = 0xffff;
#endif
	for (worker_entry_index = 0; worker_entry_index < 8; worker_entry_index++) {
		*(int*) (g_slot_table + 0x5c + off + worker_entry_index * 4) = -1;
	}
#endif
	/* Plain /O2 issues equal-priority stores in source order.
	 * The slot-index store through the symbol may alias every later `grave`
	 * store and lifts it above them.  The citizen store's only successor is
	 * the `req` read, which may alias it, so it ties with the +2 store and
	 * issues right after the slot index (0x10011dff).  The byte copy is a
	 * named local: as a colouring candidate it takes ecx over the range of
	 * the constant 1, which moves the 1 to dl and hoists the `req` reload
	 * to 0x10011df5 (shapes 201).  Inline, the 1 takes cl and the reload
	 * edx; a plain read hoists above the counter stores. */
	{
		unsigned char type;

#if defined(REBREW_SERVERDE)
		gm_ActiveCharacterCount++;
		*(int*) (grave + 4) = gm_NextEntityId;
		*(unsigned short*) ((char*) g_slot_table + off) = (unsigned short) chosen;
		*(unsigned char*) (grave + 2) = 0x14;
		*(int*) (grave + 0x170) = (int) entity;
		*(int*) (grave + 0x16c) = (int) entity;
		*(int*) (grave + 0x1f0) = 0;
		*(int*) (grave + 0x210) = -1;
		*(unsigned char*) (grave + 0x215) = 0;
		*(unsigned char*) (grave + 0x216) = 0;
		*(unsigned char*) (grave + 0x217) = 0;
		*(unsigned char*) (grave + 0x218) = 1;
		gm_NextEntityId++;
#else
#if GV_ADDON_CLIENT
		int live;
		int seq;

		live = gm_ActiveCharacterCount + 1;
		gm_ActiveCharacterCount = live;
		seq = gm_NextEntityId;
		*(int*) (grave + 4) = seq;
		gm_NextEntityId = seq + 1;
		*(unsigned short*) ((char*) g_slot_table + off) = (unsigned short) chosen;
		*(unsigned char*) (grave + 2) = 0x14;
		*(int*) (grave + 0x170) = (int) entity;
		*(int*) (grave + 0x16c) = (int) entity;
#else
		*(int*) (grave + 0x170) = (int) entity;
		*(int*) (grave + 0x16c) = (int) entity;
		gm_ActiveCharacterCount++;
		*(int*) (grave + 4) = gm_NextEntityId++;
		*(unsigned short*) ((char*) g_slot_table + off) = (unsigned short) chosen;
		*(unsigned char*) (grave + 2) = 0x14;
#endif
		*(int*) (grave + 0x1f0) = 0;
		*(int*) (grave + 0x210) = -1;
		*(unsigned char*) (grave + 0x215) = 0;
		*(unsigned char*) (grave + 0x216) = 0;
		*(unsigned char*) (grave + 0x217) = 0;
		*(unsigned char*) (grave + 0x218) = 1;
#endif
		*(int*) (grave + 0x1e4) = 0x3f800000; /* 1.0f */
		*(unsigned char*) (grave + 8) = 0x64;
		*(unsigned short*) (grave + 0xa) = 0x10;
		*(unsigned char*) (grave + 0x164) = 0;
		*(unsigned char*) (grave + 0x166) = 0;
		type = *(volatile unsigned char*) ((char*) req + 0x15);
		*(unsigned char*) (grave + 0x165) = type;
		*(unsigned char*) (grave + 0x1f4) = 0;
		*(int*) (grave + 0x190) = 4;
		*(int*) (grave + 0x194) = 0;
		*(unsigned char*) (grave + 0xd) = 1;
		*(int*) (grave + 0x18c) = -1;
		*(int*) (grave + 0x20c) = -1;
		*(unsigned short*) (grave + 0x50) = 0x7fff;
	}
	{
		int n;
		for (n = 0; n < 5; n++) {
			*(unsigned char*) (grave + 0x80 + n) = *(unsigned char*) ((char*) entry + 0x24 + n) >> 1;
		}
	}
	*(unsigned char*) (grave + 9) = *(unsigned char*) ((char*) entry + 0x38);
	strcpy((char*) grave + 0x30, (char*) entry + 4);
	strcpy((char*) grave + 0x40, (char*) entry + 0x14);
	/* After both copies, as at 0x10011eed; volatile keeps it there. */
	*(volatile int*) (grave + 0x10) = 0;
	{
		int n;
		float f;
		double g;
		/* The product before the zero stores and the rest after lets the
		 * scheduler fill the x87 latency with those stores (0x10011ef5).
		 * The literal constant may alias the slot, so `fadd [0x100257c4]`
		 * stays behind the stores written before it: the sum goes between
		 * the +0x24 and +0x28 stores (0x10011f0b).  Dividing by `(float) g`
		 * rather than `g` gives `fdivr [mem]`; a plain variable divisor
		 * gives `fld; fdiv st,st(1)` plus a trailing `fstp st(0)`. */
		f = gm_RandomFloat01() * 4.0f;
		*(int*) (grave + 0x18) = 0;
		*(int*) (grave + 0x1c) = 0x447a0000; /* 1000.0f */
		*(int*) (grave + 0x20) = 0;
		*(int*) (grave + 0x24) = 0;
		g = f + 8.0f;
		*(unsigned short*) (grave + 0x28) = 0;
		*(int*) (grave + 0x2c) = 0;
		*(float*) (grave + 0x14) = 1000.0f / (float) g;
		/* Index expressions inline, each call inside its store: the index
		 * temporaries then rank below the strength-reduced n*0x300 (esi),
		 * n itself stays on the stack and the zeros come from ebx, as at
		 * 0x10011f27.  Named index locals take esi first. */
		for (n = 0; n < 0x300; n++) {
			g_relationship_matrix_primary[n * 0x300 + *(unsigned short*) grave] =
				(unsigned char) gm_RandomMod(0x40) - 0x20;
			g_relationship_matrix_secondary[n * 0x300 + *(unsigned short*) grave] = 0;
			g_relationship_matrix_primary[*(unsigned short*) grave * 0x300 + n] =
				(unsigned char) gm_RandomMod(0x40) - 0x20;
			g_relationship_matrix_secondary[*(unsigned short*) grave * 0x300 + n] = 0;
		}
	}
#if GV_ADDON_CLIENT
	init_SpawnBuildingCharacter(*(int*) (grave + 4), *(int*) ((char*) entity + 1), -1, 0, 0);
	ch_AssignHeadIcon((struct Figure*) grave);
#endif
	if (*(int*) entry == *(int*) ((char*) slot + 4)) {
		int n;
#if defined(REBREW_SERVERDE) || GV_ADDON_CLIENT
		n = 0;
#endif
		count = gm_PowerOfTwoMasks[*(int*) ((char*) req + 0xc)];
		if (count > 0) {
			slot_ptr = *(void**) ((char*) slot + 0x10);
#if GV_ADDON_CLIENT || defined(REBREW_SERVERDE)
			do {
				if (*(int*) slot_ptr != -1 && *(int*) slot_ptr != *(int*) entry) {
					*(int*) ((char*) slot + 4) = *(int*) slot_ptr;
					goto clear_entry;
				}
				++n;
				slot_ptr = (char*) slot_ptr + 0x44;
			} while (n < count);
#else
			for (n = 0; n < count; n++, slot_ptr = (char*) slot_ptr + 0x44) {
				if (*(int*) slot_ptr == -1) {
					continue;
				}
				if (*(int*) slot_ptr != *(int*) entry) {
					*(int*) ((char*) slot + 4) = *(int*) slot_ptr;
					goto clear_entry;
				}
			}
#endif
		}
		*(int*) ((char*) slot + 4) = -1;
		*(unsigned short*) ((char*) slot + 8) = 0xffff;
	}
clear_entry:
	memset(entry, 0, 0x44);
	/* A plain zero-extending read lets msvc6 skip the `xor eax,eax`, since
	 * eax is still 0 from the memset: `mov ax,[ebp]` as at 0x10011fe2.  The
	 * volatile store keeps that read after the -1 store. */
	*(volatile int*) entry = -1;
	return *(unsigned short*) grave;
	/* With this label inside the log block, msvc6 routes the three
	 * entry-search exits to the `!slot` epilogue at 0x10011cdb; placed here
	 * they reach the log path's epilogue at 0x10011d77, as in the reference. */
#if !GV_ADDON_CLIENT && !defined(REBREW_SERVERDE)
fail_ffff:
	return 0xffff;
#endif
}
#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
#undef ch_AssignHeadIcon
#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004f36f0 */
/* ADDRESS: GOLD 0x004f15e0 */
/* ADDRESS: GOLDDETL 0x004df7b0 */
/* ADDRESS: GOLDDE 0x004f15e0 */
int gv_AssignGraveyardField(char* e)
{
	int* r;
	int* s;
	int k;

	if (gv_CanHireGraveyardWorker((unsigned char*) e, 0) != 1) {
		return -1;
	}
	r = gv_PickRandomFieldEntry((unsigned char*) e);
	if (r == 0) {
		return -1;
	}
	s = gv_LookupWorkerSlot(e, r);
	if (s == 0) {
		return -1;
	}
	k = gm_GetEntitySlotIndex(*(int*) (e + 0x65), s);
	if (k == -1) {
		return k;
	}
	return gv_SendAllocGraveyardWorker(e, *s, k, *r, 0x1c);
}

#endif

#if !defined(REBREW_LEGACY_SERVER_LAYOUT)
/* ADDRESS: GOLDTL 0x004f3770 */
/* ADDRESS: GOLD 0x004f1660 */
/* ADDRESS: GOLDDETL 0x004df830 */
/* ADDRESS: GOLDDE 0x004f1660 */
int gm_DecayServantHealth(char* entity)
{
	char* graveyard;
	float decay;
	float remaining;

	if (entity == 0 || entity[2] != 0x14 || entity[8] == 0) {
		return 0;
	}
	graveyard = *(char**) (entity + 0x16c);
	if (graveyard != 0 && *(unsigned short*) (graveyard + 0x27) != 0xffff &&
		*(unsigned short*) (graveyard + 0x27) != *((unsigned short*) gm_CityEntity)) {
		decay = *(float*) (entity + 0x14) - gv_CalcDecayReduction(graveyard) * 5.0e1f;
		remaining = *(float*) (entity + 0x1c) - decay;
		cm_RequestChangeFloat(*(int*) (entity + 4), 0x1c, -decay);
		if (!(remaining <= flt_0_0)) {
			return 0;
		}
	}
	else {
		cm_RequestChangeFloat(*(int*) (entity + 4), 0x1c, -1000.0f);
	}
	return 1;
}

#endif
/* The graveyard's upgrade bonus, 0.0125 per point of its upgrades. */
/* ADDRESS: GOLDTL 0x004f3800 */
/* ADDRESS: GOLD 0x004f16f0 */
/* ADDRESS: GOLDDETL 0x004df8c0 */
/* ADDRESS: GOLDDE 0x004f16f0 */
float gv_CalcDecayReduction(char* graveyard)
{
	unsigned short* gm_QueryEntities(int container, int arg_count, int first_arg, ...);
	int sum;

	sum = 0;
	if (gm_QueryEntities(*(int*) (graveyard + 0x5d), 2, 6, 0, 0x1ff) != 0) {
		sum = 10;
	}
	if (gm_QueryEntities(*(int*) (graveyard + 0x5d), 2, 6, 0, 0x202) != 0) {
		sum += 10;
	}
	if (gm_QueryEntities(*(int*) (graveyard + 0x5d), 2, 6, 0, 0x208) != 0) {
		sum += 10;
	}
	if (gm_QueryEntities(*(int*) (graveyard + 0x5d), 2, 6, 0, 0x20d) != 0) {
		sum += 15;
	}
	if (gm_QueryEntities(*(int*) (graveyard + 0x5d), 2, 6, 0, 0x214) != 0) {
		sum += 10;
	}
	if (gm_QueryEntities(*(int*) (graveyard + 0x5d), 2, 6, 0, 0x216) != 0) {
		sum += 10;
	}
	if (gm_QueryEntities(*(int*) (graveyard + 0x5d), 2, 6, 0, 0x219) != 0) {
		sum += 15;
	}
	return sum * 0.0125f;
}

/* Writes the graveyard slot that ls_LoadGraveyardData reads back. */
/* ADDRESS: GOLDTL 0x004f3900 */
/* ADDRESS: GOLD 0x004f17f0 */
/* ADDRESS: GOLDDETL 0x004df9c0 */
/* ADDRESS: GOLDDE 0x004f17f0 */
int gv_SaveGraveyardField(void* stream_ctx, unsigned char* field)
{
	GraveyardSlot* slot;
	char* entry;
	char* worker;
	int i;

	slot = *(GraveyardSlot**) (field + 0x65);
	if (slot == 0) {
		return 0;
	}
	if (!vfs_fwrite(slot, 4, 1, stream_ctx)) {
		return 0;
	}
	if (!vfs_fwrite(&slot->type, 4, 1, stream_ctx)) {
		return 0;
	}
	if (!vfs_fwrite(&slot->work_type_0_active, 1, 1, stream_ctx)) {
		return 0;
	}
	if (!vfs_fwrite(&slot->work_type_1_active, 1, 1, stream_ctx)) {
		return 0;
	}
	if (!vfs_fwrite(&slot->work_type_2_active, 1, 1, stream_ctx)) {
		return 0;
	}
	if (!vfs_fwrite(&slot->work_type_3_active, 1, 1, stream_ctx)) {
		return 0;
	}
	entry = slot->entry_table;
	for (i = 0; i < gv_FieldEntryCapacity[slot->type]; i++, entry += 0x44) {
		if (!vfs_fwrite(entry, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(entry + 4, 0x10, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(entry + 0x14, 0x10, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(entry + 0x24, 5, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(entry + 0x2c, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(entry + 0x30, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(entry + 0x34, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(entry + 0x38, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(entry + 0x3c, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(entry + 0x40, 4, 1, stream_ctx)) {
			return 0;
		}
	}
	worker = slot->worker;
	for (i = 0; i < gv_FieldWorkerCapacity[slot->type]; i++, worker += 0x14) {
		int sid;

		if (!vfs_fwrite(worker, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(worker + 4, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(worker + 8, 2, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(worker + 0xa, 2, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(worker + 0xc, 1, 1, stream_ctx)) {
			return 0;
		}
		sid = (*(char**) (worker + 0x10) - (char*) slot->entry_table) / 0x44;
		if (!vfs_fwrite(&sid, 4, 1, stream_ctx)) {
			return 0;
		}
	}
	return 1;
}

/* Reads a graveyard field: the slot header, gv_FieldEntryCapacity[type] entries
 * of 0x44 bytes and gv_FieldWorkerCapacity[type] workers of 0x14 bytes.  A
 * worker's index becomes a pointer into the entry table.
 *
 * The first loop reloads its bound at the end of the body, and the second reads
 * the index into a local of its own body: with a function-scope local the
 * counter of the first loop stays on the stack. */
/* ADDRESS: GOLDTL 0x004f3bb0 */
/* ADDRESS: GOLD 0x004f1aa0 */
/* ADDRESS: GOLDDETL 0x004dfc70 */
/* ADDRESS: GOLDDE 0x004f1aa0 */
/* ADDRESS: SERVER 0x10012000 */
/* ADDRESS: SERVERDE 0x10010d70 */
int ls_LoadGraveyardData(void* stream_ctx, unsigned char* field)
{
	GraveyardSlot* slot;
	char* entry;
	char* worker;
	int counter;
	int i;
	int n;

	slot = (GraveyardSlot*) gv_AllocGraveyardField(field);
	if (slot == 0) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(slot, 4, 1, stream_ctx)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&slot->type, 4, 1, stream_ctx)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&slot->work_type_0_active, 1, 1, stream_ctx)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&slot->work_type_1_active, 1, 1, stream_ctx)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&slot->work_type_2_active, 1, 1, stream_ctx)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&slot->work_type_3_active, 1, 1, stream_ctx)) {
		return 0;
	}
	entry = (char*) slot->entry_table;
	n = gv_FieldEntryCapacity[slot->type];
	counter = 0;
	while (counter < n) {
		if (!ls_ReadVfsDataChecked(entry, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry + 4, 0x10, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry + 0x14, 0x10, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry + 0x24, 5, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry + 0x2c, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry + 0x30, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry + 0x34, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry + 0x38, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry + 0x3c, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry + 0x40, 4, 1, stream_ctx)) {
			return 0;
		}
		n = gv_FieldEntryCapacity[slot->type];
		counter++;
		entry += 0x44;
	}
	/* `i` before `worker`, and both increments in the body: that keeps `slot`
	 * in ebx and the entry cursor in ebp. */
	i = 0;
	worker = (char*) slot->worker;
	while (i < gv_FieldWorkerCapacity[slot->type]) {
		int sid;

		if (!ls_ReadVfsDataChecked(worker, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(worker + 4, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(worker + 8, 2, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(worker + 0xa, 2, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(worker + 0xc, 1, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&sid, 4, 1, stream_ctx)) {
			return 0;
		}
		*(void**) (worker + 0x10) = (void*) &((int*) slot->entry_table)[sid * 0x11];
		i++;
		worker += 0x14;
	}
	return 1;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004f3e60 */
/* ADDRESS: GOLDDETL 0x004dff20 */
/* ADDRESS: GOLDDE 0x004f1d50 */
int gv_CanHireGraveyardWorker(unsigned char* building, int* count)
{
	BUILDING_PROTOTYPE* proto;
	int cap;
	int workerCount;
	int entryPtr;

	proto = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*building];
	if (proto->category != 0x1d) {
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
		/* Existing English diagnostic inferred from the server log calls. */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\friedhof_logic.c",
			__LINE__,
			"gv_HasGravediggerRoom(): building is no graveyard",
			1
		);
#endif
		return -1;
	}
	if (*(int*) (building + 0x65) == 0) {
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\friedhof_logic.c",
			__LINE__,
			"gv_HasGravediggerRoom(): no graveyard data",
			1
		);
#endif
		return -1;
	}
	cap = proto->capacity_232 + proto->capacity_231;
	workerCount = 0;
	for (entryPtr = (int) (gm_EntitySlotTable + 0x16c); entryPtr < (int) (gm_EntitySlotTable + 0x16c + 0x65400);
		 entryPtr += 0x21c) {
		if (*(unsigned short*) (entryPtr - 0x16c) != 0xffff && *(char*) (entryPtr - 0x16a) == 0x14 &&
			*(unsigned char**) entryPtr == building) {
			workerCount++;
		}
	}
	if (count != 0) {
		*count = workerCount;
	}
	return workerCount < cap;
}

static const float flt_1 = 1.0f;

static const float flt_0_5 = 0.5f;

static const float flt_inv_255 = 0.003921569f;

static const float flt_0_66 = 0.66f;

/* ADDRESS: GOLD 0x004f1de0 */
/* ADDRESS: GOLDTL 0x004f3ef0 */
/* ADDRESS: GOLDDETL 0x004dffb0 */
/* ADDRESS: GOLDDE 0x004f1de0 */
void gv_UpdateGraveyardPlots(char* entity)
{
	int n;
	int result;
	ENTITY_SLOT* home;
	int value;
	int hits;
	int count;
	int total;
	int out;
	char* list;
	ENTITY_SLOT* slot;
	int* entry;
	int handle;
	int k;
	int i;
	int* worker;
	float a;
	int found;

	home = 0;
	n = 0;
	hits = 0;
	count = 0;
	total = 0;
	handle = -1;
	if (*(unsigned short*) (entity + 0x27) != 0xffff &&
		*(unsigned short*) (entity + 0x27) != *(unsigned short*) gm_CityEntity) {
		home = (ENTITY_SLOT*) ((ENTITY_RECORD*) gm_EntitySlotTable + *(unsigned short*) (entity + 0x27));
	}
	entry = (int*) gv_FindSlotEntryFiltered(0, entity, 0, (void*) gm_IsSlotEntryValid, 0xff);
	if (entry != 0) {
		do {
			if (n >= 0x40 && handle != -1) {
				while (1) {
					if (cm_GetCommandStatus(handle) != 0) {
						break;
					}
					cm_FlushCommandQueue();
					cm_PollCommandQueue();
					cm_ExecCommand();
				}
				n = 0;
				handle = -1;
			}
			slot = (ENTITY_SLOT*) gm_LookupEntityRecordById(entry[1]);
			if (slot == 0) {
				result = entry[0];
				found = 0;
				for (i = 0; i < gm_PowerOfTwoMasks[result]; i++) {
					if (((int*) entry[4])[i * 0x11] != -1) {
						a = (gm_RandomFloat01() + flt_1) * flt_0_5;
						do {
							i = entry[0];
						} while (0);
						value = ((float) *(unsigned char*) ((char*) entry + 0xc) * flt_inv_255) *
								gv_GravePlotProgressDecayByType[i] * a;
						found = 1;
						break;
					}
				}
				if (!found) {
					handle = gv_SendSetGraveOwner(
						0,
						entity,
						result,
						gm_GetEntitySlotIndex((int) *(int*) (entity + 0x65), entry)
					);
					n++;
				}
				else if (value > 0) {
					list = (char*) *(int*) (entity + 0x65);
					if (((gm_GetEntitySlotIndex((int) list, entry) ^ *(int*) &gm_GameTime) & 1) == 0) {
						list = (char*) *(int*) (entity + 0x65);
						handle = gv_RequestUpdateProductionProgress(
							(int) entity,
							entry[0],
							gm_GetEntitySlotIndex((int) list, entry),
							-value
						);
						n++;
					}
				}
				continue;
			}
			a = (gm_RandomFloat01() + flt_1) * flt_0_5;
			result = entry[0];
			value = ((float) *(unsigned char*) ((char*) entry + 0xc) * flt_inv_255) *
					gv_GravePlotProgressDecayByType[entry[0]] * a;
			if (value > 0) {
				list = (char*) *(int*) (entity + 0x65);
				if (((gm_GetEntitySlotIndex((int) list, entry) ^ *(int*) &gm_GameTime) & 1) == 0) {
					handle = gv_RequestUpdateProductionProgress(
						(int) entity,
						result,
						gm_GetEntitySlotIndex((int) list, entry),
						-value
					);
					n++;
				}
			}
			if (home == 0) {
				continue;
			}
			if (slot != home && (*(int*) &gm_GameTime) % 4 == slot->entity_id.u32 % 4 &&
				(float) *(unsigned char*) ((char*) entry + 0xc) * flt_inv_255 < flt_0_66) {
				handle = cm_RequestCopyEntityData(
					home->entity_id.u32,
					slot->entity_id.u32,
					-5 - ((unsigned short (*)(int)) gm_RandomMod)(0x10),
					1
				);
				n++;
				hits++;
			}
			if (*(unsigned short*) ((char*) entry + 0xa) != *(int*) &gm_GameTime) {
				continue;
			}
			result = gv_CalcGravePrice((int) slot, *(unsigned char*) ((char*) entry + 0xc), entry[0], 0, &out);
			if (slot == home) {
				handle = gv_SendExtendProductionTime(
					slot,
					(int) entity,
					entry[0],
					gm_GetEntitySlotIndex((int) *(int*) (entity + 0x65), entry),
					10,
					0
				);
			}
			else if (slot->entity_state.c != 6 && slot->entity_state.c != 7) {
				if ((int) (gm_GetSeasonTreasury((char*) slot, gm_ActiveTownIndex) * flt_0_44) > result) {
					handle = gv_SendExtendProductionTime(
						slot,
						(int) entity,
						entry[0],
						gm_GetEntitySlotIndex((int) *(int*) (entity + 0x65), entry),
						10,
						result
					);
					n++;
					count++;
					total += out;
					continue;
				}
				handle = gv_SendSetGraveOwner(
					0,
					entity,
					entry[0],
					gm_GetEntitySlotIndex((int) *(int*) (entity + 0x65), entry)
				);
			}
			else {
				char block[0xf8];

				memset(block, 0, sizeof(block));
				((HE_MESSAGE_HEADER*) block)->f_8.s32 = slot->entity_id.s32;
				((HE_MESSAGE_HEADER*) block)->f_c.s32 = *(int*) (entity + 1);
				((HE_MESSAGE_HEADER*) block)->game_time = *(int*) &gm_GameTime;
				((HE_MESSAGE_HEADER*) block)->game_time_hour.s32 = *(int*) ((char*) &gm_GameTime + 4);
				((HE_MESSAGE_HEADER*) block)->game_time_slice = *(int*) ((char*) &gm_GameTime + 8);
				((HE_MESSAGE_HEADER*) block)->f_4.u8 = 0x92;
				((HE_MESSAGE_HEADER*) block)->game_time_tail.u16 = *(unsigned short*) ((char*) &gm_GameTime + 0xc);
				((HE_MESSAGE_HEADER*) block)->f_36.u8 = 9;
				*(int*) ((char*) block + 0x58) = *(int*) (entity + 1);
				*(int*) ((char*) block + 0x5c) = entry[0];
				*((char*) block + 0x60) = (char) gm_GetEntitySlotIndex((int) *(int*) (entity + 0x65), entry);
				*(int*) ((char*) block + 0x64) = result;
				*(int*) ((char*) block + 0x68) = 10;
				handle = cm_SendCopyEntityData(block);
			}
			n++;
		next_entry:;
		} while ((entry = (int*) gv_FindSlotEntryFiltered(0, entity, entry, (void*) gm_IsSlotEntryValid, 0xff)) != 0);
	}
	if (cm_CountOccupiedBuildingStats(entity) < 4) {
		gv_SendSpawnEntities((int) entity, ((unsigned short (*)(int)) gm_RandomMod)(2) + 1);
	}
	if (home != 0 && (home->entity_state.c == 6 || home->entity_state.c == 7)) {
		if (count > 0) {
			he_NotifyContractBatch(home, (int) entity, count, total);
		}
		if (hits != 0) {
			he_NotifyContractDefault(home, (int) entity);
		}
	}
}

/* ADDRESS: GOLDDETL 0x004e0470 */
/* ADDRESS: GOLDDE 0x004f22a0 */
unsigned char* gv_FindLowestCostSlot(BUILDING_RECORD* building, unsigned char lim)
{
	unsigned char* best;
	unsigned char* entry;

	best = 0;
	if (building->slot_index.u16 == 0xffff || building->slot_index.u16 == *((unsigned short*) gm_CityEntity)) {
		return 0;
	}
	if (!gm_QueryEntities(building->object_list_head.s32, 2, 4, 0x1f8, 6)) {
		return 0;
	}
	entry = gv_FindSlotEntryFiltered(0, (char*) building, best, (void*) gm_IsSlotEntryValid, 0xff);
	while (entry != 0) {
		if (entry[0xc] < lim && (best == 0 || entry[0xc] < best[0xc])) {
			best = entry;
		}
		entry = gv_FindSlotEntryFiltered(0, (char*) building, entry, (void*) gm_IsSlotEntryValid, 0xff);
	}
	return best;
}

/* ADDRESS: GOLD 0x004f2330 */
/* ADDRESS: GOLDTL 0x004f4440 */
/* ADDRESS: GOLDDETL 0x004e0500 */
/* ADDRESS: GOLDDE 0x004f2330 */
int gv_CalcGravePrice(int handle, unsigned char value, int mode, int flag, int* out)
{
	double v;
	double f;
	double bright;
	int r;

	v = gm_AmountToUnits(gm_CalcPersonWealth(*(unsigned short*) handle), gm_ActiveTownIndex);
	v = __max(__min(1000000.0, v), 10000.0);

	f = log10(v);
	v = 100.0 * f * f;
	if (mode == 0) {
		v *= 0.25;
	}
	else if (mode == 1) {
		v *= 0.5;
	}
	else if (mode == 2) {
		v *= 0.75;
	}
	if (flag == 0) {
		bright = (double) (value & 0xff) / 255.0;
		bright = bright * 0.7f + 0.3f;
		v = bright * (v * 0.75f);
	}
	r = gm_ConvertUnitsToAmount(v, gm_ActiveTownIndex);
	*out = (r * gv_GraveOwnerShare[mode]);
	return r;
}

/* ADDRESS: GOLDDETL 0x004e0610 */
/* ADDRESS: GOLDDE 0x004f2440 */
int gv_CalcGraveUpgradePrice(int entity, int currentTier, int targetTier, int* ownerShareOut)
{
	int first;
	int result;

	first = gv_CalcGravePrice(entity, 100, currentTier, 1, &currentTier);
	result = gv_CalcGravePrice(entity, 100, targetTier, 1, &currentTier) - first / 2;
	*ownerShareOut = (result * gv_GraveOwnerShare[targetTier]);
	return result;
}

/* ADDRESS: GOLDTL 0x004f45b0 */
/* ADDRESS: GOLD 0x004f24a0 */
/* ADDRESS: GOLDDETL 0x004e0670 */
/* ADDRESS: GOLDDE 0x004f24a0 */
int gm_CalcScaledWealthValue(unsigned short* e)
{
	double x;
	int pr;

	pr = gm_AmountToUnits(gm_CalcPersonWealth(*e), gm_ActiveTownIndex);
	x = pr;
	x = MAXV(MINV(100000.0, x), 10000.0);
	x = x / (log10(x) + 1.0) * 0.1f;
	return gm_ConvertUnitsToAmount(x, gm_ActiveTownIndex);
}

/* ADDRESS: GOLDTL 0x004f4650 */
/* ADDRESS: GOLDDETL 0x004e0710 */
/* ADDRESS: GOLD 0x004f2540 */
/* ADDRESS: GOLDDE 0x004f2540 */
int gv_FindEntityGraveyardSlot(int entity, unsigned char** out1, void** out2)
{
	unsigned char* rec;
	void* slot;
	int i;

	*out1 = 0;
	*out2 = 0;
	rec = lpGebaeudeINST;
	for (i = 0; i < 256; i++, rec += 0xa9) {
		if (rec[0] != 0 && ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[rec[0]].category == 0x1d) {
			slot = gv_FindSlotEntryFiltered((void*) entity, rec, 0, (void*) gv_MatchEntityGraveyardSlot, 0xff);
			if (slot != 0) {
				*out1 = rec;
				*out2 = slot;
				return 1;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004f46e0 */
/* ADDRESS: GOLDDETL 0x004e07a0 */
/* ADDRESS: GOLD 0x004f25d0 */
/* ADDRESS: GOLDDE 0x004f25d0 */
int gv_FindEntityGraveSlot(int entity, unsigned char** out_building, void** out_slot)
{
	unsigned char* rec;
	void* r;
	int i;

	*out_building = 0;
	*out_slot = 0;
	rec = lpGebaeudeINST;
	for (i = 0; i < 256; i++, rec += 0xa9) {
		if (rec[0] != 0 && ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[rec[0]].category == 0x1d) {
			r = gv_FindSlotEntryFiltered((void*) entity, rec, 0, (void*) gm_SameEntityId, 0xff);
			if (r != 0) {
				*out_building = rec;
				*out_slot = r;
				return 1;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004e0830 */
/* ADDRESS: GOLDDE 0x004f2660 */
float gv_CalcSeanceBonus(char* p)
{
	float v;

	v = 0.0f;
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x20f)) {
		v = 30.0f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x21f)) {
		v = v + 10.0f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x222)) {
		v = v + 15.0f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x223)) {
		v = v + 25.0f;
	}
	v *= 0.0125f;
	v *= 0.5f;
	return v + 0.5f;
}

#endif

#if defined(REBREW_SERVER)
#if defined(REBREW_SERVER)
#define lpGebaeudePROT g_entity_type_table
#endif
#if defined(REBREW_SERVER)
#define gm_EntitySlotTable ((char*) g_slot_table)
#endif
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */

int gv_CanHireGraveyardWorker(unsigned char* building, int* count)
{
	BUILDING_PROTOTYPE* proto;
	int cap;
	int workerCount;
	int entryPtr;

	proto = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*building];
	if (proto->category != 0x1d) {
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
		/* Existing English diagnostic inferred from the server log calls. */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\friedhof_logic.c",
			22,
			"gv_HasGravediggerRoom(): building is no graveyard",
			1
		);
#endif
		return -1;
	}
	if (*(int*) (building + 0x65) == 0) {
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\friedhof_logic.c",
			33,
			"gv_HasGravediggerRoom(): no graveyard data",
			1
		);
#endif
		return -1;
	}
	cap = proto->capacity_232 + proto->capacity_231;
	workerCount = 0;
	for (entryPtr = (int) (gm_EntitySlotTable + 0x16c); entryPtr < (int) (gm_EntitySlotTable + 0x16c + 0x65400);
		 entryPtr += 0x21c) {
		if (*(unsigned short*) (entryPtr - 0x16c) != 0xffff && *(char*) (entryPtr - 0x16a) == 0x14 &&
			*(unsigned char**) entryPtr == building) {
			workerCount++;
		}
	}
	if (count != 0) {
		*count = workerCount;
	}
	return workerCount < cap;
}
#if defined(REBREW_SERVER)
#undef gm_EntitySlotTable
#endif
#if defined(REBREW_SERVER)
#undef lpGebaeudePROT
#endif

#endif

#if defined(REBREW_SERVERDE)
#if defined(REBREW_SERVERDE)
/* Compile the consecutive client helpers in the German graveyard unit.
 * LINK counts their relocations before discarding their bodies. */
#define gm_ConvertUnitsToAmount gm_UnitsToAmount
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <math.h>
#include <stdlib.h>

extern float gv_GraveOwnerShare[];

int gm_CalcPersonWealth(unsigned short raw_idx);
int gm_AmountToUnits(int a, unsigned char k);
int gm_ConvertUnitsToAmount(int a, unsigned char k);

int gv_CalcGravePrice(int handle, unsigned char value, int mode, int flag, int* out)
{
	double v;
	double f;
	double bright;
	int r;

	v = gm_AmountToUnits(gm_CalcPersonWealth(*(unsigned short*) handle), gm_ActiveTownIndex);
	v = __max(__min(1000000.0, v), 10000.0);

	f = log10(v);
	v = 100.0 * f * f;
	if (mode == 0) {
		v *= 0.25;
	}
	else if (mode == 1) {
		v *= 0.5;
	}
	else if (mode == 2) {
		v *= 0.75;
	}
	if (flag == 0) {
		bright = (double) (value & 0xff) / 255.0;
		bright = bright * 0.7f + 0.3f;
		v = bright * (v * 0.75f);
	}
	r = gm_ConvertUnitsToAmount(v, gm_ActiveTownIndex);
	*out = (r * gv_GraveOwnerShare[mode]);
	return r;
}
#if defined(REBREW_SERVERDE)
#undef gm_ConvertUnitsToAmount
#endif

extern float gv_GraveOwnerShare[];

#ifndef REBREW_SERVERDE
#include "Develop/DieGildeAddOn/game/spiel.h"
#endif

int gv_CalcGraveUpgradePrice(int entity, int currentTier, int targetTier, int* ownerShareOut)
{
	int first;
	int result;

	first = gv_CalcGravePrice(entity, 100, currentTier, 1, &currentTier);
	result = gv_CalcGravePrice(entity, 100, targetTier, 1, &currentTier) - first / 2;
	*ownerShareOut = (result * gv_GraveOwnerShare[targetTier]);
	return result;
}

#include "Develop/DieGildeAddOn/game/game_data.h"

#if defined(REBREW_SERVERDE)
unsigned short* gm_QueryEntities(int container, int count, int first, ...);
#else
int gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
#endif

float gv_CalcSeanceBonus(char* p)
{
	float v;

	v = 0.0f;
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x20f)) {
		v = 30.0f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x21f)) {
		v = v + 10.0f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x222)) {
		v = v + 15.0f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x223)) {
		v = v + 25.0f;
	}
	v *= 0.0125f;
	v *= 0.5f;
	return v + 0.5f;
}

#if defined(REBREW_SERVERDE)
#define lpGebaeudeINST g_entity_ptr
#endif
#if defined(REBREW_SERVERDE)
#define lpGebaeudePROT g_entity_type_table
#endif
/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */
#ifndef REBREW_SERVERDE
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void* gv_FindSlotEntryFiltered(void* argument, void* record, void* prev, void* filter, int mask);
int gm_SameEntityId(int* wanted, int* entry);
#endif
#ifdef REBREW_GOLD
extern unsigned char* lpGebaeudeINST;
#endif

int gv_FindEntityGraveSlot(int entity, unsigned char** out_building, void** out_slot)
{
	unsigned char* rec;
	void* r;
	int i;

	*out_building = 0;
	*out_slot = 0;
	rec = lpGebaeudeINST;
	for (i = 0; i < 256; i++, rec += 0xa9) {
		if (rec[0] != 0 && ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[rec[0]].category == 0x1d) {
			r = gv_FindSlotEntryFiltered((void*) entity, rec, 0, (void*) gm_SameEntityId, 0xff);
			if (r != 0) {
				*out_building = rec;
				*out_slot = r;
				return 1;
			}
		}
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef lpGebaeudePROT
#endif
#if defined(REBREW_SERVERDE)
#undef lpGebaeudeINST
#endif

#if defined(REBREW_SERVERDE)
#define lpGebaeudeINST g_entity_ptr
#endif
#if defined(REBREW_SERVERDE)
#define lpGebaeudePROT g_entity_type_table
#endif
/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */
#ifndef REBREW_SERVERDE
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void* gv_FindSlotEntryFiltered(void* argument, void* record, void* prev, void* filter, int mask);
#endif
#ifdef REBREW_GOLD
extern unsigned char* lpGebaeudeINST;
#endif

int gv_FindEntityGraveyardSlot(int entity, unsigned char** out1, void** out2)
{
	unsigned char* rec;
	void* slot;
	int i;

	*out1 = 0;
	*out2 = 0;
	rec = lpGebaeudeINST;
	for (i = 0; i < 256; i++, rec += 0xa9) {
		if (rec[0] != 0 && ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[rec[0]].category == 0x1d) {
			slot = gv_FindSlotEntryFiltered((void*) entity, rec, 0, (void*) gv_MatchEntityGraveyardSlot, 0xff);
			if (slot != 0) {
				*out1 = rec;
				*out2 = slot;
				return 1;
			}
		}
	}
	return 0;
}
#if defined(REBREW_SERVERDE)
#undef lpGebaeudePROT
#endif
#if defined(REBREW_SERVERDE)
#undef lpGebaeudeINST
#endif

#include "Develop/DieGildeAddOn/game/building_record.h"
#if defined(REBREW_SERVERDE)
unsigned short* gm_QueryEntities(int container, int arg_count, int first_arg, ...);
#else
extern char* gm_CityEntity;

int gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
unsigned char* gv_FindSlotEntryFiltered(int a, char* e, unsigned char* prev, void* filter, int mask);
int gm_IsSlotEntryValid(void);
#endif

unsigned char* gv_FindLowestCostSlot(BUILDING_RECORD* building, unsigned char lim)
{
	unsigned char* best;
	unsigned char* entry;

	best = 0;
	if (building->slot_index.u16 == 0xffff || building->slot_index.u16 == *((unsigned short*) gm_CityEntity)) {
		return 0;
	}
	if (!gm_QueryEntities(building->object_list_head.s32, 2, 4, 0x1f8, 6)) {
		return 0;
	}
	entry = gv_FindSlotEntryFiltered(0, (char*) building, best, (void*) gm_IsSlotEntryValid, 0xff);
	while (entry != 0) {
		if (entry[0xc] < lim && (best == 0 || entry[0xc] < best[0xc])) {
			best = entry;
		}
		entry = gv_FindSlotEntryFiltered(0, (char*) building, entry, (void*) gm_IsSlotEntryValid, 0xff);
	}
	return best;
}

#if defined(REBREW_SERVERDE)
/* Compile the consecutive client helpers in the German graveyard unit.
 * LINK counts their relocations before discarding their bodies. */
#define gm_ConvertUnitsToAmount gm_UnitsToAmount
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
#if !defined(REBREW_SERVERDE)
#include "Develop/DieGildeAddOn/game/spiel.h"
#endif

#define MAXV(a, b) (((a) > (b)) ? (a) : (b))
#define MINV(a, b) (((a) < (b)) ? (a) : (b))

double log10(double x);
int gm_AmountToUnits(int a, unsigned char k);
int gm_ConvertUnitsToAmount(int a, unsigned char k);

int gm_CalcScaledWealthValue(unsigned short* e)
{
	double x;
	int pr;

	pr = gm_AmountToUnits(gm_CalcPersonWealth(*e), gm_ActiveTownIndex);
	x = pr;
	x = MAXV(MINV(100000.0, x), 10000.0);
	x = x / (log10(x) + 1.0) * 0.1f;
	return gm_ConvertUnitsToAmount(x, gm_ActiveTownIndex);
}
#if defined(REBREW_SERVERDE)
#undef gm_ConvertUnitsToAmount
#endif

#endif
