/* clang-format off */
#define ai_SelectZunftPrivilegeGroup ai_SelectZunftPrivilegeGroup_in_header
#define ai_StartSabotieren ai_StartSabotieren_in_header
#define ai_StartUseObjectAps ai_StartUseObjectAps_in_header
#define ai_StartUseObjectGemeinheit ai_StartUseObjectGemeinheit_in_header
#define ai_StartPamphlete ai_StartPamphlete_in_header
#define ai_StartUpgradeZunft ai_StartUpgradeZunft_in_header
#include <stdlib.h>
#include "DieGildeAddOn/game/game_storage.h"
#include "DieGildeAddOn/ai/ai_storage.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/ai_credit_method_records.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/aemter.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/client_method_result.h"
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/method_ids.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/studium_method_records.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/special_object_offer.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include <math.h>
#include "Develop/DieGildeAddOn/game/he_message_23.h"
#undef ai_SelectZunftPrivilegeGroup
#undef ai_StartSabotieren
#undef ai_StartUseObjectAps
#undef ai_StartUseObjectGemeinheit
#undef ai_StartPamphlete
#undef ai_StartUpgradeZunft
/* clang-format on */

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
	unsigned char mode;
	unsigned char pad0[3];
	int f1;
	int f2;
	int f3;
	int f4;
	int f5;
} Out495a80;

typedef struct tagS495F80 {
	unsigned char gap_00[4];
	unsigned char f04;
	unsigned char gap_05[3];
	int f08;
	int f0c;
	unsigned char gap_10[0x26];
	unsigned char f36;
	unsigned char gap_37[0x23];
	unsigned char f5a;
	unsigned char gap_5b[0x9d];
} AI_BILDUNG_MSG;

typedef struct {
	unsigned char values[6];
} AI_STAT_RECORD;

typedef struct {
	unsigned char mode;
	unsigned char pad0[3];
	int f1;
	int f2;
	int f3;
	int f4;
	int f5;
} AI_METHOD_OUT;

typedef struct Actor {
	unsigned short w0;
	char pad2[2];
	int id4;
	char pad8[0x130 - 8];
	unsigned char current_drive_id; /* 0x130 */
	char pad131[0x166 - 0x131];
	unsigned char kind166; /* 0x166 */
	unsigned char f167;
	unsigned char f168; /* 0x168 */
} Actor;

typedef struct Entry {
	char pad0[0xb0];
	int id;   /* 0xb0 */
	int val;  /* 0xb4 */
	int ref1; /* 0xb8 */
	int ref2; /* 0xbc */
} Entry;

typedef struct Msg {
	unsigned char type;
	char pad[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Msg;

typedef struct {
	int type;
	float score;
	unsigned char rank;
	char pad9[3];
} OFFICE_PICK;

typedef struct {
	char x00[0x21];
	unsigned char x21;
	char x22[0x22b];
} BUILDING_LIMIT_VIEW;

struct unit;

typedef struct {
	unsigned char kind;
	unsigned char unknown01[0x246];
	unsigned char level;
	unsigned char unknown248[5];
} BUILDING_ROW;

/* SIZE 0x24d: building prototype row of lpGebaeudePROT (0x868050) */
typedef struct {
	unsigned char type;
	char rest[0x24c];
} BLD_PROT_TYPE_VIEW;

typedef struct Blk24 {
	unsigned char kind;
	char pad1[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Blk24;

typedef struct F8 {
	int mask;
	int b;
} F8;

typedef struct Stat {
	int v[9];
} Stat;

/* SIZE 0x24 */
typedef struct Msg_ai_StartSabotieren {
	unsigned char kind;
	char pad1[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Msg_ai_StartSabotieren;

/* SIZE 0x18 */
typedef struct SABOTAGE_TARGET_FILTER {
	int mask_low;
	int mask_high;
} SABOTAGE_TARGET_FILTER;

typedef struct {
	char type;
	char pad[3];
	int a;
	int b;
	int pad2;
	int pad3;
	float value;
} AI_BEATUP_MSG;

typedef struct {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	GAME_TIMESTAMP at;
	unsigned char code;
	char pad37[0x21];
	unsigned char who;
	char pad59[3];
	int other;
	char pad60[0x98];
} CITIZENSHIP_MSG;

/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	unsigned char type;
	char pad3;
	int owner;
	char pad8[0x214];
} CITIZENSHIP_ENTITY;

typedef struct B18_499cc0 {
	char c0;
	char pad1[3];
	int f4;
	int f8;
	int fc;
	int f10;
	int f14;
} B18_499cc0;

typedef struct {
	unsigned char valid;
	char pad1[3];
	int v[4];
	float f14;
} Pos;

/* SIZE 0x10 */
typedef struct {
	int id;
	int a;
	int b;
	char* item;
} Slot;

/* SIZE 0xc */
typedef struct {
	int total;
	int blocked;
	int free;
} Counts;

/* SIZE 0x8 */
typedef struct {
	int mask;
	int b;
} F8_ai_StartUseObjectMilitary;

typedef struct Req {
	unsigned short* special_object_slot;
	int callback_arg0;
	int callback_arg1;
	int effect_direction;
	int callback_done;
} Req;

typedef struct Slot_ai_StartUseObjectAnsehen {
	int special_object_id;
	int availability_value;
	int object_entity_id;
	char* object_instance;
} Slot_ai_StartUseObjectAnsehen;

typedef struct Counts_ai_StartUseObjectAnsehen {
	int total;
	int blocked;
	int free;
} Counts_ai_StartUseObjectAnsehen;

typedef struct Ent {
	unsigned short entity_index;
	char pad2[2];
	int entity_id;
	char pad8;
	unsigned char gender;
	char padA[0x15c];
	unsigned char role_template_index;
	char pad167[0xb5];
} Ent;

typedef struct Rec18 {
	char pad0[8];
	unsigned char role_level;
	char pad9[0xf];
} Rec18;

typedef struct Msg_ai_StartUseObjectAps {
	unsigned char type;
	char pad[3];
	int object;
	int b;
	int c;
	int d;
	float f;
} Msg_ai_StartUseObjectAps;

/* SIZE 0x18 */
typedef struct Slot_ai_StartUseObjectAps {
	int special_object_id;
	int availability_value;
	int object_entity_id;
	char* object_instance;
} Slot_ai_StartUseObjectAps;

typedef struct Counts_ai_StartUseObjectAps {
	int total;
	int blocked;
	int free;
} Counts_ai_StartUseObjectAps;

typedef struct Slot_ai_RunUseObjectAps {
	int special_object_id;
	int availability_value;
	int object_entity_id;
	char* object_instance;
} Slot_ai_RunUseObjectAps;

/* SIZE 0xc */
typedef struct Counts_ai_RunUseObjectAps {
	int total;
	int blocked;
	int free;
} Counts_ai_RunUseObjectAps;

typedef struct UseObjectQuery {
	char* special_object_slot;
	int callback_arg0;
	int callback_arg1;
	int effect_direction;
	int callback_done;
} UseObjectQuery;

/* SIZE 0x18 */
typedef struct Slot_ai_StartUseObjectUnversehrtheit {
	int special_object_id;
	int availability_value;
	int object_entity_id;
	char* object_instance;
} Slot_ai_StartUseObjectUnversehrtheit;

typedef struct Counts_ai_StartUseObjectUnversehrtheit {
	int total;
	int blocked;
	int free;
} Counts_ai_StartUseObjectUnversehrtheit;

/* SIZE 0x18 */
typedef struct Slot_ai_StartUseDynastyObject {
	int special_object_id;
	int availability_value;
	int object_entity_id;
	int object_instance_word;
} Slot_ai_StartUseDynastyObject;

/* SIZE 0x10 */
typedef struct Counts_ai_StartUseDynastyObject {
	int total;
	int blocked;
	int free;
} Counts_ai_StartUseDynastyObject;

typedef struct Msg_ai_StartUseObjectGemeinheit {
	unsigned char type;
	char pad[3];
	int object;
	int b;
	int c;
	int d;
	float f;
} Msg_ai_StartUseObjectGemeinheit;

/* SIZE 0x18 */
typedef struct Slot_ai_StartUseObjectGemeinheit {
	int special_object_id;
	int availability_value;
	int object_entity_id;
	char* object_instance;
} Slot_ai_StartUseObjectGemeinheit;

typedef struct Counts_ai_StartUseObjectGemeinheit {
	int total;
	int blocked;
	int free;
} Counts_ai_StartUseObjectGemeinheit;

typedef struct ENTITY_FAVOR_FILTER {
	unsigned int filterLo;
	int filterHi;
} ENTITY_FAVOR_FILTER;

/* SIZE 0x10 */
typedef struct Slot_ai_StartUseObjectSicherheit {
	int special_object_id;
	int availability_value;
	int object_entity_id;
	char* object_instance;
} Slot_ai_StartUseObjectSicherheit;

/* SIZE 0xc */
typedef struct Counts_ai_StartUseObjectSicherheit {
	int total;
	int blocked;
	int free;
} Counts_ai_StartUseObjectSicherheit;

struct rec9c760 {
	unsigned char tag;
	int a;
	int b;
	int d[3];
};

typedef struct Msg_ai_StartPamphlete {
	unsigned char type;
	char pad1[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Msg_ai_StartPamphlete;

typedef struct PRIVILEGE_SELECTION_REQUEST {
	unsigned char request_type;
	char pad1[3];
	int privilege_id;
	int privilege_check_kind;
	char unknown_0c[0xc];
} PRIVILEGE_SELECTION_REQUEST;

/* SIZE 0x18 */
typedef struct PRIVILEGE_TARGET_RESULT {
	unsigned char result_type;
	char pad1[3];
	int target_entity_id;
	char unknown_08[0x10];
} PRIVILEGE_TARGET_RESULT;

/* SIZE 0x18 */
typedef struct {
	unsigned char type;
	char pad1[3];
	int a;
	int b;
	int c;
	int d;
	float value;
} Msg_49dd90;

/* SIZE 0x8 */
typedef struct F8_49dd90 {
	int filterLo;
	int filterHi;
} F8_49dd90;

/* AI step: take out a credit. Picks a target building of the right kind and a
 * lender, rates the lender's credit offers and fills the two action packets
 * with the best one; 0x33 on success. */
/* SIZE 0x24d */
typedef struct {
	unsigned char kind;
	char pad[0x246];
	unsigned char level;
	char pad248[0x24d - 0x248];
} BuildingRow;

#pragma pack(push, 1)
typedef struct Rec {
	unsigned char type;
	int id;
	char pad5[0x22];
	unsigned short owner;
	char pad29[0x34];
	int x5d;
	char pad61[0x48];
} Rec;

#pragma pack(pop)
/* SIZE 0xa9 */
typedef struct Act {
	unsigned char record_type;
	char pad[3];
	int entity_id;
	int operation_code;
} Act;

typedef struct Small3i {
	int operation_code;
	int actor_entity_id;
	int meeting_entity_id;
} Small3i;

/* SIZE 0xb4; recipe calculation record (see ai_EvalRecipePriceRatios). */
typedef struct Calc {
	int id;
	int count;
	int goods[10];
	int need[10];
	int price[10];
	float ratio[10];
	float avg;
	int best;
	int worst;
} Calc;

/* lpGebaeudePROT row (0x24d bytes). */
typedef struct {
	unsigned char type;
	char pad1[0x246];
	unsigned char level;
	char pad248[5];
} GebProt_49f6d0;

typedef struct ENTITY_FAVOR_FILTER_ai_RunZunftPreismanipulation {
	int filterLo;
	int filterHi;
} ENTITY_FAVOR_FILTER_ai_RunZunftPreismanipulation;

typedef struct Rec18_ai_PickOfficeRival {
	char pad0[8];
	unsigned char x8;
	char pad9[0xf];
} Rec18_ai_PickOfficeRival;

typedef struct Ent_ai_SelectZunftPrivilege0x20Target {
	unsigned short id;
	char pad2[0x164];
	unsigned char x166;
	unsigned char x167;
	unsigned char x168;
	char pad169[0x21c - 0x169];
} Ent_ai_SelectZunftPrivilege0x20Target;

/* SIZE 0x21c */
typedef struct Rec18_ai_SelectZunftPrivilege0x20Target {
	int x0;
	int id;
	unsigned char x8;
	char pad9[0xf];
} Rec18_ai_SelectZunftPrivilege0x20Target;

/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	char pad2[2];
	int h;
	char pad8[0x166 - 8];
	unsigned char x166;
	unsigned char x167;
	unsigned char x168;
	char pad169[0x21c - 0x169];
} ZUNFT_GROUP_ENTITY;

typedef struct {
	int x0;
	int id;
	unsigned char x8;
	char pad9[0xf];
} ZUNFT_GROUP_SLOT;

typedef struct Blk24_ai_StartUpgradeZunft {
	unsigned char kind;
	char pad1[3];
	int a;
	int b;
	int c;
	int d;
	int e;
} Blk24_ai_StartUpgradeZunft;

/* SIZE 0x18 */
/* SIZE 0x24d */
typedef struct {
	char pad[0x247];
	unsigned char count;
	unsigned char max;
	char pad249[0x24d - 0x249];
} BuildingRow_ai_StartUpgradeZunft;

typedef struct Unit {
	unsigned short id;
	unsigned char kind;
	char pad3[5];
	unsigned char hp;
	unsigned char busy;
	unsigned short level;
	char padc[0x14];
	float need;
	char pad24[0x164 - 0x24];
	unsigned char locked;
} Unit;

/* SIZE 0x18 */
typedef struct STUDIUM_OFFER {
	int tuition_cost;
	int stat_id;
	int goal_stat_id;
} STUDIUM_OFFER;

/* SIZE 0xc */
typedef struct STUDIUM_STAT_VALUES {
	unsigned char values[6];
} STUDIUM_STAT_VALUES;

unsigned short gm_RandomMod(int n);
int gm_CheckPrivilege(int, void*, void*);
void* gm_QueryEntities(int, int, int, int);
int he_StartHandlungSearch(int, int, int, int, int);
extern void cm_SendCopyEntityData(void*);
AI_STAT_RECORD gm_GetStatRecord(int id);
extern char* ai_FeudTargetEntity;
void* gm_LookupEntityRecordById(int id);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
void* he_fn_Handlung(void);
float gm_RandomFloat01(void);
int ai_SelectRankedCandidates(unsigned short*, unsigned int, unsigned int*, float, float, unsigned short*);
int amt_CollectOfficeCandidates(int, int, void*);
void cm_RequestMoveCredits(int, int, unsigned char, int);
void cm_RequestChangeBits(int, int, int, int, int);
extern int amt_SelectOfficeCandidates(char* who, int n, OFFICE_PICK* picks);
extern int ai_SelectPrivilegeAction(int a1, int e, int a3, void* in, void* out);
void* gm_FindRecordById(unsigned int);
void* gm_SearchTable67(unsigned int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int gm_CalcBuildingRepairCost(char*, int);
void* gm_StartFilteredEntitySearch(int, ...);
void* gm_FindNextFilteredEntity(void);
int gm_CalculateGebaeudeValue(char*, int);
int gm_BuyBuilding(int, int, int, char*, int);
int gm_CalcBuildingCost(short*, int);
int amt_ExecGebaeudeBauen(int actor, char* building_spec, char* site_spec);
/* SIZE 0x18 */
unsigned int ai_FindMissingBuildingUpgrade(unsigned int* outItem, unsigned int* outContainer, unsigned char* building);
int gm_MapBuildingCatToGuildSlot(int);
/* SIZE 0x8 */
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
int he_HasNoActiveAction0x88(char* obj, char* e);
int he_HasNoActiveEvent04b(char* obj, char* e);
int he_HasNoActiveAction0x2e(char* obj, char* e);
int he_HasNoActiveAction0x62(int* p);
int gm_SelectRandomEntityCandidate(int e);
void gm_AddTime(GAME_TIMESTAMP*, int, int, int);
void gm_CheckEntityObjectSlots(char* e, int n, void* slots, void* cnt);
float* gm_LookupSpecialObject(int id);
int amt_GetRoleTemplate(int idx, void* out);
char* gm_FindCityItemHolder(int id);
int gm_GetMsgField(char* g, char* s);
char* gm_AddObjekt(void);
int gm_HasActiveSpecialObject(void*, int);
void gs_ClearTargetStraftaten(int target, int max);
void he_NotifyAblassPurchase(int entity, char* recipient, int church, int payout, int cost);
void gm_ModifyHealth(int id, int amount);
int ai_SelectDrohenTarget(char* e, void* a, void* b);
int aip_ExecDrohen(int actor, int unused_request, int target_request);
int aip_ExecAnschwaerzen(char*, int, int);
/* SIZE 0x18 */
int ai_SelectPrivTarget(int forwarded_arg, int entity, int unused, void* a, void* b);
float gm_GetCityStatsSummary(void* p);
int gm_GetGuildHall(int);
int gm_SumQueryEntryValues(int, unsigned char);
extern int gm_GenerateLoanOffers(char*, short*, int, int*);
int gm_GetRangeStatId(int, int);
void cm_RequestRegularsTableAction(Small3i* actor);
int ai_EvalRecipePriceRatios(Calc*);
int amt_CanUpgradeBuildingTier2(char* e);
void gm_ExecZunftAufruhr(int, int*);
int amt_CollectOfficeSlotsByGroup(int k, int max, void* out);
int amt_CheckHighOfficeEligibility(char* e);
void amt_HandleOfficeAction(int, int*);
void gm_CalcStudiumOffers(char* actor_entity, STUDIUM_OFFER* offers);
int ai_StartBetriebBauen();
int ai_StartBeatUp();
int ai_StartBuergermeisterKerker();
int ai_StartBaumeister();

#if defined(REBREW_GOLDDETL)
int CheckGameDisc(void);
#endif

int ai_StartUseObjectMilitary(int methodKindArg, char* e, int busy, Pos* out1, Pos* out2);
char str_NACHRICHTEN_HS_22[] = "_NACHRICHTEN_HS_22";

/* ADDRESS: GOLDTL 0x00495890 */
/* ADDRESS: GOLDDETL 0x00484350 */
/* ADDRESS: GOLDDE 0x00495ee0 */
void ai_RollNpcActionFlags(void)
{
	int flags;
	int i;

	flags = 1;
	for (i = 0; i < 768; i++) {
		if (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_type != 3) {
			continue;
		}
		flags |= gm_RandomMod(2) ? 2 : 0;
		flags |= gm_RandomMod(3) ? 4 : 0;
		flags |= gm_RandomMod(3) ? 8 : 0;
		flags |= gm_RandomMod(2) ? 0x10 : 0;
		cm_BeginPacketFieldDelta(
			(char*) ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]),
			((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_id
		);
		cm_AppendPacketFieldDelta(4, 1, 0x1e8, &flags);
		cm_RequestChangeAttribute();
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00495950 */
void am_InitDummyMethodsNoop(void)
{
}

#endif
/* ADDRESS: GOLD 0x00495f90 */
/* ADDRESS: GOLDTL 0x00495960 */
/* ADDRESS: GOLDDETL 0x00484410 */
/* ADDRESS: GOLDDE 0x00495fa0 */
int am_StartDummyRechtschaffenheit(int hasTarget, int unusedParam, int phaseFlag)
{
	if (hasTarget != 0) {
		return 0;
	}
	return (phaseFlag != 0) ? 0 : 6;
}

/* ADDRESS: GOLDTL 0x00495980 */
/* ADDRESS: GOLDDETL 0x00484430 */
/* ADDRESS: GOLD 0x00495fb0 */
/* ADDRESS: GOLDDE 0x00495fc0 */
int am_RunDummyRechtschaffenheit(void)
{
	return 6;
}

/* ADDRESS: GOLD 0x00495fc0 */
/* ADDRESS: GOLDTL 0x00495990 */
/* ADDRESS: GOLDDETL 0x00484440 */
/* ADDRESS: GOLDDE 0x00495fd0 */
int am_StartDummySicherheit(int actorKind, int unused, int busy)
{
	if (actorKind != 0) {
		return 0;
	}
	return (busy != 0) ? 0 : 7;
}

/* ADDRESS: GOLDTL 0x004959b0 */
/* ADDRESS: GOLDDETL 0x00484460 */
/* ADDRESS: GOLD 0x00495fe0 */
/* ADDRESS: GOLDDE 0x00495ff0 */
int am_RunDummySicherheit(void)
{
	return 7;
}

/* ADDRESS: GOLD 0x00495ff0 */
/* ADDRESS: GOLDTL 0x004959c0 */
/* ADDRESS: GOLDDETL 0x00484470 */
/* ADDRESS: GOLDDE 0x00496000 */
int ai_StartDummyFortpflanzung(int action, int entity, int phase)
{
	if (action != 0) {
		return 0;
	}
	return (phase != 0) ? 0 : 8;
}

/* ADDRESS: GOLDTL 0x004959e0 */
/* ADDRESS: GOLDDETL 0x00484490 */
/* ADDRESS: GOLD 0x00496010 */
/* ADDRESS: GOLDDE 0x00496020 */
int am_RunDummyFortpflanzung(void)
{
	return 8;
}

/* Inferred name. */
/* ADDRESS: GOLDDETL 0x004844a0 */
/* ADDRESS: GOLDDE 0x00496030 */
int ai_PlanMethodUnversehrtheit(int cmd, int dummy, char* result)
{
	if (cmd != 0) {
		return 0;
	}
	return result == (char*) 0x0;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00495a10 */
int cm_RunDummyUnversehrtheit(void)
{
	return 1;
}

#endif
/* ADDRESS: GOLD 0x00496040 */
/* ADDRESS: GOLDTL 0x00495a20 */
/* ADDRESS: GOLDDETL 0x004844c0 */
/* ADDRESS: GOLDDE 0x00496050 */
int ai_StartDummyBeruf(int action_kind, int unused_entity, int busy)
{
	if (action_kind != 0) {
		return 0;
	}
	return (busy != 0) ? 0 : 2;
}

/* ADDRESS: GOLDTL 0x00495a40 */
/* ADDRESS: GOLDDETL 0x004844e0 */
/* ADDRESS: GOLD 0x00496060 */
/* ADDRESS: GOLDDE 0x00496070 */
int cm_RunDummyBeruf(void)
{
	return 2;
}

/* ADDRESS: GOLD 0x00496070 */
/* ADDRESS: GOLDTL 0x00495a50 */
/* ADDRESS: GOLDDETL 0x004844f0 */
/* ADDRESS: GOLDDE 0x00496080 */
int ai_StartDummyVergnuegen(int mode, int unused, int flag)
{
	if (mode != 0) {
		return 0;
	}
	return (flag != 0) ? 0 : 3;
}

/* ADDRESS: GOLDTL 0x00495a70 */
/* ADDRESS: GOLDDETL 0x00484510 */
/* ADDRESS: GOLD 0x00496090 */
/* ADDRESS: GOLDDE 0x004960a0 */
int ai_RunDummyVergnuegen(void)
{
	return 3;
}

/* ADDRESS: GOLDTL 0x00495a80 */
/* ADDRESS: GOLDDETL 0x00484520 */
/* ADDRESS: GOLDDE 0x004960b0 */
int ai_StartBildung(int unused, char* actorEntity, int mode, char* out1, char* out2)
{
	int left;
	unsigned int i;
	int sel;
	int r;
	int keep[5];
	int used[5];
	unsigned int weight[5];
	int buf[0x88];
	union {
		struct {
			Out495a80 extra, action;
		} msg;
		struct {
			float ratios[6];
			unsigned int count[6];
		} arr;
	} u;

	(void) unused;
	left = 5;
	keep[0] = 0x3a;
	keep[1] = 0x1a;
	keep[2] = 0x17;
	keep[3] = 0x18;
	keep[4] = 0x19;
	if (mode != 0) {
		return 0;
	}
	if (*(int*) (actorEntity + 0x170) == 0 && actorEntity[2] != 3) {
		u.msg.extra.mode = 0;
		u.msg.extra.f1 = 0;
		u.msg.extra.f2 = 0;
		u.msg.extra.f5 = 0x3f28f5c3;
		u.msg.action.mode = 0;
		u.msg.action.f1 = 0;
		u.msg.action.f2 = 0;
		r = ai_SelectBestMethod(4, *(unsigned short*) actorEntity, 1, &u.msg.extra, &u.msg.action);
		if (r != 0) {
			*(Out495a80*) out1 = u.msg.extra;
			*(Out495a80*) out2 = u.msg.action;
		}
		return r;
	}
	if (he_StartHandlungSearch(2, 2, *(unsigned short*) actorEntity, 0, 0x60) != 0) {
		return 0;
	}
	if (*out1 == 0x0e) {
		int slot;
		float f;

		memset(buf, 0, sizeof(buf));
		i = *(int*) (out1 + 4);
		buf[0] = 1;
		r = gm_CheckPrivilege(keep[i], actorEntity, buf);
		f = (r & 2) ? (-1.0f) : 0.0f;
		if (*(unsigned char*) (actorEntity + i + 0x80) < 0x2a) {
			slot = 1;
		}
		else if (*(unsigned char*) (actorEntity + i + 0x80) < 0x54) {
			slot = 2;
		}
		else if (*(unsigned char*) (actorEntity + i + 0x80) < 0x7e) {
			slot = 4;
		}
		else if (*(unsigned char*) (actorEntity + i + 0x80) < 0xa8) {
			slot = 6;
		}
		else if (*(unsigned char*) (actorEntity + i + 0x80) < 0xd2) {
			slot = 9;
		}
		else {
			slot = 12;
		}
		/* native: fild; fadd; call _ftol (0x64d228) */
		slot = ((float) slot + f);
		if (slot < *(int*) (actorEntity + 0x194)) {
			return 0;
		}
		if ((float) *(unsigned char*) (actorEntity + i + 0x80) == 252.0f) {
			return 0;
		}
		*(int*) (out1 + 0x10) = slot;
		return 4;
	}
	for (i = 0; (unsigned int) i < 5; i++) {
		float f;
		float fv;

		memset(buf, 0, sizeof(buf));
		buf[0] = 1;
		used[i] = 1;
		u.arr.count[i] = gm_GetCitySkillAverage(i);
		if (u.arr.count[i] == 0) {
			u.arr.count[i] = 0xfc;
		}
		r = gm_CheckPrivilege(keep[i], actorEntity, buf);
		f = (r & 2) ? (-1.0f) : 0.0f;
		if (*(unsigned char*) (actorEntity + 0x80 + i) < 0x2a) {
			weight[i] = 1;
		}
		else if (*(unsigned char*) (actorEntity + 0x80 + i) < 0x54) {
			weight[i] = 2;
		}
		else if (*(unsigned char*) (actorEntity + 0x80 + i) < 0x7e) {
			weight[i] = 4;
		}
		else if (*(unsigned char*) (actorEntity + 0x80 + i) < 0xa8) {
			weight[i] = 6;
		}
		else if (*(unsigned char*) (actorEntity + 0x80 + i) < 0xd2) {
			weight[i] = 9;
		}
		else {
			weight[i] = 12;
		}
		/* native: fild qword; fadd; call _ftol (0x64d228) */
		weight[i] = ((float) weight[i] + f);
		if (weight[i] > *(unsigned int*) (actorEntity + 0x194)) {
			used[i] = 0;
			left--;
		}
		else {
			fv = (float) *(unsigned char*) (actorEntity + 0x80 + i);
			if (fv == 252.0f) {
				used[i] = 0;
				left--;
			}
			else {
				u.arr.ratios[i] = fv / (float) u.arr.count[i];
			}
		}
	}
	if (left == 0) {
		return 0;
	}
	sel = gm_RandomMod(5);
	while (used[sel] == 0) {
		sel = (sel + 1) % 5;
	}
	if (actorEntity[2] == 3) {
		if (sel == 4) {
			if ((*(unsigned char*) (actorEntity + 0x1e8) & 4) == 0) {
				return 0;
			}
		}
		else if (sel == 3) {
			if ((*(unsigned char*) (actorEntity + 0x1e8) & 8) == 0) {
				return 0;
			}
		}
		else if (sel == 2) {
			if ((*(unsigned char*) (actorEntity + 0x1e8) & 2) == 0) {
				return 0;
			}
		}
		goto fill;
	}
	if (sel > 1) {
		int slot;

		if (sel == 4) {
			slot = 0x15;
		}
		else {
			slot = (sel == 3) ? 0x17 : 0x14;
		}
		if (gm_QueryEntities(*(int*) (*(char**) (actorEntity + 0x170) + 0x5d), 1, 0, slot) == 0) {
			u.msg.extra.mode = 2;
			u.msg.extra.f1 = slot;
			u.msg.extra.f2 = 1;
			u.msg.extra.f5 = 0x3ee147ae;
			u.msg.action.mode = 4;
			u.msg.action.f1 = *(int*) (*(char**) (actorEntity + 0x170) + 1);
			u.msg.action.f2 = 1;
			r = ai_SelectBestMethod(4, *(unsigned short*) actorEntity, 1, &u.msg.extra, &u.msg.action);
			if (r != 0) {
				*(Out495a80*) out1 = u.msg.extra;
				*(Out495a80*) out2 = u.msg.action;
			}
			return r;
		}
	}
fill:
	*(unsigned char*) out1 = 0x0e;
	*(int*) (out1 + 4) = sel;
	*(int*) (out1 + 0x10) = weight[sel];
	return 4;
}

/* ADDRESS: GOLD 0x004965a0 */
/* ADDRESS: GOLDTL 0x00495f80 */
/* ADDRESS: GOLDDETL 0x00484a20 */
/* ADDRESS: GOLDDE 0x004965b0 */
int ai_RunBildung(int* actor, int* req)
{
	AI_BILDUNG_MSG s;

	cm_RequestModifyHealth(actor[1], -req[4]);
	s.f36 = 1;
	s.f04 = 0x60;
	s.f08 = actor[1];
	s.f0c = -1;
	s.f5a = *((unsigned char*) req + 4);
	cm_SendCopyEntityData(&s);
	return 4;
}

/* ADDRESS: GOLD 0x00496600 */
/* ADDRESS: GOLDTL 0x00495fe0 */
/* ADDRESS: GOLDDETL 0x00484a80 */
/* ADDRESS: GOLDDE 0x00496610 */
int ai_StartBildungBeruf(int unused, char* obj, int busy, int* action_request, int* secondary_request)
{
	struct {
		int second, best, score;
	} indices;
	union {
		struct {
			AI_METHOD_OUT extra, action;
		} msg;
		struct {
			unsigned int values[6];
			float ratios[6];
		} arr;
	} u;
	int sel;
	int best_is_eligible;
	int best_skill_score;
	struct {
		AI_STAT_RECORD stats;
		unsigned int prices[5];
	} skills;
	unsigned int loop;
	int kind;
	int r;
	float bonus;

	struct {
		int privileges[5];
		int eligible[5];
	} checks;
	int frame[0x88];

	(void) unused;
	best_skill_score = 0;

	indices.score = 0;

	checks.privileges[0] = 0x3a;
	checks.privileges[1] = 0x1a;
	checks.privileges[2] = 0x17;
	checks.privileges[3] = 0x18;
	checks.privileges[4] = 0x19;
	if (busy != 0) {
		return 0;
	}
	if (obj[0x164] == 0) {
		u.msg.action.mode = 0xe;
		u.msg.action.f1 = 0;
		u.msg.action.f2 = 0;

		u.msg.extra.mode = 0;
		u.msg.extra.f1 = 0;
		u.msg.extra.f2 = 0;
		r = ai_SelectBestMethod(5, *(unsigned short*) obj, 0, &u.msg.action, &u.msg.extra);
		if (r != 0) {
			*(AI_METHOD_OUT*) action_request = u.msg.action;
			*(AI_METHOD_OUT*) secondary_request = u.msg.extra;
		}
		return r;
	}

	skills.stats = gm_GetStatRecord((unsigned char) obj[0x164]);
	if (*(int*) (obj + 0x170) == 0 && obj[2] != 3) {
		u.msg.action.mode = 0;
		u.msg.action.f1 = 0;
		u.msg.action.f2 = 0;
		u.msg.action.f5 = 0x3f28f5c3;

		u.msg.extra.mode = 0;
		u.msg.extra.f1 = 0;
		u.msg.extra.f2 = 0;
		r = ai_SelectBestMethod(4, *(unsigned short*) obj, 1, &u.msg.action, &u.msg.extra);
		if (r != 0) {
			*(AI_METHOD_OUT*) action_request = u.msg.action;
			*(AI_METHOD_OUT*) secondary_request = u.msg.extra;
		}
		return r;
	}
	r = he_StartHandlungSearch(2, 2, *(unsigned short*) obj, 0, 0x60);
	if (r != 0) {
		return 0;
	}
	indices.best = (unsigned short) gm_RandomMod(5);
	indices.second = (unsigned short) gm_RandomMod(5);
	for (loop = 0; loop < 5; loop++) {
		for (kind = 0; kind < 0x88; kind++) {
			frame[kind] = 0;
		}
		frame[0] = 1;
		if ((int) skills.stats.values[loop] > best_skill_score) {
			if (best_skill_score > 0) {
				indices.second = indices.best;
				indices.score = best_skill_score;
			}
			indices.best = loop;
			best_skill_score = skills.stats.values[loop];
		}
		else if ((int) skills.stats.values[loop] > indices.score) {
			indices.second = loop;
			indices.score = skills.stats.values[loop];
		}
		checks.eligible[loop] = 1;
		u.arr.values[loop] = ((int (*)(int)) gm_GetCitySkillAverage)(loop) & 0xff;
		if (u.arr.values[loop] == 0) {
			u.arr.values[loop] = 0xfc;
		}
		r = gm_CheckPrivilege(checks.privileges[loop], obj, frame);
		if ((r & 2) != 0) {
			bonus = -1.0f;
		}
		else {
			bonus = 0.0f;
		}
		if ((unsigned char) obj[loop + 0x80] < 0x2a) {
			skills.prices[loop] = 1;
		}
		else if ((unsigned char) obj[loop + 0x80] < 0x54) {
			skills.prices[loop] = 2;
		}
		else if ((unsigned char) obj[loop + 0x80] < 0x7e) {
			skills.prices[loop] = 4;
		}
		else if ((unsigned char) obj[loop + 0x80] < 0xa8) {
			skills.prices[loop] = 6;
		}
		else if ((unsigned char) obj[loop + 0x80] < 0xd2) {
			skills.prices[loop] = 9;
		}
		else {
			skills.prices[loop] = 0xc;
		}
		skills.prices[loop] = (skills.prices[loop] + bonus);
		if (skills.prices[loop] > *(unsigned int*) (obj + 0x194)) { /* NOLINT(bugprone-branch-clone) */
			checks.eligible[loop] = 0;
		}
		else if ((float) (unsigned char) obj[loop + 0x80] == 252.0f) {
			checks.eligible[loop] = 0;
		}
		else {
			u.arr.ratios[loop] = (float) (unsigned char) obj[loop + 0x80] / (float) u.arr.values[loop];
		}
	}
	sel = indices.best;
	best_is_eligible = checks.eligible[sel];
	r = checks.eligible[indices.second] + best_is_eligible;
	if (r == 0) {
		u.msg.action.mode = 0xf;
		u.msg.action.f1 = 0;
		u.msg.action.f2 = 0;
		u.msg.extra.mode = 0;
		u.msg.extra.f1 = 0;
		u.msg.extra.f2 = 0;
		r = ai_SelectBestMethod(5, *(unsigned short*) obj, 0, &u.msg.action, &u.msg.extra);
		if (r != 0) {
			*(AI_METHOD_OUT*) action_request = u.msg.action;
			*(AI_METHOD_OUT*) secondary_request = u.msg.extra;
		}
		return r;
	}
	if (r != 0) {
		if (r == 2) {
			if (gm_RandomMod(r) == 0) {
				sel = indices.second;
			}
		}
		else {
			if (best_is_eligible == 0) {
				sel = indices.second;
			}
		}
		if (obj[2] == 3) {
			if (sel == 4 && (obj[0x1e8] & 4) == 0) { /* NOLINT(bugprone-branch-clone) */
				return 0;
			}
			else if (sel == 3 && (obj[0x1e8] & 8) == 0) {
				return 0;
			}
			else if (sel == 2 && (obj[0x1e8] & 2) == 0) {
				return 0;
			}
		}
		else if (sel > 1) {
			if (sel == 4) {
				kind = 0x15;
			}
			else {
				kind = (sel == 3) ? 0x17 : 0x14;
			}
			r = (int) gm_QueryEntities(*(int*) (*(int*) (obj + 0x170) + 0x5d), 1, 0, kind);
			if (r == 0) {
				u.msg.action.mode = 2;
				u.msg.action.f1 = kind;
				u.msg.action.f2 = 1;
				u.msg.action.f5 = 0x3ee147ae;

				u.msg.extra.mode = 4;
				u.msg.extra.f1 = *(int*) (*(int*) (obj + 0x170) + 1);
				u.msg.extra.f2 = 1;
				r = ai_SelectBestMethod(5, *(unsigned short*) obj, 1, &u.msg.action, &u.msg.extra);
				if (r != 0) {
					*(AI_METHOD_OUT*) action_request = u.msg.action;
					*(AI_METHOD_OUT*) secondary_request = u.msg.extra;
				}
				return r;
			}
		}
	}
	*(unsigned char*) action_request = 0xe;
	action_request[1] = sel;
	action_request[4] = skills.prices[sel];
	return 5;
}

/* ADDRESS: GOLD 0x00496aa0 */
/* ADDRESS: GOLDTL 0x00496480 */
/* ADDRESS: GOLDDETL 0x00484f20 */
/* ADDRESS: GOLDDE 0x00496ab0 */
int ai_RunBildungBeruf(int* actor, unsigned char* action_request)
{
	char entity_update_message[0xf8];

	cm_RequestModifyHealth(actor[1], -(int) (*(unsigned int*) (action_request + 0x10)));
	((HE_MESSAGE_HEADER*) entity_update_message)->f_8.u32 = actor[1];
	((HE_MESSAGE_HEADER*) entity_update_message)->f_c.u32 = actor[1];
	entity_update_message[0x36] = 1;
	entity_update_message[0x04] = 0x60;
	entity_update_message[0x5a] = action_request[4];
	cm_SendCopyEntityData(entity_update_message);
	return 5;
}

/* ADDRESS: GOLDTL 0x004964e0 */
/* ADDRESS: GOLD 0x00496b00 */
/* ADDRESS: GOLDDETL 0x00484f80 */
/* ADDRESS: GOLDDE 0x00496b10 */
int ai_ScoreBestechung(
	float* firstScore,
	float* secondScore,
	int idx,
	Actor* actor,
	int busy,
	char* firstResult,
	int* secondResult
)
{
	AM_METHOD* method;
	Entry* entry;
	char* sv[3];
	char* chosen;
	float fv[3];
	float best;
	int bi;
	int i;
	int v;
	int w;
	GM_LAW_ENTRY rec;

	if (busy != 0) {
		*firstScore = -1e30f;
		*secondScore = -1e30f;
		return 0;
	}
	*firstScore = 0.0f;
	*secondScore = 0.0f;
	method = &ai_method_Tables.am_Methods[idx];
	if (actor->f168 != 0) {
		goto calc;
	}
	if (actor->kind166 != 0xd) {
		v = gm_RichterKatholisch != 0 ? *(int*) (gm_RichterKatholisch + 4) : -1;
		w = gm_RichterEvangelisch != 0 ? *(int*) (gm_RichterEvangelisch + 4) : -1;
		for (entry = (Entry*) ((char* (*)(int, int, int) ) he_StartHandlungSearch)(1, 0, 0x2c); entry != 0;
			 entry = (Entry*) he_fn_Handlung()) {
			if (entry->id != actor->id4) {
				continue;
			}
			if (entry->val == v || entry->val == w) {
				break;
			}
			fv[0] = 100.0f;
			fv[1] = 100.0f;
			fv[2] = 100.0f;
			best = 100.0f;
			bi = -1;
			sv[0] = gm_LookupEntityRecordById(entry->val);
			sv[1] = gm_LookupEntityRecordById(entry->ref1);
			sv[2] = gm_LookupEntityRecordById(entry->ref2);
			if (sv[0] != 0 && sv[0] != ai_FeudTargetEntity) {
				fv[0] = gm_CalcEntityFavor(actor->w0, *(unsigned short*) sv[0], 1);
			}
			if (sv[1] != 0 && sv[1] != ai_FeudTargetEntity) {
				fv[1] = gm_CalcEntityFavor(actor->w0, *(unsigned short*) sv[1], 1);
			}
			if (sv[2] != 0 && sv[2] != ai_FeudTargetEntity) {
				fv[2] = gm_CalcEntityFavor(actor->w0, *(unsigned short*) sv[2], 1);
			}
			for (i = 0; i < 3; i++) {
				if (fv[i] < best) {
					best = fv[i];
					bi = i;
				}
			}
			if (bi != -1) {
				chosen = sv[bi];
				firstResult[0] = 7;
				*(int*) (firstResult + 4) = *(int*) (chosen + 4);
				*(int*) (firstResult + 8) = 1;
				goto calc;
			}
			goto fallback;
		}
	}
fallback:
	gm_GetLawEntry(0x10, &rec);
	if (rec.value != 0) {
		return ai_ComputeActionScore(firstScore, secondScore, idx, (char*) actor, &rec);
	}
	return ai_ComputeBaseActionScore(firstScore, secondScore, idx, actor, 0, firstResult, secondResult);
calc:
	for (i = 0; i < 4; i++) {
		if (method->effects[i].value > 0.0f) {
			*firstScore += method->effects[i].type == actor->current_drive_id
							   ? ((const ENTITY_RECORD*) actor)->drives[method->effects[i].type].score *
									 method->effects[i].value * 0.02f
							   : ((const ENTITY_RECORD*) actor)->drives[method->effects[i].type].score *
									 method->effects[i].value * 0.01f;
		}
		if (method->other_effects[i].value > 0.0f) {
			*secondScore += method->other_effects[i].type == actor->current_drive_id
								? ((const ENTITY_RECORD*) actor)->drives[method->other_effects[i].type].score *
									  method->other_effects[i].value * 0.02f
								: ((const ENTITY_RECORD*) actor)->drives[method->other_effects[i].type].score *
									  method->other_effects[i].value * 0.01f;
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x00496810 */
/* ADDRESS: GOLD 0x00496e30 */
/* ADDRESS: GOLDDETL 0x004852b0 */
/* ADDRESS: GOLDDE 0x00496e40 */
int ai_StartBestechung(int targetSlot, short* ent, int mode, Cmd* out1, Cmd* out2, int extra)
{
	Cmd c1;
	Cmd c2;
	unsigned char* list[6];
	unsigned char* e;
	int count;
	int best;
	int i;
	int r;
	int upper;
	int chosen;
	float value;
	int strength;

	(void) extra;
	if (mode != 0) {
		return 0;
	}
	if (*(int*) ((char*) ent + 0x170) == 0 && *((char*) ent + 2) != 3) {
		c1.kind = 0;
		c1.f1 = 0;
		c1.f2 = 0;
		c1.f5 = 0x3f28f5c3;
		c2.kind = 0;
		c2.f1 = 0;
		c2.f2 = 0;
		r = ai_SelectBestMethod(9, *(unsigned short*) ent, 1, &c1, &c2);
		goto sent;
	}
	if ((*(unsigned int*) ((char*) ent + 0x1e8) & 0x400) != 0 &&
		(unsigned short) ((int (*)(unsigned short)) gm_RandomMod)(8) != 0) {
		return 0;
	}
	if (*((char*) ent + 2) == 3) {
		if ((*((unsigned char*) ent + 0x1e8) & 2) == 0) {
			return 0;
		}
	}
	else if (
		((int (*)(int, int, int, int, int))
			 gm_QueryEntities)(*(int*) (*(char**) ((char*) ent + 0x170) + 0x5d), 2, 6, 0, 0x14) == 0
	) {
		c1.kind = 2;
		c1.f1 = 0x14;
		c1.f2 = 1;
		c1.f5 = 0x3e6147ae;
		c2.kind = 4;
		c2.f1 = *(int*) (*(char**) ((char*) ent + 0x170) + 1);
		c2.f2 = 1;
		r = ai_SelectBestMethod(9, *(unsigned short*) ent, 1, &c1, &c2);
		goto sent;
	}
	strength = ((float) gm_GetSeasonTreasury((short*) ent, gm_ActiveTownIndex) * 0.33f);
	if (out1->kind == 0) {
		if (*((unsigned char*) ent + 0x168) != 0) {
			float best_value;
			best = -1;
			best_value = 100.0f;
			count = amt_CollectOfficeCandidates(*((unsigned char*) ent + 0x168), 6, list);
			if (count <= 0) {
				return 0;
			}
			for (i = 0; i < count; i++) {
				if (list[i] != (unsigned char*) ai_FeudTargetEntity) {
					float loop_value;
					if ((loop_value = gm_CalcEntityFavor(*(unsigned short*) ent, *(unsigned short*) list[i], 1)) <
						best_value) {
						best_value = loop_value;
						best = i;
					}
				}
			}
			if (best < 0) {
				return 0;
			}
			e = list[best];
		}
		else {
			unsigned int selFlags;
			unsigned int selId;
			if ((*(unsigned int*) ((char*) ent + 0x1cc) & 0x1c000) != 0) {
				return 0;
			}
			selFlags = 0x10000500;
			if (ai_SelectRankedCandidates(
					(unsigned short*) ent,
					1,
					(unsigned int*) &selFlags,
					0.0f,
					(float) (unsigned short) ((int (*)(unsigned short)) gm_RandomMod)(0x19) + 10.0,
					(unsigned short*) &selId
				) == 0) {
				return 0;
			}
			e = (unsigned char*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
				*(unsigned short*) &selId * 0x21c;
		}
		if (e == 0) {
			return 0;
		}
		out1->kind = 7;
		out1->f1 = *(int*) (e + 4);
		out1->f2 = 1;
		if ((float) abs(gm_CalcPersonWealth(*(unsigned short*) ent) + gm_CalcPersonWealth(*(unsigned short*) e)) *
				0.0007843137f >
			1600.0f) {
			value =
				(float) abs(gm_CalcPersonWealth(*(unsigned short*) ent) + gm_CalcPersonWealth(*(unsigned short*) e)) *
				0.0007843137f;
		}
		else {
			value = 1600.0f;
		}
		count = value;
		if (count > strength) {
			return 0;
		}
		upper = strength;
		if (strength >= count + 320000) {
			upper = count + 320000;
		}
		out2->kind = 0x12;
		out2->f1 = 0;
		chosen = (gm_RandomFloat01() * (upper - count) + count);
		out2->f2 = chosen;
		out2->f4 =
			((float) (unsigned int) chosen * 500.0f /
			 (float) (gm_CalcPersonWealth(*(unsigned short*) ent) + gm_CalcPersonWealth(*(unsigned short*) e)));
		return 9;
	}
	if (out1->kind != 7) {
		return 0;
	}
	e = gm_LookupEntityRecordById(out1->f1);
	if (e == 0 || e == (unsigned char*) ai_FeudTargetEntity) {
		return 0;
	}
	value = (float) strength * 0.01f;
	if (!(value > 3200.0f)) {
		value = 3200.0f;
	}
	upper = value;
	value = ((float) strength * 0.15f < 160000.0f) ? (float) strength * 0.15f : 160000.0f;
	out2->kind = 0x12;
	out2->f1 = 0;
	chosen = (gm_RandomFloat01() * ((int) value - upper) + upper);
	out2->f2 = chosen;
	out2->f4 =
		((float) (unsigned int) chosen * 500.0f /
		 (float) (gm_CalcPersonWealth(*(unsigned short*) ent) + gm_CalcPersonWealth(*(unsigned short*) e)));
	return 9;

sent:
	if (r != 0) {
		*out1 = c1;
		*out2 = c2;
	}
	return r;
}

/* ADDRESS: GOLD 0x004972c0 */
/* ADDRESS: GOLDTL 0x00496ca0 */
/* ADDRESS: GOLDDETL 0x00485740 */
/* ADDRESS: GOLDDE 0x004972d0 */
int ai_RunBestechung(int obj, char* target_desc, int bribe_data)
{
	char buf[0x400];
	int v;
	int r;
	float f;
	ENTITY_SLOT* e;

	if (*target_desc != 7) {
		return 0;
	}
	if (*(char*) bribe_data != 0x12) {
		return 0;
	}
	e = gm_LookupEntityRecordById(*(int*) (target_desc + 4));
	if (e == 0) {
		return 0;
	}
	cm_RequestMoveCredits(
		e->entity_id.s32,
		*(int*) ((char*) obj + 4),
		gm_ActiveTownIndex,
		*(int*) ((char*) bribe_data + 8)
	);
	if (*(int*) ((char*) obj + 0x1cc) & 0x800) {
		f = 6.0f;
	}
	else {
		f = 4.0f;
	}
	v = *(int*) ((char*) bribe_data + 0x10) + 1;
	r = (v * f);
	cm_RequestCopyEntityData(*(int*) ((char*) obj + 4), e->entity_id.s32, r, 1);
	cm_RequestChangeBits(*(int*) ((char*) obj + 4), 0x1e8, 4, 0x400, 0);
	if (e->entity_state.c == 6 || e->entity_state.c == 7) {
		io_FormatTextBuffer(buf, 0x1751, *(unsigned short*) obj, *(int*) ((char*) bribe_data + 8));
		he_PostEntityMessage(e->entity_id.s32, -1, buf, 0, 0x5fb, str_NACHRICHTEN_HS_22);
	}
	return 9;
}

/* ADDRESS: GOLD 0x004973e0 */
/* ADDRESS: GOLDTL 0x00496dc0 */
/* ADDRESS: GOLDDETL 0x00485860 */
/* ADDRESS: GOLDDE 0x004973f0 */
int ai_ScoreAmtsbewerbung(
	float* o1,
	float* o2,
	int actionIdx,
	unsigned char* entity,
	int skip,
	int* firstResult,
	int* secondResult
)
{
	float scale;

	if (skip) {
		*o1 = -1.0e30f;
		*o2 = -1.0e30f;
		return 0;
	}
	*o1 = 0;
	*o2 = 0;
	if (entity[0x167] && !entity[0x166]) {
		scale = 10.0f;
	}
	else {
		scale = 1.0f;
	}
	ai_ComputeBaseActionScore(o1, o2, actionIdx, entity, 0, firstResult, secondResult);
	*o1 = scale * *o1;
	*o2 = scale * *o2;
	return 1;
}

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x00496e60 */
/* ADDRESS: GOLD 0x00497480 */
/* ADDRESS: GOLDDETL 0x00485900 */
/* ADDRESS: GOLDDE 0x00497490 */
int ai_StartAmtsbewerbung(int actorKind, char* actor, int busy, Msg* out1, Msg* out2)
{
	struct {
		OFFICE_PICK office_candidates[2];
		Msg privilege_request;
		Msg method_request;
	} selection;
	int selection_result;
	int office_type;

	if (busy) {
		return 0;
	}
	if (*(unsigned char*) (actor + 0xd) < 2) {
		char* entity = actor;
		selection.method_request.type = 0xd;
		selection.method_request.a = 2;
		selection.method_request.b = 1;
		selection.method_request.f = 0.44f;
		busy = sizeof(selection.privilege_request);
		actor = (char*) &selection.privilege_request;
		/* Native fill core at 0x496ea7-0x496ec7. */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (actor);
			int fill_len_ = (int) (busy);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, actor       ; edi = destination
			mov ebx, busy        ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
		selection_result = ai_SelectBestMethod(
			10,
			*(unsigned short*) entity,
			1,
			&selection.method_request,
			&selection.privilege_request
		);
		if (selection_result) {
			*out1 = selection.method_request;
			*out2 = selection.privilege_request;
		}
		return selection_result;
	}
	if ((*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) < 0xd) {
		return 0;
	}
	if (*(unsigned char*) (actor + 0x168)) {
		return 0;
	}
	if (gm_EstimateEntityDeathAge(actor) - *(unsigned short*) (actor + 0xa) < 3) {
		return 0;
	}
	selection_result = amt_SelectOfficeCandidates(actor, 2, selection.office_candidates);
	if (selection_result == 0) {
		if (gm_RandomMod(4) != 0) {
			return 0;
		}
		selection.privilege_request.type = 0x10;
		selection.privilege_request.a = 0x12;
		selection.privilege_request.b = 0;
		if (ai_SelectPrivilegeAction(
				actorKind,
				(int) actor,
				0,
				&selection.privilege_request,
				&selection.method_request
			)) {
			*out1 = selection.privilege_request;
			*out2 = selection.method_request;
			return 0x27;
		}
	}
	else {
		office_type = selection.office_candidates[gm_RandomMod(selection_result)].type;
		if (office_type != 0 && office_type <= 0x1b) {
			out1->a = office_type;
			out1->type = 10;
			return 10;
		}
	}
	return 0;
}
#pragma optimize("", on)

/* ADDRESS: GOLDDETL 0x00485aa0 */
/* ADDRESS: GOLDDE 0x00497630 */
int ai_RunAmtsbewerbung(int entity, char* request)
{
	if (*request != 0xa) {
		return 0;
	}
	return amt_ApplyForOffice((char*) entity, *(int*) (request + 4)) != 0 ? 0xa : 0;
}

/* ADDRESS: GOLDTL 0x00497030 */
/* ADDRESS: GOLDDETL 0x00485ad0 */
/* ADDRESS: GOLDDE 0x00497660 */
int ai_StartBuyObjekt(int actionKind, int unused, int argCount, char* itemCmd, char* targetCmd)
{
	OBJECT_INSTANCE* rec;
	BUILDING_RECORD* ent;
	unsigned char* tbl;
	unsigned int id;
	OBJECT_PROTOTYPE* op;
	int i;
	int owner;
	char* bld;

	if (argCount != 1) {
		return 0;
	}
	if (*itemCmd != 2) {
		return 0;
	}
	id = *(unsigned int*) (itemCmd + 4);
	if ((*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id].value_040) != 0) {
		return 0;
	}
	if ((*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id].kind) == 2) {
		return 0;
	}
	rec = 0;
	ent = 0;
	owner = 0;
	if (*targetCmd == 1) {
		rec = gm_FindRecordById(*(unsigned int*) (targetCmd + 4));
		if (rec == 0) {
			return 0;
		}
		op = &((OBJECT_PROTOTYPE*) lpObjektePROT)[rec->type.u16];
		if (op->kind != 2 && op->kind != 6) {
			goto done;
		}
		if (gm_QueryEntities(rec->children, 1, 0, *(unsigned int*) (itemCmd + 4)) != 0) {
			return 0;
		}
		ent = gm_SearchTable67(rec->parent_entity_id.u32);
		if (ent == 0) {
			return 0;
		}
		tbl =
			(unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[(unsigned int) ent->type.u8];
		i = 0;
		for (; i < ((BUILDING_PROTOTYPE*) tbl)->component_count; i++) {
			if ((unsigned short) (*(unsigned short*) (tbl + 0x23 + i * 2) & 0x7fff) == rec->type.u16) {
				break;
			}
		}
		if (i >= ((BUILDING_PROTOTYPE*) tbl)->component_count) {
			return 0;
		}
		for (i++; i < ((BUILDING_PROTOTYPE*) tbl)->component_count; i++) {
			if ((*(unsigned short*) (tbl + 0x23 + i * 2) & 0x7fff) == *(unsigned int*) (itemCmd + 4)) {
				break;
			}
		}
		if (i >= ((BUILDING_PROTOTYPE*) tbl)->component_count) {
			return 0;
		}
		if (*(unsigned short*) (tbl + i * 4 + 0xa3) != 0) {
			if (gm_QueryEntities(rec->children, 1, 0, (unsigned int) *(unsigned short*) (tbl + i * 4 + 0xa3)) == 0) {
				return 0;
			}
		}
		if (*(unsigned short*) (tbl + i * 4 + 0xa5) != 0) {
			if (gm_QueryEntities(rec->children, 1, 0, (unsigned int) *(unsigned short*) (tbl + i * 4 + 0xa5)) == 0) {
				return 0;
			}
		}
	}
	else if (*targetCmd == 4) {
		ent = gm_SearchTable67(*(unsigned int*) (targetCmd + 4));
		if (ent == 0) {
			return 0;
		}
		if (gm_QueryEntities(ent->object_list_head.s32, 1, 0, *(unsigned int*) (itemCmd + 4)) != 0) {
			return 0;
		}
		tbl =
			(unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[(unsigned int) ent->type.u8];
		i = 0;
		for (; i < ((BUILDING_PROTOTYPE*) tbl)->component_count; i++) {
			if ((*(unsigned short*) (tbl + 0x23 + i * 2) & 0x7fff) == *(unsigned int*) (itemCmd + 4)) {
				break;
			}
		}
		if (i >= ((BUILDING_PROTOTYPE*) tbl)->component_count) {
			return 0;
		}
		if (*(unsigned short*) (tbl + i * 4 + 0xa3) != 0) {
			if (gm_QueryEntities(
					ent->object_list_head.s32,
					1,
					0,
					(unsigned int) *(unsigned short*) (tbl + i * 4 + 0xa3)
				) == 0) {
				return 0;
			}
		}
		if (*(unsigned short*) (tbl + i * 4 + 0xa5) != 0) {
			if (gm_QueryEntities(
					ent->object_list_head.s32,
					1,
					0,
					(unsigned int) *(unsigned short*) (tbl + i * 4 + 0xa5)
				) == 0) {
				return 0;
			}
		}
	}
	else if (*targetCmd == 7) {
		owner = (int) gm_LookupEntityRecordById(*(unsigned int*) (targetCmd + 4));
		if (owner == 0) {
			return 0;
		}
	}
	else {
		return 0;
	}
done:
	if (actionKind != 0x39) {
		if (rec != 0) {
			bld = (char*) gm_ResolveEntityOwnerBuilding((short*) rec);
		}
		else if (ent != 0) {
			if (ent->slot_index.u16 == 0xffff) {
				return 0;
			}
			bld = (char*) ((unsigned int) ent->slot_index.u16 * 0x21c +
						   ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable)));
		}
		else {
			if (owner == 0) {
				return 0;
			}
			bld = (char*) owner;
		}
		if (bld == 0) {
			return 0;
		}
		i = gm_GetSeasonTreasury((short*) bld, gm_ActiveTownIndex);
		*(int*) (itemCmd + 0x10) = 0;
	}
	else {
		i = *(int*) (targetCmd + 0x10);
		*(int*) (itemCmd + 0x10) = 0x39;
	}
	if (*(float*) (itemCmd + 0x14) > 0.0f && *(float*) (itemCmd + 0x14) < 1.0f) {
		i = ((float) i * *(float*) (itemCmd + 0x14));
	}
	return ((i < (int) gm_GetSeasonPrice(*(int*) (itemCmd + 4), gm_ActiveTownIndex)) - 1U) & 0xb;
}

/* ADDRESS: GOLDTL 0x004973a0 */
/* ADDRESS: GOLDDETL 0x00485e40 */
/* ADDRESS: GOLDDE 0x004979d0 */
int ai_RunBuyObject(int unused, Msg* m, Msg* ev)
{
	char* r;
	OBJECT_INSTANCE* home;
	int id;
	int n;

	id = -1;
	if (ev->type == 1) {
		r = gm_FindRecordById(ev->a);
		if (r == 0) {
			return 0;
		}
		id = *(int*) (r + 2);
	}
	else if (ev->type == 4) {
		r = gm_SearchTable67(ev->a);
		if (r == 0) {
			return 0;
		}
		id = *(int*) (r + 1);
	}
	else if (ev->type == 7) {
		r = gm_LookupEntityRecordById(ev->a);
		if (r == 0) {
			return 0;
		}
		id = *(int*) (r + 4);
	}
	if (id == -1) {
		return 0;
	}
	if (m->type != 2) {
		return 0;
	}
	if (m->d == 0x39) {
		n = gm_GetSeasonPrice(m->a, gm_ActiveTownIndex);
		gm_ResolveEntityById(0, (void**) (&home), 0, m->c);
		if (home == 0) {
			return 0;
		}
		cm_RequestMoveCredits(-1, home->entity_id.s32, gm_ActiveTownIndex, n);
		cm_SendSellObjekt(id, -1, m->a, m->b, gm_ActiveTownIndex, 0);
		return 0x39;
	}
	cm_SendSellObjekt(id, -1, m->a, m->b, gm_ActiveTownIndex, gm_GetSeasonPrice(m->a, gm_ActiveTownIndex));
	return 0xb;
}

/* ADDRESS: GOLDTL 0x004974c0 */
int am_StartBuyObjektAP(void)
{
	return 0;
}

/* ADDRESS: GOLDTL 0x004974d0 */
int am_RunBuyObjektAP(void)
{
	return 0;
}

/* ADDRESS: GOLDTL 0x004974e0 */
/* ADDRESS: GOLDDETL 0x00485f60 */
/* ADDRESS: GOLDDE 0x00497af0 */
/* ADDRESS: GOLD 0x00497ae0 */
int ai_StartRaumKaufen(int unused, char* entity, int mode, char* itemReq, char* bldReq)
{
	BUILDING_RECORD* building;
	int amount;
	unsigned short* ent;
	int i;
	char* slot;
	BUILDING_LIMIT_VIEW* limit;

	if (entity[2] == 3) {
		return 0;
	}
	if (mode != 1) {
		return 0;
	}
	if (itemReq[0] != 2) {
		return 0;
	}
	if ((*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(int*) (itemReq + 4)].kind) != 2) {
		return 0;
	}
	if (bldReq[0] != 4) {
		return 0;
	}
	building = gm_SearchTable67(*(int*) (bldReq + 4));
	if (building == 0) {
		return 0;
	}
	if (building->slot_index.u16 == 0xffff) {
		return 0;
	}
	slot = &spiel_ActorSlots.gm_EntitySlotTable[building->slot_index.u16 * 0x21c];
	amount = gm_GetSeasonTreasury((short*) slot, gm_ActiveTownIndex);
	if (*(float*) (itemReq + 0x14) > 0.0f && *(float*) (itemReq + 0x14) < 1.0f) {
		amount = ((float) amount * *(float*) (itemReq + 0x14));
	}
	if (amount < (int) gm_GetSeasonPrice(*(int*) (itemReq + 4), gm_ActiveTownIndex)) {
		return 0;
	}
	i = 0;
	limit = &((BUILDING_LIMIT_VIEW*) gm_QueryBaseRegistry.lpGebaeudePROT)[building->type.u8];
	ent = gm_QueryEntities(building->object_list_head.s32, 1, 4, 2);
	while (ent != 0) {
		if (*ent != 0xfd) {
			i++;
		}
		ent = (unsigned short*) gm_NextEntityQueryMatch();
	}
	if (i >= limit->x21) {
		return 0;
	}
	ent = (unsigned short*) he_StartHandlungSearch(2, 0, 0x1f, 3, building->entity_id.s32);
	while (ent != 0) {
		i++;
		ent = (unsigned short*) he_fn_Handlung();
	}
	return i < limit->x21 ? 0xe : 0;
}

/* ADDRESS: GOLD 0x00497c70 */
/* ADDRESS: GOLDTL 0x00497670 */
/* ADDRESS: GOLDDETL 0x004860f0 */
/* ADDRESS: GOLDDE 0x00497c80 */
int ai_RunRaumKaufen(int unused, char* it, char* x)
{
	BUILDING_RECORD* t;

	t = gm_SearchTable67(*(int*) (x + 4));
	if (!t) {
		return 0;
	}
	if (it[0] != 2) {
		return 0;
	}
	cm_SendSellObjekt(
		t->entity_id.s32,
		-1,
		*(int*) (it + 4),
		*(int*) (it + 8),
		gm_ActiveTownIndex,
		gm_GetSeasonPrice(*(int*) (it + 4), gm_ActiveTownIndex)
	);
	return 0xe;
}

/* The inventory entry also holds a second function at 0x4978d0 (180 bytes). */
/* ADDRESS: GOLD 0x00497ce0 */
/* ADDRESS: GOLDTL 0x004976e0 */
/* ADDRESS: GOLDDETL 0x00486160 */
/* ADDRESS: GOLDDE 0x00497cf0 */
int ai_StartRepairBuilding(int unused, char* entity, int unused2, char* repair_request, char* treasury_request)
{
	int minv;
	char* selected_building;
	char* building;
	int i;
	int kind;
	float repair_budget;
	float repair_cost;

	if (repair_request[0] == 0) {
		minv = gm_RandomMod(0x24) + 0x23;
		selected_building = 0;
		building = ((char*) spiel_BuildingStateData.lpGebaeudeINST);
		for (i = 0; i < 0x100; i++) {
			if (building[0] != 0 && *(unsigned short*) (building + 0x25) == *(unsigned short*) entity &&
				!(building[0x5a] & 0x45) &&
				((1
				  << ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) building].category) &
				 0x7c43b4) &&
				building[0x5c] < minv) {
				minv = building[0x5c];
				selected_building = building;
			}
			building += 0xa9;
		}
		if (selected_building != 0) {
			repair_budget = gm_GetSeasonTreasury((short*) entity, gm_ActiveTownIndex) * 0.95f;
			kind = minv < 50 ? 50 : 30;
			repair_cost = (gm_CalcBuildingRepairCost(selected_building, kind));
			if (repair_cost != 0.0f && !(repair_cost > repair_budget)) {
				repair_request[0] = 4;
				*(int*) (repair_request + 4) = *(int*) (selected_building + 1);
				*(int*) (repair_request + 8) = 1;
				*(int*) (repair_request + 0x10) = kind;
				*(float*) (repair_request + 0x14) = repair_cost;
				treasury_request[0] = 7;
				*(int*) (treasury_request + 4) = *(int*) (entity + 4);
				*(int*) (treasury_request + 8) = repair_budget;
				*(int*) (treasury_request + 0x10) = 1;
				return 0xf;
			}
		}
	}
	else if (repair_request[0] == 4) {
		building = ((char*) spiel_BuildingStateData.lpGebaeudeINST);
		for (i = 0; i < 0x100; i++, building += 0xa9) {
			if (building[0] != 0 && *(int*) (building + 1) == *(int*) (repair_request + 4)) {
				if (building[0x5a] & 5) {
					return 0;
				}
				repair_cost = (gm_CalcBuildingRepairCost(building, *(int*) (repair_request + 0x10)));
				if (repair_cost != 0.0f && !(repair_cost > *(unsigned int*) (treasury_request + 8))) {
					*(float*) (repair_request + 0x14) = repair_cost;
					return 0xf;
				}
				return 0;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x00497ed0 */
/* ADDRESS: GOLDTL 0x004978d0 */
/* ADDRESS: GOLDDETL 0x00486350 */
/* ADDRESS: GOLDDE 0x00497ee0 */
int ai_RunRepairBuilding(char* entity, char* repair_request, char* treasury_request)
{
	char msg[0xf8];
	ENTITY_TABLE_ENTRY* entry;

	memset(msg, 0, sizeof(msg));
	msg[4] = 0x1c;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (entity + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	msg[0x36] = 1;
	*(int*) (msg + 0x58) = *(int*) (repair_request + 4);
	*(int*) (msg + 0x5c) = *(int*) (repair_request + 0x10);
	cm_SendLogAction((int) "renovieren");
	cm_RequestMoveCredits(-1, *(int*) (treasury_request + 4), gm_ActiveTownIndex, (*(float*) (repair_request + 0x14)));
	cm_SendCopyEntityData(msg);
	cm_SendTraceEnd((int) "renovieren");
	entry = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(entity);
	if (entry != 0) {
		entry->f_44 = entry->f_44 + *(float*) (repair_request + 0x14);
	}
	return 0xf;
}

/* ADDRESS: GOLDTL 0x00497990 */
/* ADDRESS: GOLDDETL 0x00486410 */
/* ADDRESS: GOLDDE 0x00497fa0 */
int ai_StartWohnsitzKaufen(int unusedParam, char* entityRec, int phaseFlag, char* decisionMsg, int secondaryMsg)
{
	int A;
	int v;
	int w;
	int i;
	unsigned char* e;
	HE_ACTION_RECORD* t;
	int bits_lo;
	int bits_hi;
	int q[4];
	int B;
	int r;
	char buf[0x220];
	BUILDING_PROTOTYPE* prot;

	if (entityRec[2] == 3) {
		return 0;
	}
	for (i = 0; i < 0x88; i++) {
		((int*) buf)[i] = 0;
	}
	*(int*) buf = 1;
	if (phaseFlag == 0) {
		if (*decisionMsg != 0) {
			return 0;
		}
	}
	else if (phaseFlag == 1) {
		unsigned char b = *decisionMsg;
		if (b != 5 && b != 4) {
			return 0;
		}
	}
	if (he_StartHandlungSearch(2, 0, 0xd, 2, *(unsigned short*) entityRec) != 0) {
		return 0;
	}
	e = (unsigned char*) ((char*) spiel_BuildingStateData.lpGebaeudeINST);
	for (i = 0; i < 0x100; i++, e += 0xa9) {
		if (*e != 0) {
			unsigned char b;
			bits_lo = 0;
			b = ((BUILDING_PROTOTYPE*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT))[*e].category;
			prot = &((BUILDING_PROTOTYPE*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT))[*e];
			bits_hi = 0;
			if (prot->category > 0x1f) {
				bits_hi = (1U << (prot->category - 0x20));
			}
			else {
				bits_lo = (1U << prot->category);
			}
			if (*(unsigned short*) (e + 0x27) == *(unsigned short*) entityRec) {
				if ((gm_ResidenceBuildingMaskLo & bits_lo) != 0) {
					goto found;
				}
				if ((gm_ResidenceBuildingMaskHi & bits_hi) != 0) {
					goto found;
				}
			}
		}
	}
	return 0;
found:
	A = gm_GetSeasonTreasury((short*) entityRec, ((char) gm_ActiveTownIndex));
	A = A * 0.66f;
	r = gm_CheckPrivilege(1, entityRec, buf);
	q[0] = (r == 2 || r == 4);
	r = gm_CheckPrivilege(5, entityRec, buf);
	q[1] = (r == 2 || r == 4);
	r = gm_CheckPrivilege(9, entityRec, buf);
	q[2] = (r == 2 || r == 4);
	r = gm_CheckPrivilege(0xc, entityRec, buf);
	q[3] = (r == 2 || r == 4);
	t = (HE_ACTION_RECORD*) *(int*) (entityRec + 0x170);
	if (t != 0) {
		for (i = 0; i <= ((BUILDING_PROTOTYPE*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT))[t->kind.u8].level - 1;
			 i++) {
			q[i] = 0;
		}
	}
	if (*decisionMsg == 0) {
		e = (unsigned char*) gm_StartFilteredEntitySearch(1, 6);
		while (*decisionMsg == 0 && e != 0) {
			if (((BUILDING_PROTOTYPE*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT))[*e].category == 2 &&
				(e[0x5a] & 2) != 0 &&
				((*e == 4 && q[0] != 0) || (*e == 5 && q[1] != 0) || (*e == 6 && q[2] != 0) ||
				 (*e == 7 && q[3] != 0))) {
				for (t = ((HE_ACTION_RECORD * (*)(int, ...)) he_StartHandlungSearch)(1, 0, 0x1b); t != 0;
					 t = he_fn_Handlung()) {
					if (t->f_ac.s32 == *(int*) (e + 1)) {
						B = t->f_b0;
						if (A < B) {
							v = gm_CalculateGebaeudeValue((char*) e, *(signed char*) (e + 0x5c));
							if ((float) (B - A) / (float) B < (float) ((float) (B - v) / (float) v * -0.5f) + 0.25f) {
								((AI_CREDIT_SHORTFALL_REQUEST*) decisionMsg)->kind = 0x12;
								((AI_CREDIT_SHORTFALL_REQUEST*) decisionMsg)->credit_shortfall = B - A;
								return ai_StartKreditNehmen(
									0x10,
									(short*) entityRec,
									(char*) phaseFlag,
									decisionMsg,
									(char*) secondaryMsg
								);
							}
							return 0;
						}
						*decisionMsg = 4;
						*(int*) (decisionMsg + 4) = *(int*) (e + 1);
						*(int*) (decisionMsg + 8) = 1;
						break;
					}
				}
			}
			e = (unsigned char*) gm_FindNextFilteredEntity();
		}
		if (*decisionMsg == 0) {
			return 0;
		}
	}
	else {
		if (*(unsigned char*) decisionMsg != 5) {
			return 0;
		}
		if ((*(int*) (decisionMsg + 4) == 4 && q[0] == 0) || (*(int*) (decisionMsg + 4) == 5 && q[1] == 0) ||
			(*(int*) (decisionMsg + 4) == 6 && q[2] == 0) || (*(int*) (decisionMsg + 4) == 7 && q[3] == 0)) {
			return 0;
		}
		e = (unsigned char*) gm_StartFilteredEntitySearch(1, 6);
		while (*(unsigned char*) decisionMsg == 5 && e != 0) {
			if (((BUILDING_PROTOTYPE*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT))[*e].category ==
				*(int*) (decisionMsg + 4)) {
				for (t = ((HE_ACTION_RECORD * (*)(int, ...)) he_StartHandlungSearch)(1, 0, 0x1b); t != 0;
					 t = he_fn_Handlung()) {
					if (t->f_ac.s32 == *(int*) (e + 1)) {
						{
							int B2 = t->f_b0;
							if (A < B2) {
								w = gm_CalculateGebaeudeValue((char*) e, *(signed char*) (e + 0x5c));
								r = B2 - A;
								if ((float) r / (float) B2 < (float) ((float) (B2 - w) / (float) w * -0.5f) + 0.25f) {
									((AI_CREDIT_SHORTFALL_REQUEST*) decisionMsg)->kind = 0x12;
									((AI_CREDIT_SHORTFALL_REQUEST*) decisionMsg)->credit_shortfall = r;
									return ai_StartKreditNehmen(
										0x10,
										(short*) entityRec,
										(char*) phaseFlag,
										decisionMsg,
										(char*) secondaryMsg
									);
								}
								return 0;
							}
						}
						*decisionMsg = 4;
						*(int*) (decisionMsg + 4) = *(int*) (e + 1);
						*(int*) (decisionMsg + 8) = 1;
						break;
					}
				}
			}
			e = (unsigned char*) gm_FindNextFilteredEntity();
		}
		if (*(unsigned char*) decisionMsg == 5) {
			return 0;
		}
	}
	return 0x10;
}

/* ADDRESS: GOLD 0x00498460 */
/* ADDRESS: GOLDTL 0x00497e60 */
/* ADDRESS: GOLDDETL 0x004868e0 */
/* ADDRESS: GOLDDE 0x00498470 */
int ai_RunWohnsitzKaufen(int actor, char* request)
{
	HE_ACTION_RECORD* t;

	if (*(unsigned char*) request != 4) {
		return 0;
	}
	t = ((HE_ACTION_RECORD * (*)(int, ...)) he_StartHandlungSearch)(1, 0, 0x1b);
	while (t != 0 && t->f_ac.s32 != *(int*) (request + 4)) {
		t = he_fn_Handlung();
	}
	if (t == 0) {
		return 0;
	}
	gm_BuyBuilding(*(int*) (request + 4), *(int*) (actor + 4), t->f_b0, (char*) t, 1);
	return 0x10;
}

/* ADDRESS: GOLDTL 0x00497ec0 */
/* ADDRESS: GOLDDETL 0x00486940 */
/* ADDRESS: GOLDDE 0x004984d0 */
/* ADDRESS: GOLD 0x004984c0 */
int ai_StartWohnsitzBauen(int context, short* entity, int phaseFlag, Cmd* request, Cmd* secondaryRequest)
{
	int n;
	int chain[4] = {7, 6, 5, 4};
	Cmd cmd;
	Cmd out;
	int p;
	unsigned char* q;
	unsigned char* rec;
	unsigned char id;
	unsigned char t;
	int j;
	unsigned int lo;
	unsigned int hi;

	if (*((char*) entity + 2) == 3) {
		return 0;
	}
	if (phaseFlag == 0) {
		if (*(char*) request != 0) {
			return 0;
		}
	}
	else {
		if (phaseFlag == 1) {
			if (*(char*) request != 5 && *(char*) request != 4) {
				return 0;
			}
		}
	}
	if (he_StartHandlungSearch(2, 0, 0xd, 2, *(unsigned short*) entity) != 0) {
		return 0;
	}
	p = (int) spiel_BuildingStateData.lpGebaeudeINST;
	n = 0;
	do {
		if (*(unsigned char*) p != 0) {
			id = *(unsigned char*) p;
			rec = (unsigned char*) &((BLD_PROT_TYPE_VIEW*) gm_QueryBaseRegistry.lpGebaeudePROT)[id];
			lo = 0;
			hi = 0;
			if (rec[0] > 0x1f) {
				hi = 1U << (rec[0] - 0x20);
			}
			else {
				lo = 1U << rec[0];
			}
			if (*(unsigned short*) (p + 0x27) == *(unsigned short*) entity &&
				((gm_ResidenceBuildingMaskLo & lo) || (gm_ResidenceBuildingMaskHi & hi))) {
				int need;
				int rem;
				int v;

				/* scan address and money value share one stack slot in the
				 * native body; every hit path returns before the scan resumes */
				p = gm_GetSeasonTreasury((short*) entity, gm_ActiveTownIndex);
				p = ((float) p * 0.66f);
				out.kind = 0;
				out.f1 = 0;
				out.f2 = 0;
				if (*(char*) request == 0) {
					q = *(unsigned char**) ((char*) entity + 0x170);
					if (q != 0) {
						id = *q;
						rec = (unsigned char*) &((BLD_PROT_TYPE_VIEW*) gm_QueryBaseRegistry.lpGebaeudePROT)[id];
						if (rec[0] == 2 && !(q[0x5a] & 0x41)) {
							t = rec[0x247];
							if (t < 2 || t == 3) {
								int bid;

								j = 0;
								cmd.kind = 5;
								bid = *q;
								if (bid != 7) {
									while (chain[++j] != bid) {
									}
								}
								cmd.f1 = chain[j - 1];
								cmd.f2 = 1;
								out.kind = 4;
								out.f1 = *(int*) (q + 1);
								out.f2 = 1;
								if (!ai_PrepareBuildSite(context, entity, phaseFlag, &cmd, &out, 0)) {
									return 0;
								}
								v = gm_CalcBuildingCost(entity, cmd.f1);
								if (p < v) {
									if ((float) (v - p) / (float) v < 0.25f) {
										request->kind = 0x12;
										request->f2 = v - p;
										return ((
											int (*)(int, short*, int, Cmd*, Cmd*)
										) ai_StartKreditNehmen)(0x11, entity, phaseFlag, request, secondaryRequest);
									}
									return 0;
								}
								*request = cmd;
								*secondaryRequest = out;
								return 0x11;
							}
							if (t == 5) {
								return 0;
							}
						}
					}
					cmd.kind = 5;
					cmd.f1 = 6;
					cmd.f2 = 1;
					if (ai_PrepareBuildSite(context, entity, phaseFlag, &cmd, &out, 1)) {
						need = gm_CalcBuildingCost(entity, cmd.f1);
						if (p < need) {
							if ((float) (need - p) / (float) need < 0.25f) {
								request->kind = 0x12;
								request->f2 = need - p;
								return ((int (*)(int, short*, int, Cmd*, Cmd*))
											ai_StartKreditNehmen)(0x11, entity, phaseFlag, request, secondaryRequest);
							}
						}
						else {
							*request = cmd;
							*secondaryRequest = out;
							return 0x11;
						}
					}
					cmd.kind = 5;
					cmd.f1 = 4;
					cmd.f2 = 1;
					if (!ai_PrepareBuildSite(context, entity, (int) phaseFlag, &cmd, &out, 1)) {
						return 0;
					}
					need = gm_CalcBuildingCost(entity, cmd.f1);
					if (p < need) {
						if ((float) (need - p) / (float) need < 0.25f) {
							request->kind = 0x12;
							request->f2 = need - p;
							return ((int (*)(int, short*, int, Cmd*, Cmd*))
										ai_StartKreditNehmen)(0x11, entity, phaseFlag, request, secondaryRequest);
						}
						return 0;
					}
					goto success_last;
				}
				if (*(char*) request != 5) {
					return 0;
				}
				cmd = *request;
				q = *(unsigned char**) ((char*) entity + 0x170);
				if (q != 0) {
					if (((BLD_PROT_TYPE_VIEW*) gm_QueryBaseRegistry.lpGebaeudePROT)[*q].type != 2) {
						return 0;
					}
					v = *(int*) ((char*) request + 4);
					if (v - *q != 1) {
						return 0;
					}
					if (*q == 5 || *q == 7) {
						return 0;
					}
					cmd.f2 = 1;
					cmd.f1 = request->f1;
					out.kind = 4;
					out.f1 = *(int*) (q + 1);
					out.f2 = 1;
					v = ((float) gm_GetTypeProductValue(cmd.f1) * 0.3f);
					if (!ai_PrepareBuildSite(context, entity, phaseFlag, &cmd, &out, 0)) {
						return 0;
					}
					if (p < v) {
						if ((float) (v - p) / (float) v < 0.25f) {
							request->kind = 0x12;
							request->f2 = v - p;
							return ((int (*)(int, short*, int, Cmd*, Cmd*))
										ai_StartKreditNehmen)(0x11, entity, phaseFlag, request, secondaryRequest);
						}
						return 0;
					}
					*request = cmd;
					*secondaryRequest = out;
					return 0x11;
				}
				else {
					if (((BLD_PROT_TYPE_VIEW*) gm_QueryBaseRegistry.lpGebaeudePROT)[request->f1].type != 2) {
						return 0;
					}
					if (!ai_PrepareBuildSite(context, entity, phaseFlag, &cmd, &out, 1)) {
						return 0;
					}
					if (*((char*) entity + 2) != 5) {
						return 0;
					}
					rem = gm_CalcBuildingCost(entity, cmd.f1);
					if (p < rem) {
						if ((float) (rem - p) / (float) rem < 0.25f) {
							request->kind = 0x12;
							request->f2 = rem - p;
							return ((int (*)(int, short*, int, Cmd*, Cmd*))
										ai_StartKreditNehmen)(0x11, entity, phaseFlag, request, secondaryRequest);
						}
						return 0;
					}
					goto success_last;
				}
			}
		}
		n += 1;
		p += 0xa9;
	} while (n < 0x100);
	return 0;
success_last:
	*request = cmd;
	*secondaryRequest = out;
	return 0x11;
}

/* ADDRESS: GOLDDETL 0x00486ef0 */
/* ADDRESS: GOLDDE 0x00498a80 */
int ai_RunWohnsitzBauen(char* kontext, char* ziel, char* aktion)
{
	char msg[0xf8];

	if (*aktion == 4) {
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x1e;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (kontext + 4);
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (aktion + 4);
		msg[0x36] = 1;
		((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		*(int*) (msg + 0x58) = *(int*) (aktion + 4);
		cm_SendLogAction((int) "building_upgrade");
		cm_RequestMoveCredits(
			-1,
			*(int*) (kontext + 4),
			((char) gm_ActiveTownIndex),
			(gm_GetTypeProductValue(*(int*) (ziel + 4)) * 0.3f)
		);
		cm_SendCopyEntityData(msg);
		cm_SendTraceEnd((int) "building_upgrade");
		return 0x11;
	}
	return ((int (*)(char* a1, char* a2, char* a3)) amt_ExecGebaeudeBauen)(kontext, ziel, aktion) ? 0x11 : 0;
}

/* ADDRESS: GOLD 0x00498b70 */
/* ADDRESS: GOLDTL 0x00498570 */
/* ADDRESS: GOLDDETL 0x00486ff0 */
/* ADDRESS: GOLDDE 0x00498b80 */
int ai_StartWohnsitzUpgraden(int unused, char* e, int y, Msg* out1, Msg* out2)
{
	Msg a;
	Msg b;
	int x;
	int r;

	if (e[2] != 3 && (y || out1->type == 0) && *(char**) (e + 0x170) && out1->type == 0 &&
		((int (*)(int* x, int* y, void* home, int a4))
			 ai_FindMissingBuildingUpgrade)(&x, &y, *(char**) (e + 0x170), 0)) {
		b.type = 2;
		b.a = x;
		b.b = 1;
		if (y != -1) {
			a.type = 1;
			a.a = y;
		}
		else {
			a.type = 4;
			a.a = *(int*) (*(char**) (e + 0x170) + 1);
		}
		a.b = 1;
		a.f = 0.44f;
		r = ai_SelectBestMethod(0x15, *(unsigned short*) e, 1, &b, &a);
		if (r) {
			*out1 = b;
			*out2 = a;
			return r;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00498660 */
int ai_RunWohnsitzUpgraden(void)
{
	return 0;
}

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x00498670 */
/* ADDRESS: GOLDDETL 0x004870e0 */
/* ADDRESS: GOLDDE 0x00498c70 */
/* ADDRESS: GOLD 0x00498c60 */
int ai_StartBetriebBauen(int target_action, short* ent, int mode, Cmd* out1, Cmd* out2)
{
	Cmd o1;
	Cmd o2;
	Cmd c1;
	Cmd c2;
	unsigned char* p;
	int slot;
	int count;
	int ones;
	int sum;
	int idx;
	int tmp;
	Cmd* clear_destination;
	int clear_byte_count;
	int cap;
	int ratio;
	int act;
	int type;
	int v;
	int t;

	sum = 0;
	ones = 0;
	count = 0;
	cap = (*((char*) ent + 2) == 5) + 2;
	slot = 0;
	if (*((char*) ent + 2) == 3) {
		return 0;
	}
	if (target_action != 0) {
		return 0;
	}
	if (mode == 0) {
		if (out1->kind != 0) {
			return 0;
		}
	}
	else if (mode == 1 && out1->kind != 5) {
		return 0;
	}
	v = gm_GetSeasonTreasury((short*) ent, gm_ActiveTownIndex);
	ratio = ((float) v * 0.660000026f);
	c2.kind = 0;
	c2.f1 = 0;
	c2.f2 = 0;
	for (idx = 0; idx < 0x100; idx++) {
		if (((BUILDING_RECORD*) spiel_BuildingStateData.lpGebaeudeINST)[idx].type.u8 != 0 &&
			((BUILDING_RECORD*) spiel_BuildingStateData.lpGebaeudeINST)[idx].slot_index.s16 == *ent) {
			p = (unsigned char*) &(
				(BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT
			)[((BUILDING_RECORD*) spiel_BuildingStateData.lpGebaeudeINST)[idx].type.u8];
			type = gm_MapBuildingCatToGuildSlot(((BUILDING_PROTOTYPE*) p)->category);
			if (type > 0 && type < 0x10) {
				sum += ((BUILDING_PROTOTYPE*) p)->level;
				count++;
				if (((BUILDING_PROTOTYPE*) p)->level == 1) {
					ones++;
				}
			}
		}
	}
	if (sum != 0) {
		unsigned char* other;

		other = *(unsigned char**) ((char*) ent + 0x170);
		if (other == 0 ||
			(*other != 7 && (tmp = (int) ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*other].level -
								   (int) ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[4].level + 1,
							 (float) tmp / (float) sum < 0.33f))) {
			{
				Cmd* clear_destination;
				int clear_byte_count;

				clear_byte_count = 0x18;
				clear_destination = &o1;
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (clear_destination);
					int fill_len_ = (int) (clear_byte_count);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
				 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
				 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
			__asm {
				mov edi, clear_destination ; edi = destination
				mov ebx, clear_byte_count  ; ebx = byte count
				xor eax, eax               ; fill value 0
				lea ecx, [edi+edi*2]       ; ecx = 3 * destination
				and ecx, 3                 ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx               ; bytes left after the head
				jle short L104             ; too short for the aligned path: do it all bytewise
				rep stosb                  ; fill one byte at a time
				mov ecx, ebx               ; ecx = bytes after the head
				and ebx, 3                 ; ebx = tail bytes
				shr ecx, 2                 ; ecx = whole dwords
				rep stosd                  ; fill four bytes at a time
			L104:
				add ecx, ebx               ; ecx = remaining bytes
				rep stosb                  ; fill one byte at a time
			}
			/* clang-format on */
#endif
			}
			clear_byte_count = 0x18;
			clear_destination = &o1; /* native clears o1 twice and leaves o2 as is */
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (clear_destination);
				int fill_len_ = (int) (clear_byte_count);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, clear_destination ; edi = destination
				mov ebx, clear_byte_count  ; ebx = byte count
				xor eax, eax               ; fill value 0
				lea ecx, [edi+edi*2]       ; ecx = 3 * destination
				and ecx, 3                 ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx               ; bytes left after the head
				jle short L107             ; too short for the aligned path: do it all bytewise
				rep stosb                  ; fill one byte at a time
				mov ecx, ebx               ; ecx = bytes after the head
				and ebx, 3                 ; ebx = tail bytes
				shr ecx, 2                 ; ecx = whole dwords
				rep stosd                  ; fill four bytes at a time
			L107:
				add ecx, ebx               ; ecx = remaining bytes
				rep stosb                  ; fill one byte at a time
			}
			/* clang-format on */
#endif
			t = ai_StartWohnsitzBauen(0x13, ent, 0, &o1, &o2);
			if (t != 0) {
				*out1 = o1;
				*out2 = o2;
				return t;
			}
		}
	}
	if (out1->kind != 0) {
		return 0;
	}
	for (idx = 0; idx < 0x100; idx++) {
		p = (unsigned char*) &((BUILDING_RECORD*) spiel_BuildingStateData.lpGebaeudeINST)[idx];
		if (*p != 0 && *(short*) (p + 0x27) == *ent && (p[0x5a] & 0x41) == 0) {
			BUILDING_PROTOTYPE* proto;

			proto = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[(int) *p];
			if (proto->level < proto->level_limit) {
				v = gm_MapBuildingCatToGuildSlot(proto->category);
				t = gm_CheckStatLevel(*(unsigned short*) ent, v);
				if (t != 0) {
					t = gm_GetOppositeStatIndex(t);
					t = t / 2 + t % 2;
					if (t > proto->level && v != 7) {
						tmp = ((float) gm_GetTypeProductValue(*p + 1) * 0.3f);
						if (ratio < tmp) {
							if ((float) (tmp - ratio) / (float) tmp < 0.25f) {
								out1->f2 = tmp - ratio;
								out1->kind = 0x12;
								return ai_StartKreditNehmen(
									0x13,
									(short*) ent,
									(char*) mode,
									(char*) out1,
									(char*) out2
								);
							}
							return 0;
						}
						out1->kind = 5;
						out1->f1 = *p + 1;
						out1->f2 = 1;
						out2->kind = 4;
						out2->f1 = *(int*) (p + 1);
						out2->f2 = 1;
						return 0x13;
					}
					else if (v == 7 && t > proto->level) {
						slot = *p + 1;
					}
				}
			}
		}
	}
	if ((*(unsigned int*) ((char*) ent + 0x1c8) & 0x1000000) != 0) {
		return 0;
	}
	if (count > 3) {
		return 0;
	}
	if (ones > 0 && slot == 0) {
		if (ones > cap) {
			return 0;
		}
		if ((int) gm_ClockTimestampNow.a % 8 != *(unsigned int*) ((char*) ent + 4) % 8) {
			return 0;
		}
	}
	if (slot == 0) {
		slot = gm_JobToBuildingType(*(unsigned char*) ((char*) ent + 0x164));
		if (slot == 0) {
			return 0;
		}
	}
	c1.kind = 5;
	c1.f1 = slot;
	c1.f2 = 1;
	c2.kind = 0;
	c2.f1 = 0;
	c2.f2 = 0;
	act = ai_PrepareBuildSite(0, ent, mode, &c1, &c2, 1);
	if (act != 0) {
		v = gm_CalcBuildingCost(ent, c1.f1);
		if (ratio >= v) {
			goto accept;
		}
		if ((float) (v - ratio) / (float) v < 0.25f) {
			out1->f2 = v - ratio;
			out1->kind = 0x12;
			return ai_StartKreditNehmen(0, (short*) ent, (char*) mode, (char*) out1, (char*) out2);
		}
		return 0;
	}
	{
		int limit;
		int price;
		int value;
		HE_ACTION_RECORD* e;

		v = gm_MapEntityStatRange(*(unsigned char*) ((char*) ent + 0x164));
		t = gm_MapZunftToBuildingCategory(v);
		limit = gm_GetOppositeStatIndex(*(unsigned char*) ((char*) ent + 0x164));
		limit = limit % 2 + limit / 2;
		if (t == 0x10) {
			limit = 3;
		}
		c1.kind = 0;
		c2.kind = 0;
		p = (unsigned char*) gm_StartFilteredEntitySearch(1, 5, t);
		while (c1.kind == 0 && p != 0) {
			if ((int) ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[(int) *p].level <= limit &&
				(p[0x5a] & 2) != 0) {
				e = ((HE_ACTION_RECORD * (*)(int, int, int) ) he_StartHandlungSearch)(1, 0, 0x1b);
				while (e != 0) {
					if (e->f_ac.s32 == *(int*) (p + 1)) {
						price = e->f_b0;
						if (ratio < price) {
							value = gm_CalculateGebaeudeValue(p, (char) p[0x5c]);
							ratio = price - ratio;
							if ((float) ratio / (float) price <
								((float) (((float) (price - value) / (float) value) * -0.5f) + 0.25f)) {
								out1->f2 = ratio;
								out1->kind = 0x12;
								return ai_StartKreditNehmen(
									0x13,
									(short*) ent,
									(char*) mode,
									(char*) out1,
									(char*) out2
								);
							}
							return 0;
						}
						c1.kind = 4;
						c1.f1 = *(int*) (p + 1);
						c1.f2 = 1;
						c2.kind = 8;
						c2.f1 = e->serial;
						break;
					}
					e = he_fn_Handlung();
				}
			}
			p = (unsigned char*) gm_FindNextFilteredEntity();
		}
		if (c1.kind == 4 && c2.kind == 8) {
		accept:
			*out1 = c1;
			*out2 = c2;
			return 0x13;
		}
	}
	return 0;
}
#pragma optimize("", on)

/* ADDRESS: GOLDDETL 0x00487700 */
/* ADDRESS: GOLDDE 0x00499290 */
int ai_RunBetriebBauen(char* actor, char* building_spec, char* target_arg)
{
	char msg[0xf8];
	char* owner_building;

	if (*building_spec == 4 && *target_arg == 8) {
		owner_building = ((char* (*)(int, int, int) ) he_StartHandlungSearch)(1, 1, *(int*) (target_arg + 4));
		if (owner_building == 0) {
			return 0;
		}
		gm_BuyBuilding(
			*(int*) (building_spec + 4),
			*(int*) (actor + 4),
			((HE_ACTION_RECORD*) owner_building)->f_b0,
			owner_building,
			1
		);
		return 0x13;
	}
	if (*target_arg == 4) {
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x1e;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (actor + 4);
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (target_arg + 4);
		msg[0x36] = 1;
		((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		*(int*) (msg + 0x58) = *(int*) (target_arg + 4);
		cm_SendLogAction((int) "building_upgrade");
		cm_RequestMoveCredits(
			-1,
			*(int*) (actor + 4),
			((char) gm_ActiveTownIndex),
			(gm_GetTypeProductValue(*(int*) (building_spec + 4)) * 0.3f)
		);
		cm_SendCopyEntityData(msg);
		cm_SendTraceEnd((int) "building_upgrade");
		return 0x13;
	}
	if (((int (*)(char* actor, char* building_spec, char* target_arg))
			 amt_ExecGebaeudeBauen)(actor, building_spec, target_arg) != 0) {
		cm_RequestChangeBits(*(int*) (actor + 4), 0x1c8, 4, 0x1000000, 0);
		return 0x13;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00498e00 */
int am_StartBetriebUpgradenAP(void)
{
	return 0;
}

/* ADDRESS: GOLDTL 0x00498e10 */
int ai_RunBetriebUpgradenAP(void)
{
	return 0;
}

/* ADDRESS: GOLDTL 0x00498e20 */
/* ADDRESS: GOLDDETL 0x00487870 */
/* ADDRESS: GOLDDE 0x00499400 */
/* ADDRESS: GOLD 0x004993f0 */
int ai_StartBetriebUpgraden(int actionKind, char* actor, int busy, Blk24* out1, Blk24* out2)
{
	Blk24 b2;
	Blk24 b1;
	int found;
	char* building;
	int upgrade_container_id;
	int upgrade_item_id;
	register int one;
	F8 f;

	if (actionKind != 0 || actor[2] == 3) {
		return 0;
	}
	if (busy == 0 && out1->kind != 0) {
		return 0;
	}
	if (busy != 0 && out1->kind != 0) {
		return 0;
	}
	one = 1;
	f.mask = 0xa07d7bb0;
	f.b = one;
	if (((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
			 ai_FindEntityInFavorRange)(actor, 4, f, 0, 100.0f, &found) == 0) {
		return 0;
	}
	gm_ResolveEntityById((void**) (&building), 0, 0, found);
	if (((int (*)(int* a, int* b, char* q, int c))
			 ai_FindMissingBuildingUpgrade)(&upgrade_item_id, &upgrade_container_id, building, 0) == 0) {
		return 0;
	}
	b1.kind = 2;
	b1.a = upgrade_item_id;
	b1.b = one;
	b1.f = 0.44f;
	if (upgrade_container_id != -1) {
		b2.kind = one;
		b2.a = upgrade_container_id;
		b2.b = one;
		b2.f = 0.44f;
	}
	else {
		b2.kind = 4;
		b2.a = ((BUILDING_RECORD*) building)->entity_id.s32;
		b2.b = one;
		b2.f = 0.44f;
	}
	found = ai_SelectBestMethod(0x15, *(unsigned short*) actor, one, &b1, &b2);
	if (found == 0) {
		return 0;
	}
	*out1 = b1;
	*out2 = b2;
	return found;
}

/* ADDRESS: GOLDTL 0x00498f40 */
int ai_RunBetriebUpgraden(void)
{
	return 0;
}

/* ADDRESS: GOLDTL 0x00498f50 */
/* ADDRESS: GOLDDETL 0x00487990 */
/* ADDRESS: GOLDDE 0x00499520 */
int ai_StartMedicusAufsuchen(int busy, char* name)
{
	int buf[0x88];

	if (busy != 0) {
		return 0;
	}
	memset(buf, 0, sizeof(buf));
	buf[0] = 1;
	return gm_CheckPrivilege(2, name, buf) == 2 ? 0x16 : 0;
}

/* ADDRESS: GOLDTL 0x00498fb0 */
/* ADDRESS: GOLDDETL 0x004879f0 */
/* ADDRESS: GOLDDE 0x00499580 */
int ai_RunMedicusAufsuchen(char* name)
{
	int buf[0x88];

	memset(buf, 0, sizeof(buf));
	buf[0] = 1;
	return gm_CheckPrivilege(2, name, buf) == 2 ? 0x16 : 0;
}

/* ADDRESS: GOLD 0x004995c0 */
/* ADDRESS: GOLDTL 0x00499000 */
/* ADDRESS: GOLDDETL 0x00487a40 */
/* ADDRESS: GOLDDE 0x004995d0 */
int ai_ScoreSabotieren(
	float* firstScore,
	float* secondScore,
	int idx,
	unsigned char* entity,
	int extra,
	int* firstResult,
	int* secondResult
)
{
	GM_LAW_ENTRY law;

	*firstScore = 0;
	*secondScore = 0;
	gm_GetLawEntry(0x18, &law);
	if (law.value && (entity[2] != 5 || !(entity[0x1c8] & 2))) {
		return ai_ComputeActionScore(firstScore, secondScore, idx, (char*) entity, &law);
	}
	return ai_ComputeBaseActionScore(firstScore, secondScore, idx, entity, extra, firstResult, secondResult);
}

/* ADDRESS: GOLD 0x00499650 */
/* ADDRESS: GOLDTL 0x00499090 */
/* ADDRESS: GOLDDETL 0x00487ad0 */
/* ADDRESS: GOLDDE 0x00499660 */
int ai_StartSabotieren(int who, char* entity, int busy, Msg_ai_StartSabotieren* out1, Msg_ai_StartSabotieren* out2)
{
	int targetRec;
	int sabotage_cost;
	int season_treasury;
	int id;
	Msg_ai_StartSabotieren b1;
	Msg_ai_StartSabotieren b2;
	Stat st;
	int buf[0x88];
	char* owner;
	SABOTAGE_TARGET_FILTER target_filter;
	int r;

	season_treasury = gm_GetSeasonTreasury((short*) entity, gm_ActiveTownIndex);
	if (busy != 0) {
		return 0;
	}
	if (*(int*) (entity + 0x170) == 0 && entity[2] != 3) {
		b1.kind = 0;
		b1.a = 0;
		b1.b = 0;
		b2.kind = 0;
		b2.a = 0;
		b2.b = 0;
		r = ai_SelectBestMethod(0x17, *(unsigned short*) entity, 1, &b1, &b2);
		if (r != 0) {
			*out1 = b1;
			*out2 = b2;
		}
		return r;
	}
	if (entity[2] == 3) {
		if ((entity[0x1e8] & 2) == 0) {
			return 0;
		}
	}
	else if (
		((int (*)(int, int, int, int, int))
			 gm_QueryEntities)(*(int*) (*(int*) (entity + 0x170) + 0x5d), 2, 6, 0, 0x14) == 0
	) {
		b1.kind = 2;
		b1.a = 0x14;
		b1.b = 1;
		b1.f = 0.22f;
		b2.kind = 4;
		b2.a = *(int*) (*(int*) (entity + 0x170) + 1);
		b2.b = 1;
		r = ai_SelectBestMethod(0x17, *(unsigned short*) entity, 1, &b1, &b2);
		if (r != 0) {
			*out1 = b1;
			*out2 = b2;
		}
		return r;
	}
	gm_GetLawEntry(0x18, &st);
	if (st.v[6] != 0 && gm_RandomMod(4) == 0 && ai_FeudTargetEntity == 0) {
		return 0;
	}
	if (out1->kind == 0) {
		target_filter.mask_low = 0x344015;
		target_filter.mask_high = 1;
		id = -1;
		if (ai_FeudTargetEntity != 0) {
			((int (*)(char* p, int kind, SABOTAGE_TARGET_FILTER f, int c, float r, int* out))
				 ai_FindEntityInFavorRange)(ai_FeudTargetEntity, 4, target_filter, 0, 100.0f, &id);
		}
		if (id != -1 ||
			((
				int (*)(char* p, int kind, SABOTAGE_TARGET_FILTER f, int c, float r, int* out)
			) ai_FindEntityInFavorRange)(entity, 6, target_filter, 0, (float) gm_RandomMod(0x20) + 19.0f, &id) != 0) {
			gm_ResolveEntityById((void**) &targetRec, 0, 0, id);
			if (targetRec != 0) {
				if (((BUILDING_RECORD*) targetRec)->slot_index.u16 != 0xffff) {
					if (he_HasNoActiveAction0x88(
							((char*) spiel_ActorSlots.gm_EntitySlotTable) +
								((BUILDING_RECORD*) targetRec)->slot_index.u16 * 0x21c,
							entity
						) != 0) {
						memset(buf, 0, 0x220);
						buf[0] = 1;
						sabotage_cost =
							((float) gm_CalculateGebaeudeValue((char*) targetRec, 100) * 0.05f +
							 (float) gm_CalcPersonWealth(*(unsigned short*) entity) * 0.02f);
						owner = ((char*) spiel_ActorSlots.gm_EntitySlotTable) +
								((BUILDING_RECORD*) targetRec)->slot_index.u16 * 0x21c;
						if ((gm_CheckPrivilege(0x1b, entity, buf) & 2) != 0) {
							sabotage_cost = sabotage_cost / 2;
						}
						if (!((float) season_treasury * 0.44f < (float) sabotage_cost)) {
							if (!(gm_CalcSkillDuelScore(entity, owner, 2) + gm_RandomFloat01() >= 1.0f)) {
								b1.kind = 0xe;
								b1.a = 2;
								b1.b = 1;
								b1.f = 0;
								b2.kind = 0;
								b2.a = 0;
								b2.b = 0;
								r = ai_SelectBestMethod(0x17, *(unsigned short*) entity, 0, &b1, &b2);
								if (r != 0) {
									*out1 = b1;
									*out2 = b2;
								}
								return r;
							}
							if (he_HasNoActiveEvent04b(
									((char*) spiel_ActorSlots.gm_EntitySlotTable) +
										((BUILDING_RECORD*) targetRec)->slot_index.u16 * 0x21c,
									entity
								) != 0) {
								if (he_HasNoActiveAction0x2e(
										((char*) spiel_ActorSlots.gm_EntitySlotTable) +
											((BUILDING_RECORD*) targetRec)->slot_index.u16 * 0x21c,
										entity
									) != 0) {
									if (he_HasNoActiveAction0x62((int*) targetRec) != 0) {
										if (he_HasNoActiveAction0x88(
												((char*) spiel_ActorSlots.gm_EntitySlotTable) +
													((BUILDING_RECORD*) targetRec)->slot_index.u16 * 0x21c,
												entity
											) != 0) {
											out1->kind = 4;
											out1->a = ((BUILDING_RECORD*) targetRec)->entity_id.s32;
											out1->d = sabotage_cost;
											out1->b = 1;
											out1->f = (st.v[6] * 2 + 1);
											return 0x17;
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00487f00 */
/* ADDRESS: GOLDDE 0x00499a90 */
int ai_RunSabotieren(char* actor, char* cmd)
{
	char msg[0xf8];
	BUILDING_RECORD* t;
	char* o;

	if (*cmd != 4) {
		return 0;
	}
	t = gm_SearchTable67(*(int*) (cmd + 4));
	if (t == 0) {
		return 0;
	}
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x19;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (actor + 4);
	o = *(char**) (actor + 0x170);
	if (o != 0) {
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (o + 1);
	}
	else {
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	}
	msg[0x36] = 1;
	*(int*) (msg + 0x58) = t->entity_id.s32;
	*(int*) (msg + 0x7c) = *(int*) (cmd + 0x10);
	cm_SendLogAction((int) "sabotage");
	cm_SendCopyEntityData(msg);
	cm_SendTraceEnd((int) "sabotage");
	ai_method_Tables.am_Methods[am_METHOD_SABOTIEREN].saved_effects[0].value =
		ai_method_Tables.am_Methods[am_METHOD_SABOTIEREN].effects[0].value * *(float*) (cmd + 0x14);
	ai_method_Tables.am_Methods[am_METHOD_SABOTIEREN].saved_effects[1].value =
		ai_method_Tables.am_Methods[am_METHOD_SABOTIEREN].effects[1].value * *(float*) (cmd + 0x14);
	ai_method_Tables.am_Methods[am_METHOD_SABOTIEREN].saved_effects[2].value =
		ai_method_Tables.am_Methods[am_METHOD_SABOTIEREN].effects[2].value * *(float*) (cmd + 0x14);
	ai_method_Tables.am_Methods[am_METHOD_SABOTIEREN].saved_effects[3].value =
		ai_method_Tables.am_Methods[am_METHOD_SABOTIEREN].effects[3].value * *(float*) (cmd + 0x14);
	return 0x17;
}

/* ADDRESS: GOLD 0x00499b70 */
/* ADDRESS: GOLDTL 0x004995b0 */
/* ADDRESS: GOLDDETL 0x00487ff0 */
/* ADDRESS: GOLDDE 0x00499b80 */
int ai_ScoreVerpruegeln(
	float* outFirst,
	float* outSecond,
	int methodIndex,
	unsigned char* entity,
	int extra,
	int* firstResult,
	int* secondResult
)
{
	GM_LAW_ENTRY actionDef;

	*outFirst = 0.0f;
	*outSecond = 0.0f;
	gm_GetLawEntry(0x15, &actionDef);
	if (actionDef.value && (entity[2] != 5 || !(entity[0x1c8] & 2))) {
		return ai_ComputeActionScore(outFirst, outSecond, methodIndex, (char*) entity, &actionDef);
	}
	return ai_ComputeBaseActionScore(outFirst, outSecond, methodIndex, entity, extra, firstResult, secondResult);
}

/* ADDRESS: GOLDTL 0x00499640 */
/* ADDRESS: GOLDDETL 0x00488080 */
/* ADDRESS: GOLD 0x00499c00 */
/* ADDRESS: GOLDDE 0x00499c10 */
int ai_StartBeatUp(int unused0, char* e, int busy, AI_BEATUP_MSG* out1, AI_BEATUP_MSG* out2)
{
	int va;
	int vb;
	AI_BEATUP_MSG msg0;
	AI_BEATUP_MSG msg1;
	int mask;
	GM_LAW_ENTRY rec;
	int buf[0x88];
	char* entry;
	int r;
	float limit;
	int (*sel)(int, int, int, void*, void*);

	sel = ai_SelectBestMethod;

	va = gm_GetSeasonTreasury((short*) e, gm_ActiveTownIndex);
	if (busy != 0) {
		return 0;
	}
	memset(buf, 0, sizeof(buf));
	buf[0] = 1;
	vb = ((float) gm_CalcPersonWealth(*(unsigned short*) e) * 0.0085f);
	if ((gm_CheckPrivilege(0x1b, e, buf) & 2) != 0) {
		vb /= 2;
	}
	if ((float) va * 0.22f < (float) vb) {
		return 0;
	}
	if (*(int*) (e + 0x170) == 0 && e[2] != 3) {
		msg0.type = 5;
		msg0.a = 4;
		msg0.b = 1;
		msg1.type = 0;
		msg1.a = 0;
		msg1.b = 0;
		r = sel(0x18, *(unsigned short*) e, 1, &msg0, &msg1);
		if (r != 0) {
			*out1 = msg0;
			*out2 = msg1;
		}
		return r;
	}
	if (e[2] == 3) {
		if ((*(unsigned char*) (e + 0x1e8) & 2) == 0) {
			return 0;
		}
	}
	else if (
		((unsigned short* (*)(int, int, ...))
			 gm_QueryEntities)(*(int*) (*(char**) (e + 0x170) + 0x5d), 2, 6, 0, 0x14) == 0
	) {
		msg0.type = 2;
		msg0.a = 0x14;
		msg0.b = 1;
		msg0.value = 0.22f;
		msg1.type = 4;
		msg1.a = *(int*) (*(char**) (e + 0x170) + 1);
		msg1.b = 1;
		r = sel(0x18, *(unsigned short*) e, 1, &msg0, &msg1);
		if (r != 0) {
			*out1 = msg0;
			*out2 = msg1;
		}
		return r;
	}
	gm_GetLawEntry(0x15, &rec);
	if (rec.value != 0 && gm_RandomMod(3) == 0 && ai_FeudTargetEntity == 0) {
		return 0;
	}
	if (*(char*) out1 != 0) {
		return 0;
	}
	{
		int idx;

		mask = 0xf00500;
		limit = (float) (gm_RandomMod(0x20) & 0xffff) + 32.0f;
		if (((int (*)(char*, int, int*, int, float, unsigned short*))
				 ai_SelectRankedCandidates)(e, 1, &mask, 0, limit, (unsigned short*) &idx) == 0) {
			return 0;
		}
		entry = (char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + (idx & 0xffff) * sizeof(ENTITY_SLOT);
	}
	if (*(int*) (entry + 0x194) < 2) {
		return 0;
	}
	if (!(gm_CalcSkillDuelScore(e, entry, 3) + gm_RandomFloat01() >= 1.0f)) {
		msg0.type = 0x0e;
		msg0.a = 3;
		msg0.b = 1;
		msg0.value = 0.0f;
		msg1.type = 0;
		msg1.a = 0;
		msg1.b = 0;
		r = ai_SelectBestMethod(0x18, *(unsigned short*) e, 0, &msg0, &msg1);
		if (r != 0) {
			*out1 = msg0;
			*out2 = msg1;
		}
		return r;
	}
	if (he_HasNoActiveEvent04b(entry, e) != 0 && he_HasNoActiveAction0x2e(entry, e) != 0) {
		out1->type = 7;
		out1->a = *(int*) (entry + 4);
		out1->value = (float) (rec.value * 2 + 1);
		out1->pad3 = vb;
		out1->b = 1;
		return 0x18;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00499950 */
/* ADDRESS: GOLDDETL 0x00488390 */
/* ADDRESS: GOLDDE 0x00499f20 */
/* ADDRESS: GOLD 0x00499f10 */
int ai_RunBeatUp(int actor, char* request)
{
	char buf[0xf8];
	ENTITY_SLOT* targetEntity;
	int paramVal;

	if (*request != 7) {
		return 0;
	}
	targetEntity = gm_LookupEntityRecordById(*(int*) (request + 4));
	if (targetEntity == 0) {
		return 0;
	}
	memset(buf, 0, sizeof(buf));
	buf[4] = 0x1a;
	((HE_MESSAGE_HEADER*) buf)->f_8.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_HEADER*) buf)->f_c.s32 = (*(int*) (actor + 0x170) != 0) ? *(int*) (*(int*) (actor + 0x170) + 1) : -1;
	paramVal = *(int*) (request + 0x10);
	buf[0x36] = 1;
	*(int*) (buf + 0x84) = paramVal;
	*(int*) (buf + 0x60) = targetEntity->entity_id.s32;
	*(int*) (buf + 0x58) = gm_SelectRandomEntityCandidate((int) targetEntity);
	ai_method_Tables.am_Methods[0x18].saved_effects[0].value =
		ai_method_Tables.am_Methods[0x18].effects[0].value * *(float*) (request + 0x14);
	ai_method_Tables.am_Methods[0x18].saved_effects[1].value =
		ai_method_Tables.am_Methods[0x18].effects[1].value * *(float*) (request + 0x14);
	ai_method_Tables.am_Methods[0x18].saved_effects[2].value =
		ai_method_Tables.am_Methods[0x18].effects[2].value * *(float*) (request + 0x14);
	ai_method_Tables.am_Methods[0x18].saved_effects[3].value =
		ai_method_Tables.am_Methods[0x18].effects[3].value * *(float*) (request + 0x14);
	cm_SendLogAction((int) "pruegel");
	cm_SendCopyEntityData(buf);
	cm_SendTraceEnd((int) "pruegel");
	return 0x18;
}

/* ADDRESS: GOLDDETL 0x00488490 */
/* ADDRESS: GOLDDE 0x0049a020 */
int PrepareBuergerrecht(void* kontext, char* objekt, int modus, char* ergebnis)
{
	(void) kontext;
	if (modus != 1) {
		if (modus != 0) {
			return 0;
		}
	}
	else {
		if ((unsigned char) ergebnis[0] != 0x0d || *(int*) (ergebnis + 4) != 2) {
			return 0;
		}
	}
	if ((unsigned char) objekt[0x0d] >= 2) {
		return 0;
	}
	if ((*(unsigned int*) (objekt + 0x1c8) & 0x4000) == 0) {
		return 0;
	}
	modus = gm_GetSeasonTreasury((short*) objekt, gm_ActiveTownIndex);
	if (modus < 0) {
		return 0;
	}
	if (modus * 0.44f < 16000.0f) {
		return 0;
	}
	ergebnis[0] = 0x0d;
	*(int*) (ergebnis + 4) = 2;
	*(int*) (ergebnis + 8) = 1;
	return 0x19;
}

#pragma optimize("y", off)
/* ADDRESS: GOLD 0x0049a090 */
/* ADDRESS: GOLDDETL 0x00488510 */
/* ADDRESS: GOLDDE 0x0049a0a0 */
int ai_RunBuergerrecht(char* entity)
{
	CITIZENSHIP_MSG m;
	GAME_TIMESTAMP st;
	int ret;
	BUILDING_RECORD* s;
	OBJECT_INSTANCE* r;
	int i;
	int slotIdx;

	s = gm_StartFilteredEntitySearch(1, 5, 0xf);
	ret = 2;
	if (s == 0) {
		return 0;
	}
	r = ((OBJECT_INSTANCE * (*)(int, ...)) gm_QueryEntities)(s->object_list_head.s32, 2, 6, 0, 0x115);
	if (r == 0) {
		return 0;
	}
	cm_RequestTransferCurrencyNoKill(r->entity_id.s32, *(int*) (entity + 4), 0, 0x3e80);
	cm_BeginPacketFieldDelta(entity, *(int*) (entity + 4));
	cm_AppendPacketFieldDelta(1, 1, 0xd, &ret);
	cm_RequestChangeAttribute();
	cm_RequestChangeBits(*(int*) (entity + 4), 0x1c8, 4, 0, 0x4000);
	st = (*(GAME_TIMESTAMP*) &gm_ClockTimestampNow);
	gm_AddTime(&st, gm_RandomMod(4) + 1, gm_RandomMod(8) * 7, 0);
	if (entity[2] == 5) {
		i = 0;
		for (slotIdx = 0; slotIdx < 768; slotIdx++) {
			if (i >= gm_PlayerCount) {
				break;
			}
			if ((*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slotIdx].entity_type) == 6 ||
				(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slotIdx].entity_type) == 7) {
				{
					int dst;
					int n;

					n = sizeof(m);
					dst = (int) &m;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (dst);
						int fill_len_ = (int) (n);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte
					 * of eax), bytewise up to a 4-byte boundary, then dwords, then the tail.
					 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
					 * used. Asm because the original likely used an inline asm fill macro, and no
					 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
					mov edi, dst         ; edi = destination
					mov ebx, n           ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L1         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L1:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
					}
					/* clang-format on */
#endif
				}
				m.owner = (*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slotIdx].entity_id);
				m.kind = 0x69;
				m.target = -1;
				m.code = 9;
				m.at = st;
				m.who = 2;
				m.other = *(int*) (entity + 4);
				cm_SendCopyEntityData(&m);
				i++;
			}
		}
	}
	return 0x19;
}
#pragma optimize("", on)

/* ADDRESS: GOLD 0x0049a280 */
/* ADDRESS: GOLDTL 0x00499cc0 */
/* ADDRESS: GOLDDETL 0x00488700 */
/* ADDRESS: GOLDDE 0x0049a290 */
int ai_StartApsSparen(int unused, unsigned short* entity_id, int busy, B18_499cc0* out1, B18_499cc0* out2)
{
	B18_499cc0 b1;
	B18_499cc0 b2;
	AM_METHOD* method;
	int id;
	int i;

	if (busy != 0) {
		return 0;
	}
	b1.f8 = 1;
	b2.f8 = 1;
	b1.c0 = 0;
	b1.f4 = 0;
	b2.c0 = 0;
	b2.f4 = 0;
	id = ai_SelectBestMethod(0x1a, *entity_id, 0, &b1, &b2);
	if (id != 0) {
		method = &ai_method_Tables.am_Methods[id];
		for (i = 0; i < 4; i++) {
			if (method->effects[i].type == 0 && method->effects[i].value < 0.0f) {
				return 0x1a;
			}
		}
		for (i = 0; i < 4; i++) {
			if (method->other_effects[i].type == 0 && method->other_effects[i].value < 0.0f) {
				return 0x1a;
			}
		}
		*out1 = b1;
		*out2 = b2;
		return id;
	}
	return 0x1a;
}

/* ADDRESS: GOLDTL 0x00499db0 */
/* ADDRESS: GOLDDETL 0x004887f0 */
/* ADDRESS: GOLD 0x0049a370 */
/* ADDRESS: GOLDDE 0x0049a380 */
int cm_RunApsSparen(void)
{
	return 26;
}

/* ADDRESS: GOLD 0x0049a380 */
/* ADDRESS: GOLDDE 0x0049a390 */
/* ADDRESS: GOLDTL 0x00499dc0 */
/* ADDRESS: GOLDDETL 0x00488800 */
int ai_StartUseObjectMilitary(int methodKindArg, char* e, int busy, Pos* out1, Pos* out2)
{
	Slot slot;
	Counts cnt;
	F8_ai_StartUseObjectMilitary f;
	char* p;
	int kind;
	int found;
	int count;
	int sum;
	int roll;
	int r;
	char* q;

	kind = methodKindArg;
	if (kind == 0) {
		kind = 0x1c;
	}
	if (busy == 0 && methodKindArg == 0) {
		f.mask = 0x90010;
		f.b = 0;
		if (((int (*)(char* p, int kind, F8_ai_StartUseObjectMilitary f, int c, float r, int* out))
				 ai_FindEntityInFavorRange)(e, 4, f, 0, 100.0f, &found) != 0) {
			((void (*)(char**, int, int, int)) gm_ResolveEntityById)(&p, 0, 0, found);
			if (p != 0) {
				count = 0;
				sum = 0;
				q = (char*) ((int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x16c)) + 0x59;
				do {
					if (*(char**) (q - 0x59) == p) {
						count++;
						sum += *(unsigned char*) q;
					}
					q += 0x21c;
				} while ((int) q < ((int) spiel_ActorSlots.g_entity_base + 0x1c5));
				roll = (unsigned short) ((int (*)(unsigned short)) gm_RandomMod)(4);
				if (!((float) roll + (float) sum / (float) count < 6.0f)) {
					memset(&slot, 0, sizeof(slot));
					slot.id = 0x161;
					gm_CheckEntityObjectSlots(e, 1, &slot, &cnt);
					if (!(cnt.total == 6 && cnt.free == 0) && cnt.blocked != 1) {
						if (cnt.total < 6 && cnt.free == 0) {
							Pos a;
							Pos b;
							a.valid = 2;
							a.v[0] = slot.id;
							a.v[1] = 1;
							a.f14 = 0.05f;
							b.valid = 7;
							b.v[0] = *(int*) (e + 4);
							b.v[1] = 1;
							r = ai_SelectBestMethod(kind, *(unsigned short*) e, 2, &a, &b);
							if (r != 0) {
								*out1 = a;
								*out2 = b;
							}
							return r;
						}
						if (cnt.free != 0) {
							Pos a;
							Pos b;
							a.valid = 1;
							a.v[0] = slot.b;
							b.valid = 4;
							b.v[0] = ((BUILDING_RECORD*) p)->entity_id.s32;
							a.v[1] = 1;
							b.v[1] = -1;
							b.v[3] = 0x1b;
							*out1 = a;
							*out2 = b;
							return 0x1b;
						}
					}
				}
			}
		}
	}
	return 0;
}
/* ADDRESS: GOLD 0x0049a5a0 */
/* ADDRESS: GOLDTL 0x00499fe0 */
/* ADDRESS: GOLDDETL 0x00488a20 */
/* ADDRESS: GOLDDE 0x0049a5b0 */
int ai_RunUseObjectMilitary(char* e, int* p, int* q)
{
	float* d;
	unsigned short* s;
	Req r;

	s = gm_QueryEntities(*(int*) (e + 0x178), 1, 1, p[1]);
	if (!s) {
		return 0;
	}
	d = gm_LookupSpecialObject(*s);
	if (d) {
		r.special_object_slot = s;
		r.callback_arg0 = q[1];
		r.callback_arg1 = -1;
		r.effect_direction = 0;
		r.callback_done = 0;
		if (gm_UseSpecialObject((struct Ent*) e, (struct Cmd*) &r) == 1) {
			if (r.effect_direction == 1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_MILITARY].saved_effects[0].value =
					ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_MILITARY].effects[0].value * d[3];
				return 0x1b;
			}
			if (r.effect_direction == -1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_MILITARY].saved_effects[0].value =
					ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_MILITARY].effects[0].value * d[3] * -0.5f;
			}
			return 0x1b;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0049a0c0 */
/* ADDRESS: GOLDDETL 0x00488b00 */
/* ADDRESS: GOLDDE 0x0049a690 */
int ai_StartUseObjectAnsehen(int kind, char* entity, int busy, Msg* out1, Msg* out2)
{
	Slot_ai_StartUseObjectAnsehen slot[12];
	Counts_ai_StartUseObjectAnsehen cnt;
	Msg a;
	Msg b;
	Rec18 q;
	int r;
	int i;
	int k;
	int total;
	int free;

	k = kind;
	if (k == 0) {
		k = 0x1c;
	}
	if (busy != 0 || kind != 0) {
		return 0;
	}
	memset(slot, 0, sizeof(slot));
	slot[0].special_object_id = 0x155;
	slot[1].special_object_id = 0x15d;
	slot[2].special_object_id = 0x157;
	slot[3].special_object_id = 0x15f;
	slot[4].special_object_id = 0x159;
	slot[5].special_object_id = 0x165;
	slot[6].special_object_id = 0x166;
	slot[7].special_object_id = 0x16b;
	slot[8].special_object_id = 0x170;
	slot[9].special_object_id = 0x167;
	slot[10].special_object_id = 0x229;
	slot[11].special_object_id = 0x2b6;
	gm_CheckEntityObjectSlots(entity, 12, slot, &cnt);
	total = cnt.total;
	free = cnt.free;
	if (total == 6 && free == 0) {
		return 0;
	}
	if (cnt.blocked == 12) {
		return 0;
	}
	if (total < 6) {
		if (free != 0) {
			goto pick_used;
		}
	}
	else {
		if (free != 0) {
			goto pick_used;
		}
		return 0;
	}
	{
		if (!amt_GetRoleTemplate(((Ent*) entity)->role_template_index, &q)) {
			i = 7;
		}
		else {
			if (q.role_level < 4) {
				i = 0;
			}
			else if (q.role_level < 7) {
				i = 2;
			}
			else {
				i = 4;
			}
		}
		while (slot[i].availability_value != 0) {
			i = (i + 1) % 12;
		}
		b.type = 2;
		b.a = slot[i].special_object_id;
		b.b = 1;
		b.f = 0.05f;
		a.type = 7;
		a.a = ((Ent*) entity)->entity_id;
		a.b = 1;
		r = ai_SelectBestMethod(k, ((Ent*) entity)->entity_index, 2, &b, &a);
		if (r != 0) {
			*out1 = b;
			*out2 = a;
		}
		return r;
	}
pick_used:
	i = ((int (*)(unsigned short)) gm_RandomMod)(12) & 0xffff;
	while (slot[i].availability_value < 1) {
		i = (i + 1) % 12;
	}
	a.type = 1;
	a.a = slot[i].object_entity_id;
	a.b = 1;
	b.type = 0;
	b.a = -1;
	b.b = -1;
	b.d = 0x1c;
	if (i == 9) {
		unsigned short picked;
		int mask;
		mask = (((Ent*) entity)->gender ? 1 : 2) | 0xf00500;
		if (ai_SelectRankedCandidates(
				(unsigned short*) entity,
				1,
				&mask,
				10.0f,
				(((int (*)(unsigned short)) gm_RandomMod)(0x20) & 0xffff) + 40.0f,
				&picked
			) == 0) {
			return 0;
		}
		b.type = 7;
		b.a = ((Ent*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[picked].entity_id;
		b.b = -1;
	}
	else if (i == 10) {
		int mask;
		unsigned short picked;
		mask = (((Ent*) entity)->gender == 1 ? 2 : 1) | 0xf00500;
		if (ai_SelectRankedCandidates(
				(unsigned short*) entity,
				1,
				&mask,
				10.0f,
				(((int (*)(unsigned short)) gm_RandomMod)(0x20) & 0xffff) + 40.0f,
				&picked
			) == 0) {
			return 0;
		}
		b.type = 7;
		b.a = ((Ent*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[picked].entity_id;
		b.b = -1;
	}
	else if (i == 8) {
		r = ai_SelectBestMethod(k, ((Ent*) entity)->entity_index, 3, &a, &b);
		if (r != 0) {
			*out1 = a;
			*out2 = b;
		}
		return r;
	}
	*out1 = a;
	*out2 = b;
	return 0x1c;
}

/* ADDRESS: GOLD 0x0049aa70 */
/* ADDRESS: GOLDTL 0x0049a4b0 */
/* ADDRESS: GOLDDETL 0x00488ef0 */
/* ADDRESS: GOLDDE 0x0049aa80 */
int ai_RunUseObjectAnsehen(char* e, int* p, int* q)
{
	float* d;
	unsigned short* s;
	Req r;

	s = gm_QueryEntities(*(int*) (e + 0x178), 1, 1, p[1]);
	if (!s) {
		return 0;
	}
	d = gm_LookupSpecialObject(*s);
	if (d) {
		r.special_object_slot = s;
		r.callback_arg0 = q[1];
		r.callback_arg1 = q[2];
		r.effect_direction = 0;
		r.callback_done = 0;
		if (gm_UseSpecialObject((struct Ent*) e, (struct Cmd*) &r) == 1) {
			if (r.effect_direction == 1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_ANSEHEN].saved_effects[0].value =
					ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_ANSEHEN].effects[0].value * d[3];
				return 0x1c;
			}
			if (r.effect_direction == -1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_ANSEHEN].saved_effects[0].value =
					ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_ANSEHEN].effects[0].value * d[3] * -0.5f;
			}
			return 0x1c;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0049a590 */
/* ADDRESS: GOLD 0x0049ab50 */
/* ADDRESS: GOLDDETL 0x00488fd0 */
/* ADDRESS: GOLDDE 0x0049ab60 */
int ai_StartUseObjectAps(
	int kind,
	char* actor,
	int busy,
	Msg_ai_StartUseObjectAps* out1,
	Msg_ai_StartUseObjectAps* out2
)
{
	int action = kind;
	Counts_ai_StartUseObjectAps cnt;
	Slot_ai_StartUseObjectAps slot[2];
	Msg_ai_StartUseObjectAps a;
	Msg_ai_StartUseObjectAps b;
	int r;
	int i;

	if (action == 0) {
		action = 0x1d;
	}
	if (busy == 0) {
		memset(slot, 0, sizeof(slot));
		slot[0].special_object_id = 0x173;
		slot[1].special_object_id = 0x15b;
		gm_CheckEntityObjectSlots(actor, 2, slot, &cnt);
		if ((cnt.total != 6 || cnt.free != 0) && cnt.blocked != 2) {
			if (cnt.total < 6 && cnt.free == 0) {
				i = gm_RandomMod(2);
				while (slot[i].availability_value != 0) {
					i = (i + 1) % 2;
				}
				a.type = 2;
				a.object = slot[i].special_object_id;
				a.b = 1;
				a.f = 0.05f;
				b.type = 7;
				b.object = *(int*) (actor + 4);
				b.b = 1;
				r = ai_SelectBestMethod(action, *(unsigned short*) actor, 2, &a, &b);
				if (r != 0) {
					*out1 = a;
					*out2 = b;
				}
				return r;
			}
			if (cnt.free != 0) {
				i = gm_RandomMod(2);
				while (slot[i].availability_value < 1) {
					i = (i + 1) % 2;
				}
				b.object = slot[i].object_entity_id;
				b.type = 1;
				b.b = 1;
				a.type = 0;
				a.object = -1;
				a.b = -1;
				a.d = 0x1d;
				if (i == 0) {
					r = ai_SelectBestMethod(action, *(unsigned short*) actor, 4, &b, &a);
					if (r != 0) {
						*out1 = b;
						*out2 = a;
					}
					return r;
				}
				*out1 = b;
				*out2 = a;
				return 0x1d;
			}
		}
	}
	return 0;
}

/* Method 0x1d (UseObject) start callback: looks up the target object record and its
 * type entry, queries it, and stores the resulting speed (+/-) in the shared float. */
/* ADDRESS: GOLDTL 0x0049a7b0 */
/* ADDRESS: GOLDDETL 0x004891f0 */
/* ADDRESS: GOLDDE 0x0049ad80 */
/* ADDRESS: GOLD 0x0049ad70 */
int ai_RunUseObjectAps(char* ctx, int* arg)
{
	char* e;
	char* rec;
	int r;
	float t;
	UseObjectQuery q;

	e = gm_QueryEntities(*(int*) (ctx + 0x178), 1, 1, arg[1]);
	r = 0;
	if (!e) {
		return r;
	}
	rec = (char*) gm_LookupSpecialObject(((OBJECT_INSTANCE*) e)->type.u16);
	if (rec) {
		q.special_object_slot = e;
		q.callback_arg0 = -1;
		q.callback_arg1 = -1;
		q.effect_direction = 0;
		q.callback_done = 0;
		if (gm_UseSpecialObject((struct Ent*) ctx, (struct Cmd*) &q) == 1) {
			if (q.effect_direction == 1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_APS].saved_effects[0].value =
					ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_APS].effects[0].value *
					((SPECIAL_OBJECT_OFFER*) rec)->f_c;
				return 0x1d;
			}
			if (q.effect_direction == -1) {
				t = ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_APS].effects[0].value *
					((SPECIAL_OBJECT_OFFER*) rec)->f_c;
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_APS].saved_effects[0].value = -(t * 0.5f);
			}
			return 0x1d;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0049a880 */
/* ADDRESS: GOLDDETL 0x004892c0 */
/* ADDRESS: GOLDDE 0x0049ae50 */
int ai_StartEducationObject(int kind, char* e, int busy, Msg* out1, Msg* out2)
{
	Slot_ai_RunUseObjectAps slots[4];
	Msg m2;
	Msg m1;
	Counts_ai_RunUseObjectAps cnt;
	int idx;
	int result;
	int selection_kind;

	selection_kind = kind != 0 ? kind : 0x1e;
	if (busy == 0) {
		memset(slots, 0, sizeof slots);
		slots[0].special_object_id = 0x168;
		slots[1].special_object_id = 0x16c;
		slots[2].special_object_id = 0x297;
		slots[3].special_object_id = 0x2b7;
		gm_CheckEntityObjectSlots(e, 4, slots, &cnt);
		if (!(cnt.total == 6 && cnt.free == 0) && cnt.blocked != 4) {
			if (cnt.total >= 6 || cnt.free != 0) {
				if (cnt.free != 0) {
					idx = gm_RandomMod(4) & 0xffff;
					while (slots[idx].availability_value < 1) {
						idx = (idx + 1) % 4;
					}
					m1.type = 1;
					m1.b = 1;
					m1.a = slots[idx].object_entity_id;
					*out1 = m1;
					m2.type = 0;
					m2.a = -1;
					m2.b = -1;
					m2.d = 0x1e;
					*out2 = m2;
					return 0x1e;
				}
			}
			else {
				idx = gm_RandomMod(4) & 0xffff;
				while (slots[idx].availability_value != 0) {
					idx = (idx + 1) % 4;
				}
				m1.type = 2;
				m1.b = 1;
				m1.a = slots[idx].special_object_id;
				m1.f = 0.05f;
				m2.type = 7;
				m2.a = *(int*) (e + 4);
				m2.b = 1;
				result = ai_SelectBestMethod(selection_kind, *(unsigned short*) e, 2, &m1, &m2);
				if (result != 0) {
					*out1 = m1;
					*out2 = m2;
				}
				return result;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0049b040 */
/* ADDRESS: GOLDTL 0x0049aa80 */
/* ADDRESS: GOLDDETL 0x004894c0 */
/* ADDRESS: GOLDDE 0x0049b050 */
int ai_RunEducationObject(char* entity, int* action)
{
	float* objData;
	unsigned short* slot;
	Req req;

	slot = gm_QueryEntities(*(int*) (entity + 0x178), 1, 1, action[1]);
	if (!slot) {
		return 0;
	}
	objData = gm_LookupSpecialObject(*slot);
	if (objData) {
		req.special_object_slot = slot;
		req.callback_arg0 = -1;
		req.callback_arg1 = -1;
		req.effect_direction = 0;
		req.callback_done = 0;
		if (gm_UseSpecialObject((struct Ent*) entity, (struct Cmd*) &req) == 1) {
			if (req.effect_direction == 1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_BILDUNG].saved_effects[0].value =
					ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_BILDUNG].effects[0].value * objData[3];
				return 0x1e;
			}
			if (req.effect_direction == -1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_BILDUNG].saved_effects[0].value =
					-(ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_BILDUNG].effects[0].value * objData[3]);
			}
			return 0x1e;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0049ab50 */
/* ADDRESS: GOLD 0x0049b110 */
/* ADDRESS: GOLDDETL 0x00489590 */
/* ADDRESS: GOLDDE 0x0049b120 */
int ai_StartUseObjectUnversehrtheit(int kind, char* entity, int busy, Msg* out1, Msg* out2)
{
	Counts_ai_StartUseObjectUnversehrtheit cnt;
	Slot_ai_StartUseObjectUnversehrtheit slot;
	Msg a;
	Msg b;
	int r;

	if (kind == 0) {
		kind = 0x1f;
	}
	if (busy == 0) {
		memset(&slot, 0, sizeof(slot));
		if (*(int*) (entity + 0x2c) != 0) {
			slot.special_object_id = 0x17e;
		}
		else if (gm_RandomMod(3) == 0) {
			slot.special_object_id = 0x175;
		}
		else {
			return 0;
		}
		gm_CheckEntityObjectSlots(entity, 1, &slot, &cnt);
		if ((cnt.total != 6 || cnt.free != 0) && cnt.blocked != 1) {
			if (cnt.total < 6 && cnt.free == 0) {
				a.type = 2;
				a.a = slot.special_object_id;
				a.b = 1;
				a.f = 0.05f;
				b.type = 7;
				b.a = *(int*) (entity + 4);
				b.b = 1;
				r = ai_SelectBestMethod(kind, *(unsigned short*) entity, 2, &a, &b);
				if (r != 0) {
					*out1 = a;
					*out2 = b;
				}
				return r;
			}
			if (cnt.free != 0) {
				a.a = -1;
				a.b = -1;
				b.a = slot.object_entity_id;
				b.type = 1;
				b.b = 1;
				a.type = 0;
				a.d = 0x1f;
				r = ai_SelectBestMethod(kind, *(unsigned short*) entity, 4, &b, &a);
				if (r != 0) {
					*out1 = b;
					*out2 = a;
				}
				return r;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0049b2a0 */
/* ADDRESS: GOLDTL 0x0049ace0 */
/* ADDRESS: GOLDDETL 0x00489720 */
/* ADDRESS: GOLDDE 0x0049b2b0 */
int ai_RunUseObjectUnversehrtheit(char* entity, int* args)
{
	float* objDef;
	unsigned short* item;
	Req req;

	item = gm_QueryEntities(*(int*) (entity + 0x178), 1, 1, args[1]);
	if (!item) {
		return 0;
	}
	objDef = gm_LookupSpecialObject(*item);
	if (objDef) {
		req.special_object_slot = item;
		req.callback_arg0 = -1;
		req.callback_arg1 = -1;
		req.effect_direction = 0;
		req.callback_done = 0;
		if (gm_UseSpecialObject((struct Ent*) entity, (struct Cmd*) &req) == 1) {
			if (req.effect_direction == 1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_UNVERSEHRTHEIT].saved_effects[0].value =
					ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_UNVERSEHRTHEIT].effects[0].value * objDef[3];
				return 0x1f;
			}
			if (req.effect_direction == -1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_UNVERSEHRTHEIT].saved_effects[0].value =
					-(ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_UNVERSEHRTHEIT].effects[0].value * objDef[3]);
			}
			return 0x1f;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0049adb0 */
/* ADDRESS: GOLD 0x0049b370 */
/* ADDRESS: GOLDDETL 0x004897f0 */
/* ADDRESS: GOLDDE 0x0049b380 */
int ai_StartUseDynastyObject(int kind, char* e, int busy, Msg* out1, Msg* out2)
{
	int result;
	Counts_ai_StartUseDynastyObject cnt;
	Msg b;
	Msg a;
	Slot_ai_StartUseDynastyObject slots[3];
	ENTITY_SLOT* s;
	ENTITY_SLOT* rec;
	void* o;
	int i;
	int r;
	int n;
	int type;
	int* p;
	int* q;

	type = kind;
	if (type == 0) {
		type = 0x20;
	}
	if (busy != 0) {
		result = 0;
		goto done;
	}
	if (kind != 0) {
		result = 0;
		goto done;
	}
	p = (int*) (e + 0x5c);
	q = p + 3;
	for (i = 3; i < 8; i++, q++) {
		o = gm_LookupEntityRecordById(*q);
		if (o != 0 && *(unsigned short*) ((char*) o + 0xa) < 0x28) {
			break;
		}
	}
	q = p + 3;
	for (i = 3; i < 8; i++, q++) {
		s = gm_LookupEntityRecordById(*q);
		if (s != 0 && s->profession_type < 0x28) {
			break;
		}
	}
	memset(slots, 0, sizeof(slots));
	if (s != 0) {
		slots[0].special_object_id = 0x162;
		slots[1].special_object_id = 0x163;
		slots[2].special_object_id = 0x164;
		n = 3;
	}
	else if (*(int*) (e + 0x5c) == -1) {
		o = ((void* (*)(int, int, int) ) he_StartHandlungSearch)(1, 0, 0x41);
		while (o != 0) {
			if (*(int*) ((char*) o + 0xac) == *(int*) (e + 4)) {
				rec = gm_LookupEntityRecordById(*(int*) ((char*) o + 0xb0));
				if (rec == 0) {
					return 0;
				}
				slots[0].special_object_id = 0x167;
				slots[1].special_object_id = 0;
				slots[2].special_object_id = 0;
				n = 1;
				goto build;
			}
			o = he_fn_Handlung();
		}
		slots[0].special_object_id = 0x170;
		slots[1].special_object_id = 0;
		slots[2].special_object_id = 0;
		n = 1;
	}
	else {
		result = 0;
		goto done;
	}
build:
	gm_CheckEntityObjectSlots(e, n, slots, &cnt);
	if (cnt.total == 6 && cnt.free == 0) {
		result = 0;
		goto done;
	}
	if (cnt.blocked == n) {
		result = 0;
		goto done;
	}
	if (cnt.total < 6) {
		if (cnt.free == 0) {
			r = gm_RandomMod(n);
			while (slots[r].availability_value != 0) {
				r = (r + 1) % n;
			}
			a.type = 2;
			a.a = slots[r].special_object_id;
			a.b = 1;
			a.f = 0.05f;
			b.type = 7;
			b.a = *(int*) (e + 4);
			b.b = 1;
			r = ai_SelectBestMethod(type, *(unsigned short*) e, 2, &a, &b);
			result = r;
			if (r == 0) {
				goto done;
			}
			*out1 = a;
			*out2 = b;
			goto done;
		}
	}
	else {
		if (cnt.free == 0) {
			result = 0;
			goto done;
		}
	}
	r = gm_RandomMod(n);
	while (slots[r].availability_value < 1) {
		r = (r + 1) % n;
	}
	a.type = 1;
	a.a = slots[r].object_entity_id;
	a.b = 1;
	a.f = 0.05f;
	switch (slots[r].special_object_id) {
	case 0x170:
		b.a = -1;
		b.type = 0;
		b.b = -1;
		break;
	case 0x167:
		b.a = rec->entity_id.s32;
		b.type = 7;
		b.b = -1;
		break;
	case 0x162:
	case 0x163:
	case 0x164:
		b.a = s->entity_id.s32;
		b.type = 7;
		b.b = -1;
		break;
	default:
		result = 0;
		goto done;
	}
	b.d = 0x20;
	if (slots[r].special_object_id == 0x170) {
		r = ai_SelectBestMethod(type, *(unsigned short*) e, 3, &a, &b);
		result = r;
		if (r == 0) {
			goto done;
		}
		*out1 = a;
		*out2 = b;
		goto done;
	}
	*out1 = a;
	*out2 = b;
	result = 0x20;
done:
	return result;
}

/* ADDRESS: GOLD 0x0049b6e0 */
/* ADDRESS: GOLDTL 0x0049b120 */
/* ADDRESS: GOLDDETL 0x00489b60 */
/* ADDRESS: GOLDDE 0x0049b6f0 */
int ai_RunUseDynastyObject(char* entity, int* itemReq, int* targetReq)
{
	float* itemProto;
	unsigned short* item;
	Req req;

	item = gm_QueryEntities(*(int*) (entity + 0x178), 1, 1, itemReq[1]);
	if (!item) {
		return 0;
	}
	itemProto = gm_LookupSpecialObject(*item);
	if (itemProto) {
		req.special_object_slot = item;
		req.callback_arg0 = targetReq[1];
		req.callback_arg1 = -1;
		if (gm_UseSpecialObject((struct Ent*) entity, (struct Cmd*) &req) == 1) {
			if (req.effect_direction == 1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_DYNASTIE].saved_effects[0].value =
					ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_DYNASTIE].effects[0].value * itemProto[3];
				return 0x20;
			}
			if (req.effect_direction == -1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_DYNASTIE].saved_effects[0].value =
					-(ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_DYNASTIE].effects[0].value * itemProto[3] *
					  0.5f);
			}
			return 0x20;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0049b1f0 */
/* ADDRESS: GOLD 0x0049b7b0 */
/* ADDRESS: GOLDDETL 0x00489c30 */
/* ADDRESS: GOLDDE 0x0049b7c0 */
int ai_StartUseObjectGemeinheit(
	int kind,
	char* e,
	int busy,
	Msg_ai_StartUseObjectGemeinheit* out1,
	Msg_ai_StartUseObjectGemeinheit* out2
)
{
	Slot_ai_StartUseObjectGemeinheit slot[12];
	Counts_ai_StartUseObjectGemeinheit cnt;
	Slot_ai_StartUseObjectGemeinheit* sv;
	Msg_ai_StartUseObjectGemeinheit a;
	unsigned int colors[2];
	Msg_ai_StartUseObjectGemeinheit b;
	ENTITY_FAVOR_FILTER f;
	unsigned short ids[2];
	int found;
	int k;
	int ncolors;
	int r;
	int i;

	k = kind;
	if (kind == 0) {
		k = 0x1c;
	}
	if (busy != 0 || kind != 0) {
		return 0;
	}
	memset(slot, 0, sizeof(slot));
	slot[0].special_object_id = 0x169;
	slot[1].special_object_id = 0x16a;
	slot[2].special_object_id = 0x177;
	slot[3].special_object_id = 0x178;
	slot[4].special_object_id = 0x17d;
	slot[5].special_object_id = 0x16d;
	slot[6].special_object_id = 0x17b;
	slot[7].special_object_id = 0x22c;
	slot[8].special_object_id = 0x22b;
	slot[9].special_object_id = 0x22d;
	slot[10].special_object_id = 0x29a;
	slot[11].special_object_id = 0x29c;
	gm_CheckEntityObjectSlots(e, 12, slot, &cnt);
	if (cnt.total == 6 && cnt.free == 0) {
		return 0;
	}
	if (cnt.blocked == 0xc) {
		return 0;
	}
	if (cnt.total < 6 && cnt.free == 0) {
		i = gm_RandomMod(0xc);
		while (slot[i].availability_value != 0) {
			i = (i + 1) % 12;
		}
		r = *(int*) (e + 4);
		a.object = slot[i].special_object_id;
		a.b = 1;
		b.b = 1;
		a.type = 2;
		a.f = 0.05f;
		b.type = 7;
		b.object = r;
		r = ai_SelectBestMethod(k, *(unsigned short*) e, 2, &a, &b);
		if (r != 0) {
			*out1 = a;
			*out2 = b;
		}
		return r;
	}
	if (cnt.free == 0) {
		return 0;
	}
	i = gm_RandomMod(0xc);
	while (slot[i].availability_value < 1) {
		i = (i + 1) % 12;
	}
	a.type = 1;
	a.object = slot[i].object_entity_id;
	a.b = 1;
	a.f = 0.05f;
	sv = &slot[i];
	if (sv->special_object_id != 0x169 && sv->special_object_id != 0x16d) {
		if (sv->special_object_id == 0x29a) {
			ncolors = 1;
			colors[0] = 0xf00d00;
		}
		else {
			ncolors = 1;
			colors[0] = 0xf00500;
		}
	}
	else {
		ncolors = 2;
		colors[0] = 0xf00500;
		colors[1] = 0xf00500;
	}
	if (sv->special_object_id == 0x177) {
		colors[0] |= 0x10000;
	}
	if (sv->special_object_id == 0x178) {
		f.filterLo = 0xa07c4390;
		f.filterHi = 1;
		found = -1;
		if (ai_FeudTargetEntity == 0 || (((int (*)(char* p, int kind, ENTITY_FAVOR_FILTER f, int c, float r, int* out))
											  ai_FindEntityInFavorRange)(ai_FeudTargetEntity, 4, f, 0, 100.0f, &found),
										 found == -1)) {
			if (((int (*)(char* p, int kind, ENTITY_FAVOR_FILTER f, int c, float r, int* out))
					 ai_FindEntityInFavorRange)(e, 6, f, 0, (float) gm_RandomMod(0x40), &found) == 0) {
				return 0;
			}
		}
	}
	else {
		if (((int (*)(char*, int, unsigned int*, int, float, unsigned short*))
				 ai_SelectRankedCandidates)(e, ncolors, colors, 0, (float) gm_RandomMod(0x40), ids) == 0) {
			return 0;
		}
	}
	switch (sv->special_object_id) {
	case 0x169:
	case 0x16d:
		b.type = 7;
		b.object = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + (ids[0] & 0xffff) * 540);
		b.b = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + (ids[1] & 0xffff) * 540);
		break;
	case 0x16a:
		b.type = 7;
		b.b = -1;
		b.object = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + (ids[0] & 0xffff) * 540);
		break;
	case 0x177:
		b.type = 4;
		b.object =
			*(int*) (*(char**) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + (ids[0] & 0xffff) * 540 + 0x16c) +
					 1);
		b.b = -1;
		break;
	case 0x178:
		b.type = 4;
		b.object = found;
		b.b = -1;
		break;
	case 0x17b:
	case 0x17d:
	case 0x22b:
	case 0x22c:
	case 0x22d:
	case 0x29a:
	case 0x29c:
		b.type = 7;
		b.b = -1;
		b.object = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + (ids[0] & 0xffff) * 540);
		break;
	default:
		return 0;
	}
	b.d = 0x21;
	r = 0x21;
	if (i > 1) {
		r = ai_SelectBestMethod(k, *(unsigned short*) e, 4, &a, &b);
		if (r != 0) {
			*out1 = a;
			*out2 = b;
		}
		return r;
	}
	*out1 = a;
	*out2 = b;
	return r;
}

/* ADDRESS: GOLDTL 0x0049b680 */
/* ADDRESS: GOLDDETL 0x0048a0c0 */
/* ADDRESS: GOLDDE 0x0049bc50 */
int ai_RunUseObjectGemeinheit(char* e, int* p, int* q)
{
	float* d;
	unsigned short* s;
	Req r;

	s = gm_QueryEntities(*(int*) (e + 0x178), 1, 1, p[1]);
	if (!s) {
		return 0;
	}
	d = gm_LookupSpecialObject(*s);
	if (d) {
		r.special_object_slot = s;
		r.callback_arg0 = q[1];
		r.callback_arg1 = q[2];
		if (gm_UseSpecialObject((struct Ent*) e, (struct Cmd*) &r) == 1) {
			if (r.effect_direction == 1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].saved_effects[0].value =
					ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].effects[0].value * d[3];
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].saved_effects[1].value =
					ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].effects[1].value * d[3];
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].saved_effects[2].value =
					ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].effects[2].value * d[3];
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].saved_effects[3].value =
					ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].effects[3].value * d[3];
				return 0x21;
			}
			if (r.effect_direction == -1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].saved_effects[0].value =
					-(ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].effects[0].value * d[3] * 0.5f);
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].saved_effects[1].value =
					-(ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].effects[1].value * d[3] * 0.5f);
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].saved_effects[2].value =
					-(ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].effects[2].value * d[3] * 0.5f);
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].saved_effects[3].value =
					-(ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].effects[3].value * d[3] * 0.5f);
			}
			return 0x21;
		}
	}
	return 0;
}

/* Each arm declares its own message pair (block scope) so the pair lands in
 * the reference slots; every arm keeps its own call-and-copy tail, which c2
 * cross-jumps into one call site as in the reference. */
/* ADDRESS: GOLDDETL 0x0048a200 */
/* ADDRESS: GOLDDE 0x0049bd90 */
int ai_StartUseObjectSicherheit(int kind, char* entity, int busy, Msg* out1, Msg* out2)
{
	Slot_ai_StartUseObjectSicherheit slots[10];
	Counts_ai_StartUseObjectSicherheit cnt;
	int r;
	int i;

	r = kind;
	if (r == 0) {
		r = 0x22;
	}
	if (busy == 0 && kind == 0) {
		memset(slots, 0, sizeof(slots));
		slots[0].special_object_id = 0x17c;
		slots[1].special_object_id = 0x171;
		slots[2].special_object_id = 0x16f;
		slots[3].special_object_id = 0x15c;
		slots[4].special_object_id = 0x15a;
		slots[5].special_object_id = 0x22e;
		slots[6].special_object_id = 0x22a;
		slots[7].special_object_id = 0x2b4;
		slots[8].special_object_id = 0x2b5;
		slots[9].special_object_id = 0x2b3;
		gm_CheckEntityObjectSlots(entity, 10, slots, &cnt);
		if ((cnt.total != 6 || cnt.free != 0) && cnt.blocked != 10) {
			if (cnt.total < 6 && cnt.free == 0) {
				Msg a;
				Msg b;

				i = gm_RandomMod(10);
				while (slots[i].availability_value != 0) {
					i = (i + 1) % 10;
				}
				a.type = 2;
				a.a = slots[i].special_object_id;
				a.b = 1;
				a.f = 0.05f;
				b.type = 7;
				b.a = *(int*) (entity + 4);
				b.b = 1;
				r = ai_SelectBestMethod(r, *(unsigned short*) entity, 2, &a, &b);
				if (r != 0) {
					*out1 = a;
					*out2 = b;
				}
				return r;
			}
			if (cnt.free != 0) {
				Msg a;
				Msg b;

				i = gm_RandomMod(10);
				while (slots[i].availability_value < 1) {
					i = (i + 1) % 10;
				}
				a.type = 1;
				a.a = slots[i].object_entity_id;
				a.b = 1;
				b.type = 0;
				b.a = -1;
				b.b = -1;
				b.d = 0x22;
				if (i == 0) {
					r = ai_SelectBestMethod(r, *(unsigned short*) entity, 4, &a, &b);
					if (r != 0) {
						*out1 = a;
						*out2 = b;
					}
					return r;
				}
				if (i < 4) {
					r = ai_SelectBestMethod(r, *(unsigned short*) entity, 3, &a, &b);
					if (r != 0) {
						*out1 = a;
						*out2 = b;
					}
					return r;
				}
				*out1 = a;
				*out2 = b;
				return 0x22;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0049bff0 */
/* ADDRESS: GOLDTL 0x0049ba30 */
/* ADDRESS: GOLDDETL 0x0048a470 */
/* ADDRESS: GOLDDE 0x0049c000 */
int ai_RunSecurityObject(char* e, int* p)
{
	float* d;
	unsigned short* s;
	Req r;

	s = gm_QueryEntities(*(int*) (e + 0x178), 1, 1, p[1]);
	if (!s) {
		return 0;
	}
	d = gm_LookupSpecialObject(*s);
	if (d) {
		r.special_object_slot = s;
		r.callback_arg0 = -1;
		r.callback_arg1 = -1;
		r.effect_direction = 0;
		r.callback_done = 0;
		if (gm_UseSpecialObject((struct Ent*) e, (struct Cmd*) &r) == 1) {
			if (r.effect_direction == 1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_SICHERHEIT].saved_effects[0].value =
					ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_SICHERHEIT].effects[0].value * d[3];
				return 0x22;
			}
			if (r.effect_direction == -1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_SICHERHEIT].saved_effects[0].value =
					ai_method_Tables.am_Methods[am_METHOD_USE_OBJECT_SICHERHEIT].effects[0].value * d[3] * -0.5f;
			}
			return 0x22;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0049c0c0 */
/* ADDRESS: GOLDTL 0x0049bb00 */
/* ADDRESS: GOLDDETL 0x0048a540 */
/* ADDRESS: GOLDDE 0x0049c0d0 */
int ai_ScoreUseParfuem(
	float* first_score,
	float* second_score,
	int method_index,
	char* entity,
	int unused,
	int first_result,
	char* second_result
)
{
	GM_LAW_ENTRY st;

	*first_score = 0;
	*second_score = 0;
	if ((int) ((AM_METHOD_RESULT*) second_result)->param < 0x1c ||
		(int) ((AM_METHOD_RESULT*) second_result)->param > 0x22) {
		return 0;
	}
	gm_GetLawEntry(0x11, &st);
	if (st.value) {
		return ai_ComputeActionScore(first_score, second_score, method_index, entity, &st);
	}
	return ai_ComputeBaseActionScore(
		first_score,
		second_score,
		method_index,
		entity,
		unused,
		(void*) first_result,
		second_result
	);
}

/* ADDRESS: GOLD 0x0049c160 */
/* ADDRESS: GOLDTL 0x0049bba0 */
/* ADDRESS: GOLDDETL 0x0048a5e0 */
/* ADDRESS: GOLDDE 0x0049c170 */
int ai_StartUseParfuem(int unusedParam, int unusedContext, int phaseFlag, unsigned char* state)
{
	if (*state == 1 && phaseFlag == 3) {
		return 35;
	}
	return 0;
}

/* ADDRESS: GOLD 0x0049c180 */
/* ADDRESS: GOLDTL 0x0049bbc0 */
/* ADDRESS: GOLDDETL 0x0048a600 */
/* ADDRESS: GOLDDE 0x0049c190 */
int ai_RunUseParfuem(char* actor, int* itemArgs, int* animData)
{
	float* props;
	unsigned short* slot;
	Req req;

	slot = gm_QueryEntities(*(int*) (actor + 0x178), 1, 1, itemArgs[1]);
	if (!slot) {
		return 0;
	}
	props = gm_LookupSpecialObject(*slot);
	if (props) {
		req.special_object_slot = slot;
		req.callback_arg0 = animData[1];
		req.callback_arg1 = animData[2];
		if (gm_UseSpecialObject((struct Ent*) actor, (struct Cmd*) &req) == 1) {
			if (req.effect_direction == 1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_PARFUEM].saved_effects[0].value =
					ai_method_Tables.am_Methods[animData[4]].effects[0].value * props[3];
				ai_method_Tables.am_Methods[am_METHOD_USE_PARFUEM].saved_effects[1].value =
					ai_method_Tables.am_Methods[animData[4]].effects[1].value * props[3];
				ai_method_Tables.am_Methods[am_METHOD_USE_PARFUEM].saved_effects[2].value =
					ai_method_Tables.am_Methods[animData[4]].effects[2].value * props[3];
				ai_method_Tables.am_Methods[am_METHOD_USE_PARFUEM].saved_effects[3].value =
					ai_method_Tables.am_Methods[animData[4]].effects[3].value * props[3];
				return 0x23;
			}
			if (req.effect_direction == -1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_PARFUEM].saved_effects[0].value =
					-(ai_method_Tables.am_Methods[animData[4]].effects[0].value * props[3] * 0.5f);
				ai_method_Tables.am_Methods[am_METHOD_USE_PARFUEM].saved_effects[1].value =
					-(ai_method_Tables.am_Methods[animData[4]].effects[1].value * props[3] * 0.5f);
				ai_method_Tables.am_Methods[am_METHOD_USE_PARFUEM].saved_effects[2].value =
					-(ai_method_Tables.am_Methods[animData[4]].effects[2].value * props[3] * 0.5f);
				ai_method_Tables.am_Methods[am_METHOD_USE_PARFUEM].saved_effects[3].value =
					-(ai_method_Tables.am_Methods[animData[4]].effects[3].value * props[3] * 0.5f);
			}
			return 0x23;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0049c310 */
/* ADDRESS: GOLDTL 0x0049bd50 */
/* ADDRESS: GOLDDETL 0x0048a790 */
/* ADDRESS: GOLDDE 0x0049c320 */
int ai_ScoreUseTrank(
	float* firstScore,
	float* secondScore,
	int idx,
	unsigned char* entity,
	int extra,
	int* firstResult,
	int* secondResult
)
{
	GM_LAW_ENTRY lawInfo;

	*firstScore = 0.0f;
	*secondScore = 0.0f;
	if (secondResult[4] < 0x1c || secondResult[4] > 0x22) {
		return 0;
	}
	gm_GetLawEntry(0x12, &lawInfo);
	if (lawInfo.value != 0) {
		return ai_ComputeActionScore(firstScore, secondScore, idx, (char*) entity, &lawInfo);
	}
	return ai_ComputeBaseActionScore(firstScore, secondScore, idx, entity, extra, firstResult, secondResult);
}

/* ADDRESS: GOLD 0x0049c3b0 */
/* ADDRESS: GOLDTL 0x0049bdf0 */
/* ADDRESS: GOLDDETL 0x0048a830 */
/* ADDRESS: GOLDDE 0x0049c3c0 */
int cm_StartUseTrank(int unused1, int unused2, int action_type, unsigned char* state)
{
	if (*state == 1 && action_type == 4) {
		return 36;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0049be10 */
/* ADDRESS: GOLD 0x0049c3d0 */
/* ADDRESS: GOLDDETL 0x0048a850 */
/* ADDRESS: GOLDDE 0x0049c3e0 */
int ai_RunUseTrank(char* entity, int* args, int* ctx)
{
	float* d;
	unsigned short* s;
	Req r;

	s = gm_QueryEntities(*(int*) (entity + 0x178), 1, 1, args[1]);
	if (!s) {
		return 0;
	}
	d = gm_LookupSpecialObject(*s);
	if (d) {
		r.special_object_slot = s;
		r.callback_arg0 = ctx[1];
		r.callback_arg1 = ctx[2];
		if (gm_UseSpecialObject((struct Ent*) entity, (struct Cmd*) &r) == 1) {
			if (r.effect_direction == 1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_TRANK].saved_effects[0].value =
					ai_method_Tables.am_Methods[ctx[4]].effects[0].value * d[3];
				ai_method_Tables.am_Methods[am_METHOD_USE_TRANK].saved_effects[1].value =
					ai_method_Tables.am_Methods[ctx[4]].effects[1].value * d[3];
				ai_method_Tables.am_Methods[am_METHOD_USE_TRANK].saved_effects[2].value =
					ai_method_Tables.am_Methods[ctx[4]].effects[2].value * d[3];
				ai_method_Tables.am_Methods[am_METHOD_USE_TRANK].saved_effects[3].value =
					ai_method_Tables.am_Methods[ctx[4]].effects[3].value * d[3];
				return 0x24;
			}
			if (r.effect_direction == -1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_TRANK].saved_effects[0].value =
					-(ai_method_Tables.am_Methods[ctx[4]].effects[0].value * d[3] * 0.5f);
				ai_method_Tables.am_Methods[am_METHOD_USE_TRANK].saved_effects[1].value =
					-(ai_method_Tables.am_Methods[ctx[4]].effects[1].value * d[3] * 0.5f);
				ai_method_Tables.am_Methods[am_METHOD_USE_TRANK].saved_effects[2].value =
					-(ai_method_Tables.am_Methods[ctx[4]].effects[2].value * d[3] * 0.5f);
				ai_method_Tables.am_Methods[am_METHOD_USE_TRANK].saved_effects[3].value =
					-(ai_method_Tables.am_Methods[ctx[4]].effects[3].value * d[3] * 0.5f);
			}
			return 0x24;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0049bfa0 */
/* ADDRESS: GOLD 0x0049c560 */
/* ADDRESS: GOLDDETL 0x0048a9e0 */
/* ADDRESS: GOLDDE 0x0049c570 */
int ai_StartSpionage(int code, short* target, int zero, char* out1, char* out2)
{
	int mask;
	int idx;
	int rnd;
	int thr;
	ENTITY_SLOT* p;
	int score;
	float first;

	mask = 0xf00500;
	rnd = gm_RandomMod(3) & 0xffff;
	thr = gm_GetSeasonTreasury((short*) target, gm_ActiveTownIndex);
	if (zero != 0) {
		return 0;
	}
	if (((
			int (*)(short*, int, int*, int, float, int*)
		) ai_SelectRankedCandidates)(target, 1, &mask, 0, ((double) (gm_RandomMod(0x19) & 0xffff) + 10.0), &idx) == 0) {
		return 0;
	}
	p = (ENTITY_SLOT*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[(unsigned short) idx];
	first = (float) gm_CalcPersonWealth(*target) * 0.005f;
	score =
		((float) (int) ((float) gm_CalcPersonWealth(p->entity_index.u16) * 0.005f + first) *
		 ((float) rnd * 0.33f + 1.0f));
	if ((float) thr * 0.22f < (float) score) {
		return 0;
	}
	if (he_StartHandlungSearch(2, 0, 0x18, 2, *(unsigned short*) target) != 0) {
		return 0;
	}
	*out1 = 7;
	*(int*) (out1 + 4) = p->entity_id.s32;
	*(int*) (out1 + 8) = 1;
	*(int*) (out1 + 0x10) = score;
	*out2 = 0;
	*(int*) (out2 + 4) = 0;
	*(int*) (out2 + 8) = 0;
	*(int*) (out2 + 0x10) = 0;
	return 0x25;
}

/* ADDRESS: GOLDTL 0x0049c130 */
/* ADDRESS: GOLDDETL 0x0048ab70 */
/* ADDRESS: GOLDDE 0x0049c700 */
int ai_RunSpionage(char* entity, char* request)
{
	char msg[0xf8];

	if (request[0] != 7) {
		return 0;
	}
	msg[4] = 0x18;
	msg[0x36] = 2;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (entity + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	if (*(char**) (entity + 0x170)) {
		*(int*) (msg + 0x58) = *(int*) (*(char**) (entity + 0x170) + 1);
	}
	else {
		*(int*) (msg + 0x58) = -1;
	}
	*(int*) (msg + 0x70) = *(int*) (request + 4);
	*(int*) (msg + 0x90) = *(int*) (request + 0x10);
	cm_SendLogAction((int) "spionage");
	cm_SendCopyEntityData(msg);
	cm_SendTraceEnd((int) "spionage");
	return 0x25;
}

/* ADDRESS: GOLD 0x0049c780 */
/* ADDRESS: GOLDTL 0x0049c1c0 */
/* ADDRESS: GOLDDETL 0x0048ac00 */
/* ADDRESS: GOLDDE 0x0049c790 */
int ai_StartObjektKaufen(int unusedParam, int actor, int k, char* it, char* out)
{
	char* g;
	char* s;
	int n;

	if (k == 2 && it[0] == 2) {
		g = gm_FindCityItemHolder(*(int*) (it + 4));
		if (g) {
			s = gm_QueryEntities(((OBJECT_INSTANCE*) g)->children, 1, 0, *(int*) (it + 4));
			if (s && gm_GetMsgField(g, s) >= 1) {
				n = gm_GetSeasonTreasury((short*) actor, gm_ActiveTownIndex);
				if (*(float*) (it + 0x14) > 0.0f && *(float*) (it + 0x14) < 1.0f) {
					n = (n * *(float*) (it + 0x14));
				}
				if (n >= (int) gm_GetSeasonPrice(*(int*) (it + 4), gm_ActiveTownIndex)) {
					out[0] = 1;
					*(int*) (out + 4) = ((OBJECT_INSTANCE*) g)->entity_id.s32;
					*(int*) (out + 8) = 1;
					return 0xc;
				}
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0049c870 */
/* ADDRESS: GOLDTL 0x0049c2b0 */
/* ADDRESS: GOLDDETL 0x0048acf0 */
/* ADDRESS: GOLDDE 0x0049c880 */
int ai_RunObjektKaufen(int* a, char* e, int* b)
{
	int n;

	if (*e != 2) {
		return 0;
	}
	n = gm_GetSeasonPrice(*(int*) (e + 4), ((char) gm_ActiveTownIndex));
	cm_SendSellObjekt(a[1], b[1], *(int*) (e + 4), *(int*) (e + 8), ((char) gm_ActiveTownIndex), n);
	return 0xc;
}

/* ADDRESS: GOLDTL 0x0049c310 */
/* ADDRESS: GOLDDETL 0x0048ad50 */
/* ADDRESS: GOLDDE 0x0049c8e0 */
int ai_StartAblassKaufen(int unused, char* e, int busy, char* out, char* kind)
{
	int crime_severity;
	int funds;
	char* list[8];
	int crime_count;
	int n;
	int h;
	int amt;
	char* p;
	char* t;
	float wealth_scale;

	if (busy == 0 && (*(unsigned int*) (e + 4) & 3) == (unsigned int) ((*(int*) &gm_ClockTimestampNow) % 4) &&
		(*(unsigned int*) (e + 4) & 7) ==
			(unsigned int) (((*(int*) ((char*) &gm_ClockTimestampNow + 0x4)) & 0xffff) % 8)) {
		crime_severity = gm_SumStraftatSeverity(*(int*) (e + 4));
		crime_count = gm_CountStraftatenForEntity(*(int*) (e + 4));
		if (gm_RandomMod(8) + 8 <= crime_severity) {
			n = 0;
			p = gm_StartFilteredEntitySearch(1, 5, 7);
			if (p != 0) {
				do {
					if (((BUILDING_RECORD*) p)->slot_index.u16 != 0xffff &&
						((BUILDING_RECORD*) p)->slot_index.u16 != *(unsigned short*) e && !(p[0x5a] & 1)) {
						list[n] = p;
						n++;
					}
					p = gm_FindNextFilteredEntity();
				} while (p != 0);
				if (n != 0) {
					t = list[gm_RandomMod(n)];
					if (*(int*) (e + 0x194) < 4) {
						funds = gm_GetSeasonTreasury((short*) e, gm_ActiveTownIndex);
						wealth_scale = gm_CalcPersonWealth(*(unsigned short*) e) * 0.005f;
						amt =
							(crime_severity *
							 ((200.0f - gm_CalcEntityFavor(*(unsigned short*) e, *(unsigned short*) (t + 0x27), 1)) *
							  0.01f) *
							 wealth_scale);
						amt = (int) MIN(MAX(amt * 0.01, 3200.0), 320000.0);
						if (gm_HasActiveSpecialObject(e, 0x2c6) != 0) {
							amt /= 2;
						}
						if (!(amt > funds * 0.44f)) {
							if (crime_count <= 1) {
								crime_count = 1;
							}
							out[0] = 4;
							*(int*) (out + 4) = *(int*) (t + 1);
							*(int*) (out + 0x10) = amt;
							*(float*) (out + 0x14) = crime_count;
							*kind = 0x12;
							return 0x26;
						}
					}
					else {
						h = *(int*) (e + 0x194) / 2;
						h += h & 1;
						amt = h / 2;
						if (amt > crime_count) {
							amt = crime_count;
							h = crime_count * 2;
						}
						out[0] = 4;
						*(int*) (out + 4) = *(int*) (t + 1);
						*(int*) (out + 0x10) = h;
						*(float*) (out + 0x14) = amt;
						*kind = 0xf;
						return 0x26;
					}
				}
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0049c590 */
/* ADDRESS: GOLDDETL 0x0048afd0 */
/* ADDRESS: GOLDDE 0x0049cb60 */
int ai_RunAblassKaufen(int entityArg, char* purchaseReq, char* commandArg)
{
	BUILDING_RECORD* rec;
	int itemMatch;
	int computedAmount;
	unsigned char cmd;
	int n;

	if (*(unsigned char*) purchaseReq != 4) {
		return 0;
	}
	rec = gm_StartFilteredEntitySearch(1, 1, *(int*) (purchaseReq + 4));
	if (rec == 0) {
		return 0;
	}
	if (rec->slot_index.u16 == 0xffff) {
		return 0;
	}
	itemMatch = ((int (*)(int, int, int, int, int)) gm_QueryEntities)(rec->object_list_head.s32, 2, 6, 0, 0xf2);
	cmd = *(unsigned char*) commandArg;
	if (cmd == 0x12) {
		n = *(int*) (purchaseReq + 0x10);
		computedAmount = ((float) n / log10(n));
		cm_BeginPacketFieldDelta((char*) entityArg, *(int*) (entityArg + 4));
		cm_AppendPacketFieldValue(4, 1, 0x1ac, purchaseReq + 0x10);
		cm_RequestChangeAttribute();
		cm_RequestTransferCurrencyNoKill(
			-1,
			*(int*) (entityArg + 4),
			((char) gm_ActiveTownIndex),
			*(int*) (purchaseReq + 0x10)
		);
		cm_RequestTransferCurrencyNoKill(
			*(int*) ((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[rec->slot_index.u16] +
					 4),
			-1,
			((char) gm_ActiveTownIndex),
			computedAmount
		);
		gs_ClearTargetStraftaten(*(int*) (entityArg + 4), *(float*) (purchaseReq + 0x14));
		he_NotifyAblassPurchase(
			entityArg,
			(char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[rec->slot_index.u16],
			(int) rec,
			computedAmount,
			*(int*) (purchaseReq + 0x10)
		);
		ai_method_Tables.am_Methods[am_METHOD_ABLASS_KAUFEN].saved_effects[0].value =
			ai_method_Tables.am_Methods[am_METHOD_ABLASS_KAUFEN].effects[0].value * *(float*) (purchaseReq + 0x14);
		ai_method_Tables.am_Methods[am_METHOD_ABLASS_KAUFEN].saved_effects[1].value =
			ai_method_Tables.am_Methods[am_METHOD_ABLASS_KAUFEN].effects[1].value * *(float*) (purchaseReq + 0x14);
		ai_method_Tables.am_Methods[am_METHOD_ABLASS_KAUFEN].saved_effects[2].value =
			ai_method_Tables.am_Methods[am_METHOD_ABLASS_KAUFEN].effects[2].value * *(float*) (purchaseReq + 0x14);
		return 0x26;
	}
	if (cmd == 0x0f && itemMatch != 0) {
		gs_ClearTargetStraftaten(*(int*) (entityArg + 4), *(float*) (purchaseReq + 0x14));
		gm_ModifyHealth(*(int*) (entityArg + 4), -*(int*) (purchaseReq + 0x10));
		gm_ModifyHealth(
			*(int*) ((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[rec->slot_index.u16] +
					 4),
			1
		);
		he_NotifyConfession(
			(void*) entityArg,
			&((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[rec->slot_index.u16],
			(int) rec
		);
		return 0x26;
	}
	return 0;
}

/* ADDRESS: GOLD 0x0049cd20 */
/* ADDRESS: GOLDTL 0x0049c760 */
/* ADDRESS: GOLDDETL 0x0048b1a0 */
/* ADDRESS: GOLDDE 0x0049cd30 */
int ai_StartUseAmt(int a, int b, int c, int* o1, int* o2)
{
	struct rec9c760 first;
	struct rec9c760 second;

	if (a != 0) {
		return 0;
	}
	if (c != 0) {
		return 0;
	}
	first.tag = 0;
	first.a = 0;
	first.b = 0;
	if (ai_SelectPrivilegeAction(0, b, 0, &first, &second) == 0) {
		return 0;
	}
	memcpy(o1, &first, sizeof(first));
	memcpy(o2, &second, sizeof(second));
	return 0x27;
}

/* ADDRESS: GOLD 0x0049cda0 */
/* ADDRESS: GOLDTL 0x0049c7e0 */
/* ADDRESS: GOLDDETL 0x0048b220 */
/* ADDRESS: GOLDDE 0x0049cdb0 */
int ai_RunUseAmt(int entity, int command, int parameters)
{
	return ai_ExecuteAmtAction((char*) entity, (char*) command, (char*) parameters) ? 0x27 : 0;
}

/* ADDRESS: GOLD 0x0049cdc0 */
/* ADDRESS: GOLDTL 0x0049c800 */
/* ADDRESS: GOLDDETL 0x0048b240 */
/* ADDRESS: GOLDDE 0x0049cdd0 */
int ai_ScoreDrohen(
	float* firstScore,
	float* secondScore,
	int methodIndex,
	unsigned char* entity,
	int extra,
	int* firstResult,
	int* secondResult
)
{
	GM_LAW_ENTRY law;

	*firstScore = 0.0f;
	*secondScore = 0.0f;
	gm_GetLawEntry(0x13, &law);
	if (law.value != 0) {
		return ai_ComputeActionScore(firstScore, secondScore, methodIndex, (char*) entity, &law);
	}
	return ai_ComputeBaseActionScore(firstScore, secondScore, methodIndex, entity, extra, firstResult, secondResult);
}

/* ADDRESS: GOLD 0x0049ce40 */
/* ADDRESS: GOLDTL 0x0049c880 */
/* ADDRESS: GOLDDETL 0x0048b2c0 */
/* ADDRESS: GOLDDE 0x0049ce50 */
int ai_StartDrohen(int unusedContext, unsigned short* actor, int phaseFlag, int* primaryOut, int* secondaryOut)
{
	int secondary_command[6];
	int primary_command[6];
	float duel_score;
	int method;
	char* p;
	char kind;

	(void) unusedContext;
	if (phaseFlag == 0) {
		p = (char*) actor;
		kind = p[2];
		if (*(char**) (p + 0x170) == 0) {
			if (kind != 3) {
				*(unsigned char*) primary_command = 5;
				primary_command[1] = 4;
				primary_command[2] = 1;
				*(unsigned char*) secondary_command = 0;
				secondary_command[1] = 0;
				secondary_command[2] = 0;
				method = ai_SelectBestMethod(0x28, *actor, 1, primary_command, secondary_command);
				if (method != 0) {
					memcpy(primaryOut, primary_command, sizeof(primary_command));
					memcpy(secondaryOut, secondary_command, sizeof(secondary_command));
				}
				return method;
			}
			if ((p[0x1e8] & 4) == 0) {
				return 0;
			}
		}
		else if (kind == 3) {
			if ((p[0x1e8] & 4) == 0) {
				return 0;
			}
		}
		else if (
			((unsigned short* (*)(int, int, ...))
				 gm_QueryEntities)(*(int*) (*(char**) (p + 0x170) + 0x5d), 2, 6, 0, 0x15) == 0
		) {
			*(unsigned char*) primary_command = 2;
			primary_command[1] = 0x15;
			primary_command[2] = 1;
			*(float*) &primary_command[5] = 0.44f;
			*(unsigned char*) secondary_command = 4;
			secondary_command[1] = *(int*) (*(char**) (p + 0x170) + 1);
			secondary_command[2] = 1;
			method = ai_SelectBestMethod(0x28, *actor, 1, primary_command, secondary_command);
			if (method != 0) {
				memcpy(primaryOut, primary_command, sizeof(primary_command));
				memcpy(secondaryOut, secondary_command, sizeof(secondary_command));
			}
			return method;
		}
		memset(primary_command, 0, sizeof(primary_command));
		memset(secondary_command, 0, sizeof(secondary_command));
		if (ai_SelectDrohenTarget(p, primary_command, secondary_command) == 0) {
			return 0;
		}
		{
			char* targetEnt =
				(char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[secondary_command[4]];
			duel_score = gm_CalcSkillDuelScore(p, targetEnt, 4);
		}
		if (!(gm_RandomFloat01() + duel_score >= 1.0f)) {
			*(unsigned char*) primary_command = 4;
			primary_command[1] = 3;
			primary_command[2] = 1;
			*(float*) &primary_command[5] = 0.0f;
			*(unsigned char*) secondary_command = 0;
			secondary_command[1] = 0;
			secondary_command[2] = 0;
			method = ai_SelectBestMethod(0x28, *actor, 0, primary_command, secondary_command);
			if (method != 0) {
				memcpy(primaryOut, primary_command, sizeof(primary_command));
				memcpy(secondaryOut, secondary_command, sizeof(secondary_command));
			}
			return method;
		}
		memcpy(primaryOut, primary_command, sizeof(primary_command));
		memcpy(secondaryOut, secondary_command, sizeof(secondary_command));
		return 0x28;
	}
	return 0;
}

/* ADDRESS: GOLD 0x0049d020 */
/* ADDRESS: GOLDTL 0x0049ca60 */
/* ADDRESS: GOLDDETL 0x0048b4a0 */
/* ADDRESS: GOLDDE 0x0049d030 */
int ai_RunDrohen(int actor, int unused_request, int target_request)
{
	return aip_ExecDrohen(actor, unused_request, target_request) ? 0x28 : 0;
}

/* ADDRESS: GOLD 0x0049d040 */
/* ADDRESS: GOLDTL 0x0049ca80 */
/* ADDRESS: GOLDDETL 0x0048b4c0 */
/* ADDRESS: GOLDDE 0x0049d050 */
int ai_ScorePamphlete(
	float* firstScore,
	float* secondScore,
	int methodIndex,
	unsigned char* entity,
	int skip,
	int* firstResult,
	int* secondResult
)
{
	GM_LAW_ENTRY law;

	if (skip != 0) {
		*firstScore = -1.0e30f;
		*secondScore = -1.0e30f;
		return 0;
	}
	*firstScore = 0;
	*secondScore = 0;
	gm_GetLawEntry(3, &law);
	if (law.value != 0) {
		return ai_ComputeActionScore(firstScore, secondScore, methodIndex, (char*) entity, &law);
	}
	return ai_ComputeBaseActionScore(firstScore, secondScore, methodIndex, entity, 0, firstResult, secondResult);
}

/* ADDRESS: GOLDTL 0x0049cb20 */
/* ADDRESS: GOLDDETL 0x0048b560 */
/* ADDRESS: GOLDDE 0x0049d0f0 */
int ai_StartPamphlete(int unused_method, char* e, int busy, Msg_ai_StartPamphlete* out1, Msg_ai_StartPamphlete* out2)
{
	Msg_ai_StartPamphlete a;
	Msg_ai_StartPamphlete b;
	Msg_ai_StartPamphlete c;
	Msg_ai_StartPamphlete d;
	int r;

	if (busy != 0) {
		return 0;
	}
	if (*(int*) (e + 0x1e8) & 0x100) {
		if (gm_RandomMod(4) != 0) {
			return 0;
		}
	}
	if (*(int*) (e + 0x170) == 0 && e[2] != 3) {
		a.type = 5;
		a.a = 4;
		a.b = 1;
		b.type = 0;
		b.a = 0;
		b.b = 0;
		r = ai_SelectBestMethod(0x28, *(unsigned short*) e, 1, &a, &b);
		if (r != 0) {
			*out1 = a;
			*out2 = b;
		}
		return r;
	}
	if (e[2] == 3) {
		if ((e[0x1e8] & 4) == 0) {
			return 0;
		}
	}
	else if (
		((char* (*)(int, int, int, int, int) ) gm_QueryEntities)(*(int*) (*(int*) (e + 0x170) + 0x5d), 2, 6, 0, 0x15) ==
		0
	) {
		a.type = 2;
		a.a = 0x15;
		a.b = 1;
		a.f = 0.44f;
		b.type = 4;
		b.a = *(int*) (*(int*) (e + 0x170) + 1);
		b.b = 1;
		r = ai_SelectBestMethod(0x29, *(unsigned short*) e, 1, &a, &b);
		if (r != 0) {
			*out1 = a;
			*out2 = b;
		}
		return r;
	}
	memset(&c, 0, sizeof(c));
	memset(&d, 0, sizeof(d));
	if (ai_SelectPamphletTarget(e, (char*) &c, (char*) &d) != 0) {
		*out1 = c;
		*out2 = d;
		return 0x29;
	}
	return 0;
}

/* ADDRESS: GOLD 0x0049d270 */
/* ADDRESS: GOLDTL 0x0049ccb0 */
/* ADDRESS: GOLDDETL 0x0048b6f0 */
/* ADDRESS: GOLDDE 0x0049d280 */
int ai_RunPamphlete(char* a, int b, int c)
{
	if (aip_ExecPamphlet(a, b, (char*) c) != 0) {
		cm_RequestChangeBits(*(int*) (a + 4), 0x1e8, 4, 0x100, 0);
		return 0x29;
	}
	return 0;
}

/* SIZE 0x18 */
/* ADDRESS: GOLDTL 0x0049cd00 */
/* ADDRESS: GOLD 0x0049d2c0 */
/* ADDRESS: GOLDDETL 0x0048b740 */
/* ADDRESS: GOLDDE 0x0049d2d0 */
int ai_StartAnschwaerzen(int unused_method, char* ent, int selection_mode, Blk24* o1, Blk24* o2)
{
	Blk24 b1;
	Blk24 b2;
	int r;

	(void) unused_method;
	if (selection_mode != 0 || ((*(int*) (ent + 0x1e8) & 0x200) && gm_RandomMod(8) != 0)) {
		return 0;
	}
	if (*(char**) (ent + 0x170) == 0 && *(unsigned char*) (ent + 2) != 3) {
		b1.kind = 5;
		b1.a = 4;
		b1.b = 1;
		b2.kind = 0;
		b2.a = 0;
		b2.b = 0;
		r = ai_SelectBestMethod(0x28, *(unsigned short*) ent, 1, &b1, &b2);
		if (r != 0) {
			*o1 = b1;
			*o2 = b2;
		}
		return r;
	}
	if (*(unsigned char*) (ent + 2) == 3) {
		if ((*(int*) (ent + 0x1e8) & 4) == 0) {
			return 0;
		}
		goto fill;
	}
	if (((unsigned short* (*)(int, int, ...))
			 gm_QueryEntities)(*(int*) (*(char**) (ent + 0x170) + 0x5d), 2, 6, 0, 0x15) == 0) {
		b1.kind = 2;
		b1.a = 0x15;
		b1.b = 1;
		b1.f = 0.44f;
		b2.kind = 4;
		b2.a = *(int*) (*(char**) (ent + 0x170) + 1);
		b2.b = 1;
		r = ai_SelectBestMethod(0x28, *(unsigned short*) ent, 1, &b1, &b2);
		if (r != 0) {
			*o1 = b1;
			*o2 = b2;
		}
		return r;
	}
fill:
	memset(&b1, 0, sizeof(b1));
	memset(&b2, 0, sizeof(b2));
	if (ai_SelectAnschwaerzenTargets((short*) ent, (int) &b1, (char*) &b2) == 0) {
		return 0;
	}
	memcpy(o1, &b1, sizeof(b1));
	memcpy(o2, &b2, sizeof(b2));
	return 0x2a;
}

/* ADDRESS: GOLD 0x0049d450 */
/* ADDRESS: GOLDTL 0x0049ce90 */
/* ADDRESS: GOLDDETL 0x0048b8d0 */
/* ADDRESS: GOLDDE 0x0049d460 */
int ai_RunAnschwaerzen(char* a, int b, int c)
{
	if (aip_ExecAnschwaerzen(a, b, c) != 0) {
		cm_RequestChangeBits(*(int*) (a + 4), 0x1e8, 4, 0x200, 0);
		return 0x2a;
	}
	return 0;
}

/* ADDRESS: GOLD 0x0049d4a0 */
/* ADDRESS: GOLDTL 0x0049cee0 */
/* ADDRESS: GOLDDETL 0x0048b920 */
/* ADDRESS: GOLDDE 0x0049d4b0 */
int ai_ScoreBeleidigen(
	float* first_score,
	float* second_score,
	int method_index,
	char* entity,
	int skip,
	int first_result,
	int second_result
)
{
	GM_LAW_ENTRY st;

	if (skip) {
		*first_score = -1.0e30f;
		*second_score = -1.0e30f;
		return 0;
	}
	*first_score = 0;
	*second_score = 0;
	gm_GetLawEntry(4, &st);
	if (st.value) {
		return ai_ComputeActionScore(first_score, second_score, method_index, entity, &st);
	}
	return ai_ComputeBaseActionScore(
		first_score,
		second_score,
		method_index,
		entity,
		0,
		(void*) first_result,
		(void*) second_result
	);
}

/* ADDRESS: GOLDTL 0x0049cf80 */
/* ADDRESS: GOLD 0x0049d540 */
/* ADDRESS: GOLDDETL 0x0048b9c0 */
/* ADDRESS: GOLDDE 0x0049d550 */
int ai_StartBeleidigen(int parent_method, int entity, int k, Msg* out1, Msg* out2)
{
	Msg a;
	Msg b;

	if (!k) {
		memset(&a, 0, sizeof(a));
		memset(&b, 0, sizeof(b));
		a.type = 0x10;
		a.a = 8;
		a.b = 0;
		if (ai_SelectPrivTarget(parent_method, entity, 0, &a, &b)) {
			*out1 = a;
			*out2 = b;
			return 0x2b;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0049d5d0 */
/* ADDRESS: GOLDTL 0x0049d010 */
/* ADDRESS: GOLDDETL 0x0048ba50 */
/* ADDRESS: GOLDDE 0x0049d5e0 */
int ai_RunBeleidigen(int actor, int request, int context)
{
	return ai_DispatchPrivilege((unsigned short*) actor, (char*) request, (char*) context) ? 0x2b : 0;
}

/* ADDRESS: GOLD 0x0049d5f0 */
/* ADDRESS: GOLDTL 0x0049d030 */
/* ADDRESS: GOLDDETL 0x0048ba70 */
/* ADDRESS: GOLDDE 0x0049d600 */
int ai_ScoreErpressen(
	float* firstOut,
	float* secondOut,
	int methodIndex,
	unsigned char* entity,
	int flag,
	int* firstResult,
	int* secondResult
)
{
	GM_LAW_ENTRY law;
	float* firstScore;
	float* secondScore;

	firstScore = firstOut;
	secondScore = secondOut;
	if (flag != 0) {
		*firstScore = -1.0e30f;
		*secondScore = -1.0e30f;
		return 0;
	}
	*firstScore = 0;
	*secondScore = 0;
	gm_GetLawEntry(0x16, &law);
	if (law.value != 0) {
		return ai_ComputeActionScore(firstScore, secondScore, methodIndex, (char*) entity, &law);
	}
	return ai_ComputeBaseActionScore(firstScore, secondScore, methodIndex, entity, 0, firstResult, secondResult);
}

/* ADDRESS: GOLDTL 0x0049d0d0 */
/* ADDRESS: GOLDDETL 0x0048bb10 */
/* ADDRESS: GOLDDE 0x0049d6a0 */
int ai_StartErpressen(int parent_method, int entity, int k, Msg* out1, Msg* out2)
{
	Msg a;
	Msg b;

	if (!k) {
		memset(&a, 0, sizeof(a));
		memset(&b, 0, sizeof(b));
		a.type = 0x10;
		a.a = 4;
		a.b = 0;
		if (ai_SelectPrivTarget(parent_method, entity, 0, &a, &b)) {
			*out1 = a;
			*out2 = b;
			return 0x2c;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0049d720 */
/* ADDRESS: GOLDTL 0x0049d160 */
/* ADDRESS: GOLDDETL 0x0048bba0 */
/* ADDRESS: GOLDDE 0x0049d730 */
int ai_RunErpressen(int actor, int request, int context)
{
	return ai_DispatchPrivilege((unsigned short*) actor, (char*) request, (char*) context) ? 0x2c : 0;
}

/* ADDRESS: GOLD 0x0049d740 */
/* ADDRESS: GOLDTL 0x0049d180 */
/* ADDRESS: GOLDDETL 0x0048bbc0 */
/* ADDRESS: GOLDDE 0x0049d750 */
int ai_StartUsePrivs(int action_kind, int entity, int busy, void* firstOut, void* secondOut)
{
	PRIVILEGE_SELECTION_REQUEST selection_request;
	PRIVILEGE_TARGET_RESULT target_result;

	if (action_kind != 0) {
		return 0;
	}
	if (busy != 0) {
		return 0;
	}
	selection_request.request_type = 0;
	selection_request.privilege_id = 0;
	selection_request.privilege_check_kind = 0;
	if (ai_SelectPrivTarget(0, entity, 0, &selection_request, &target_result) == 0) {
		return 0;
	}
	memcpy(firstOut, &selection_request, 0x18);
	memcpy(secondOut, &target_result, 0x18);
	return 0x2d;
}

/* ADDRESS: GOLDDETL 0x0048bc40 */
/* ADDRESS: GOLDDE 0x0049d7d0 */
int ai_RunUsePrivs(int actor, int request, int context)
{
	return ai_DispatchPrivilege((unsigned short*) actor, (char*) request, (char*) context) ? 0x2d : 0;
}

/* ADDRESS: GOLDTL 0x0049d220 */
/* ADDRESS: GOLDDETL 0x0048bc60 */
/* ADDRESS: GOLDDE 0x0049d7f0 */
/* ADDRESS: GOLD 0x0049d7e0 */
int ai_ScoreBuergermeister(
	float* scoreFirst,
	float* scoreSecond,
	int methodIndex,
	unsigned char* candidateRecord,
	int skip,
	int* firstResult,
	int* secondResult
)
{
	float buf[10];
	float t;

	if (candidateRecord[0x166] != 0xf) {
		*scoreFirst = -1e30f;
		*scoreSecond = -1e30f;
		return 0;
	}
	*scoreFirst = 0.0f;
	*scoreSecond = 0.0f;
	gm_GetCityStatsSummary((char*) buf);
	if ((float) ((*(float*) (candidateRecord + 0x100) - 2.0) * 0.4f) < buf[3]) {
		ai_CalculateMatchingMethodEffects(
			scoreFirst,
			scoreSecond,
			methodIndex,
			candidateRecord,
			skip,
			firstResult,
			secondResult
		);
		t = *scoreFirst;
		*scoreFirst = t * 3.0f;
		t = *scoreSecond;
		*scoreSecond = t * 3.0f;
		return 1;
	}
	return ai_ComputeBaseActionScore(
		scoreFirst,
		scoreSecond,
		methodIndex,
		candidateRecord,
		skip,
		firstResult,
		secondResult
	);
}

/* ADDRESS: GOLDTL 0x0049d300 */
/* ADDRESS: GOLDDETL 0x0048bd40 */
/* ADDRESS: GOLDDE 0x0049d8d0 */
int ai_StartBuergermeister(
	int method_or_treasury,
	unsigned short* actor,
	int mode_or_remaining,
	unsigned int* primary_order,
	unsigned int* secondary_order
)
{
	int counts[3];
	unsigned char* buildings[3];
	unsigned char* e;
	unsigned char* best;
	unsigned char* prot;
	int r;
	int n;
	unsigned short flags;
	char val;
	float buf[10];

	buildings[0] = 0;
	buildings[1] = 0;
	counts[0] = 0;
	counts[1] = 0;
	if (method_or_treasury != 0 || mode_or_remaining != 0 || *(unsigned char*) &actor[0xb3] != 0x0f) {
		return 0;
	}
	r = gm_GetGuildHall(1);
	if (r == 0) {
		return 0;
	}
	r = ((int (*)(int, int, int, int, int)) gm_QueryEntities)(*(int*) (r + 0x5d), 2, 6, 0, 0x115);
	method_or_treasury = gm_SumQueryEntryValues(*(int*) (r + 0x14), gm_ActiveTownIndex);
	gm_GetCityStatsSummary((char*) buf);
	e = spiel_BuildingStateData.lpGebaeudeINST;
	prot = gm_QueryBaseRegistry.lpGebaeudePROT;
	best = 0;
	for (mode_or_remaining = 0x100; mode_or_remaining != 0; e += 0xa9, mode_or_remaining -= 1) {
		if (*e == 0) {
			continue;
		}
		if (prot[*e * 0x24d] != 1) {
			continue;
		}
		flags = *(unsigned short*) (e + 0x5a);
		if ((flags & 0x40) == 0 && (flags & 4) == 0 && (flags & 1) == 0) {
			if (*(char*) (e + 0x5c) < 0x50 && (best == 0 || *(char*) (best + 0x5c) > *(char*) (e + 0x5c))) {
				best = e;
			}
			if (*e == 3) {
			}
			else if (*e == 2) {
				counts[1] += 1;
				if ((flags & 0x45) == 0) {
					buildings[1] = e;
				}
			}
			else {
				counts[0] += 1;
				if ((flags & 0x45) == 0) {
					buildings[0] = e;
				}
			}
		}
	}
	if ((float) ((*(float*) ((char*) actor + 0x100) - 2.0) * 0.4f) < buf[3]) {
		if (counts[0] != 0 && buildings[0] != 0) {
			*(unsigned char*) primary_order = 4;
			primary_order[1] = 2;
			if ((float) gm_GetTypeProductValue(2) * 0.4f > method_or_treasury) {
				return 0;
			}
			primary_order[2] = 1;
			*(unsigned char*) secondary_order = 4;
			secondary_order[1] = *(unsigned int*) (buildings[0] + 1);
			secondary_order[2] = 1;
			return 0x2e;
		}
		else if (counts[1] != 0 && buildings[1] != 0) {
			*(unsigned char*) primary_order = 4;
			primary_order[1] = 3;
			if ((float) gm_GetTypeProductValue(3) * 0.4f > method_or_treasury) {
				return 0;
			}
			primary_order[2] = 1;
			*(unsigned char*) secondary_order = 4;
			secondary_order[1] = *(unsigned int*) (buildings[1] + 1);
			secondary_order[2] = 1;
			return 0x2e;
		}
		else {
			int ptrs[6];
			int vals[6];

			*(unsigned char*) ptrs = 5;
			ptrs[1] = 1;
			n = gm_GetTypeProductValue(1);
			if (n * 1.2f > method_or_treasury) {
				return 0;
			}
			ptrs[2] = 1;
			*(unsigned char*) vals = 0;
			vals[1] = 0;
			vals[2] = 0;
			if (ai_PrepareBuildSite(0, (short*) actor, 1, (Cmd*) ptrs, (Cmd*) vals, 1) == 0) {
				return 0;
			}
			memcpy(primary_order, ptrs, 0x18);
			memcpy(secondary_order, vals, 0x18);
			return 0x2e;
		}
	}
	else if (best != 0) {
		val = *(char*) (best + 0x5c);
		if (val - (gm_RandomMod(0x20) & 0xffff) < 0x42) {
			int ptrs[6];
			int vals[6];

			ptrs[1] = *(int*) (best + 1);
			*(unsigned char*) ptrs = 4;
			ptrs[2] = 1;
			if (val < 0x21) {
				ptrs[4] = 50;
			}
			else {
				ptrs[4] = val < 0x42 ? 30 : 10;
			}
			vals[1] = *(int*) (r + 2);
			vals[2] = method_or_treasury;
			vals[4] = 1;
			*(unsigned char*) vals = 1;
			n = ai_SelectBestMethod(0xf, *actor, 0, ptrs, vals);
			if (n != 0) {
				memcpy(primary_order, ptrs, 0x18);
				memcpy(secondary_order, vals, 0x18);
				return n;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0049d640 */
/* ADDRESS: GOLDDETL 0x0048c080 */
/* ADDRESS: GOLDDE 0x0049dc10 */
int RunBuergermeister(char* objekt, char* ziel, char* aktion)
{
	char paket[0xf8];
	char* spieler;

	spieler = gm_FindPublicTreasury(1);
	if (spieler == 0 || (unsigned char) objekt[0x166] != 0x0f) {
		goto out0;
	}
	if (*aktion == 4) {
		memset(paket, 0, sizeof(paket));
		paket[4] = 0x1e;
		((HE_MESSAGE_HEADER*) paket)->f_8.s32 = *(int*) (objekt + 4);
		((HE_MESSAGE_HEADER*) paket)->f_c.s32 = *(int*) (aktion + 4);
		paket[0x36] = 1;
		((HE_MESSAGE_HEADER*) paket)->game_time = (*(int*) (&gm_ClockTimestampNow));
		((HE_MESSAGE_HEADER*) paket)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
		((HE_MESSAGE_HEADER*) paket)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		((HE_MESSAGE_HEADER*) paket)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		*(int*) (paket + 0x58) = *(int*) (aktion + 4);
		cm_SendLogAction((int) "upgr_arbeiter_unterk");
		cm_RequestMoveCredits(
			-1,
			((OBJECT_INSTANCE*) spieler)->entity_id.s32,
			gm_ActiveTownIndex,
			(gm_GetTypeProductValue(*(int*) (ziel + 4)) * 0.3f)
		);
		cm_SendCopyEntityData(paket);
		cm_SendTraceEnd((int) "upgr_arbeiter_unterk");
		return 0x2e;
	}
	else {
		cm_SendLogAction((int) "bau_arbeiter_unterk");
		if (amt_ExecGebaeudeBauen((int) gm_CityEntity, ziel, aktion)) {
			cm_RequestMoveCredits(
				-1,
				((OBJECT_INSTANCE*) spieler)->entity_id.s32,
				gm_ActiveTownIndex,
				gm_GetTypeProductValue(*(int*) (ziel + 4))
			);
			cm_SendTraceEnd((int) "bau_arbeiter_unterk");
			return 0x2e;
		}
		else {
			cm_SendTraceEnd((int) "bau_arbeiter_unterk");
			return 0;
		}
	}
out0:
	return 0;
}

/* ADDRESS: GOLDDETL 0x0048c200 */
/* ADDRESS: GOLDDE 0x0049dd90 */
int ai_StartBuergermeisterUpgrade(int kind, char* e, int busy, Blk24* o1, Blk24* o2)
{
	int v[2];
	Blk24 b2;
	Blk24 b1;
	int found;
	char* target;
	int tries;
	int r;
	F8 f;

	if (busy != 0 || e[0x166] != 0xf || o1->kind != 0) {
		return 0;
	}
	if (kind != 0 && (char) ((const ENTITY_RECORD_VIEW*) e)->current_drive_id != 6 &&
		(char) ((const ENTITY_RECORD_VIEW*) e)->current_drive_id != 9) {
		return 0;
	}
	tries = 4;
	f.mask = 2;
	f.b = 0;
	do {
		if (((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
				 ai_FindEntityInFavorRange)(e, 2, f, 0, 100.0f, &found) != 0) {
			gm_ResolveEntityById((void**) (&target), 0, 0, found);
			if (target != 0 &&
				((int (*)(int* a, int* b, char* q, int c)) ai_FindMissingBuildingUpgrade)(&v[0], &v[1], target, 0) !=
					0) {
				b1.kind = 2;
				b1.a = v[0];
				b1.b = 1;
				if (v[1] != -1) {
					b2.kind = 1;
					b2.a = v[1];
				}
				else {
					b2.kind = 4;
					b2.a = ((BUILDING_RECORD*) target)->entity_id.s32;
				}
				b2.b = 1;
				b2.f = 0.44f;
				r = ai_SelectBestMethod(0x15, *(unsigned short*) e, 1, &b1, &b2);
				if (r != 0) {
					*o1 = b1;
					*o2 = b2;
					return r;
				}
			}
		}
	} while (--tries);
	return 0;
}

#if !defined(REBREW_GOLDDE)
/* ADDRESS: GOLDTL 0x0049d920 */
/* ADDRESS: GOLD 0x0049dee0 */
int am_RunBuergermeisterUpgrade(void)
{
	return 0;
}

#endif
/* ADDRESS: GOLDTL 0x0049d930 */
/* ADDRESS: GOLD 0x0049def0 */
/* ADDRESS: GOLDDETL 0x0048c360 */
/* ADDRESS: GOLDDE 0x0049def0 */
int ai_StartBuergermeisterRathaus(
	int method_or_building_id,
	char* actor,
	char* q,
	Blk24* primary_method_output,
	Blk24* secondary_method_output
)
{
	int upgrade_item_type;
	int upgrade_container_id;
	int query_value;
	Blk24 secondary_method_input;
	Blk24 primary_method_input;
	float city_stats[10];
	OBJECT_INSTANCE* query_result;
	int next_building_type;
	int selected_method;
	F8 building_filter = {0x8000, 0};

	if (q != 0 || actor[0x166] != 0xf || primary_method_output->kind != 0) {
		return 0;
	}
	if (method_or_building_id != 0 && (char) ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id != 7 &&
		(char) ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id != 6) {
		return 0;
	}
	if (((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
			 ai_FindEntityInFavorRange)(actor, 2, building_filter, 0, 100.0f, &method_or_building_id) == 0) {
		return 0;
	}
	gm_ResolveEntityById((void**) &q, 0, 0, method_or_building_id);
	if (q == 0) {
		return 0;
	}
	query_result =
		((OBJECT_INSTANCE * (*)(int, int, int, int, int) ) gm_QueryEntities)(*(int*) (q + 0x5d), 2, 6, 0, 0x115);
	query_value = gm_SumQueryEntryValues(query_result->children, gm_ActiveTownIndex);
	if (!(*(unsigned char*) (q + 0x5a) & 4)) {
		if (q[0x5c] < gm_RandomMod(0x40) + 0x25) {
			primary_method_input.kind = 4;
			primary_method_input.a = *(int*) (q + 1);
			primary_method_input.b = 1;
			if (q[0x5c] < 0x21) {
				primary_method_input.d = 50;
			}
			else {
				primary_method_input.d = q[0x5c] < 0x42 ? 30 : 10;
			}
			secondary_method_input.kind = 1;
			secondary_method_input.a = query_result->entity_id.s32;
			secondary_method_input.b = query_value;
			secondary_method_input.d = 1;
			selected_method =
				ai_SelectBestMethod(0xf, *(unsigned short*) actor, 0, &primary_method_input, &secondary_method_input);
			if (selected_method != 0) {
				*primary_method_output = primary_method_input;
				*secondary_method_output = secondary_method_input;
				return selected_method;
			}
		}
	}
	if (((int (*)(int* a, int* b, char* q, int c))
			 ai_FindMissingBuildingUpgrade)(&upgrade_item_type, &upgrade_container_id, q, 0) != 0) {
		primary_method_input.kind = 2;
		primary_method_input.a = upgrade_item_type;
		primary_method_input.b = 1;
		if (upgrade_container_id != -1) {
			secondary_method_input.kind = 1;
			secondary_method_input.a = upgrade_container_id;
		}
		else {
			secondary_method_input.kind = 4;
			secondary_method_input.a = *(int*) (q + 1);
		}
		secondary_method_input.b = 1;
		secondary_method_input.f = 0.44f;
		selected_method =
			ai_SelectBestMethod(0x15, *(unsigned short*) actor, 1, &primary_method_input, &secondary_method_input);
		if (selected_method != 0) {
			*primary_method_output = primary_method_input;
			*secondary_method_output = secondary_method_input;
			return selected_method;
		}
	}
	if (!(*(unsigned char*) (q + 0x5a) & 0x41)) {
		gm_GetCityStatsSummary((char*) city_stats);
		if (*(unsigned char*) q == 0x24) {
			next_building_type = 0x25;
			if (gm_RandomMod(0x200) + city_stats[6] < 1250.0f) {
				return 0;
			}
		}
		else if (*(unsigned char*) q == 0x25) {
			next_building_type = 0x26;
			if (gm_RandomMod(0x400) + city_stats[6] < 5000.0f) {
				return 0;
			}
		}
		else {
			return 0;
		}
		if (!((float) gm_GetTypeProductValue(next_building_type) * 0.4f > (float) query_value)) {
			primary_method_output->kind = 4;
			primary_method_output->a = next_building_type;
			primary_method_output->b = 1;
			primary_method_output->d = 0;
			secondary_method_output->kind = 4;
			secondary_method_output->a = *(int*) (q + 1);
			secondary_method_output->b = 1;
			secondary_method_output->d = 0;
			return 0x31;
		}
	}
	return 0;
}

/* Client dialog record setup: allocates the dialog object (gm_FindPublicTreasury(1)),
 * accepts only type 0xf records on channel 4, clears a 0x3e-dword stack record,
 * fills it with the entity position block (g_7f4c00..g_7f4c0c), the object id
 * and the open flag, then runs the cm_SendLogAction/cm_RequestCopyEntityData/cm_SendCopyEntityData chain
 * and returns 0x31. */
/* ADDRESS: GOLDTL 0x0049dc70 */
/* ADDRESS: GOLD 0x0049e230 */
/* ADDRESS: GOLDDETL 0x0048c6a0 */
/* ADDRESS: GOLDDE 0x0049e230 */
int ai_RunBuergermeisterRathaus(unsigned char* rec, unsigned char* obj, unsigned char* out)
{
	char msg[0xf8];
	char* dialog;

	dialog = gm_FindPublicTreasury(1);
	if (dialog == 0) {
		return 0;
	}
	if (rec[0x166] != 0xf) {
		return 0;
	}
	if (out[0] != 4 && *(int*) (obj + 0x10) != 0) {
		return 0;
	}
	memset(msg, 0, sizeof(msg));
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (rec + 4);
	msg[4] = 0x1e;
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (out + 4);
	msg[0x36] = 1;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	*(int*) (msg + 0x58) = *(int*) (out + 4);
	cm_SendLogAction((int) "upgr_rathaus");
	cm_RequestMoveCredits(
		-1,
		((OBJECT_INSTANCE*) dialog)->entity_id.s32,
		((char) gm_ActiveTownIndex),
		(gm_GetTypeProductValue(*(int*) (obj + 4)) * 0.3f)
	);
	cm_SendCopyEntityData(msg);
	cm_SendTraceEnd((int) "upgr_rathaus");
	return 0x31;
}

/* ADDRESS: GOLDTL 0x0049dd90 */
/* ADDRESS: GOLDDETL 0x0048c7c0 */
/* ADDRESS: GOLD 0x0049e350 */
/* ADDRESS: GOLDDE 0x0049e350 */
int ai_StartBuergermeisterKerker(
	int hasTarget,
	unsigned short* actor,
	int unused_context,
	Msg_49dd90* primary_method_output,
	Msg_49dd90* secondary_method_output
)
{
	BUILDING_RECORD* targetEntity;
	int target_entity_id;
	int upgrade_item_type;
	int upgrade_container_id;
	int treasury_value;
	Msg_49dd90 secondary_method_input;
	Msg_49dd90 primary_method_input;
	float city_stats[10];
	OBJECT_INSTANCE* treasury;
	int next_building_type;
	int selected_method;
	F8_49dd90 building_filter;

	gm_FindPublicTreasury(1);
	building_filter.filterLo = 0x40;
	building_filter.filterHi = 0;
	if (unused_context != 0 || *((unsigned char*) actor + 0x166) != 0xf || primary_method_output->type != 0) {
		return 0;
	}
	if (hasTarget != 0 && (char) ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id != 7 &&
		(char) ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id != 6) {
		return 0;
	}
	if (((int (*)(unsigned short* p, int kind, F8_49dd90 f, int c, float r, int* out))
			 ai_FindEntityInFavorRange)(actor, 2, building_filter, 0, 100.0f, &target_entity_id) == 0) {
		return 0;
	}
	gm_ResolveEntityById((void**) &targetEntity, 0, 0, target_entity_id);
	if (targetEntity == 0) {
		return 0;
	}
	treasury = (OBJECT_INSTANCE*) gm_FindPublicTreasury(1);
	if (treasury == 0) {
		return 0;
	}
	treasury_value = gm_SumQueryEntryValues(treasury->children, gm_ActiveTownIndex);
	if (!(targetEntity->state_flags.c[0] & 4)) {
		if (targetEntity->condition_percent.c < gm_RandomMod(0x40) + 0x25) {
			primary_method_input.type = 4;
			primary_method_input.a = targetEntity->entity_id.s32;
			primary_method_input.b = 1;
			if (targetEntity->condition_percent.c < 0x21) {
				primary_method_input.d = 50;
			}
			else {
				primary_method_input.d = targetEntity->condition_percent.c < 0x42 ? 30 : 10;
			}
			secondary_method_input.type = 1;
			secondary_method_input.a = treasury->entity_id.s32;
			secondary_method_input.b = treasury_value;
			secondary_method_input.d = 1;
			selected_method = ai_SelectBestMethod(0xf, *actor, 0, &primary_method_input, &secondary_method_input);
			if (selected_method != 0) {
				*primary_method_output = primary_method_input;
				*secondary_method_output = secondary_method_input;
				return selected_method;
			}
		}
	}
	if (((int (*)(int* out_item, int* out_container, char* building, int flags))
			 ai_FindMissingBuildingUpgrade)(&upgrade_item_type, &upgrade_container_id, (char*) targetEntity, 0) != 0) {
		primary_method_input.type = 2;
		primary_method_input.a = upgrade_item_type;
		primary_method_input.b = 1;
		if (upgrade_container_id != -1) {
			secondary_method_input.type = 1;
			secondary_method_input.a = upgrade_container_id;
		}
		else {
			secondary_method_input.type = 4;
			secondary_method_input.a = targetEntity->entity_id.s32;
		}
		secondary_method_input.b = 1;
		secondary_method_input.value = 0.44f;
		selected_method = ai_SelectBestMethod(0x15, *actor, 1, &primary_method_input, &secondary_method_input);
		if (selected_method != 0) {
			*primary_method_output = primary_method_input;
			*secondary_method_output = secondary_method_input;
			return selected_method;
		}
	}
	if (!(targetEntity->state_flags.c[0] & 0x41)) {
		gm_GetCityStatsSummary(city_stats);
		if ((unsigned char) targetEntity->type.c == 0x11) {
			next_building_type = 0x12;
			if (gm_RandomMod(0x200) + city_stats[6] < 1250.0f) {
				return 0;
			}
		}
		else if ((unsigned char) targetEntity->type.c == 0x12) {
			next_building_type = 0x13;
			if (gm_RandomMod(0x400) + city_stats[6] < 5000.0f) {
				return 0;
			}
		}
		else {
			return 0;
		}
		if (!((float) gm_GetTypeProductValue(next_building_type) * 0.4f > (float) treasury_value)) {
			primary_method_output->type = 4;
			primary_method_output->a = next_building_type;
			primary_method_output->b = 1;
			primary_method_output->d = 0;
			secondary_method_output->type = 4;
			secondary_method_output->a = targetEntity->entity_id.s32;
			secondary_method_output->b = 1;
			secondary_method_output->d = 0;
			return 0x3c;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0048caf0 */
/* ADDRESS: GOLDDE 0x0049e680 */
int ai_RunBuergermeisterKerker(char* actor, char* request, char* target)
{
	char msg[0xf8];
	char* p;

	p = gm_FindPublicTreasury(1);
	if (p == 0) {
		return 0;
	}
	if (actor[0x166] != 0xf) {
		return 0;
	}
	if (*target != 4 && *(int*) (request + 0x10) != 0) {
		return 0;
	}
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x1e;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (target + 4);
	msg[0x36] = 1;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	*(int*) (msg + 0x58) = *(int*) (target + 4);
	cm_SendLogAction((int) "upgr_kerker");
	cm_RequestMoveCredits(
		-1,
		((OBJECT_INSTANCE*) p)->entity_id.s32,
		((char) gm_ActiveTownIndex),
		(gm_GetTypeProductValue(*(int*) (request + 4)) * 0.3f)
	);
	cm_SendCopyEntityData(msg);
	cm_SendTraceEnd((int) "upgr_kerker");
	return 0x3c;
}

/* The fallback's b1.kind is never written (as in the reference). The
 * pair structs are block-scoped: at function scope the b1.kind store is
 * scheduled ahead of the b1.a load. */
/* ADDRESS: GOLDDETL 0x0048cc10 */
/* ADDRESS: GOLD 0x0049e7a0 */
/* ADDRESS: GOLDDE 0x0049e7a0 */
int ai_StartBaumeister(OBJECT_INSTANCE* building, char* e, int phaseFlag, Blk24* o1, Blk24* o2)
{
	unsigned char* rec;
	unsigned char* fr[3];
	int n[3];
	int val;
	int r;
	char* q;
	char lvl;

	fr[0] = 0;
	fr[1] = 0;
	n[0] = 0;
	n[1] = 0;
	if (gm_ClockTimestampNow.a < 4 || phaseFlag != 0 || e[0x166] != 0xa || building != 0) {
		return 0;
	}
	q = (char*) gm_GetGuildHall(1);
	if (q == 0) {
		return 0;
	}
	building = ((OBJECT_INSTANCE * (*)(int, int, int, int, int) )
					gm_QueryEntities)(((BUILDING_RECORD*) q)->object_list_head.s32, 2, 6, 0, 0x115);
	val = gm_SumQueryEntryValues(building->children, gm_ActiveTownIndex);
	if (val < (gm_RandomMod(3000) + 1000) * 32) {
		return 0;
	}
	rec = spiel_BuildingStateData.lpGebaeudeINST;
	for (phaseFlag = 0; phaseFlag < 0x100; phaseFlag++) {
		if (rec[0] != 0 && ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[rec[0]].category == 3 &&
			!(rec[0x5a] & 4)) {
			lvl = rec[0x5c];
			if (lvl < gm_RandomMod(0x40) + 0x25) {
				Blk24 b1;
				Blk24 b2;

				b1.kind = 4;
				b1.a = *(int*) (rec + 1);
				b1.b = 1;
				if (lvl < 0x21) {
					b1.d = 50;
				}
				else {
					b1.d = lvl < 0x42 ? 30 : 10;
				}
				b2.a = building->entity_id.s32;
				b2.b = val;
				b2.kind = 1;
				b2.d = 1;
				r = ai_SelectBestMethod(0xf, *(unsigned short*) e, 0, &b1, &b2);
				if (r != 0) {
					*o1 = b1;
					*o2 = b2;
					return r;
				}
			}
			if (rec[0] != 10) {
				if (rec[0] == 9) {
					n[1]++;
					if (!(rec[0x5a] & 0x41)) {
						fr[1] = rec;
					}
				}
				else {
					n[0]++;
					if (!(rec[0x5a] & 0x41)) {
						fr[0] = rec;
					}
				}
			}
		}
		rec += 0xa9;
	}
	if (gm_RandomMod(8) != 0) {
		return 0;
	}
	if (n[0] != 0 && fr[0] != 0) {
		o1->kind = 4;
		o1->a = 9;
		o1->b = 1;
		o2->kind = 4;
		o2->a = *(int*) (fr[0] + 1);
		o2->b = 1;
		return 0x2f;
	}
	if (n[1] != 0 && fr[1] != 0) {
		o1->kind = 4;
		o1->a = 10;
		o1->b = 1;
		o2->kind = 4;
		o2->a = *(int*) (fr[1] + 1);
		o2->b = 1;
		return 0x2f;
	}
	{
		Blk24 b1;
		Blk24 b2;

		b1.a = 8;
		b1.b = 1;
		b2.kind = 0;
		b2.a = 0;
		b2.b = 0;
		if (ai_PrepareBuildSite(0, (short*) e, 1, (Cmd*) &b1, (Cmd*) &b2, 1) != 0) {
			*o1 = b1;
			*o2 = b2;
			return 0x2f;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0048cf00 */
/* ADDRESS: GOLDDE 0x0049ea90 */
int ai_RunBaumeister(char* entity, char* primary_order, char* secondary_order)
{
	char msg[0xf8];
	char* b;

	b = gm_FindPublicTreasury(1);
	if (b == 0 || (unsigned char) entity[0x166] != 0xa) {
		goto out0;
	}
	if (*secondary_order == 4) {
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x1e;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (entity + 4);
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (secondary_order + 4);
		msg[0x36] = 1;
		((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		*(int*) (msg + 0x58) = *(int*) (secondary_order + 4);
		cm_SendLogAction((int) "upgr_brunnen");
		cm_RequestMoveCredits(
			-1,
			((OBJECT_INSTANCE*) b)->entity_id.s32,
			((char) gm_ActiveTownIndex),
			(gm_GetTypeProductValue(*(int*) (primary_order + 4)) * 0.3f)
		);
		cm_SendCopyEntityData(msg);
		cm_SendTraceEnd((int) "upgr_brunnen");
		if (*(int*) (primary_order + 0x10) > 0 && *(int*) (primary_order + 0x10) < 4) {
			ai_method_Tables.am_Methods[am_METHOD_BAUMEISTER].saved_effects[*(int*) (primary_order + 0x10)].value =
				ai_method_Tables.am_Methods[am_METHOD_BAUMEISTER].effects[0].value +
				ai_method_Tables.am_Methods[am_METHOD_BAUMEISTER].effects[0].value;
		}
		return 0x2f;
	}
	else {
		cm_SendLogAction((int) "bau_brunnen");
		if (((int (*)(char* a1, char* primary_order, char* secondary_order))
				 amt_ExecGebaeudeBauen)(gm_CityEntity, primary_order, secondary_order)) {
			cm_RequestMoveCredits(
				-1,
				((OBJECT_INSTANCE*) b)->entity_id.s32,
				((char) gm_ActiveTownIndex),
				gm_GetTypeProductValue(*(int*) (primary_order + 4))
			);
			cm_SendTraceEnd((int) "bau_brunnen");
			if (*(int*) (primary_order + 0x10) > 0 && *(int*) (primary_order + 0x10) < 4) {
				ai_method_Tables.am_Methods[am_METHOD_BAUMEISTER].saved_effects[*(int*) (primary_order + 0x10)].value =
					ai_method_Tables.am_Methods[am_METHOD_BAUMEISTER].effects[0].value +
					ai_method_Tables.am_Methods[am_METHOD_BAUMEISTER].effects[0].value;
			}
			return 0x2f;
		}
		else {
			cm_SendTraceEnd((int) "bau_brunnen");
			return 0;
		}
	}
out0:
	return 0;
}

/* ADDRESS: GOLDDETL 0x0048d080 */
/* ADDRESS: GOLDDE 0x0049ec10 */
int ai_ScoreDunkleEcke(
	float* firstScore,
	float* secondScore,
	int method,
	unsigned short* actor,
	int skip,
	AM_METHOD_RESULT* firstResult,
	AM_METHOD_RESULT* secondResult
)
{
	AM_METHOD_RESULT candidateFirst;
	AM_METHOD_RESULT candidateSecond;
	int statLevel;

	*firstScore = -1.0e30f;
	*secondScore = -1.0e30f;
	if (skip) {
		return 0;
	}
	statLevel = gm_CheckStatLevel(*actor, 4);
	if (statLevel != 0 && gm_GetOppositeStatIndex(statLevel) > 2) {
		if (ai_FindDunkleEckeTarget(actor, &candidateFirst, &candidateSecond) != 0) {
			ai_CalculateMatchingMethodEffects(firstScore, secondScore, method, actor, 0, firstResult, secondResult);
			*firstResult = candidateFirst;
			*secondResult = candidateSecond;
			*firstScore = *firstScore * 6.0f;
			*secondScore = *secondScore + *secondScore;
			return 1;
		}
		return 0;
	}
	if ((*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) < 0x14) {
		return 0;
	}
	return ai_ComputeBaseActionScore(firstScore, secondScore, method, actor, 0, firstResult, secondResult);
}

/* ADDRESS: GOLDDETL 0x0048d180 */
/* ADDRESS: GOLDDE 0x0049ed10 */
int ai_StartDunkleEcke(
	int action,
	unsigned short* actor,
	int busy,
	AM_METHOD_RESULT* firstResult,
	AM_METHOD_RESULT* secondResult
)
{
	AM_METHOD_RESULT candidateFirst;
	AM_METHOD_RESULT candidateSecond;
	int statLevel;

	statLevel = gm_CheckStatLevel(*actor, 4);
	if ((action == 0x32 || action == 0x25 || action == 0) && busy == 0) {
		memset(&candidateFirst, 0, sizeof(candidateFirst));
		memset(&candidateSecond, 0, sizeof(candidateSecond));
		if (statLevel != 0 && gm_GetOppositeStatIndex(statLevel) > 2) {
			if (firstResult->type == 4 && secondResult->type == 1) {
				return 0x32;
			}
			if (ai_FindDunkleEckeTarget(actor, &candidateFirst, &candidateSecond) != 0) {
				*firstResult = candidateFirst;
				*secondResult = candidateSecond;
				return 0x32;
			}
		}
		if (ai_FindDunkleEckeStraftat(actor, &candidateFirst, &candidateSecond) != 0) {
			*firstResult = candidateFirst;
			*secondResult = candidateSecond;
			return 0x32;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0049ee20 */
/* ADDRESS: GOLDTL 0x0049e860 */
/* ADDRESS: GOLDDETL 0x0048d290 */
/* ADDRESS: GOLDDE 0x0049ee20 */
int ai_RunDunkleEcke(char* e, char* a, char* b)
{
	if (a[0] == 4 && b[0] == 1) {
		if (ai_DispatchDunkleEcke(e, a, b)) {
			return 0x32;
		}
	}
	else if (a[0] == 0x13 && b[0] == 4) {
		cm_RequestChangeBits(*(int*) (e + 4), 0x1cc, 4, 0x2000000, 0);
		if (ai_RequestBuyGood(e, a, b)) {
			return 0x32;
		}
	}
	else if (a[0] == 0) {
		cm_RequestChangeBits(*(int*) (e + 4), 0x1cc, 4, 0x2000000, 0);
		return 0x32;
	}
	return 0;
}

/* ADDRESS: GOLD 0x0049eec0 */
/* ADDRESS: GOLDTL 0x0049e900 */
/* ADDRESS: GOLDDETL 0x0048d330 */
/* ADDRESS: GOLDDE 0x0049eec0 */
int ai_StartKreditNehmen(int code, short* target, char* ent, char* out1, char* out2)
{
	int step_and_thresholds[4];
	int offer_terms[9];
	GM_LAW_ENTRY law;
	float score[4];
	int offer_count;
	int remaining_slots;
	int building_index;
	int active_action_count;
	int offer_index;
	float threshold_scale;
	int best_offer;
	BUILDING_RECORD* target_building;
	BUILDING_RECORD* lender;
	BuildingRow* building_prototype;
	float best_score;

	step_and_thresholds[0] = ai_SmallCellSearchSteps[gm_RandomMod(0x10)];
	if (((char*) target)[2] == 3) {
		return 0;
	}
	if (code != 0x33 && code != 0x13 && code != 0x10 && code != 0x11) {
		return 0;
	}
	active_action_count = 0;
	if (he_StartHandlungSearch(2, 0, 0x23, 2, *(unsigned short*) target) != 0) {
		do {
			active_action_count++;
		} while (he_fn_Handlung() != 0);
	}
	if (gm_RandomMod(10) < active_action_count + 1) {
		return 0;
	}
	if (code == 0x33) {
		threshold_scale = (10 - MIN(MAX(((*(int*) ((char*) &gm_ClockTimestampNow + 0x4)) & 0xffff) - 8, 0), 10)) * 0.1f;
		threshold_scale = threshold_scale * threshold_scale;
		step_and_thresholds[1] = (6400.0f * threshold_scale);
		step_and_thresholds[2] = (12800.0f * threshold_scale);
		step_and_thresholds[3] = (threshold_scale * 25600.0f);
		remaining_slots = 0x100;
		building_index = gm_RandomMod(remaining_slots);
		for (;;) {
			target_building =
				(BUILDING_RECORD*) ((char*) spiel_BuildingStateData.lpGebaeudeINST + building_index * 0xa9);
			if (target_building->type.c != 0 && target_building->slot_index.s16 == *target) {
				building_prototype = &((BuildingRow*) gm_QueryBaseRegistry.lpGebaeudePROT)[target_building->type.u8];
				if (((1 << building_prototype->kind) & 0x7d4390) != 0 &&
					target_building->ai_budget_allowance < step_and_thresholds[building_prototype->level]) {
					break;
				}
			}
			remaining_slots--;
			building_index = (building_index + step_and_thresholds[0]) % 0x100;
			if (remaining_slots == 0) {
				return 0;
			}
		}
		remaining_slots = 0x100;
		building_index = gm_RandomMod(remaining_slots);
		for (;;) {
			lender = (BUILDING_RECORD*) ((char*) spiel_BuildingStateData.lpGebaeudeINST + building_index * 0xa9);
			if (lender->type.c != 0 && lender->slot_index.s16 != *target &&
				((BuildingRow*) gm_QueryBaseRegistry.lpGebaeudePROT)[lender->type.u8].kind == 5) {
				break;
			}
			remaining_slots--;
			building_index = (building_index + step_and_thresholds[0]) % 0x100;
			if (remaining_slots == 0) {
				return 0;
			}
		}
		offer_count = gm_GenerateLoanOffers((char*) lender, target, 3, offer_terms);
		if (offer_count <= 0) {
			return 0;
		}
		gm_GetLawEntry(0xe, &law);
		for (offer_index = 0; offer_index < offer_count; offer_index++) {
			score[offer_index + 1] = (float) (law.value - 2) / offer_terms[offer_index * 3 + 2] *
									 (offer_terms[offer_index * 3 + 1] * 0.14285715f) * offer_terms[offer_index * 3];
		}
		best_score = 0.0f;
		best_offer = -1;
		for (offer_index = 0; offer_index < offer_count; offer_index++) {
			if (best_score < score[offer_index + 1]) {
				best_score = score[offer_index + 1];
				best_offer = offer_index;
			}
		}
		/* Preserve the measured native bounds check. */
		if (best_offer < 0) {
			if (best_offer > 2) {
				return 0;
			}
		}
		((AI_CREDIT_ACTION*) out1)->kind = 4;
		((AI_CREDIT_ACTION*) out1)->lender_building_id = lender->entity_id.s32;
		((AI_CREDIT_ACTION*) out1)->loan_target_building_id = target_building->entity_id.s32;
		((AI_CREDIT_TERMS*) out2)->kind = 0x14;
		((AI_CREDIT_TERMS*) out2)->principal_amount = offer_terms[best_offer * 3];
		((AI_CREDIT_TERMS*) out2)->term_days = offer_terms[best_offer * 3 + 1];
		((AI_CREDIT_TERMS*) out2)->interest_rate_percent = offer_terms[best_offer * 3 + 2];
		return 0x33;
	}
	if (((AI_CREDIT_SHORTFALL_REQUEST*) out1)->kind != 0x12) {
		return 0;
	}
	remaining_slots = 0x100;
	building_index = gm_RandomMod(remaining_slots);
	for (;;) {
		lender = (BUILDING_RECORD*) ((char*) spiel_BuildingStateData.lpGebaeudeINST + building_index * 0xa9);
		if (lender->type.c != 0 && lender->slot_index.s16 != *target &&
			((BuildingRow*) gm_QueryBaseRegistry.lpGebaeudePROT)[lender->type.u8].kind == 5) {
			break;
		}
		remaining_slots--;
		building_index = (building_index + step_and_thresholds[0]) % 0x100;
		if (remaining_slots == 0) {
			return 0;
		}
	}
	offer_count = gm_GenerateLoanOffers((char*) lender, target, 3, offer_terms);
	if (offer_count <= 0) {
		return 0;
	}
	gm_GetLawEntry(0xe, &law);
	for (offer_index = 0; offer_index < offer_count; offer_index++) {
		score[offer_index + 1] = ((unsigned int) offer_terms[offer_index * 3] >
								  (unsigned int) ((AI_CREDIT_SHORTFALL_REQUEST*) out1)->credit_shortfall)
									 ? ((float) (law.value - 2) / offer_terms[offer_index * 3 + 2] *
										(offer_terms[offer_index * 3 + 1] * 0.14285715f) * offer_terms[offer_index * 3])
									 : -1.0f;
	}
	best_score = 0.0f;
	best_offer = -1;
	for (offer_index = 0; offer_index < offer_count; offer_index++) {
		if (best_score < score[offer_index + 1]) {
			best_score = score[offer_index + 1];
			best_offer = offer_index;
		}
	}
	if (best_offer < 0 || best_offer > 2) {
		return 0;
	}
	((AI_CREDIT_ACTION*) out1)->kind = 4;
	((AI_CREDIT_ACTION*) out1)->lender_building_id = lender->entity_id.s32;
	((AI_CREDIT_ACTION*) out1)->loan_target_building_id = -1;
	((AI_CREDIT_TERMS*) out2)->kind = 0x14;
	((AI_CREDIT_TERMS*) out2)->principal_amount = offer_terms[best_offer * 3];
	((AI_CREDIT_TERMS*) out2)->term_days = offer_terms[best_offer * 3 + 1];
	((AI_CREDIT_TERMS*) out2)->interest_rate_percent = offer_terms[best_offer * 3 + 2];
	return 0x33;
}

/* ADDRESS: GOLDDETL 0x0048d7e0 */
/* ADDRESS: GOLDDE 0x0049f370 */
int ai_RunKreditNehmen(char* actor, char* action, char* terms)
{
	BUILDING_RECORD* p1;
	char* p2;
	int v;
	char msg[0xf8];
	AI_CREDIT_ACTION* credit_action;
	AI_CREDIT_TERMS* credit_terms;

	credit_action = (AI_CREDIT_ACTION*) action;
	credit_terms = (AI_CREDIT_TERMS*) terms;
	if (credit_action->kind == 4 && credit_terms->kind == 0x14) {
		gm_ResolveEntityById((void**) (&p1), 0, 0, credit_action->lender_building_id);
		if (p1 != 0) {
			gm_ResolveEntityById((void**) (&p2), 0, 0, credit_action->loan_target_building_id);
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x23;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
				((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[p1->slot_index.u16].entity_id;
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = p1->entity_id.s32;
			((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
			((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
			((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
			((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
			msg[0x36] = 0x12;
			((HE_MESSAGE_23*) msg)->f_58 = p1->entity_id.s32;
			((HE_MESSAGE_23*) msg)->f_5c = *(int*) (actor + 4);
			((HE_MESSAGE_23*) msg)->f_60 = credit_terms->principal_amount;
			((HE_MESSAGE_23*) msg)->f_64 = credit_terms->term_days;
			((HE_MESSAGE_23*) msg)->f_6c = credit_terms->interest_rate_percent;
			v = credit_terms->principal_amount;
			cm_SendLogAction((int) "AI Kredit");
			cm_RequestMoveCredits(
				*(int*) (actor + 4),
				p1->entity_id.s32,
				((char) gm_ActiveTownIndex),
				credit_terms->principal_amount
			);
			cm_SendCopyEntityData(msg);
			if (p2 != 0) {
				cm_BeginPacketFieldDelta(p2, ((BUILDING_RECORD*) p2)->entity_id.s32);
				cm_AppendPacketFieldValue(4, 1, p2 - cm_AttrDeltaBase + 0x39, &v);
				cm_RequestChangeAttribute();
			}
			cm_SendTraceEnd((int) "AI Kredit");
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0049f4f0 */
/* ADDRESS: GOLDTL 0x0049ef30 */
/* ADDRESS: GOLDDETL 0x0048d960 */
/* ADDRESS: GOLDDE 0x0049f4f0 */
int ai_ScoreChangeProfession(
	float* firstScore,
	float* secondScore,
	int methodIndex,
	unsigned char* e,
	int skip,
	int* firstResult,
	int* secondResult
)
{
	int n;

	*firstScore = -100.0f;
	*secondScore = -100.0f;
	if (skip) {
		*firstScore = -1.0e30f;
		*secondScore = -1.0e30f;
	}
	else if (e[2] == 5 && !e[0x169]) {
		n = gm_GetOppositeStatIndex(e[0x164]);
		if (n >= 3) {
			if (n < 6) {
				if (gm_RandomMod(n - 1)) {
					return ai_ComputeBaseActionScore(
						firstScore,
						secondScore,
						methodIndex,
						e,
						0,
						firstResult,
						secondResult
					);
				}
			}
			else {
				ai_CalculateMatchingMethodEffects(
					firstScore,
					secondScore,
					methodIndex,
					e,
					0,
					firstResult,
					secondResult
				);
				*firstScore = *firstScore + *firstScore;
				*secondScore = *secondScore * 3.0f;
				return 1;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0049f5c0 */
/* ADDRESS: GOLDTL 0x0049f000 */
/* ADDRESS: GOLDDETL 0x0048da30 */
/* ADDRESS: GOLDDE 0x0049f5c0 */
unsigned int ai_StartChangeProfession(int context, char* actor, int phaseFlag, int* primaryOut, int* secondaryOut)
{
	int season_treasury;
	int build_command[6];
	int site_command[6];
	int building_count_by_guild_slot[17];
	int profession_rank_by_slot[17];
	int entity_entry_or_budget_or_stat_id;
	int pending_action_or_site_result;
	int guild_slot_or_building_type;
	int i;
	int limit;
	unsigned char* p;

	entity_entry_or_budget_or_stat_id = (int) gm_GetEntityTableEntry((char*) actor);
	if (actor[2] != 5) {
		return 0;
	}
	if (*(int*) (actor + 0x194) < 4) {
		return 0;
	}
	if (entity_entry_or_budget_or_stat_id == 0) {
		return 0;
	}
	season_treasury = gm_GetSeasonTreasury((short*) actor, ((char) gm_ActiveTownIndex));
	if (season_treasury / 0x20 < 5000) {
		return 0;
	}
	pending_action_or_site_result = ((int (*)(int, int, int)) he_StartHandlungSearch)(1, 0, 0x24);
	while (pending_action_or_site_result != 0) {
		if (*(int*) (pending_action_or_site_result + 0xac) == *(int*) (actor + 4)) {
			return 0;
		}
		pending_action_or_site_result = (int) he_fn_Handlung();
	}
	gm_GetOppositeStatIndex(*(unsigned char*) (actor + 0x164));
	p = (unsigned char*) (entity_entry_or_budget_or_stat_id + 0x75);
	memset(&building_count_by_guild_slot[1], 0, 0x3c);
	i = 0;
	do {
		*(int*) ((char*) profession_rank_by_slot + i + 4) = gm_GetOppositeStatIndex(*p);
		i += 4;
		p++;
	} while (i < 0x3c);
	for (i = 0; i < 0x100; i++) {
		if (((unsigned char*) spiel_BuildingStateData.lpGebaeudeINST)[i * 0xa9] != 0) {
			p = (unsigned char*) &(
				(BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT
			)[((unsigned char*) spiel_BuildingStateData.lpGebaeudeINST)[i * 0xa9]];
			building_count_by_guild_slot[gm_MapBuildingCatToGuildSlot(((BUILDING_PROTOTYPE*) p)->category)]++;
		}
	}
	limit = (int) gm_RandomMod(4) + 1;
	guild_slot_or_building_type = gm_RandomMod(0x10) & 0xffff;
	entity_entry_or_budget_or_stat_id = 0x10;
	do {
		if (guild_slot_or_building_type != 0 && profession_rank_by_slot[guild_slot_or_building_type] == 0 &&
			building_count_by_guild_slot[guild_slot_or_building_type] < limit) {
			if (guild_slot_or_building_type == -1) {
				return 0;
			}
			entity_entry_or_budget_or_stat_id = gm_GetRangeStatId(guild_slot_or_building_type, 1);
			guild_slot_or_building_type = gm_JobToBuildingType(entity_entry_or_budget_or_stat_id);
			if (guild_slot_or_building_type == 0) {
				return 0;
			}
			build_command[1] = guild_slot_or_building_type;
			*(unsigned char*) build_command = 5;
			build_command[2] = 1;
			*(unsigned char*) site_command = 0;
			site_command[1] = 0;
			site_command[2] = 0;
			pending_action_or_site_result =
				ai_PrepareBuildSite(context, (short*) actor, phaseFlag, (Cmd*) build_command, (Cmd*) site_command, 1);
			if (pending_action_or_site_result == 0) {
				return 0;
			}
			if (season_treasury < gm_GetTypeProductValue(build_command[1])) {
				return 0;
			}
			memcpy(primaryOut, build_command, 0x18);
			primaryOut[4] = entity_entry_or_budget_or_stat_id;
			memcpy(secondaryOut, site_command, 0x18);
			return 0x34;
		}
		guild_slot_or_building_type = (guild_slot_or_building_type + 1) % 0x10;
		entity_entry_or_budget_or_stat_id--;
	} while (entity_entry_or_budget_or_stat_id != 0);
	return 0;
}

/* ADDRESS: GOLD 0x0049f7f0 */
/* ADDRESS: GOLDTL 0x0049f230 */
/* ADDRESS: GOLDDETL 0x0048dc60 */
/* ADDRESS: GOLDDE 0x0049f7f0 */
int ai_RunChangeProfession(char* a, char* b, int c)
{
	if (((int (*)(char*, char*, int)) amt_ExecGebaeudeBauen)(a, b, c) != 0) {
		cm_RequestChangeBits(*(int*) (a + 4), 0x1c8, 4, 0x1000000, 0);
		((void (*)(int, int)) cm_RequestSetEntityLevel)(*(int*) (a + 4), *(int*) (b + 0x10));
		gm_ModifyHealth(*(int*) (a + 4), 8);
		return 0x34;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0048dcc0 */
/* ADDRESS: GOLD 0x0049f850 */
/* ADDRESS: GOLDTL 0x0049f290 */
/* ADDRESS: GOLDDE 0x0049f850 */
int ai_StartStammtisch(int busy, unsigned short* self, int pending, Act* out, Act* out2)
{
	int sel;
	int step;
	Rec* cand[4];
	char* res[4];
	int flag[4];
	int n;
	int idx;
	int count;
	int i;
	int k;
	int* p;
	int cnt;
	float sum;
	unsigned short* o;
	Rec* e;
	char* r;

	step = ai_SmallCellSearchSteps[gm_RandomMod(0x10)];
	sel = -1;
	if ((*(int*) ((char*) self + 0x1c8) & 0x2000000) != 0) {
		return 0;
	}
	if (busy != 0) {
		return 0;
	}
	if (pending != 0) {
		return 0;
	}
	n = 0x100;
	count = 0;
	idx = gm_RandomMod(n);
	while (count < 4 && n != 0) {
		e = (Rec*) (spiel_BuildingStateData.lpGebaeudeINST + idx * sizeof(Rec));
		if (e->type == 0x37 && e->owner != 0xffff && e->owner != *self) {
			r = ((char* (*)(int, int, int, int, int) ) gm_QueryEntities)(e->x5d, 2, 6, 0, 0x12d);
			if (r != 0) {
				cand[count] = e;
				res[count] = r;
				count++;
			}
		}
		n--;
		idx = (idx + step) % 256;
	}
	if (count == 0) {
		if (gm_RandomFloat01() > 0.33f) {
			goto noop;
		}
		return 0;
	}
	for (i = 0; i < count; i++) {
		flag[i] = 0;
		p = (int*) (res[i] + 0x1c);
		for (k = 4; k != 0; k--) {
			flag[i] |= *p == -1;
			if (sel == -1) {
				sel = *p == *(int*) (self + 2) ? i : -1;
			}
			p++;
		}
	}
	if (sel != -1) {
		sum = 0.0f;
		cnt = 0;
		p = (int*) (res[sel] + 0x1c);
		for (k = 4; k != 0; k--) {
			o = gm_LookupEntityRecordById(*p);
			if (o != 0 && o != self) {
				cnt++;
				sum += gm_CalcEntityFavor(*self, *o, 1);
			}
			p++;
		}
		if (cnt == 0 && gm_RandomMod(4) == 0) {
			out->record_type = 4;
			out->entity_id = cand[sel]->id;
			out->operation_code = 0x6c656176;
			return 0x35;
		}
		sum = sum / (float) (cnt * 100);
		if (sum > 0.666f) {
			if (gm_RandomFloat01() + 0.166667f < sum) {
				out->record_type = 4;
				out->entity_id = cand[sel]->id;
				out->operation_code = 0x6c656176;
				return 0x35;
			}
			out->record_type = 0;
			out->entity_id = -1;
			out->operation_code = 0x6e6f6f70;
			return 0x35;
		}
		return 0;
	}
	idx = gm_RandomMod(count);
	sel = -1;
	k = count;
	do {
		if (flag[idx] == 1) {
			sel = idx;
			break;
		}
		k--;
		idx = (idx + 1) % count;
	} while (k != 0);
	if (sel == -1) {
		return 0;
	}
	if (gm_RandomFloat01() > 0.75f) {
		out->record_type = 4;
		out->entity_id = cand[sel]->id;
		out->operation_code = 0x6a6f696e;
		out2->record_type = 0x12;
		out2->entity_id = ((int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))[cand[sel]->owner * 135];
		out2->operation_code = 0;
		return 0x35;
	}
noop:
	out->record_type = 0;
	out->entity_id = -1;
	out->operation_code = 0x6e6f6f70;
	return 0x35;
}

/* ADDRESS: GOLDDETL 0x0048dff0 */
/* ADDRESS: GOLDDE 0x0049fb80 */
int ai_RunStammtisch(char* actor, char* request)
{
	Small3i msg;

	if (*(int*) (request + 8) == 0x6a6f696e) {
		msg.operation_code = *(int*) (request + 8);
		msg.actor_entity_id = *(int*) (actor + 4);
		msg.meeting_entity_id = *(int*) (request + 4);
		cm_SendLogAction((int) "stammtisch join AI-Plr");
		cm_RequestRegularsTableAction(&msg);
		cm_RequestChangeBits(*(int*) (actor + 4), 0x1c8, 4, 0x2000000, 0);
		cm_SendTraceEnd((int) "stammtisch join AI-Plr");
		return 0x35;
	}
	if (*(int*) (request + 8) == 0x6c656176) {
		msg.operation_code = *(int*) (request + 8);
		msg.actor_entity_id = *(int*) (actor + 4);
		msg.meeting_entity_id = *(int*) (request + 4);
		cm_SendLogAction((int) "stammtisch leave AI-Plr");
		cm_RequestRegularsTableAction(&msg);
		cm_RequestChangeBits(*(int*) (actor + 4), 0x1c8, 4, 0x2000000, 0);
		cm_SendTraceEnd((int) "stammtisch leave AI-Plr");
		return 0x35;
	}
	if (*(int*) (request + 8) == 0x6e6f6f70) {
		cm_RequestChangeBits(*(int*) (actor + 4), 0x1c8, 4, 0x2000000, 0);
		return 0x35;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0049f6d0 */
/* ADDRESS: GOLDDETL 0x0048e100 */
/* ADDRESS: GOLDDE 0x0049fc90 */
/* ADDRESS: GOLD 0x0049fc90 */
unsigned int ai_StartZunftPreismanipulation(
	int parent_method,
	unsigned short* actorEntity,
	int* selection_mode,
	char* price_order
)
{
	Calc calc[7];
	int matched[7];
	int total[7];
	int ids[7];
	unsigned __int64 bits;
	float scores[7];
	unsigned char* ent;
	GebProt_49f6d0* rec;
	int i;
	int kind;
	int k;
	int best;
	int tie;
	float score;
	int clear_byte_count;
	int* clear_destination;
	const unsigned __int64 guild_category_mask = 0x744180;

	if (parent_method != 0 || selection_mode != 0) {
		return 0;
	}
	if (gm_CheckZunftPreismanipulation((char*) actorEntity) != 1) {
		return 0;
	}
	clear_byte_count = sizeof(matched);
	clear_destination = matched;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (clear_destination);
		int fill_len_ = (int) (clear_byte_count);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, clear_destination ; edi = destination
		mov ebx, clear_byte_count  ; ebx = byte count
		xor eax, eax               ; fill value 0
		lea ecx, [edi+edi*2]       ; ecx = 3 * destination
		and ecx, 3                 ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx               ; bytes left after the head
		jle short L63              ; too short for the aligned path: do it all bytewise
		rep stosb                  ; fill one byte at a time
		mov ecx, ebx               ; ecx = bytes after the head
		and ebx, 3                 ; ebx = tail bytes
		shr ecx, 2                 ; ecx = whole dwords
		rep stosd                  ; fill four bytes at a time
	L63:
		add ecx, ebx               ; ecx = remaining bytes
		rep stosb                  ; fill one byte at a time
	}
	/* clang-format on */
#endif
	clear_byte_count = sizeof(total);
	clear_destination = total;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (clear_destination);
		int fill_len_ = (int) (clear_byte_count);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, clear_destination ; edi = destination
		mov ebx, clear_byte_count  ; ebx = byte count
		xor eax, eax               ; fill value 0
		lea ecx, [edi+edi*2]       ; ecx = 3 * destination
		and ecx, 3                 ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx               ; bytes left after the head
		jle short L66              ; too short for the aligned path: do it all bytewise
		rep stosb                  ; fill one byte at a time
		mov ecx, ebx               ; ecx = bytes after the head
		and ebx, 3                 ; ebx = tail bytes
		shr ecx, 2                 ; ecx = whole dwords
		rep stosd                  ; fill four bytes at a time
	L66:
		add ecx, ebx               ; ecx = remaining bytes
		rep stosb                  ; fill one byte at a time
	}
	/* clang-format on */
#endif
	clear_byte_count = sizeof(ids);
	clear_destination = ids;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (clear_destination);
		int fill_len_ = (int) (clear_byte_count);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, clear_destination ; edi = destination
		mov ebx, clear_byte_count  ; ebx = byte count
		xor eax, eax               ; fill value 0
		lea ecx, [edi+edi*2]       ; ecx = 3 * destination
		and ecx, 3                 ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx               ; bytes left after the head
		jle short L69              ; too short for the aligned path: do it all bytewise
		rep stosb                  ; fill one byte at a time
		mov ecx, ebx               ; ecx = bytes after the head
		and ebx, 3                 ; ebx = tail bytes
		shr ecx, 2                 ; ecx = whole dwords
		rep stosd                  ; fill four bytes at a time
	L69:
		add ecx, ebx               ; ecx = remaining bytes
		rep stosb                  ; fill one byte at a time
	}
	/* clang-format on */
#endif
	for (i = 0; i < 0x100; i++) {
		ent = spiel_BuildingStateData.lpGebaeudeINST + i * 0xa9;
		if (ent[0] == 0) {
			continue;
		}
		if (*(unsigned short*) (ent + 0x27) == 0xffff) {
			continue;
		}
		rec = &((GebProt_49f6d0*) gm_QueryBaseRegistry.lpGebaeudePROT)[ent[0]];
		bits = 0;
		if (rec->type > 0x1f) {
			((unsigned int*) &bits)[1] = 1 << (rec->type - 0x20);
		}
		else {
			((unsigned int*) &bits)[0] = 1 << rec->type;
		}
		if (((unsigned int) bits & (unsigned int) guild_category_mask) ||
			((unsigned int) (bits >> 32) & (unsigned int) (guild_category_mask >> 32))) {
			kind = gm_MapBuildingCatToGuildSlot(rec->type);
			if (kind == 0 || kind > 7) {
				continue;
			}
			kind--;
			if (*(unsigned short*) (ent + 0x27) == actorEntity[0]) {
				matched[kind] += rec->level;
			}
			total[kind] += rec->level;
			if (ids[kind] == 0) { /* NOLINT(bugprone-branch-clone): preserve native candidate selection order. */
				ids[kind] = ent[0];
			}
			else if (rec->level > ((GebProt_49f6d0*) gm_QueryBaseRegistry.lpGebaeudePROT)[ids[kind]].level) {
				ids[kind] = ent[0];
			}
		}
	}
	k = -1;
	best = -1;
	for (i = 0; i < 7; i++) {
		int count;
		int have;

		scores[i] = -1.0f;
		calc[i].id = ids[i];
		calc[i].count = 0;
		count = total[i];
		if (count >= 0xf) {
			count = 0xf;
		}
		total[i] = count;
		have = matched[i];
		if (have >= 0xf) {
			have = 0xf;
		}
		matched[i] = have;
		if (count > 0 && ai_EvalRecipePriceRatios(&calc[i])) {
			score = ((float) total[i] + 1.0f - (float) matched[i]) / (float) total[i] *
					((16.0f - (float) matched[i]) * 0.06666667f) * calc[i].avg;
			scores[i] = score;
			if (k == -1) {
				k = i;
			}
			else if (score < scores[k]) {
				k = 1;
			}
			if (best == -1) { /* NOLINT(bugprone-branch-clone): native tests best == -1 first, like k. */
				best = i;
			}
			else if (scores[best] < score) {
				best = i;
			}
		}
	}
	if (k == -1 || best == -1 || k == best) {
		return 0;
	}
	tie = 0;
	if (calc[k].avg > 1.0f || matched[k] == 0) {
		if (calc[best].avg < 1.0f) {
			return 0;
		}
		if (matched[best] * 2 + 1 >= total[best]) {
			return 0;
		}
		tie = -1;
	}
	if (calc[best].avg < 1.0f || matched[best] * 2 + 1 >= total[best]) {
		if (calc[k].avg > 1.0f || matched[k] == 0) {
			return 0;
		}
		tie = 1;
	}
	if (tie == 0) {
		tie = (gm_RandomMod(4) & 0xffff) - 1;
	}
	if (tie == -1 || tie == 1) {
		*price_order = 0x15;
		*(int*) (price_order + 4) = k + 1;
		*(int*) (price_order + 0x10) = tie;
		return 0x36;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0049fa80 */
/* Zunft Preismanipulation run callback: forwards {3, e+4, e+0x10, ., .} to
 * gm_ExecZunftPreismanipulation when the record is kind 0x15. */
/* ADDRESS: GOLD 0x004a0040 */
/* ADDRESS: GOLDDETL 0x0048e4b0 */
/* ADDRESS: GOLDDE 0x004a0040 */
int ai_RunZunftPreismanipulation(int actor, char* e)
{
	int m[5];

	if (e[0] == 0x15) {
		m[1] = *(int*) (e + 4);
		m[0] = 3;
		m[2] = *(int*) (e + 0x10);
		gm_ExecZunftPreismanipulation((char*) actor, m);
		return 0x36;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0048e500 */
/* ADDRESS: GOLDDE 0x004a0090 */
int ai_StartZunftAufruhr(int hasTarget, char* e, int phaseFlag, char* out)
{
	int v;
	int targetId;
	char* target;
	int count;
	int i;
	ENTITY_FAVOR_FILTER_ai_RunZunftPreismanipulation f;

	if (phaseFlag != 0) {
		return 0;
	}
	if (hasTarget != 0) {
		return 0;
	}
	if (amt_CanUpgradeBuildingTier2(e) != 1) {
		return 0;
	}
	v = (int) MAX(gm_CalcPersonWealth(*(unsigned short*) e) * 0.01f, 160.0f);
	if (v > (int) (gm_GetSeasonTreasury((short*) e, ((char) gm_ActiveTownIndex)) * 0.22f)) {
		return 0;
	}
	f.filterLo = 0x807d4190;
	f.filterHi = 1;
	if (((int (*)(char* p, int kind, ENTITY_FAVOR_FILTER_ai_RunZunftPreismanipulation f, int c, float r, int* out))
			 ai_FindEntityInFavorRange)(e, 6, f, 0, (gm_RandomMod(0x20) + 0x20), &targetId) == 0) {
		return 0;
	}
	gm_ResolveEntityById((void**) (&target), 0, 0, targetId);
	if (target == 0) {
		return 0;
	}
	count = 0;
	for (i = 0; i < 768; i++) {
		if ((*(char**) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].ptr_16c) == target) {
			count++;
		}
	}
	if (count == 0) {
		return 0;
	}
	*(int*) (out + 0x10) = v;
	out[0] = 4;
	*(int*) (out + 4) = targetId;
	return 0x37;
}

/* ADDRESS: GOLD 0x004a01f0 */
/* ADDRESS: GOLDTL 0x0049fc30 */
/* ADDRESS: GOLDDETL 0x0048e660 */
/* ADDRESS: GOLDDE 0x004a01f0 */
int ai_RunZunftAufruhr(int a, char* e)
{
	int msg[5];

	if (*e == 4) {
		msg[0] = 2;
		msg[1] = *(int*) (e + 4);
		msg[2] = *(int*) (e + 0x10);
		gm_ExecZunftAufruhr(a, msg);
		return 0x37;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0049fc80 */
/* ADDRESS: GOLDDETL 0x0048e6b0 */
/* ADDRESS: GOLDDE 0x004a0240 */
ENTITY_RECORD* ai_PickOfficeRival(ENTITY_RECORD* subject)
{
	ENTITY_RECORD* list[5];
	Rec18_ai_PickOfficeRival roleTmpl;
	Rec18_ai_PickOfficeRival rivalTmpl;
	ENTITY_RECORD* best;
	ENTITY_RECORD* candidate;
	float favor;
	int i;

	best = 0;
	if (subject->role_flags[1] == 0) {
		float bestFavor;

		amt_GetRoleTemplate(subject->role_flags[2], &roleTmpl);
		for (i = 0; i < 768; i++) {
			candidate = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]);
			if (candidate->role_flags[1] != 0 &&
				srv_GetEntityOfficeSlot((unsigned char*) candidate, &roleTmpl, &rivalTmpl) != 0 && roleTmpl.x8 <= 1) {
				if (best == 0) {
					best = candidate;
					bestFavor = gm_CalcEntityFavor(subject->entity_index, candidate->entity_index, 1);
				}
				else {
					favor = gm_CalcEntityFavor(subject->entity_index, candidate->entity_index, 1);
					if (favor < bestFavor) {
						bestFavor = favor;
						best = candidate;
					}
				}
			}
		}
	}
	else {
		if (subject->role_flags[3] != 0) {
			int candidateCount;
			float bestFavor;

			candidateCount = amt_CollectOfficeCandidates(subject->role_flags[3], 5, list);
			if (candidateCount != 0) {
				for (i = 0; i < candidateCount; i++) {
					if (list[i] != subject) {
						if (best == 0) {
							best = list[i];
							bestFavor = gm_CalcEntityFavor(subject->entity_index, best->entity_index, 1);
						}
						else {
							favor = gm_CalcEntityFavor(subject->entity_index, list[i]->entity_index, 1);
							if (favor < bestFavor) {
								best = list[i];
								bestFavor = favor;
							}
						}
					}
				}
				if (best != 0) {
					if (candidateCount * 8.0f + 52.0f < bestFavor) {
						best = 0;
					}
				}
			}
		}
		if (best == 0) {
			int mask;
			int idx;

			mask = 0xc00;
			if (((int (*)(ENTITY_RECORD*, int, int*, int, float, int*))
					 ai_SelectRankedCandidates)(subject, 1, &mask, 0, 25.0f, &idx) != 0) {
				return ((ENTITY_RECORD*) &(
					(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
				)[(unsigned short) idx]);
			}
		}
	}
	return best;
}

/* ADDRESS: GOLDTL 0x0049fe50 */
/* ADDRESS: GOLDDETL 0x0048e880 */
/* ADDRESS: GOLDDE 0x004a0410 */
int ai_SelectZunftPrivilege0x20Target(char* e)
{
	float sum;
	int n;
	int ord[6];
	Rec18_ai_SelectZunftPrivilege0x20Target q;
	Rec18_ai_SelectZunftPrivilege0x20Target list[6];
	int i;
	int j;
	int a;
	int b;
	int t;

	for (i = 0; i < 6; i++) {
		ord[i] = i + 1;
	}
	if (((Ent_ai_SelectZunftPrivilege0x20Target*) e)->x168 != 0) {
		n = ((Ent_ai_SelectZunftPrivilege0x20Target*) e)->x168;
	}
	else if (((Ent_ai_SelectZunftPrivilege0x20Target*) e)->x166 != 0) {
		n = ((Ent_ai_SelectZunftPrivilege0x20Target*) e)->x166;
	}
	else if (((Ent_ai_SelectZunftPrivilege0x20Target*) e)->x167 != 0) {
		n = ((Ent_ai_SelectZunftPrivilege0x20Target*) e)->x167;
	}
	if (n != 0) {
		if (amt_GetRoleTemplate(n, &q) == 0) {
			return 0;
		}
		j = (q.x8 - 1) / 3;
		if (j == 1) {
			for (i = 0; i < 6; i++) {
				ord[i] = (i + 4) % 6 + 1;
			}
		}
		else if (j == 2) {
			for (i = 0; i < 6; i++) {
				ord[i] = 6 - i;
			}
		}
	}
	for (i = 6; i != 0; i--) {
		a = gm_RandomMod(3);
		b = gm_RandomMod(3);
		t = ord[a];
		ord[a] = ord[b];
		ord[b] = t;
		a = gm_RandomMod(3) + 3;
		b = gm_RandomMod(3) + 3;
		t = ord[a];
		ord[a] = ord[b];
		ord[b] = t;
	}
	for (i = 0; i < 5; i++) {
		n = amt_CollectOfficeSlotsByGroup(ord[i], 6, list);
		if (n >= 3) {
			sum = 0;
			for (j = 0; j < n; j++) {
				sum += gm_CalcEntityFavor(
					((Ent_ai_SelectZunftPrivilege0x20Target*) e)->id,
					((Ent_ai_SelectZunftPrivilege0x20Target*) gm_LookupEntityRecordById(list[j].id))->id,
					1
				);
			}
			if (sum / n < 66.0f) {
				return ord[i];
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004a0020 */
/* ADDRESS: GOLDDETL 0x0048ea50 */
/* ADDRESS: GOLDDE 0x004a05e0 */
int ai_SelectZunftPrivilegeGroup(ZUNFT_GROUP_ENTITY* entity)
{
	float favor_sum;
	int favor_sample_count;
	int i;
	int j;
	int office_slot_count;
	int office_group_order[6];
	ZUNFT_GROUP_SLOT q;
	ZUNFT_GROUP_SLOT list[6];
	ZUNFT_GROUP_ENTITY* d;
	ZUNFT_GROUP_ENTITY* d2;
	int k;
	int a;
	int b;
	int t;

	for (i = 0; i < 6; i++) {
		office_group_order[i] = i + 1;
	}
	if (entity->x168 != 0) {
		j = entity->x168;
	}
	else if (entity->x166 != 0) {
		j = entity->x166;
	}
	else if (entity->x167 != 0) {
		j = entity->x167;
	}
	if (j != 0) {
		if (amt_GetRoleTemplate(j, &q) == 0) {
			return 0;
		}
		j = (q.x8 - 1) / 3;
		if (j == 1) {
			for (i = 0; i < 6; i++) {
				office_group_order[i] = (i + 4) % 6 + 1;
			}
		}
		else if (j == 2) {
			for (i = 0; i < 6; i++) {
				office_group_order[i] = 6 - i;
			}
		}
	}
	for (i = 6; i != 0; i--) {
		a = gm_RandomMod(3);
		b = gm_RandomMod(3);
		t = office_group_order[a];
		office_group_order[a] = office_group_order[b];
		office_group_order[b] = t;
		a = gm_RandomMod(3) + 3;
		b = gm_RandomMod(3) + 3;
		t = office_group_order[a];
		office_group_order[a] = office_group_order[b];
		office_group_order[b] = t;
	}
	for (i = 0; i < 5; i++) {
		favor_sample_count = 0;
		favor_sum = 0;
		office_slot_count = amt_CollectOfficeSlotsByGroup(office_group_order[i], 6, list);
		if (office_slot_count >= 3) {
			for (j = 0; j < office_slot_count - 1; j++) {
				if (list[j].id != entity->h && list[j].id != -1) {
					d = gm_LookupEntityRecordById(list[j].id);
					for (k = j + 1; k < office_slot_count; k++) {
						if (d == 0) {
							break;
						}
						if (list[k].id != entity->h && list[k].id != -1) {
							d2 = gm_LookupEntityRecordById(list[k].id);
							if (d2 != 0) {
								favor_sum += gm_CalcEntityFavor(d->id, d2->id, 1);
								favor_sum += gm_CalcEntityFavor(d2->id, d->id, 1);
								favor_sample_count += 2;
							}
						}
					}
				}
			}
			if (favor_sample_count != 0 && favor_sum / favor_sample_count > 33.0f) {
				return office_group_order[i];
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x004a0890 */
/* ADDRESS: GOLDTL 0x004a02d0 */
/* ADDRESS: GOLDDETL 0x0048ed00 */
/* ADDRESS: GOLDDE 0x004a0890 */
int ai_StartZunftLevel3(int hasTarget, char* e, int phaseFlag, char* out)
{
	char c;
	char* p;
	int r;

	if (phaseFlag) {
		return 0;
	}
	if (hasTarget) {
		return 0;
	}
	if (amt_CheckHighOfficeEligibility(e) != 1) {
		return 0;
	}
	c = e[0x169];
	if (c == 0x1e) {
		p = (char*) ai_PickOfficeRival((struct ENTITY_RECORD*) e);
		if (!p) {
			return 0;
		}
		out[0] = 7;
		*(int*) (out + 4) = *(int*) (p + 4);
		*(int*) (out + 0x10) = 1;
		return 0x38;
	}
	if (c == 0x20) {
		r = ai_SelectZunftPrivilege0x20Target(e);
	}
	else if (c == 0x1f || c == 0x21) {
		r = ai_SelectZunftPrivilegeGroup((ZUNFT_GROUP_ENTITY*) e);
	}
	else {
		return 0;
	}
	if (!r) {
		return 0;
	}
	*(int*) (out + 4) = r;
	out[0] = 0x16;
	*(int*) (out + 0x10) = 4;
	return 0x38;
}

/* ADDRESS: GOLD 0x004a0940 */
/* ADDRESS: GOLDTL 0x004a0380 */
/* ADDRESS: GOLDDETL 0x0048edb0 */
/* ADDRESS: GOLDDE 0x004a0940 */
int ai_RunZunftLevel3(int a, char* e)
{
	int msg[5];

	if (*e != 7 && *e != 0x16) {
		return 0;
	}
	msg[0] = *(int*) (e + 0x10);
	msg[1] = *(int*) (e + 4);
	msg[2] = 0;
	amt_HandleOfficeAction(a, msg);
	return 0x38;
}

/* ADDRESS: GOLDTL 0x004a03d0 */
/* ADDRESS: GOLDDETL 0x0048ee00 */
/* ADDRESS: GOLDDE 0x004a0990 */
int ai_ScoreUpgradeZunft(
	float* o1,
	float* o2,
	int methodIndex,
	unsigned char* e,
	int skip,
	int* firstResult,
	int* secondResult
)
{
	unsigned char kind;
	char* found;

	*o1 = -100.0f;
	*o2 = -100.0f;
	kind = e[0x169];
	if (kind < 0x1e && kind > 0x21) { /* NOLINT(misc-redundant-expression) */
		return 0;
	}
	if (kind == 0x1e) {
		found = gm_StartFilteredEntitySearch(1, 5, 0x17);
	}
	else if (kind == 0x1f) {
		found = gm_StartFilteredEntitySearch(1, 5, 0x18);
	}
	else if (kind == 0x20) {
		found = gm_StartFilteredEntitySearch(1, 5, 0x19);
	}
	else {
		found = gm_StartFilteredEntitySearch(1, 5, 0x1a);
	}
	if (!found) {
		return 0;
	}
	if (found[0x5c] < gm_RandomMod(0x10) + 0x32) {
		ai_CalculateMatchingMethodEffects(o1, o2, methodIndex, e, skip, firstResult, secondResult);
		*o1 = *o1 * 3.0f;
		*o2 = *o2 * 3.0f;
		return 1;
	}
	return ai_ComputeBaseActionScore(o1, o2, methodIndex, e, skip, firstResult, secondResult);
}

/* ADDRESS: GOLDTL 0x004a04b0 */
/* ADDRESS: GOLD 0x004a0a70 */
/* ADDRESS: GOLDDETL 0x0048eee0 */
/* ADDRESS: GOLDDE 0x004a0a70 */
int ai_StartUpgradeZunft(
	int container_id,
	char* entity,
	int item_id,
	Blk24_ai_StartUpgradeZunft* order1,
	Blk24_ai_StartUpgradeZunft* order2
)
{
	Blk24_ai_StartUpgradeZunft d;
	Blk24_ai_StartUpgradeZunft c;
	Blk24_ai_StartUpgradeZunft a;
	Blk24_ai_StartUpgradeZunft b;
	int t;
	int repair_pct;
	int val;
	int flag;
	int r;
	BUILDING_RECORD* guild_building;
	OBJECT_INSTANCE* item;
	int price;
	BUILDING_PROTOTYPE* row;
	unsigned char guild_type;
	char condition_pct;

	if (item_id != 0 || order1->kind != 0 || container_id != 0) {
		return 0;
	}
	guild_type = entity[0x169];
	/* NOLINTNEXTLINE(misc-redundant-expression): preserve the native bounds test. */
	if (guild_type < 0x1e && guild_type > 0x21) {
		return 0;
	}
	if (guild_type == 0x1e) {
		guild_building = gm_StartFilteredEntitySearch(1, 5, 0x17);
	}
	else if (guild_type == 0x1f) {
		guild_building = gm_StartFilteredEntitySearch(1, 5, 0x18);
	}
	else if (guild_type == 0x20) {
		guild_building = gm_StartFilteredEntitySearch(1, 5, 0x19);
	}
	else {
		guild_building = gm_StartFilteredEntitySearch(1, 5, 0x1a);
	}
	if (guild_building == 0) {
		return 0;
	}
	item = ((OBJECT_INSTANCE * (*)(int, int, int, int, int) )
				gm_QueryEntities)(guild_building->object_list_head.s32, 2, 6, 0, 0x142);
	price = gm_SumQueryEntryValues(item->children, gm_ActiveTownIndex);
	condition_pct = guild_building->condition_percent.c;
	if (condition_pct < gm_RandomMod(0x10) + 0x32 && !(guild_building->state_flags.c[0] & 4)) {
		a.a = guild_building->entity_id.s32;
		a.kind = 4;
		a.b = 1;
		if (condition_pct < 0x21) {
			repair_pct = 0x32;
		}
		else {
			repair_pct = (condition_pct < 0x42) ? 0x1e : 10;
		}
		b.a = item->entity_id.s32;
		b.d = 1;
		a.d = repair_pct;
		b.kind = 1;
		b.b = price;
		r = ai_SelectBestMethod(0xf, *(unsigned short*) entity, 0, &a, &b);
		if (r != 0) {
			*order1 = a;
			*order2 = b;
			return r;
		}
		val = gm_CalcBuildingRepairCost((char*) guild_building, repair_pct);
		if (val > price) {
			t = val;
			flag = 1;
		sell:
			r = gm_GetSeasonTreasury((short*) entity, gm_ActiveTownIndex);
			if (r < 80000) {
				return 0;
			}
			t += 0x20;
			if ((int) ((r - 80000) * 0.25f) < t) {
				return 0;
			}
			order1->kind = 1;
			order1->a = item->entity_id.s32;
			order1->d = flag;
			order2->b = t;
			order2->kind = 0x12;
			return 0x39;
		}
	}
	if (((int (*)(int* a, int* b, char* q, int c))
			 ai_FindMissingBuildingUpgrade)(&item_id, &container_id, (char*) guild_building, 0)) {
		flag = 1;
		c.kind = 2;
		c.a = item_id;
		c.b = flag;
		c.c = item->entity_id.s32;
		c.d = 0x39;
		if (container_id != -1) {
			d.d = price;
			d.kind = flag;
			d.a = container_id;
		}
		else {
			d.d = price;
			d.kind = 4;
			d.a = guild_building->entity_id.s32;
		}
		d.b = flag;
		d.e = 0;
		t = gm_GetSeasonPrice(item_id, gm_ActiveTownIndex);
		if (t >= price) {
			r = ai_SelectBestMethod(0x39, *(unsigned short*) entity, flag, &c, &d);
			if (r == 0) {
				return 0;
			}
			*order1 = c;
			*order2 = d;
			return r;
		}
		goto sell;
	}
	t = guild_building->type.u8;
	row = ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT) + t;
	if (guild_building->state_flags.c[0] & 0x45) {
		return 0;
	}
	if (row->level >= row->level_limit) {
		return 0;
	}
	flag = t + 1;
	t = (gm_GetTypeProductValue(flag) * 0.4f);
	if (t < price) {
		order1->kind = 4;
		order1->a = flag;
		order1->b = 1;
		order1->c = guild_building->entity_id.s32;
		order2->kind = 1;
		order2->a = item->entity_id.s32;
		order2->b = 1;
		return 0x39;
	}
	r = gm_GetSeasonTreasury((short*) entity, gm_ActiveTownIndex);
	if (r < 80000) {
		return 0;
	}
	if ((int) ((r - 80000) * 0.5f) < t + 0x20) {
		return 0;
	}
	order1->kind = 1;
	order1->a = item->entity_id.s32;
	order1->d = 1;
	order2->b = t + 0x20;
	order2->kind = 0x12;
	return 0x39;
}

/* ADDRESS: GOLDDETL 0x0048f2d0 */
/* ADDRESS: GOLDDE 0x004a0e60 */
int ai_RunUpgradeZunft(char* actor, char* primary_order, char* secondary_order)
{
	OBJECT_INSTANCE* resolved;
	char* other;
	char msg[0xf8];

	if (*primary_order == 1 && *secondary_order == 0x12 && *(unsigned int*) (secondary_order + 8) > 0) {
		gm_ResolveEntityById(0, (void**) (&resolved), 0, *(int*) (primary_order + 4));
		if (resolved == 0) {
			return 0;
		}
		cm_RequestMoveCredits(
			resolved->entity_id.s32,
			*(int*) (actor + 4),
			((char) gm_ActiveTownIndex),
			*(int*) (secondary_order + 8)
		);
		return 0x39;
	}
	if (*primary_order == 4 && *secondary_order == 1) {
		gm_ResolveEntityById((void**) (&other), 0, 0, *(int*) (primary_order + 0xc));
		if (other == 0) {
			return 0;
		}
		gm_ResolveEntityById(0, (void**) (&resolved), 0, *(int*) (secondary_order + 4));
		if (resolved == 0) {
			return 0;
		}
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x1e;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (actor + 4);
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (primary_order + 0xc);
		((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
		msg[0x36] = 1;
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		*(int*) (msg + 0x58) = *(int*) (primary_order + 0xc);
		cm_SendLogAction((int) "upgr_ai_zunfthaus");
		cm_RequestMoveCredits(
			-1,
			resolved->entity_id.s32,
			((char) gm_ActiveTownIndex),
			(gm_GetTypeProductValue(*(int*) (primary_order + 4)) * 0.3f)
		);
		cm_SendCopyEntityData(msg);
		cm_SendTraceEnd((int) "upgr_ai_zunfthaus");
		return 0x39;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004a1000 */
/* ADDRESS: GOLDTL 0x004a0a40 */
/* ADDRESS: GOLDDETL 0x0048f470 */
/* ADDRESS: GOLDDE 0x004a1000 */
int ai_ScoreBerufsausbildung(
	float* s1,
	float* s2,
	int idx,
	unsigned char* actor,
	int flag,
	int* firstResult,
	int* secondResult
)
{
	char* other;
	Unit* unit;
	Unit* best;
	int i;
	int eligible;

	if (flag != 0) {
		*s1 = -1.0e30f;
		*s2 = -1.0e30f;
		return 0;
	}
	if (actor[2] != 5) {
		other = gm_LookupEntityRecordById(*(int*) (actor + 0x5c));
		if (other != 0) {
			if (other[2] == 5) {
				return 0;
			}
			if (other[9] == 0 && gm_IsNpcEntityState(other) != 0) {
				return 0;
			}
		}
	}
	best = 0;
	for (i = 0; i < 5; i++) {
		unit = (Unit*) gm_LookupEntityRecordById(((int*) (actor + 0x68))[i]);
		if (unit != 0 && unit->hp > 0 && unit->level + 4 >= unit->need && unit->locked == 0 &&
			he_StartHandlungSearch(2, 2, unit->id, 0, 0x5e) == 0) {
			if (best == 0 || unit->level > best->level) {
				best = unit;
			}
		}
	}
	if (best == 0) {
		return 0;
	}
	*s1 = 0;
	*s2 = 0;
	ai_ComputeBaseActionScore(s1, s2, idx, actor, 0, firstResult, secondResult);
	eligible = best->level + 4 >= best->need;
	*s1 *= eligible;
	*s2 *= eligible;
	return 1;
}

/* ADDRESS: GOLDTL 0x004a0bb0 */
/* ADDRESS: GOLD 0x004a1170 */
/* ADDRESS: GOLDDETL 0x0048f5e0 */
/* ADDRESS: GOLDDE 0x004a1170 */
int ai_StartBerufsausbildung(int busy, char* ent, int pending, char* out1, char* out2)
{
	char* q;
	char* best;
	char* slots;
	int i;
	int scale;
	int rnd;
	int idx;
	unsigned short w;

	if (pending != 0) {
		return 0;
	}
	if (busy != 0) {
		return 0;
	}
	if (*(unsigned char*) (ent + 2) != 5) {
		q = gm_LookupEntityRecordById(*(int*) (ent + 0x5c));
		if (q != 0) {
			if (*(unsigned char*) (q + 2) == 5 || *(unsigned char*) (q + 2) == 6 || *(unsigned char*) (q + 2) == 7) {
				return 0;
			}
			if (q[9] == 0) {
				if (gm_IsNpcEntityState(q) != 0) {
					return 0;
				}
			}
		}
	}
	best = 0;
	for (i = 0; i < 5; i++) {
		q = gm_LookupEntityRecordById(*(int*) (ent + 0x68 + i * 4));
		if (q == 0) {
			continue;
		}
		if (*(unsigned char*) (q + 8) <= 0) {
			continue;
		}
		if ((float) (*(unsigned short*) (q + 0xa) + 4) >= *(float*) (q + 0x20)) {
			if (*(unsigned char*) (q + 0x164) == 0) {
				if (he_StartHandlungSearch(2, 2, *(unsigned short*) q, 0, 0x5e) == 0) {
					if (best == 0 || *(unsigned short*) (q + 0xa) > *(unsigned short*) (best + 0xa)) {
						best = q;
					}
				}
			}
		}
	}
	if (best == 0) {
		return 0;
	}
	scale = ((float) gm_CalcPersonWealth(*(unsigned short*) ent) * 0.015f);
	if (gm_GetSeasonTreasury((short*) ent, gm_ActiveTownIndex) < scale * 6) {
		return 0;
	}
	w = gm_RandomMod(0xf);
	idx = w + 1;
	if (*(unsigned char*) (ent + 2) == 5) {
		q = (char*) gm_GetEntityTableEntry(ent);
		rnd = gm_RandomMod(0x10) & 0xffff;
		slots = q + 0x74;
		for (i = 0x10; i != 0; i--) {
			if (rnd != 0 && slots[rnd] == 0) {
				idx = rnd;
				break;
			}
			rnd = (rnd + 1) % 0x10;
		}
	}
	else if (*(unsigned char*) (ent + 0x164) != 0) {
		idx = gm_MapEntityStatRange(*(unsigned char*) (ent + 0x164));
	}
	*out1 = 7;
	*(int*) (out1 + 4) = *(int*) (best + 4);
	*out2 = 0x17;
	*(int*) (out2 + 4) = gm_GetRangeStatId(idx, 1);
	*(int*) (out2 + 0x10) = scale;
	return 0x3a;
}

/* ADDRESS: GOLD 0x004a1360 */
/* ADDRESS: GOLDTL 0x004a0da0 */
/* ADDRESS: GOLDDETL 0x0048f7d0 */
/* ADDRESS: GOLDDE 0x004a1360 */
int ai_RunBerufsausbildung(char* actor, char* selected_entity_request, char* training_parameters)
{
	char msg[0xf8];

	if (selected_entity_request[0] == 7 && training_parameters[0] == 0x17) {
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (selected_entity_request + 4);
		msg[0x36] = 0x12;
		*(int*) (msg + 0x58) = *(int*) (actor + 4);
		msg[4] = 0x5e;
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
		msg[0x5c] = training_parameters[4];
		*(int*) (msg + 0x60) = *(int*) (training_parameters + 0x10);
		cm_SendCopyEntityData(msg);
		return 0x3a;
	}
	return 0;
}

/* SIZE 0x6 */
/* The block-scoped r shares the stat-record return slot. The unsigned p[8]
 * test matches the reference's jbe. */
/* ADDRESS: GOLDDETL 0x0048f850 */
/* ADDRESS: GOLDDE 0x004a13e0 */
int ai_StartStudium(
	int parent_method,
	char* actor,
	int selection_mode,
	Blk24* study_request_buffer,
	Blk24* study_details_buffer
)
{
	STUDIUM_OFFER offers[3];
	STUDIUM_STAT_VALUES stat_values;
	ENTITY_SLOT* p;
	unsigned char* best_student;
	int i;
	int selected_offer_index;
	STUDIUM_REQUEST* study_request;
	STUDIUM_DETAILS* study_details;

	if (selection_mode != 0) {
		return 0;
	}
	if (parent_method != 0) {
		return 0;
	}
	if (actor[2] != 5) {
		p = gm_LookupEntityRecordById(*(int*) (actor + 0x5c));
		if (p != 0) {
			if (p->entity_state.u8 == 5 || p->entity_state.u8 == 6 || p->entity_state.u8 == 7) {
				return 0;
			}
			if (p->gender.u8 == 0 && gm_IsNpcEntityState((unsigned char*) p) != 0) {
				return 0;
			}
		}
	}
	best_student = 0;
	for (i = 0; i < 5; i++) {
		p = gm_LookupEntityRecordById(((int*) (actor + 0x68))[i]);
		if (p != 0 && p->health.u8 > 0 && p->occupation_code.u8 != 0 && !(p->f_1c8.s32 & 0x10000)) {
			if (best_student == 0 || p->profession_type > ((ENTITY_SLOT*) best_student)->profession_type) {
				best_student = (unsigned char*) p;
			}
		}
	}
	if (best_student == 0) {
		return 0;
	}
	gm_CalcStudiumOffers(actor, offers);
	stat_values = ((STUDIUM_STAT_VALUES (*)(int)) gm_GetStatRecord)(best_student[0x164]);
	{
		float r[3];

		for (i = 0; i < 3; i++) {
			r[i] = best_student[0x80 + offers[i].stat_id] / MAX((float) stat_values.values[offers[i].stat_id], 1.0f) +
				   best_student[0x80 + offers[i].goal_stat_id] /
					   MAX((float) stat_values.values[offers[i].goal_stat_id], 1.0f);
		}
		if (gm_RandomMod(2) != 0) {
			selected_offer_index = r[0] > r[1] ? 0 : 1;
			if (!(r[selected_offer_index] > r[2])) {
				selected_offer_index = 2;
			}
		}
		else {
			selected_offer_index = r[0] < r[1] ? 0 : 1;
			if (!(r[selected_offer_index] < r[2])) {
				selected_offer_index = 2;
			}
		}
	}
	if (gm_GetSeasonTreasury((short*) actor, gm_ActiveTownIndex) < offers[selected_offer_index].tuition_cost * 10) {
		return 0;
	}
	study_request = (STUDIUM_REQUEST*) study_request_buffer;
	study_details = (STUDIUM_DETAILS*) study_details_buffer;
	study_request->kind = 7;
	study_request->student_entity_id = ((ENTITY_SLOT*) best_student)->entity_id.s32;
	study_request->tuition_cost = offers[selected_offer_index].tuition_cost;
	study_details->kind = 0xe;
	study_details->stat_id = offers[selected_offer_index].stat_id;
	study_details->goal_stat_id = offers[selected_offer_index].goal_stat_id;
	return 0x3b;
}

/* ADDRESS: GOLD 0x004a1640 */
/* ADDRESS: GOLDTL 0x004a1080 */
/* ADDRESS: GOLDDETL 0x0048fab0 */
/* ADDRESS: GOLDDE 0x004a1640 */
int ai_RunStudium(char* actor, char* study_request, char* study_details)
{
	char packet[0xf8];
	ENTITY_SLOT* entity;
	STUDIUM_REQUEST* request;
	STUDIUM_DETAILS* details;

	request = (STUDIUM_REQUEST*) study_request;
	details = (STUDIUM_DETAILS*) study_details;
	if (request->kind == 7 && details->kind == 0x0e) {
		entity = gm_LookupEntityRecordById(0);
		if (entity != 0) {
			((HE_MESSAGE_HEADER*) packet)->f_36.u8 = 0x12;
			((HE_MESSAGE_HEADER*) packet)->f_4.u8 = 0x5f;
			((HE_MESSAGE_HEADER*) packet)->f_8.s32 = entity->entity_id.s32;
			*(int*) (packet + 0x58) = *(int*) (actor + 4);
			*(unsigned char*) (packet + 0x64) = *(unsigned char*) &details->stat_id;
			((HE_MESSAGE_HEADER*) packet)->f_c.s32 = -1;
			*(unsigned char*) (packet + 0x65) = *(unsigned char*) &details->goal_stat_id;
			*(int*) (packet + 0x60) = request->tuition_cost;
			cm_SendCopyEntityData(packet);
			cm_RequestChangeBits(entity->entity_id.s32, 0x1c8, 4, 0x10000, 0);
			return 0x3b;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004a1130 */
/* ADDRESS: GOLDDETL 0x0048fb60 */
/* ADDRESS: GOLDDE 0x004a16f0 */
int am_RegisterGameMethods(char* e)
{
	AM_METHOD d;

	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x1;
	strcpy(d.name, "DummyUnversehrtheit");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_PlanMethodUnversehrtheit;
#if defined(REBREW_GOLD)
	d.run = ai_PrivilegeAction33AlwaysAllowed;
#elif defined(REBREW_GOLDDETL)
	d.run = CheckGameDisc;
#else
	d.run = cm_RunDummyUnversehrtheit;
#endif
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x2;
	strcpy(d.name, "DummyBeruf");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartDummyBeruf;
	d.run = cm_RunDummyBeruf;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L3         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L3:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x3;
	strcpy(d.name, "DummyVergnuegen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartDummyVergnuegen;
	d.run = ai_RunDummyVergnuegen;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L4         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L4:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x4;
	strcpy(d.name, "Bildung");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartBildung;
	d.run = ai_RunBildung;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L5         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L5:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x5;
	strcpy(d.name, "Bildung (Beruf)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartBildungBeruf;
	d.run = ai_RunBildungBeruf;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L6         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L6:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x6;
	strcpy(d.name, "DummyRechtschaffenheit");
	d.score = ai_ComputeBaseActionScore;
	d.start = am_StartDummyRechtschaffenheit;
	d.run = am_RunDummyRechtschaffenheit;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L7         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L7:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x7;
	strcpy(d.name, "DummySicherheit");
	d.score = ai_ComputeBaseActionScore;
	d.start = am_StartDummySicherheit;
	d.run = am_RunDummySicherheit;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L8         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L8:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x8;
	strcpy(d.name, "DummyFortpflanzung");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartDummyFortpflanzung;
	d.run = am_RunDummyFortpflanzung;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L9         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L9:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x9;
	strcpy(d.name, "Bestechung");
	d.score = ai_ScoreBestechung;
	d.start = ai_StartBestechung;
	d.run = ai_RunBestechung;
	d.flags = 0x19;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L10        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L10:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0xa;
	strcpy(d.name, "Amtsbewerbung");
	d.score = ai_ScoreAmtsbewerbung;
	d.start = ai_StartAmtsbewerbung;
	d.run = ai_RunAmtsbewerbung;
	d.flags = 0x1b;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L11        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L11:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0xb;
	strcpy(d.name, "Objekt kaufen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartBuyObjekt;
	d.run = ai_RunBuyObject;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L12        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L12:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0xd;
	strcpy(d.name, "Objekt kaufen (AP)");
	d.score = ai_ComputeBaseActionScore;
	d.start = am_StartBuyObjektAP;
	d.run = am_RunBuyObjektAP;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L13        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L13:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0xe;
	strcpy(d.name, "Raum kaufen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartRaumKaufen;
	d.run = ai_RunRaumKaufen;
	d.flags = 0xff;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L14        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L14:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0xf;
	strcpy(d.name, "Repair Building");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartRepairBuilding;
	d.run = ai_RunRepairBuilding;
	d.flags = 0xff;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L15        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L15:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x10;
	strcpy(d.name, "Wohnsitz kaufen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartWohnsitzKaufen;
	d.run = ai_RunWohnsitzKaufen;
	d.flags = 0x3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L16        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L16:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x11;
	strcpy(d.name, "Wohnsitz bauen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartWohnsitzBauen;
	d.run = ai_RunWohnsitzBauen;
	d.flags = 0x3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L17        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L17:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x12;
	strcpy(d.name, "Wohnsitz upgraden (Credits)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartWohnsitzUpgraden;
	d.run = ai_RunWohnsitzUpgraden;
	d.flags = 0x3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L18        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L18:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x13;
	strcpy(d.name, "Betrieb bauen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartBetriebBauen;
	d.run = ai_RunBetriebBauen;
	d.flags = 0x3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L19        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L19:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x14;
	strcpy(d.name, "Betrieb upgraden (AP)");
	d.score = ai_ComputeBaseActionScore;
	d.start = am_StartBetriebUpgradenAP;
	d.run = ai_RunBetriebUpgradenAP;
	d.flags = 0x3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L20        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L20:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x15;
	strcpy(d.name, "Betrieb upgraden (Credits)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartBetriebUpgraden;
	d.run = ai_RunBetriebUpgraden;
	d.flags = 0x3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L21        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L21:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x16;
	strcpy(d.name, "Medicus ausfsuchen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartMedicusAufsuchen;
	d.run = ai_RunMedicusAufsuchen;
	d.flags = 0x3b;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L22        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L22:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x17;
	strcpy(d.name, "Sabotieren");
	d.score = ai_ScoreSabotieren;
	d.start = ai_StartSabotieren;
	d.run = ai_RunSabotieren;
	d.flags = 0x1c3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L23        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L23:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x18;
	strcpy(d.name, "Verpruegeln");
	d.score = ai_ScoreVerpruegeln;
	d.start = ai_StartBeatUp;
	d.run = ai_RunBeatUp;
	d.flags = 0x1c9;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L24        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L24:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x19;
	strcpy(d.name, "Buergerrecht");
	d.score = ai_ComputeBaseActionScore;
	d.start = PrepareBuergerrecht;
	d.run = ai_RunBuergerrecht;
	d.flags = 0x1b;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L25        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L25:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x1a;
	strcpy(d.name, "ApsSparen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartApsSparen;
	d.run = cm_RunApsSparen;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L26        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L26:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x1b;
	strcpy(d.name, "UseObject (Military)");
	d.score = ai_ComputeBaseActionScore;
	d.start = (int (*)(int, char*, int, void*, void*)) ai_StartUseObjectMilitary;
	d.run = ai_RunUseObjectMilitary;
	d.flags = 0x3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L27        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L27:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x1c;
	strcpy(d.name, "UseObject (Ansehen)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartUseObjectAnsehen;
	d.run = ai_RunUseObjectAnsehen;
	d.flags = 0x19;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L28        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L28:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x1d;
	strcpy(d.name, "UseObject (APS)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartUseObjectAps;
	d.run = ai_RunUseObjectAps;
	d.flags = 0x39;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L29        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L29:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x1e;
	strcpy(d.name, "UseObject (Bildung)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartEducationObject;
	d.run = ai_RunEducationObject;
	d.flags = 0x3b;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L30        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L30:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x1f;
	strcpy(d.name, "UseObject (Unversehrtheit)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartUseObjectUnversehrtheit;
	d.run = ai_RunUseObjectUnversehrtheit;
	d.flags = 0x3f;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L31        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L31:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x20;
	strcpy(d.name, "UseObject (Dynastie)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartUseDynastyObject;
	d.run = ai_RunUseDynastyObject;
	d.flags = 0x17;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L32        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L32:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x21;
	strcpy(d.name, "UseObject (Gemeinheit)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartUseObjectGemeinheit;
	d.run = ai_RunUseObjectGemeinheit;
	d.flags = 0xc9;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L33        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L33:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x22;
	strcpy(d.name, "UseObject (Sicherheit)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartUseObjectSicherheit;
	d.run = ai_RunSecurityObject;
	d.flags = 0x39;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L34        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L34:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x23;
	strcpy(d.name, "Use Parfuem");
	d.score = ai_ScoreUseParfuem;
	d.start = ai_StartUseParfuem;
	d.run = ai_RunUseParfuem;
	d.flags = 0xff;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L35        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L35:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x24;
	strcpy(d.name, "Use Trank");
	d.score = ai_ScoreUseTrank;
	d.start = cm_StartUseTrank;
	d.run = ai_RunUseTrank;
	d.flags = 0xff;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L36        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L36:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x25;
	strcpy(d.name, "Spionage");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartSpionage;
	d.run = ai_RunSpionage;
	d.flags = 0x69;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L37        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L37:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0xc;
	strcpy(d.name, "Objekt Kaufen (Markt)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartObjektKaufen;
	d.run = ai_RunObjektKaufen;
	d.flags = 0xff;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L38        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L38:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x26;
	strcpy(d.name, "Ablass Kaufen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartAblassKaufen;
	d.run = ai_RunAblassKaufen;
	d.flags = 0x39;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L39        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L39:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x27;
	strcpy(d.name, "UseAmt");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartUseAmt;
	d.run = ai_RunUseAmt;
	d.flags = 0xff;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L40        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L40:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x28;
	strcpy(d.name, "Drohen");
	d.score = ai_ScoreDrohen;
	d.start = ai_StartDrohen;
	d.run = ai_RunDrohen;
	d.flags = 0x5d;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L41        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L41:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x29;
	strcpy(d.name, "Pamphlete");
	d.score = ai_ScorePamphlete;
	d.start = ai_StartPamphlete;
	d.run = ai_RunPamphlete;
	d.flags = 0x5d;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L42        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L42:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x2a;
	strcpy(d.name, "Anschwaerzen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartAnschwaerzen;
	d.run = ai_RunAnschwaerzen;
	d.flags = 0x39;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L43        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L43:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x2b;
	strcpy(d.name, "Beleidigen");
	d.score = ai_ScoreBeleidigen;
	d.start = ai_StartBeleidigen;
	d.run = ai_RunBeleidigen;
	d.flags = 0xc9;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L44        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L44:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x2c;
	strcpy(d.name, "Erpressen");
	d.score = ai_ScoreErpressen;
	d.start = ai_StartErpressen;
	d.run = ai_RunErpressen;
	d.flags = 0xc9;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L45        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L45:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x2d;
	strcpy(d.name, "UsePrivs");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartUsePrivs;
	d.run = ai_RunUsePrivs;
	d.flags = 0xff;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L46        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L46:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x2e;
	strcpy(d.name, "Buergermeister");
	d.score = ai_ScoreBuergermeister;
	d.start = ai_StartBuergermeister;
	d.run = RunBuergermeister;
	d.flags = 0x39;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L47        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L47:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x2f;
	strcpy(d.name, "Baumeister");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartBaumeister;
	d.run = ai_RunBaumeister;
	d.flags = 0x3b;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L48        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L48:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x30;
	strcpy(d.name, "Buergermeister upgrade");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartBuergermeisterUpgrade;
	d.run = am_RunBuergermeisterUpgrade;
	d.flags = 0x39;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L49        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L49:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x31;
	strcpy(d.name, "Buergermeister Rathaus");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartBuergermeisterRathaus;
	d.run = ai_RunBuergermeisterRathaus;
	d.flags = 0x39;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L50        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L50:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x3c;
	strcpy(d.name, "Buergermeister Kerker");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartBuergermeisterKerker;
	d.run = ai_RunBuergermeisterKerker;
	d.flags = 0x39;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L51        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L51:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x32;
	strcpy(d.name, "Dunkle Ecke");
	d.score = ai_ScoreDunkleEcke;
	d.start = ai_StartDunkleEcke;
	d.run = ai_RunDunkleEcke;
	d.flags = 0x69;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L52        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L52:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x33;
	strcpy(d.name, "Kredit Nehmen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartKreditNehmen;
	d.run = ai_RunKreditNehmen;
	d.flags = 0x7;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L53        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L53:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x34;
	strcpy(d.name, "Change Profession");
	d.score = ai_ScoreChangeProfession;
	d.start = ai_StartChangeProfession;
	d.run = ai_RunChangeProfession;
	d.flags = 0x7;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L54        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L54:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x35;
	strcpy(d.name, "Stammtisch");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartStammtisch;
	d.run = ai_RunStammtisch;
	d.flags = 0x19;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L55        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L55:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x36;
	strcpy(d.name, "Zunft Preismanipulation");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartZunftPreismanipulation;
	d.run = ai_RunZunftPreismanipulation;
	d.flags = 0x3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L56        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L56:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x37;
	strcpy(d.name, "Zunft Aufruhr");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartZunftAufruhr;
	d.run = ai_RunZunftAufruhr;
	d.flags = 0x43;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L57        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L57:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x38;
	strcpy(d.name, "Zunft Level 3");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartZunftLevel3;
	d.run = ai_RunZunftLevel3;
	d.flags = 0x4b;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L58        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L58:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x39;
	strcpy(d.name, "Upgrade Zunft");
	d.score = ai_ScoreUpgradeZunft;
	d.start = ai_StartUpgradeZunft;
	d.run = ai_RunUpgradeZunft;
	d.flags = 0x1b;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L59        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L59:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x3a;
	strcpy(d.name, "Berufsausbildung");
	d.score = ai_ScoreBerufsausbildung;
	d.start = ai_StartBerufsausbildung;
	d.run = ai_RunBerufsausbildung;
	d.flags = 0x1f;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L60        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L60:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d.type = 0x3b;
	strcpy(d.name, "Studium");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartStudium;
	d.run = ai_RunStudium;
	d.flags = 0x13;
	return am_RegisterMethod(&d, e) != 0;
}

#if defined(REBREW_GOLDDE)
/* ADDRESS: GOLDDE 0x0052a040 */
int am_RunBuergermeisterUpgrade(void)
{
	return 0;
}

#endif
