/* Preserve the native compiler declaration order. */
/* clang-format off */
#include "../../Units/Error/error.h"
#include "Units/units_storage.h"
#if defined(REBREW_SERVER)
#include "Units/d2.v1/d2_storage.h"
#endif
#include "DieGildeAddOn/windows/windows_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "DieGildeAddOn/ai/ai_storage.h"
#include "../../Units/m_alloc/m_alloc.h"
#include <stdio.h>
#include <stdlib.h>

#include <string.h>
#include <windows.h>
#include <stddef.h>
#include "rebrew_types.h"
/* clang-format on */
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
#include "spiel.h"
#endif
#include "rebrew_globals.h"
/* English MSVC6 uses this declaration order for gm_AllocSpieler reloads. */
#pragma intrinsic(memcpy, memset)

typedef int (*ALLOCFN)(int, int, int);

void gm_InitObjektHersteller(void);
void gm_KillAllSpieler(void);

extern int gm_FilterTextDest;
extern char gm_FilterAllowAny;
extern char gm_FilterAtStart;
extern int gm_FilterSearchCount;
extern unsigned char* gm_FilterCursor;
#include "../../game_structs.h"
#include "entity.h"
#include "game_data.h"

#if !defined(REBREW_SERVER)
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/ai_supply_candidate.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/ch_character_record.h"
#include "Develop/DieGildeAddOn/game/character_stat_record.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/client_game_tables.h"
#include "Develop/DieGildeAddOn/game/currency_units.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_matrices.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/preset_character.h"
#include "Develop/DieGildeAddOn/game/season_slots.h"
#include "Develop/Units/d2.v1/d2_dependency_node.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_scene_visit.h"
#include "Develop/Units/net/nt_connection.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/client_types.h"

#include <math.h>
#include <stdarg.h>

char* lpObjektePROT;
unsigned short gm_CollectedTradeItemCount;
Rec34_7f3f00 d2_DependencyDiagramNodes[64];
extern int d2_BuildingUiRefreshNeeded;
extern int gm_AllEntitiesControllable;
extern GM_RECIPE_ENTRY gm_RecipeTable[37];
#if defined(REBREW_SERVER)
extern char* gm_MarketEntity;
extern int gm_ObjectQueryVisitedCount;
extern char gm_ObjectQueryScanArray;
extern char gm_ObjectQueryIncludeChildren;
extern char gm_ObjectQueryAllowUnfilteredMatch;
#else
int gm_NextNonHumanFamilyId = 0;
int gm_CurrentHumanFamilyCount = 0;
int gm_ActiveCharacterCount = 0;
/* No code names this byte of .bss in any client (matches g_gap_10035438 in server). */
char gm_SpielUnused1 = 0;
unsigned char gm_ActiveTownIndex = 0;
char* gm_MarketEntity = 0;
int g_6f1bcc = 0;
int gm_FilterTextDest = 0;
char gm_FilterAllowAny = 0;
char gm_FilterAtStart = 0;
int gm_FilterSearchCount = 0;
int gm_ActiveObjectCount = 0;
char gm_QueryActive = 0;
int gm_ObjectQueryVisitedCount = 0;
char gm_ObjectQueryScanArray = 0;
char gm_ObjectQueryIncludeChildren = 0;
char gm_ObjectQueryAllowUnfilteredMatch = 0;
/* No code names these 4 bytes of .bss in any client (matches g_gap_10035460 in server). */
int gm_SpielUnused2 = 0;
unsigned char* gm_FilterCursor = 0;
unsigned short* gm_QueryCursor = 0;
char* gm_CityEntity = 0;
#endif
#if !defined(REBREW_GOLDDETL)
int amt_GetRoleTemplate(int idx, Rec18_68da68* out);
void amt_InitRulerEntity(int type, int a, int b, char* rec);
void ch_AssignHeadIcon(char* rec);

int cm_AppendCommandSyncField(unsigned char type, unsigned char count, short id, char* data);
int cm_AppendPacketFieldDelta(unsigned char type, unsigned char count, unsigned short offset, void* data);
int cm_AppendPacketFieldValue(unsigned char type, unsigned char count, short id, void* data);
#endif
char* cm_GetCommandResult(int);
void cm_RequestChangeAttribute(void);
void cm_RequestChangeBits(int, int, int, int, int);
void cm_RequestChangeFloat(int, int, float);
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void cm_SendCopyEntityData(void*);
int cm_SendMarktSlotDelta(void* o, unsigned char who);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void cm_SendSetGebBesitzer(int, int, int);
void cm_StepCommandQueue(void);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
int gm_ConvertUnitsToAmount(int value, unsigned char index);
char* gm_FindCityItemHolder(int id);
void* gm_FindKind47ByOwner(int owner);
int gm_FindHeadIconIndex(char* name);
char* gm_GetGuildHall(int guild);
int gm_GetBuildingUiFlags(void* player, void* building, void* object);
float gm_GetSeasonPrice(int id, unsigned char town_index);
int gm_HasActiveSpecialObject(char* entity, int object_id);
int gm_MapBuildingCatToGuildSlot(int kind);
void gm_PlayerActionCleanupNoop(unsigned short*);
void gv_FreeFieldAllocs(int* fields);
void he_CancelEntityActions0x23(unsigned short*);
void he_ClearEntityActions(void* entity);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, ...);
HE_ACTION_RECORD* he_fn_Handlung(void);
void hp_AddProdSetting(char* building);
void hp_RemoveProdEntry(int building_key);
void io_FormatTextBuffer(char*, int, ...);
void* ahm_GetWorkshopOwner(unsigned char* e);
int gm_CheckPrivilege(int, unsigned short*, unsigned int*);
int gm_CollectPaymentOrLiquidate(int receiverId, char* ownerEntity, int requestedAmount, char* outLog);
float amt_CalcOfficeFavor(void*, void*, int, unsigned int);
void cm_RequestCopyEntityData(int targetId, int sourceId, int value, int mode);
void gm_FormatEntityTitleAndName(int id, int a, int b, char* out);
int gm_SumQueryEntryValues(int list, unsigned char town);
void he_PostEntityMessage(int, int, int, int, int, char*);

/* The servers link these constants by name; the clients hold them as literals. */
#define g_const_42_0 42.0f
#define g_const_neg_1_0 (-1.0f)
#define gm_ItemPricePercentToRatio 0.01f
#endif

#define Record LinkedNode

void m_FreeTracked(void*);
void* gm_FindNextFilteredEntity(void);
int gm_FreeGebaeude(unsigned char*);
unsigned short* gm_StartFilteredEntitySearch(int, ...);

int gm_GetStorageSlotCapacity(char*, int);
int gm_CheckEntityType(unsigned char* entity_ptr);
int gm_FreeObjectListRecursive(LinkedNode** head);
/* Keep the original declaration position in the shared implementation. */
int gm_GetBuildingTypeCategory(int building_type);
short* gm_GetEntityTableEntry(char* param);

#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
int gm_RandomMod(unsigned short n);
#else
unsigned short gm_RandomMod(unsigned short n);
#endif
int gm_RemoveObjectByType(int a, int b);
char* gm_SearchStruct(void);
#if defined(REBREW_SERVER)
unsigned short* gm_QueryEntities(int container_id, int arg_count, int first_arg, ...);
#else
unsigned short* gm_QueryEntities(int container_id, int arg_count, ...);
#endif

extern char* gm_MarketEntity;

void* gm_NextEntityQueryMatch(void);

char* gm_AllocateObjectSlot(void);
short* gm_ResolveParentEntity(short*);

#pragma pack(push, 1)
struct blk14 {
	int a;
	int b;
	int c;
	short d;
};
#pragma pack(pop)

char* gm_FindEntityByOwner(int);

#define PTR_10035A10(idx) (*(unsigned char***) (((idx) * 0x21c) + ((int) spiel_ActorSlots.gm_EntitySlotTable + 0x170)))
#define BYTE_100358A2(idx) (*(unsigned char*) (((idx) * 0x21c) + ((int) spiel_ActorSlots.gm_EntitySlotTable + 2)))
#define DWORD_100358A4(idx) (*(unsigned int*) (((idx) * 0x21c) + ((int) spiel_ActorSlots.gm_EntitySlotTable + 4)))

int gm_EntityAccumulate(void*);
int gm_RemoveLinkedNodeById(int*, int);

int gm_MapEntityStatRange(int);
int gm_LookupEntityRecordById(int);

#if defined(REBREW_SERVER)
#if !defined(__clang__)
void gm_AssignBuildingOwner(char*, int, int);
#elif defined(REBREW_SERVER)
void gm_AssignBuildingOwner(unsigned char*, unsigned short, unsigned int);
#endif
#endif
int gm_CheckStatLevel(int, int);
int gm_GetOppositeStatIndex(int);
int gm_AddObjekt(int, int, int);
#if defined(__clang__) && defined(REBREW_SERVER)
void gm_KillSpieler(unsigned int, int);
#else
void gm_KillSpieler(int, int);
#endif

int gm_EntityClassCheck(int);
int gm_IsInRange(int);
double gm_RandomFloat01(void);
char gm_RandomStatModifier(char);
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
#endif
void ahm_ResetEntityState(char*);
void InitNewDynastyEntity(int, void*, unsigned short, void*);

struct traits5 {
	unsigned char b[5];
};

/* German server: one more zero record precedes the second block (spiel_data.c). */
#if defined(REBREW_SERVERDE)
#define gm_AlternateStatProfiles (gm_InitialStatProfiles + 96 * 6)
#else
#define gm_AlternateStatProfiles (gm_InitialStatProfiles + 95 * 6)
#endif

#if defined(__clang__) && defined(REBREW_SERVER)
double eval_ObjektPreis2Credits(int, int);
#elif defined(REBREW_SERVER)
double eval_ObjektPreis2Credits(int, unsigned char);
#else
float eval_ObjektPreis2Credits(int id, unsigned char percentage);
#endif
int gm_CalculateGebaeudeValue(char*, int);
int gm_GetMsgField(char*, char*);

/* Canonical definitions live in Units/m_alloc/m_alloc2.c. */

/* 0x10034678 */

/* 0x10030b9c */

/* 0x101398a0 */

/* Round-558: same-size majority types that still emit BSS commons.
 * Incomplete [] does not emit; sized arrays broke .text layout. */

/* Indexed as `char gm_EntitySlotKind[]` by cm_ExAllocCharacter.c and
   gm_Open.c; metadata records a 2-byte object at 0x100358a2 (round 925). */

/* Indexed as `unsigned char gm_EntityOccupationCode[]` by sim.c, spiel62.c and
   gm_Open.c; metadata: 1-byte object at 0x10035a04 (round 925). */

/* 0x1003542c */

/* Named, in the reference's order: as a literal, the SpID format swaps two
 * stack loads in this function (3681/3689).  The spiel.c path stays a raw
 * address; gm_InitObjektHersteller emits it. */
/* 0x100256cc */

/* Allocates a game entity structure via m_AllocTracked and zeroes the initial fields. */

/* Client-only game-clock helpers (the Gold T&L client's spiel order).  No
 * server function calls them, so /OPT:REF discards them; their absolute
 * fixups, where they have any, still count toward LINK's .reloc reservation. */

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004fe140 */
/* ADDRESS: GOLDTL 0x00500bb0 */
/* ADDRESS: GOLDDETL 0x004ec320 */
/* ADDRESS: GOLDDE 0x004fe140 */
void gm_AddTime(GAME_TIMESTAMP* clock, int hours_to_add, int minutes_to_add, int seconds_to_add)
{
	int hour_total;

	clock->minute += (seconds_to_add + clock->second) / 60;
	clock->second = (seconds_to_add + clock->second) % 60;
	clock->hour += (minutes_to_add + clock->minute) / 60;
	hour_total = clock->hour;
	clock->minute = (minutes_to_add + clock->minute) % 60;
	hour_total += hours_to_add;

	while (hour_total >= 24) {
		clock->unit_0++;
		hour_total -= 24;
	}
	while (hour_total < 0) {
		clock->unit_0--;
		hour_total += 24;
	}

	clock->hour = hour_total;
}

/* Stores the target, type, and field values of the
 * entity query for later use by the query
 * dispatcher. */

/* ADDRESS: GOLDTL 0x00500c50 */
/* ADDRESS: GOLD 0x004fe1e0 */
/* ADDRESS: GOLDDETL 0x004ec3c0 */
/* ADDRESS: GOLDDE 0x004fe1e0 */
void sim_SetSyncParams(int target, unsigned char hour, unsigned int minute, unsigned int second)
{
	*(unsigned int*) (target + 10) = second & 0xff;
	*(unsigned short*) (target + 4) = (unsigned short) hour;
	*(unsigned int*) (target + 6) = minute & 0xff;
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00500c80 */
void gm_CopyGameTime(pos14_7f4c00* out)
{
	*out = gm_ClockTimestampNow;
}
#endif
#endif /* !REBREW_SERVER */

#if defined(REBREW_SERVER)
int gm_CompareGameTime(char* a, char* b)
{
	int ta;
	int tb;

	if (*(int*) a < *(int*) b) {
		return -1;
	}
	if (*(int*) a > *(int*) b) {
		return 1;
	}
	ta = (*(unsigned short*) (a + 4) * 60 + *(int*) (a + 6)) * 60 + *(int*) (a + 0xa);
	tb = (*(unsigned short*) (b + 4) * 60 + *(int*) (b + 6)) * 60 + *(int*) (b + 0xa);
	if (ta < tb) {
		return -1;
	}
	return ta > tb;
}
#else
/* ADDRESS: GOLDTL 0x00500cb0 */
/* ADDRESS: GOLD 0x004fe210 */
/* ADDRESS: GOLDDETL 0x004ec3f0 */
/* ADDRESS: GOLDDE 0x004fe210 */
int gm_CompareGameTime(GAME_TIMESTAMP* first_time, GAME_TIMESTAMP* second_time)
{
	int first_seconds;
	int second_seconds;

	if (first_time->unit_0 < second_time->unit_0) {
		return -1;
	}
	if (first_time->unit_0 > second_time->unit_0) {
		return 1;
	}
	first_seconds = (first_time->hour * 60 + first_time->minute) * 60 + first_time->second;
	second_seconds = (second_time->hour * 60 + second_time->minute) * 60 + second_time->second;
	if (first_seconds < second_seconds) {
		return -1;
	}
	return first_seconds > second_seconds;
}
#endif

#if defined(REBREW_SERVER)
int gm_GameTimeMinutesBetween(char* a, char* b)
{
	return ((*(int*) b - *(int*) a) * 24 - *(unsigned short*) (a + 4) + *(unsigned short*) (b + 4)) * 60 -
		   *(int*) (a + 6) + *(int*) (b + 6);
}
#else
/* ADDRESS: GOLDTL 0x00500d20 */
/* ADDRESS: GOLD 0x004fe280 */
/* ADDRESS: GOLDDETL 0x004ec460 */
/* ADDRESS: GOLDDE 0x004fe280 */
int gm_GetElapsedMinutes(GAME_TIMESTAMP* start, GAME_TIMESTAMP* end)
{
	return ((end->unit_0 - start->unit_0) * 24 - start->hour + end->hour) * 60 - start->minute + end->minute;
}
#endif

/* ADDRESS: GOLDTL 0x00500d60 */
/* ADDRESS: GOLDDETL 0x004ec4a0 */
/* ADDRESS: GOLDDE 0x004fe2c0 */
void gm_PackGameTime(int* src, char* dst)
{
	*(short*) (dst + 2) = (short) *src + 0x578;
	dst[1] = (char) (*src % 4) * 3 + 1;
	dst[0] = 1;
	dst[4] = ((char*) src)[4];
	dst[5] = ((char*) src)[6];
	*(int*) (dst + 6) = *(int*) ((char*) src + 0xa);
}

#if defined(REBREW_SERVER)
void gm_UnpackGameTime(char* src, char* dst)
{
	*(int*) dst = *(short*) (src + 2) - 0x578;
	*(unsigned short*) (dst + 4) = (unsigned short) *(char*) (src + 4);
	*(int*) (dst + 6) = *(signed char*) (src + 5);
	*(int*) (dst + 0xa) = *(int*) (src + 6);
}
#else
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00500db0 */
void gm_UnpackGameTimestamp(char* p, char* q)
{
	*(int*) q = *(short*) (p + 2) - 0x578;
	*(unsigned short*) (q + 4) = p[4];
	*(int*) (q + 6) = *(signed char*) (p + 5);
	*(int*) (q + 0xa) = *(int*) (p + 6);
}
#endif
#endif

#if defined(REBREW_SERVER)
void gm_AdvanceGameTime(void* clock, int unused, int hours, int minutes, int seconds)
{
	void sim_AdvanceGameClock(void* clock, int arg2, int arg3, int arg4);

	(void) unused;
	sim_AdvanceGameClock(clock, hours, minutes, seconds);
}
#else
/* ADDRESS: GOLDDETL 0x004ec4f0 */
/* ADDRESS: GOLDDE 0x004fe310 */
void gm_AdvanceGameTime(GAME_TIMESTAMP* clock, int unused, int hours, int minutes, int seconds)
{
	gm_AddTime(clock, hours, minutes, seconds);
}
#endif

#if defined(REBREW_SERVER)
int gm_GetPackedSeason(char* packed)
{
	return *(short*) (packed + 2) % 4;
}
#else
/* gm_GetSeasonFromDate: (short)a[1] % 4. */
/* ADDRESS: GOLDTL 0x00500e00 */
/* ADDRESS: GOLDDETL 0x004ec510 */
/* ADDRESS: GOLDDE 0x004fe330 */
int gm_GetSeasonFromDate(char* date)
{
	return *(short*) (date + 2) % 4;
}
#endif

/* ADDRESS: GOLDTL 0x00500e20 */
/* ADDRESS: GOLDDETL 0x004ec530 */
/* ADDRESS: GOLDDE 0x004fe350 */
int gm_GetSeason(int* time)
{
	return *time % 4;
}

/* Game function - gm_InitObjektHersteller (initialize object manufacturers)
 *
 * RELOC, 642/642, obj size equals the target (642).
 *
 * The last 28 bytes came from three changes to the scan loop, in this order. Earlier rounds read
 * the residual as "msvc6 rotates the loop and the target does not"; the rotation was a symptom, and
 * each of the three has its own cause:
 *
 *   1. The rotation itself (614 -> 498, un-rotated but 2 bytes short). With `scan = record` and
 *   `entity_type = *record`, msvc6 proves the loop's first byte test true and peels it above the
 *   head. A loop-invariant head test it cannot fold defeats that: spelling the loop as `while
 *   (byte_offset < 0xca78)` with the counter break at the bottom keeps the byte test at the head,
 *   as in the target. 0x58 * 0x24d == 0xca78, so the target's `cmp ebp,0xca78` is the counter bound
 *   strength-reduced onto the live byte offset, not a separate guard.
 *   2. The `mov eax,[esp+0x1c]` load hoisting above the guard (615 -> 635). Wrapping the loop in a
 *   redundant `if (byte_offset < 0xca78)` gives the loads a block that post-dominates the guard, so
 *   they sink below the `jge` as in the target. The inner test then folds into the back edge and
 *   costs nothing.
 *   3. Bottom-branch polarity, `jge out; jmp head` against the target's `jl head; jmp out` (639 ->
 *   642). Decided by the outer entity-type branch, not by the loop: with the `goto diff_type`
 *   skeleton msvc6 lays the loop exit ahead of the same_count++ block. A plain `if (entity_type !=
 *   prev_type) { ... } else { same_count++; }` puts the two blocks in the target's order and flips
 *   both branches.
 *
 * All six `~~` operands resolved: the four calls are LogMessageInternal 0x10003640 (disps -0x120b5,
 * -0x1212f, -0x121c6, -0x122ca from 0x100156f0, 0x1001576a, 0x10015801, 0x10015905) and both
 * absolute loads are lpObjektePROT 0x101de450. The four string arguments are unrelocated
 * literals and read out of original/server.exe as the file name
 * "D:\Develop\DieGildeAddOn\game\spiel.c" at 0x10031004 plus three gm_InitObjektHersteller()
 * messages at 0x1003102c, 0x10030fb0 and 0x10030f54.
 *
 * Dead ends measured this round, all reverted: `volatile` on the scan-site byte read (246/651) or
 * on the outer read (239/647); deriving `scan` from `record_base + byte_offset` instead of `record`
 * (290/649); indexing the scan by `record_base + idx * 0x24d` (214/662); comparing against a
 * byte-punned `entity_type` (217/641); guarding on `record_index < 0x58` with the head test on the
 * counter (223/651); the bottom test spelled `continue`/`break`, `!(idx < 0x58)` or `idx == 0x58`,
 * and both breaks as `goto after_branch` (all inert at 639); `for (; byte_offset < 0xca78; scan +=
 * 0x24d, idx++)` (227/638); folding the two tests into `while (byte_offset < 0xca78 && idx < 0x58)`
 * (279/641); inverting only the outer test while keeping the goto skeleton (570/642).
 *
 * Levers that moved it from the 131/653 baseline:
 *   - `record_index` declared volatile homed it in the target's [esp+0x1c] slot, which made the
 *     outer loop head fall through instead of jumping to a reloaded index (131 -> 147). Removed
 *     again at 584 once the other levers below were in place; by then it cost 24 bytes (584 ->
 *     608).
 *   - Spelling the entity-type test as `!=` with the same_count++ arm inline puts the shared tail
 *     where the target has it (147 -> 167).
 *   - Reading `idx` before `scan` in the scan loop's setup gives the target's `mov eax,[esp+0x1c];
 *     mov ecx,edi` order (167 -> 170).
 *   - The scan loop as do/while drops the pre-test the target does not have (170 -> 181).
 *   - Zeroing `comp_count` before the record_base reload lets the target's `mov [esp+0x28],ebx; mov
 *     ebx,[g_entity_type_table]` pair emit in order and closed the size gap (181 -> 464, obj 642 =
 *     target).
 *   - The same read-order fix in the inner manufacturer scan (464 -> 466).
 *   - Accumulating into `mfr_start` and loading the table entry into its own local gives the
 *     target's `add ecx,eax; cmp ecx,eax` roles (466 -> 470).
 *   - `record_index++` before `byte_offset += 0x24d` in the outer loop tail (470 -> 478).
 *   - Writing the ten constant stores through a local base pointer (`mfr_table[8] = 0x2f`) instead
 *     of ten independent literal-address stores lets the second LogMessageInternal's four argument
 *     pushes hoist ahead of them, as in the target at 0x100156f5 (478 -> 577). The literal
 *     addresses are preserved: an `extern int g_mfr[]` declaration also hoists but emits
 *     relocations against a symbol that does not exist.
 *   - The component-count guard as unsigned `> 0` gives the target's `test al,al; jbe` at
 *     0x10015818 where `!= 0` gives `je`; the loop-bottom compare stays signed `jl` (577 -> 578).
 *   - `j++` before the cursor advance in the inner manufacturer scan gives the target's `inc eax;
 *     inc edi; add ebp,0x24d` at 0x10015881 (578 -> 584).
 *   - Dropping the now-stale `volatile` on `record_index` (584 -> 608): with the loop bodies in the
 *     target's shape it no longer bought the [esp+0x1c] home, and its ordering pin cost 24 bytes
 *     across the outer loop tail.
 *   - Assigning `prev_type = 0x58` *after* the 0x2dc fill loop emits the target's `mov ecx,0x2dc;
 *     mov eax,0x58` count-then-value order (608 -> 614). Written first, msvc6 materializes 0x58
 *     into eax ahead of the rep-stosd count and the two immediates swap.
 *
 * Residual: 28 bytes in one cluster, indices 57-67. MSVC6 rotates the scan loop, peeling the first
 * byte test above the head and copying it to the bottom as the back-edge; the target does not
 * rotate and uses the counter test there, reloading run_length from [esp+0x14] inside the body.
 *   - Rotating forms that keep the target's `mov eax,[esp+0x1c]; mov ecx,edi` roles but stay
 *     rotated (all 614, no change): do/while+break, while, for(;;) with either exit order, `goto`
 *     out of the enclosing block, operand order swapped, the byte hoisted to a local, an `int*`
 *     alias on entity_type, `unsigned char* scan`, `idx != 0x58` as the exit test, a `char`-aliased
 *     store on run_length, and `prev_type` moved below the scan loop.
 *   - Forms that DO un-rotate all grow the function and score far worse: recomputing the cursor as
 *     `record_base + byte_offset` instead of reusing `record`, a `char**` alias read of `record`,
 *     and a volatile read of `record` each defeat the value numbering that peels the test, but cost
 *     7 bytes (obj 649) and swap the eax/ecx roles: 290/649. A `for (idx = record_index; idx <
 *     0x58; idx++)` counter loop keeps the target's eax/ecx roles and un-rotates, but msvc6 then
 *     emits its own redundant `cmp eax,0x58` pre-test above the head: 9 bytes, 223/651. Volatile on
 *     the byte read un-rotates but adds `and edx,0xff` per read. That round read the peel and the
 *     register roles as coupled. They are not; see the top of this comment.
 *   - 2026-09-05 round, all 614/642 at obj 642, criteria_left.e. byte-identical output: an `int*`
 *     alias carrying every `run_length` read and write (aimed at the target's [esp+0x14] reload), a
 *     `*(char*) &prev_type` narrow store before the widening one, an `int*` alias on `prev_type`
 *     used for the store, testing the scan byte against `prev_type` instead of the equal-valued
 *     `entity_type`, and both remaining body permutations (`scan += 0x24d` first, and `idx++` ahead
 *     of `run_length++`). Re-measured on the un-rotating cursor recompute: initializing `idx`
 *     before `scan` does not move it off 290/649, and a `while (*scan == entity_type)` head with
 *     the counter break at the bottom lands on the same 290/649. A `goto`-based loop whose only
 *     back-edge is the counter test still rotates: 614/642.
 *   - 2026-09-06 round. The residual is a pure cyclic rotation: both sides emit the same eleven
 *     instructions with the same register roles and the object size already equals the target's
 *     642, so the whole 28-byte deficit is where the block starts, not what it contains. Still
 *     614/642: a `while (*scan == entity_type)` head with the counter break at the bottom, `for
 *     (;;)` with both breaks explicit, a redundant `if (*scan == entity_type)` wrapper above the
 *     loop, the scan byte hoisted into a block-local `int`, the compare operands reversed, an
 *     `int*` alias carrying run_length, an explicit `goto` loop, and initializing `scan` before
 *     `idx`.
 *     Regressions, all rejected: `while (idx < 0x58)` as the head and `for (idx = record_index; idx
 *     < 0x58; idx++)` both make msvc6 duplicate the byte test at the bottom (223/651); `while (idx
 *     < 0x58 && *scan ==
 *     entity_type)` likewise (223/651); a redundant `if (idx < 0x58)` wrapper 224/651; `volatile`
 *     on the outer `entity_type` read 239/647; a `char* volatile` cursor 223/656; a `volatile`
 *     counter 215/659; `*scan - entity_type != 0` 234/642; a do/while with the byte test at the
 *     bottom 219/666; and aliased pre-stores through `&run_length`, `&prev_type` or `&same_count`
 *     cost 281/646, 239/642 and 285/646.
 *     The peel comes from msvc6 proving `*record == entity_type` on entry, since `scan = record`
 *     and `entity_type = *record`. Every form that defeats that proof also defeats the value
 *     numbering that keeps the cursor in the target's registers, so the block grows past 642. 614
 *     stands.
 *   - 2026-09-06 round, aimed squarely at the rotation. Still 614/642 at obj 642: `goto` into the
 *     middle of a `for (;;)` so the byte test is the loop entry, the scan byte hoisted into a
 *     block-local `int` read once per iteration, the compare operands reversed with a `goto` exit
 *     past the block, re-deriving `entity_type` from `scan` inside the block, an `unsigned char`
 *     copy of `entity_type` as the compare operand, and `idx++` moved ahead of `run_length++`.
 *     Regressions, all rejected: `while (idx < 0x58 && *scan == entity_type)` un-rotates but msvc6
 *     then adds its own `cmp eax,0x58` pre-test above the head (223/651); `for (;;)` with both
 *     breaks at the bottom 219/666; a do/while with the counter break inside and the byte test as
 *     the back-edge 219/666; advancing `record` itself and restoring it after 263/646; two reaching
 *     definitions for `scan` (an `if (idx != 0)` picking between `record` and a recomputed
 *     `record_base + byte_offset`) defeats the peel but costs 13 bytes, 218/655; `scan = record +
 *     (idx - record_index)` 290/649; a `t = entity_type + run_length - run_length` launder 614/642.
 *     Dropping the enclosing `if (byte_offset < 0xca78)` and letting the `idx < 0x58` head serve as
 *     the guard emits the target's un-rotated loop instruction-for-instruction, but msvc6 then
 *     reorders the two [esp] spills above it and folds the guard to `cmp ebp,0x58`, so the block
 *     lands two bytes short and 8 instructions out of phase: 498/642 at obj 640, the closest any
 *     un-rotating form has come.
 *     Flag sweep (/G5 /G6 /Ob1 /Oy- /Ox /Gy) does not un-rotate either; /G6 shortens the function
 *     to 186 instructions and diverges much earlier.
 *   - 2026-09-05 round, aimed at the ebp allocation, not the rotation. In the un-rotated 498/640
 *     form the eleven scan-loop instructions (target IDX 57-68) match the target one-for-one with
 *     identical register roles, and the entire deficit is that ebp holds `record_index` where the
 *     target holds `byte_offset`. That single role swap costs the 2 bytes (`cmp ebp,0x58` 3 bytes
 *     against the target's `cmp ebp,0xca78` 6) and shifts every later instruction by one slot,
 *     which collapses the positional score. The two outer spill slots are swapped for the same
 *     reason: the target keeps record_index at [esp+0x1c] and byte_offset at [esp+0x2c] (IDX
 *     141-147), ours the reverse.
 *     Levers tried against that swap, none of which moved ebp to byte_offset: swapping the two
 *     initializers (498), swapping their declaration order (498), swapping `record_index++` and
 *     `byte_offset += 0x24d` in the outer tail (495), recomputing `record_base + byte_offset` for
 *     the entity_type read (498), assigning `scan` before `idx` (498), and `idx++` ahead of `scan
 *     += 0x24d` (498). Forcing record_index to memory to free ebp regresses badly: an `int*` alias
 *     carrying its reads 231/628, address-taken with `(*ri)++` 233/628, `volatile` 254/639.
 *     Rewriting the scan loop to induct on the byte offset directly (`off = byte_offset; while (off
 *     < 0xca78) { ...; off += 0x24d; }`) puts a 0xca78 compare in the loop but loses the counter
 *     entirely: 197/629. `while (idx * 0x24d < 0xca78)` 235/655.
 *     Keeping the `if (byte_offset < 0xca78)` guard above the un-rotated `while (idx < 0x58)` head
 *     emits BOTH tests (target's `cmp ebp,0xca78` plus msvc6's own `cmp eax,0x58` pre-test, 9
 *     bytes): 223/651. Guarding on `record_index < 0x58` instead lets msvc6 fold the guard into the
 *     head, which is the 499/640 variant of the same un-rotated shape.
 *     `#pragma optimize` sweep on the whole function: "a",off, "l",off, "w",off and
 *     "table_cursor",on are all inert at 614/642; "g",off explodes to obj 926 at 26/926.
 *     That round concluded the rotation and the ebp role were one coupled decision and that 614 was
 *     the ceiling. Superseded: they are separate, and both are reachable together. See the
 *     three-step account at the top of this comment, which closed the function at 642/642.
 *
 * PROVEN 2026-08-29: symbolic equivalence (mem on 0x10139840 + 0x101dd8e0) with --loop-bound 4000.
 * The scan loop's per-state back-edge count is cumulative (88+87+...+1 = 3916) across the outer
 * loop's iterations, so a bound below ~3900 makes LoopSeer discard the state before the function
 * terminates; lower bounds report "no terminal states". */

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x100140f0 */
void gm_InitObjektHersteller(void)
{
#if defined(REBREW_SERVERDE)
	int* table_cursor;
	int i;
	int record_index;
	unsigned short* comp_ptr;
	int same_count;
	volatile int run_length;
	int prev_type;
	char* record;
	int entity_type;
	int comp_count;

	table_cursor = spiel_DiplomacyRecords.gm_ManufacturerPrototypeByType;
	for (i = 0x19; i != 0; i--) {
		*table_cursor = 0;
		table_cursor++;
	}

	table_cursor = spiel_DiplomacyDeltaStore.gm_ObjektNr2MinimalHersteller;
	for (i = 0x2dc; i != 0; i--) {
		*table_cursor = 0x58;
		table_cursor++;
	}

	same_count = 0;
	run_length = 0;

	spiel_DiplomacyRecords.gm_ManufacturerPrototypeByType[8] = 0x2f;
	spiel_DiplomacyRecords.gm_ManufacturerPrototypeByType[7] = 0x32;
	spiel_DiplomacyRecords.gm_ManufacturerPrototypeByType[6] = 0x29;
	spiel_DiplomacyRecords.gm_ManufacturerPrototypeByType[10] = 0x21;
	spiel_DiplomacyRecords.gm_ManufacturerPrototypeByType[14] = 0x1e;
	spiel_DiplomacyRecords.gm_ManufacturerPrototypeByType[15] = 0x1f;
	spiel_DiplomacyRecords.gm_ManufacturerPrototypeByType[16] = 0x20;
	spiel_DiplomacyRecords.gm_ManufacturerPrototypeByType[11] = 0x17;
	spiel_DiplomacyRecords.gm_ManufacturerPrototypeByType[12] = 0x35;
	spiel_DiplomacyRecords.gm_ManufacturerPrototypeByType[9] = 0x14;

	prev_type = 0x58;
	record_index = 0;
	record = *(char**) &gm_QueryBaseRegistry.lpGebaeudePROT;
	do {
		entity_type = *(unsigned char*) record;
		if (entity_type != prev_type) {
			same_count = 0;
			prev_type = entity_type;
			run_length = 0;
			if (record_index < 0x58) {
				int idx = record_index;
				char* scan = record;
				while (idx < 0x58) {
					if (*(unsigned char*) scan != entity_type) {
						break;
					}
					scan += 0x24d;
					run_length++;
					idx++;
				}
			}
		}
		else {
			same_count++;
		}

		comp_count = 0;
		if ((unsigned int) *(unsigned char*) (record + 0x22) > 0u) {
			comp_ptr = (unsigned short*) (record + 0x23);
			do {
				unsigned short entry = *comp_ptr;
				if (entry != 0xffff) {
					int ent_idx = entry & 0x7fff;
					int mfr_start = *(unsigned char*) (lpObjektePROT + (ent_idx << 6) + ent_idx + 0x21);
					char* mfr_record;
					int mfr_type;
					int consec;
					int new_val;

					mfr_start = *(int*) (mfr_start * 4 + (int) spiel_DiplomacyRecords.gm_ManufacturerPrototypeByType);
					mfr_record = *(char**) &gm_QueryBaseRegistry.lpGebaeudePROT + mfr_start * 0x24d;
					mfr_type = *(unsigned char*) mfr_record;
					consec = 0;
					if (mfr_start < 0x58) {
						int j = mfr_start;
						char* scan = mfr_record;
						while (j < 0x58) {
							if (*(unsigned char*) scan != mfr_type) {
								break;
							}
							consec++;
							j++;
							scan += 0x24d;
						}
					}
					mfr_start += (consec * same_count) / run_length;
					new_val = *(int*) (ent_idx * 4 + (int) spiel_DiplomacyDeltaStore.gm_ObjektNr2MinimalHersteller);
					if (mfr_start < new_val) {
						spiel_DiplomacyDeltaStore.gm_ObjektNr2MinimalHersteller[ent_idx] = mfr_start;
					}
				}
				comp_count++;
				comp_ptr++;
			} while (comp_count < *(unsigned char*) (record + 0x22));
		}
		record_index++;
		record += 0x24d;
	} while (record_index < 0x58);

	{
		int* min_ptr = spiel_DiplomacyDeltaStore.gm_ObjektNr2MinimalHersteller;
		unsigned char* type_ptr = (unsigned char*) (lpObjektePROT + 0x21);
		do {
			if (*min_ptr == 0x58) {
				*min_ptr = *(int*) (*type_ptr * 4 + (int) spiel_DiplomacyRecords.gm_ManufacturerPrototypeByType);
			}
			min_ptr++;
			type_ptr += 0x41;
		} while ((int) min_ptr < (int) ((char*) spiel_DiplomacyDeltaStore.gm_ObjektNr2MinimalHersteller + 0xb70));
	}
#else
	int* table_cursor;
	int i;
	int* mfr_table;
	char* record_base;
	int byte_offset;
	int record_index;
	int same_count;
	int run_length;
	int prev_type;
	char* record;
	int entity_type;
	int comp_count;

	/* Zero manufacturer table (25 ints) */
	table_cursor = spiel_DiplomacyRecords.gm_ManufacturerPrototypeByType;
	for (i = 0x19; i != 0; i--) {
		*table_cursor = 0;
		table_cursor++;
	}

	same_count = 0;
	run_length = 0;

	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 0x458, "gm_InitObjektHersteller(): fill tab...", 1);

	/* Indexing through a local base pointer, not ten independent literal-address stores, lets the
	 * second call's argument pushes hoist ahead of the stores as in the target. */
	mfr_table = spiel_DiplomacyRecords.gm_ManufacturerPrototypeByType;
	mfr_table[8] = 0x2f;
	mfr_table[7] = 0x32;
	mfr_table[6] = 0x29;
	mfr_table[10] = 0x21;
	mfr_table[14] = 0x1e;
	mfr_table[15] = 0x1f;
	mfr_table[16] = 0x20;
	mfr_table[11] = 0x17;
	mfr_table[12] = 0x35;
	mfr_table[9] = 0x14;

	LogMessageInternal(
		"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
		0x46d,
		"gm_InitObjektHersteller(): Initialisiere gm_ObjektNr2MinimalHersteller[Objekte_MAX]",
		1
	);

	record_base = *(char**) &gm_QueryBaseRegistry.lpGebaeudePROT;

	/* Fill ObjektNr2MinimalHersteller with 0x58 (732 ints) */
	table_cursor = spiel_DiplomacyDeltaStore.gm_ObjektNr2MinimalHersteller;
	for (i = 0x2dc; i != 0; i--) {
		*table_cursor = 0x58;
		table_cursor++;
	}

	/* prev_type shares the fill constant and must be written *after* the loop:
	 * that order gives the target's `mov ecx,0x2dc; mov eax,0x58`. Written
	 * first, 0x58 lands in eax ahead of the count and the two swap. */
	prev_type = 0x58;

	record_index = 0;
	byte_offset = 0;

	do {
		record = record_base + byte_offset;
		entity_type = *(unsigned char*) record;

		if (entity_type != prev_type) {
			same_count = 0;
			prev_type = entity_type;
			run_length = 0;

			if (byte_offset < 0xca78) {
				int idx;
				char* scan;
				idx = record_index;
				scan = record;
				while (byte_offset < 0xca78) {
					if (*(unsigned char*) scan != entity_type) {
						break;
					}
					run_length++;
					scan += 0x24d;
					idx++;
					if (idx >= 0x58) {
						break;
					}
				}
			}
		}
		else {
			same_count++;
		}
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
			0x490,
			"gm_InitObjektHersteller(): // ---- Alle Objekte im Geb\344ude-Prototypen durchgehen... ----",
			1
		);

		comp_count = 0;
		record_base = *(char**) &gm_QueryBaseRegistry.lpGebaeudePROT;

		/* Unsigned `> 0` gives the target's `test al,al; jbe`, where a plain
		 * `!= 0` emits `je`; the loop-bottom compare stays signed (`jl`). */
		if ((unsigned int) *(unsigned char*) (record + 0x22) > 0u) {
			unsigned short* comp_ptr;

			comp_ptr = (unsigned short*) (record + 0x23);

			do {
				unsigned short entry;

				entry = *comp_ptr;

				if (entry != 0xffff) {
					int ent_idx;
					int mfr_start;
					char* mfr_record;
					int mfr_type;
					int* mfr_type_alias;
					int consec;
					int new_val;

					ent_idx = entry & 0x7fff;
					mfr_start = *(unsigned char*) (lpObjektePROT + (ent_idx << 6) + ent_idx + 0x21);
					mfr_start = *(int*) (mfr_start * 4 + (int) spiel_DiplomacyRecords.gm_ManufacturerPrototypeByType);

					mfr_record = record_base + mfr_start * 0x24d;
#if defined(REBREW_SERVERDE)
					mfr_type = *(unsigned char*) mfr_record;
					consec = 0;

					if (mfr_start < 0x58) {
						int j;
						char* scan;
						j = mfr_start;
						scan = mfr_record;
						while (j < 0x58) {
							if (*(unsigned char*) scan != mfr_type) {
								break;
							}
							consec++;
							j++;
							scan += 0x24d;
						}
					}
#else
					mfr_type_alias = &mfr_type;
					*mfr_type_alias = *(unsigned char*) mfr_record;
					consec = 0;

					if (mfr_start < 0x58) {
						int j;
						char* scan;
						j = mfr_start;
						scan = mfr_record;
						/* j++ ahead of the cursor advance gives the target's
						 * `inc eax; inc edi; add ebp,0x24d` order. */
						while (j < 0x58) {
							if (*(unsigned char*) scan != *mfr_type_alias) {
								break;
							}
							consec++;
							j++;
							scan += 0x24d;
						}
					}
#endif

					mfr_start += (consec * same_count) / run_length;
					new_val = *(int*) (ent_idx * 4 + (int) spiel_DiplomacyDeltaStore.gm_ObjektNr2MinimalHersteller);
					if (mfr_start < new_val) {
						spiel_DiplomacyDeltaStore.gm_ObjektNr2MinimalHersteller[ent_idx] = mfr_start;
					}
				}

				comp_count++;
				comp_ptr++;
			} while (comp_count < *(unsigned char*) (record + 0x22));
		}

		record_index++;
		byte_offset += 0x24d;
	} while (byte_offset < 0xca78);

	LogMessageInternal(
		"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
		0x4ae,
		"gm_InitObjektHersteller(): Initialisieren der Objekt2MinimalHersteller-Tabelle anhand der Rohstoffe ",
		1
	);

	{
		int* min_ptr;
		unsigned char* type_ptr;

		min_ptr = spiel_DiplomacyDeltaStore.gm_ObjektNr2MinimalHersteller;
		type_ptr = (unsigned char*) (lpObjektePROT + 0x21);

		do {
			if (*min_ptr == 0x58) {
				*min_ptr = *(int*) (*type_ptr * 4 + (int) spiel_DiplomacyRecords.gm_ManufacturerPrototypeByType);
			}
			min_ptr++;
			type_ptr += 0x41;
		} while ((int) min_ptr < (int) ((char*) spiel_DiplomacyDeltaStore.gm_ObjektNr2MinimalHersteller + 0xb70));
	}
#endif
}
#else
/* both tables start where a relation matrix ends */
#define minimal_producers ((int*) ((int) spiel_DiplomacyDeltaStore.gm_RelationDeltaMatrix + 0x90000))
#define producer_buildings ((int*) ((int) spiel_DiplomacyRecords.gm_EntityRelationMatrix + 0x90000))
/* ADDRESS: GOLD 0x004fe370 */
/* ADDRESS: GOLDDE 0x004fe370 */
/* ADDRESS: GOLDTL 0x00500e40 */
/* ADDRESS: GOLDDETL 0x004ec550 */
void init_BuildObjectProducerTables(void)
{
	int kind;
	int i;
	int k;
	int prev;
	unsigned char* bld;
	int count;
	int run;
	int type;
	int j;
	unsigned char* r;
	unsigned char* t;
	int id;
	int tgt;
	int cnt;
	int n;

	run = 0;
	count = 0;
	memset(producer_buildings, 0, 0x64);
	for (n = 0; n < 0x2dc; n++) {
		minimal_producers[n] = 0x58;
	}
	producer_buildings[8] = 0x2f;
	producer_buildings[7] = 0x32;
	producer_buildings[6] = 0x29;
	producer_buildings[10] = 0x21;
	producer_buildings[14] = 0x1e;
	producer_buildings[15] = 0x1f;
	producer_buildings[16] = 0x20;
	producer_buildings[11] = 0x17;
	producer_buildings[12] = 0x35;
	producer_buildings[9] = 0x14;
	prev = 0x58;
	i = 0;
	bld = gm_QueryBaseRegistry.lpGebaeudePROT;
	for (; i < 0x58; i++, bld += 0x24d) {
		type = ((BUILDING_PROTOTYPE*) bld)->category;
		if (type != prev) {
			run = 0;
			prev = type;
			count = 0;
			if (i < 0x58) {
				for (j = i, r = bld; j < 0x58 && ((BUILDING_PROTOTYPE*) r)->category == type; j++, r += 0x24d) {
					count++;
				}
			}
		}
		else {
			run++;
		}
		k = 0;
		if (((BUILDING_PROTOTYPE*) bld)->component_count > 0) {
			for (r = bld + 0x23; k < (int) ((BUILDING_PROTOTYPE*) bld)->component_count; k++, r += 2) {
				if (*(unsigned short*) r != 0xffff) {
					id = *(unsigned short*) r & 0x7fff;
					tgt = producer_buildings[((unsigned char*) lpObjektePROT)[id * 0x41 + 0x21]];
					kind = ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[tgt].category;
					cnt = 0;
					if (tgt < 0x58) {
						while (tgt + cnt < 0x58 &&
							   ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[tgt + cnt].category ==
								   kind) {
							cnt++;
						}
					}
					tgt += cnt * run / count;
					if (tgt < minimal_producers[id]) {
						minimal_producers[id] = tgt;
					}
				}
			}
		}
	}
	r = (unsigned char*) minimal_producers;
	t = (unsigned char*) lpObjektePROT + 0x21;
	do {
		if (*(int*) r == 0x58) {
			*(int*) r = producer_buildings[*t];
		}
		r += 4;
		t += 0x41;
	} while ((int) r < (int) minimal_producers + 0x2dc * 4);
}
#undef minimal_producers
#undef producer_buildings
#endif

/* Round-548: cross-TU path share with the spiel module's named definition.  The
   reference pushes the SAME address (0x10031004, "D:\Develop\DieGildeAddOn\game\
   spiel.c") at every log site, so it is one shared object, not an anonymous
   per-site literal.  Expressed as the raw-address cast the rest of the tree uses
   for this exact string; the earlier `extern char s_...[]` form had no definition
   anywhere, so every one of the 11 sites emitted an unrelocatable operand
   (round 924). */

#if defined(REBREW_SERVER)
/* RELOC, 861/861. The category byte load must be split across `def_row`/`cat_p` and dereferenced
 * through `volatile char*` so msvc6 materializes the address (`mov ecx,eax; add ecx,ebx; mov
 * cl,[ecx]`) instead of folding it into `[eax+ebx]`. Both halves are required: one expression, even
 * with the volatile cast, is 5 bytes short and scores 750.
 *
 * The prologue player-copy loop now matches byte for byte. Two separate locals are required, each
 * deciding a different thing:
 *   - `copy_dst` (= dst + 3) is the memcpy destination. It must have a second use in the loop body,
 *     or msvc6 folds the lea into the call argument. Writing the first store through it
 *     (`copy_dst[-4]`) as well as the third (`copy_dst[-1]`) pulls the lea above the stores,
 *     matching the reference (846 -> 849).
 *   - `base` (= dst + 2) carries the two middle stores as `base[-2]` and `base[-1]`. That sets the
 *     store base register 8 bytes higher so the displacements land on [-4]/[0]/[+4]/[+8] as in the
 *     reference (849 -> 858). With `copy_dst` alone the schedule is right but every displacement is
 *     8 low; with `base` alone the lea trails the stores. Dead ends measured on the way: routing
 *     all four stores through `copy_dst` (843), only the first store through it (846), `copy_dst`
 *     assigned after the first store (SIZE_MISMATCH, 211), a `char*` typed `copy_dst` with byte
 *     displacements (SIZE_MISMATCH, 786), and biasing `market_seed` itself by +2 (849, same as no
 *     bias) or +1/-1/-2 (worse).
 *
 * The producible-count loop's SIB base/index roles (`[esi+eax+0x21]`, counter as base and table as
 * index) come from the induction variable's form, not from the addend order. Counting rows in
 * `row_index` and spelling every address as `g_entity_type_table + row_index * 0x24d + disp` makes
 * msvc6 strength-reduce the multiply into the loop-carried register and give it the base role;
 * accumulating a byte offset (`table_offset += 0x24d`) gives the reloaded table pointer the base
 * role, whatever the addend order. The final read-modify-write is spelled out twice: a pointer
 * local forces a `lea` into a register plus `[reg]` accesses and lands 2 bytes short (859); the
 * double spelling keeps the load and store as direct `[counter + table + disp]` operands. Dead ends
 * on this loop: addend-order swaps and array-subscript spellings (no change, 858), `(char*)
 * table_offset` casts and a pointer-local rmw on the offset-accumulating shape (785,
 * SIZE_MISMATCH), caching the table pointer in a local (671), an `unsigned char` count (697),
 * seeding the count from the byte instead of zero (711), and keeping `row_index * 0x24d` in
 * `table_offset` instead of inlining it at each use (798). */
extern char s_gzip_mode_rb[];
/* ADDRESS: SERVERDE 0x100142f0 */
int gm_Open(char* map_id)
{
	unsigned int* city_seed;
	unsigned int* market_seed;
	unsigned int city_seed_word;
	FILE* file_handle;
	unsigned short slot_entry;
	char item_category;
	int producible_count;
	unsigned short* slot_ptr;
	int slot_counter;
	int slot_idx;
	unsigned char path_buf[512];
	int row_index;
	char* def_row;
	char* cat_p;

	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 0x4d3, "gm_Open(): enter", 1);
	/* 0x10031204 is "gm_Open(): St\344dte" (Latin-1 a-umlaut, byte 0xe4).  The
	   text sits in a relocation slot, so a wrong string still scores RELOC;
	   see archived docs/msvc6-c-shapes.md section 36. */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 0x4d6, "gm_Open(): St\344dte", 1);
	city_seed = (unsigned int*) ((char*) gm_TownBaseBlock.gm_TownTable + 0xb8);
	market_seed = (unsigned int*) ((char*) spiel_MarketCoreArea.gm_SeasonTable + 4);
	do {
#if defined(REBREW_SERVERDE)
		unsigned int* first_slot;
		unsigned int* header_tail;
		header_tail = market_seed + 2;
		first_slot = market_seed + 3;
		header_tail[-3] = city_seed[-0x14];
		city_seed_word = *city_seed;
		header_tail[-2] = 1000;
		header_tail[-1] = city_seed_word;
		first_slot[-1] = 1000;
		memcpy((void*) first_slot, &gm_ProducerInitDataTable, 0x2a80);
#else
		unsigned int* first_slot;
		unsigned int* header_tail;
		header_tail = market_seed + 2;
		first_slot = market_seed + 3;
		first_slot[-4] = city_seed[-0x14];
		city_seed_word = *city_seed;
		header_tail[-2] = 1000;
		header_tail[-1] = city_seed_word;
		first_slot[-1] = 1000;
		memcpy((void*) first_slot, &gm_ProducerInitDataTable, 0x2a80);
#endif
		city_seed = city_seed + 0xbd;
		market_seed = market_seed + 0xaa4;
	} while ((int) city_seed < (int) ((char*) gm_TownBaseBlock.gm_TownTable + 0xb8 + 0xec4));
	/* 0x100311f0 is "gm_Open(): Geb\344ude" (Latin-1 a-umlaut, byte 0xe4). */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 0x4e3, "gm_Open(): Geb\344ude", 1);
	*(char**) &gm_QueryBaseRegistry.lpGebaeudePROT = (char*) m_alloc(0xca78, "f3_gm:lpGebaeudePROT");
	if (*(char**) &gm_QueryBaseRegistry.lpGebaeudePROT == 0) {
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 0x4e8, "Memory could not be allocated!", 1);
		return -1;
	}
	spiel_BuildingStateData.lpGebaeudeINST = (unsigned char*) m_alloc(0xa900, "f3_gm:lpGebaeudeINST");
	memset(spiel_BuildingStateData.lpGebaeudeINST, 0, 0xa900);
	if (spiel_BuildingStateData.lpGebaeudeINST == 0) {
		return -2;
	}
	sprintf((char*) path_buf, "%s%s", map_id, "A_Geb.dat");
	file_handle = fopen((char*) path_buf, s_gzip_mode_rb);
	if (file_handle == 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
			0x4f5,
			"Geb\344ude-Daten konnten nicht geladen werden! (A_Geb.dat)",
			1
		);
		return -3;
	}
	fread((void*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT), 0x24d, 0x58, file_handle);
	fclose(file_handle);
	lpObjektePROT = (char*) m_alloc(0xb9dc, "f3_gm:lpObjektePROT");
	if (lpObjektePROT == 0) {
		return -4;
	}
	gm_QueryBaseRegistry.lpObjekteINST = (unsigned short*) m_alloc(0x14f218, "f3_gm:lpObjekteINST");
	if (gm_QueryBaseRegistry.lpObjekteINST == 0) {
		return -5;
	}
	memset(gm_QueryBaseRegistry.lpObjekteINST, 0, 0x14f218);
	sprintf((char*) path_buf, "%s%s", map_id, "A_Obj.dat");
	file_handle = fopen((char*) path_buf, s_gzip_mode_rb);
	if (file_handle == 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
			0x52d,
			"Objekt-Daten konnten nicht geladen werden! (A_Obj.dat)",
			1
		);
		return -6;
	}
	fread((void*) lpObjektePROT, 0x41, 0x2dc, file_handle);
	fclose(file_handle);
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 0x536, "gm_Open(): gm_InitObjektHersteller", 1);
	/* Called through a pointer: with the callee defined earlier in this TU a direct
	 * call lets the compiler use its register summary and gm_Open sheds ebx
	 * (859 vs 861 bytes); the reference does not. */
	gm_InitObjektHersteller();
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 0x53a, "gm_Open(): gm_KillAllSpieler", 1);
	gm_KillAllSpieler();
	LogMessageInternal(
		"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
		0x53e,
		"gm_Open(): ---- Das dusselige Datendesign hinbiegen !! -----",
		1
	);
#if defined(REBREW_SERVERDE)
	for (row_index = 0; row_index < 0x58; row_index++) {
		producible_count = 0;
		slot_counter = 0x40;
		slot_ptr = (unsigned short*) (((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + row_index * 0x24d + 0x23);
		for (; slot_counter != 0; slot_counter--, slot_ptr++) {
			slot_entry = *slot_ptr;
			if (slot_entry != 0xffff) {
				slot_idx = slot_entry & 0x7fff;
				def_row = lpObjektePROT + slot_idx * 0x40;
				cat_p = (char*) slot_idx;
				cat_p += (int) def_row;
				item_category = *(volatile char*) cat_p;
				if (((item_category == '\x02') || (item_category == '\x06')) && (slot_idx != 0xfd) &&
					((slot_entry & 0x8000) != 0)) {
					producible_count = producible_count + 1;
				}
			}
		}
		*(char*) (((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + row_index * 0x24d + 0x21) =
			*(char*) (((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + row_index * 0x24d + 0x21) + producible_count;
	}
#else
	row_index = 0;
	do {
		producible_count = 0;
		slot_counter = 0x40;
		slot_ptr = (unsigned short*) (((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + row_index * 0x24d + 0x23);
		do {
			slot_entry = *slot_ptr;
			if (slot_entry != 0xffff) {
				slot_idx = slot_entry & 0x7fff;
				def_row = lpObjektePROT + slot_idx * 0x40;
				cat_p = (char*) slot_idx;
				cat_p += (int) def_row;
				item_category = *(volatile char*) cat_p;
				if (((item_category == '\x02') || (item_category == '\x06')) && (slot_idx != 0xfd) &&
					((slot_entry & 0x8000) != 0)) {
					producible_count = producible_count + 1;
				}
			}
			slot_ptr = slot_ptr + 1;
			slot_counter = slot_counter + -1;
		} while (slot_counter != 0);
		*(char*) (((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + row_index * 0x24d + 0x21) =
			*(char*) (((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + row_index * 0x24d + 0x21) + producible_count;
		row_index = row_index + 1;
	} while (row_index < 0x58);
#endif
	/* Original seeds the RNG from the system timer before the exit log
	 * (fcn.1001a140 = srand(timeGetTime())). */
	srv_SeedRandomWithTime();
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 0x588, "gm_Open(): exit", 1);
	return 0;
}
#else
/* ADDRESS: GOLD 0x004fe570 */
/* ADDRESS: GOLDDE 0x004fe570 */
/* ADDRESS: GOLDTL 0x00501040 */
/* ADDRESS: GOLDDETL 0x004ec750 */
int gm_InitGameData(char* dir)
{
	unsigned int* src;
	unsigned int* dst;
	FILE* f;
	unsigned short entry;
	unsigned char* objp;
	int count;
	unsigned short* slot;
	int left;
	int idx;
	char path[0x200];
	int row;

	src = (unsigned int*) (gm_TownBaseBlock.gm_TownTable + 0xb8);
	dst = (unsigned int*) spiel_MarketCoreArea.gm_SeasonTable + 1;
	do {
		unsigned int* copy_dst;
		unsigned int* base;

		base = dst + 2;
		copy_dst = dst + 3;
		base[-3] = src[-0x14];
		base[-2] = 1000;
		base[-1] = *src;
		base[0] = 1000;
		memcpy(copy_dst, gm_ProducerInitDataTable, sizeof(gm_ProducerInitDataTable));
		src += 0xbd;
		dst += 0xaa4;
	} while ((int) src < (int) gm_TownBaseBlock.gm_TownTable + 0xf7c);
	gm_QueryBaseRegistry.lpGebaeudePROT = m_alloc(0xca78, "f3_gm:lpGebaeudePROT");
	if (gm_QueryBaseRegistry.lpGebaeudePROT == 0) {
		return -1;
	}
	spiel_BuildingStateData.lpGebaeudeINST = m_alloc(0xa900, "f3_gm:lpGebaeudeINST");
	memset(spiel_BuildingStateData.lpGebaeudeINST, 0, 0xa900);
	if (spiel_BuildingStateData.lpGebaeudeINST == 0) {
		return -2;
	}
	sprintf(path, "%s%s", dir, "A_Geb.dat");
	f = fopen(path, "rb");
	if (f == 0) {
		return -3;
	}
	fread(gm_QueryBaseRegistry.lpGebaeudePROT, 0x24d, 0x58, f);
	fclose(f);
	lpObjektePROT = m_alloc(0xb9dc, "f3_gm:lpObjektePROT");
	if (lpObjektePROT == 0) {
		return -4;
	}
	gm_QueryBaseRegistry.lpObjekteINST = m_alloc(0x14f218, "f3_gm:lpObjekteINST");
	if (gm_QueryBaseRegistry.lpObjekteINST == 0) {
		return -5;
	}
	memset(gm_QueryBaseRegistry.lpObjekteINST, 0, 0x14f218);
	sprintf(path, "%s%s", dir, "A_Obj.dat");
	f = fopen(path, "rb");
	if (f == 0) {
		return -6;
	}
	fread(lpObjektePROT, 0x41, 0x2dc, f);
	fclose(f);
	init_BuildObjectProducerTables();
	gm_KillAllSpieler();
	row = 0;
	do {
#if !defined(REBREW_GOLD)
		BUILDING_PROTOTYPE* proto;
#endif

		count = 0;
		left = 0x40;
		slot = ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[row].components;
		do {
			entry = *slot;
			if (entry != 0xffff) {
				idx = entry & 0x7fff;
				objp = &((OBJECT_PROTOTYPE*) lpObjektePROT)[idx].kind;
				if ((*objp == 2 || *objp == 6) && idx != 0xfd && (entry & 0x8000) != 0) {
					count++;
				}
			}
			slot++;
			left--;
		} while (left != 0);
#if defined(REBREW_GOLD)
		/* GOLD/GOLDDE need the esi/edi flip (625B) after sim_SetSyncParams moved here. */
		((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[row].count_021 += count;
#else
		proto = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[row];
		proto->count_021 += count;
#endif
		row++;
	} while (row < 0x58);
	srv_SeedRandomWithTime();
	return 0;
}
/* The registers of gm_InitGameData depend on the number of names declared above it: new declarations go here. */
#if defined(REBREW_GOLDDETL)
int amt_GetRoleTemplate(int idx, Rec18_68da68* out);
void amt_InitRulerEntity(int type, int a, int b, char* rec);
void ch_AssignHeadIcon(char* rec);
int cm_AppendCommandSyncField(unsigned char type, unsigned char count, short id, char* data);
int cm_AppendPacketFieldDelta(unsigned char type, unsigned char count, unsigned short offset, void* data);
int cm_AppendPacketFieldValue(unsigned char type, unsigned char count, short id, void* data);
#endif
#include "Develop/DieGildeAddOn/game/event_deal.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

typedef struct {
	float min;
	float max;
} TraitRange;

/* The 14 desires in amt_GetDesireByName (ai_objekte.c), matching the 14-step
 * loop in gm_AllocSpieler writing slot + 0x88 (stride 0xc: increment, damping,
 * score). traegheit (+0x124) has its increment and damping overwritten right
 * after the loop. */
typedef struct {
	TraitRange aps;               /* 0: slot +0x088 */
	TraitRange unversehrtheit;    /* 1: slot +0x094 */
	TraitRange wohnung;           /* 2: slot +0x0a0 */
	TraitRange geld;              /* 3: slot +0x0ac */
	TraitRange beruf;             /* 4: slot +0x0b8 */
	TraitRange vergnuegen;        /* 5: slot +0x0c4 */
	TraitRange ansehen;           /* 6: slot +0x0d0 */
	TraitRange amt;               /* 7: slot +0x0dc */
	TraitRange bildung;           /* 8: slot +0x0e8 */
	TraitRange rechtschaffenheit; /* 9: slot +0x0f4 */
	TraitRange gemeinheit;        /* 10: slot +0x100 */
	TraitRange sicherheit;        /* 11: slot +0x10c */
	TraitRange fortpflanzung;     /* 12: slot +0x118 */
	TraitRange traegheit;         /* 13: slot +0x124 */
} InitialTraitProfile;

/* Initial drive increment {min, max} ranges for the 17 occupation classes
 * returned by gm_MapEntityStatRange (0..16). */
const InitialTraitProfile gm_InitialTraitRanges[17] = {
	/* Class 0: default (occupation 0, 0x52, or unmapped) */
	{{2.0f, 3.0f},    /* aps */
	 {2.0f, 3.0f},    /* unversehrtheit */
	 {2.0f, 3.0f},    /* wohnung */
	 {2.0f, 3.0f},    /* geld */
	 {2.0f, 3.0f},    /* beruf */
	 {2.0f, 3.0f},    /* vergnuegen */
	 {2.0f, 3.0f},    /* ansehen */
	 {2.0f, 3.0f},    /* amt */
	 {2.0f, 3.0f},    /* bildung */
	 {2.0f, 3.0f},    /* rechtschaffenheit */
	 {2.0f, 3.0f},    /* gemeinheit */
	 {2.0f, 3.0f},    /* sicherheit */
	 {2.0f, 3.0f},    /* fortpflanzung */
	 {16.0f, 24.0f}}, /* traegheit */
	/* Class 1: occupation 0x2e..0x33 */
	{{2.2f, 2.8f},    /* aps */
	 {2.4f, 3.0f},    /* unversehrtheit */
	 {2.0f, 3.0f},    /* wohnung */
	 {2.3f, 2.9f},    /* geld */
	 {2.4f, 3.0f},    /* beruf */
	 {2.0f, 2.7f},    /* vergnuegen */
	 {2.3f, 2.9f},    /* ansehen */
	 {2.5f, 3.0f},    /* amt */
	 {2.1f, 2.7f},    /* bildung */
	 {2.5f, 3.0f},    /* rechtschaffenheit */
	 {2.0f, 2.6f},    /* gemeinheit */
	 {2.4f, 3.0f},    /* sicherheit */
	 {2.4f, 3.0f},    /* fortpflanzung */
	 {16.0f, 24.0f}}, /* traegheit */
	/* Class 2: occupation 0x3a..0x3f */
	{{2.2f, 2.8f},    /* aps */
	 {2.4f, 3.0f},    /* unversehrtheit */
	 {2.0f, 3.0f},    /* wohnung */
	 {2.3f, 2.9f},    /* geld */
	 {2.4f, 3.0f},    /* beruf */
	 {2.0f, 2.7f},    /* vergnuegen */
	 {2.3f, 2.9f},    /* ansehen */
	 {2.5f, 3.0f},    /* amt */
	 {2.1f, 2.7f},    /* bildung */
	 {2.5f, 3.0f},    /* rechtschaffenheit */
	 {2.0f, 2.6f},    /* gemeinheit */
	 {2.4f, 3.0f},    /* sicherheit */
	 {2.4f, 3.0f},    /* fortpflanzung */
	 {16.0f, 24.0f}}, /* traegheit */
	/* Class 3: occupation 0x40..0x45 */
	{{2.2f, 2.8f},    /* aps */
	 {2.4f, 3.0f},    /* unversehrtheit */
	 {2.0f, 3.0f},    /* wohnung */
	 {2.3f, 2.9f},    /* geld */
	 {2.4f, 3.0f},    /* beruf */
	 {2.0f, 2.7f},    /* vergnuegen */
	 {2.3f, 2.9f},    /* ansehen */
	 {2.5f, 3.0f},    /* amt */
	 {2.1f, 2.7f},    /* bildung */
	 {2.5f, 3.0f},    /* rechtschaffenheit */
	 {2.0f, 2.6f},    /* gemeinheit */
	 {2.4f, 3.0f},    /* sicherheit */
	 {2.4f, 3.0f},    /* fortpflanzung */
	 {16.0f, 24.0f}}, /* traegheit */
	/* Class 4: occupation 0x46..0x4b */
	{{2.3f, 2.8f},    /* aps */
	 {2.3f, 2.8f},    /* unversehrtheit */
	 {2.0f, 3.0f},    /* wohnung */
	 {2.3f, 2.8f},    /* geld */
	 {2.4f, 3.0f},    /* beruf */
	 {2.2f, 2.9f},    /* vergnuegen */
	 {2.3f, 2.9f},    /* ansehen */
	 {2.5f, 3.0f},    /* amt */
	 {2.0f, 2.6f},    /* bildung */
	 {2.4f, 2.8f},    /* rechtschaffenheit */
	 {2.2f, 2.8f},    /* gemeinheit */
	 {2.4f, 3.0f},    /* sicherheit */
	 {2.2f, 3.0f},    /* fortpflanzung */
	 {16.0f, 24.0f}}, /* traegheit */
	/* Class 5: occupation 0x22..0x27 */
	{{2.3f, 2.8f},    /* aps */
	 {2.3f, 2.8f},    /* unversehrtheit */
	 {2.0f, 3.0f},    /* wohnung */
	 {2.3f, 2.8f},    /* geld */
	 {2.4f, 3.0f},    /* beruf */
	 {2.2f, 2.9f},    /* vergnuegen */
	 {2.3f, 2.9f},    /* ansehen */
	 {2.5f, 3.0f},    /* amt */
	 {2.3f, 2.8f},    /* bildung */
	 {2.4f, 2.8f},    /* rechtschaffenheit */
	 {2.2f, 2.8f},    /* gemeinheit */
	 {2.3f, 2.8f},    /* sicherheit */
	 {2.4f, 3.0f},    /* fortpflanzung */
	 {16.0f, 24.0f}}, /* traegheit */
	/* Class 6: occupation 0x13..0x18 */
	{{2.3f, 2.8f},    /* aps */
	 {2.3f, 2.8f},    /* unversehrtheit */
	 {2.0f, 3.0f},    /* wohnung */
	 {2.3f, 2.8f},    /* geld */
	 {2.4f, 3.0f},    /* beruf */
	 {2.2f, 2.9f},    /* vergnuegen */
	 {2.2f, 2.7f},    /* ansehen */
	 {2.5f, 3.0f},    /* amt */
	 {2.5f, 3.0f},    /* bildung */
	 {2.4f, 2.7f},    /* rechtschaffenheit */
	 {2.3f, 2.9f},    /* gemeinheit */
	 {2.2f, 2.8f},    /* sicherheit */
	 {2.0f, 3.0f},    /* fortpflanzung */
	 {16.0f, 24.0f}}, /* traegheit */
	/* Class 7: occupation 0x0d..0x12 */
	{{2.4f, 3.0f},    /* aps */
	 {2.5f, 3.0f},    /* unversehrtheit */
	 {2.0f, 3.0f},    /* wohnung */
	 {2.1f, 2.9f},    /* geld */
	 {2.5f, 3.0f},    /* beruf */
	 {2.0f, 2.5f},    /* vergnuegen */
	 {2.5f, 3.0f},    /* ansehen */
	 {2.5f, 3.0f},    /* amt */
	 {2.5f, 3.0f},    /* bildung */
	 {2.2f, 3.0f},    /* rechtschaffenheit */
	 {2.0f, 2.6f},    /* gemeinheit */
	 {2.4f, 3.0f},    /* sicherheit */
	 {2.2f, 3.0f},    /* fortpflanzung */
	 {16.0f, 24.0f}}, /* traegheit */
	/* Class 8: occupation 0x19..0x1e */
	{{2.3f, 2.8f},    /* aps */
	 {2.3f, 2.9f},    /* unversehrtheit */
	 {2.0f, 3.0f},    /* wohnung */
	 {2.1f, 2.9f},    /* geld */
	 {2.2f, 2.7f},    /* beruf */
	 {2.0f, 2.8f},    /* vergnuegen */
	 {2.1f, 2.6f},    /* ansehen */
	 {2.2f, 2.7f},    /* amt */
	 {2.2f, 2.7f},    /* bildung */
	 {2.2f, 2.7f},    /* rechtschaffenheit */
	 {2.3f, 2.8f},    /* gemeinheit */
	 {2.5f, 3.0f},    /* sicherheit */
	 {2.3f, 2.8f},    /* fortpflanzung */
	 {16.0f, 24.0f}}, /* traegheit */
	/* Class 9: occupation 0x07..0x0c */
	{{2.5f, 2.9f},    /* aps */
	 {2.4f, 2.9f},    /* unversehrtheit */
	 {2.0f, 3.0f},    /* wohnung */
	 {2.1f, 2.9f},    /* geld */
	 {2.0f, 2.9f},    /* beruf */
	 {2.0f, 2.6f},    /* vergnuegen */
	 {2.6f, 2.9f},    /* ansehen */
	 {2.3f, 2.8f},    /* amt */
	 {2.4f, 2.8f},    /* bildung */
	 {2.2f, 2.8f},    /* rechtschaffenheit */
	 {2.3f, 2.8f},    /* gemeinheit */
	 {2.5f, 3.0f},    /* sicherheit */
	 {2.3f, 2.8f},    /* fortpflanzung */
	 {16.0f, 24.0f}}, /* traegheit */
	/* Class 10: occupation 0x34..0x39 */
	{{2.5f, 2.9f},    /* aps */
	 {2.3f, 2.8f},    /* unversehrtheit */
	 {2.0f, 3.0f},    /* wohnung */
	 {2.4f, 2.9f},    /* geld */
	 {2.5f, 2.9f},    /* beruf */
	 {2.1f, 2.9f},    /* vergnuegen */
	 {2.1f, 2.8f},    /* ansehen */
	 {2.1f, 2.9f},    /* amt */
	 {2.5f, 2.8f},    /* bildung */
	 {2.6f, 2.9f},    /* rechtschaffenheit */
	 {2.5f, 3.0f},    /* gemeinheit */
	 {2.3f, 2.8f},    /* sicherheit */
	 {2.3f, 2.7f},    /* fortpflanzung */
	 {16.0f, 24.0f}}, /* traegheit */
	/* Class 11: occupation 0x01..0x06 */
	{{2.3f, 2.9f},    /* aps */
	 {2.3f, 3.0f},    /* unversehrtheit */
	 {2.0f, 3.0f},    /* wohnung */
	 {2.4f, 2.9f},    /* geld */
	 {2.5f, 3.0f},    /* beruf */
	 {2.1f, 3.0f},    /* vergnuegen */
	 {2.0f, 2.7f},    /* ansehen */
	 {2.0f, 2.9f},    /* amt */
	 {2.3f, 2.8f},    /* bildung */
	 {2.0f, 2.3f},    /* rechtschaffenheit */
	 {2.6f, 3.0f},    /* gemeinheit */
	 {2.0f, 2.4f},    /* sicherheit */
	 {2.3f, 2.7f},    /* fortpflanzung */
	 {16.0f, 24.0f}}, /* traegheit */
	/* Class 12: occupation 0x28..0x2d */
	{{2.3f, 2.9f},    /* aps */
	 {2.1f, 2.7f},    /* unversehrtheit */
	 {2.0f, 3.0f},    /* wohnung */
	 {2.4f, 2.9f},    /* geld */
	 {2.5f, 3.0f},    /* beruf */
	 {2.1f, 3.0f},    /* vergnuegen */
	 {2.0f, 2.7f},    /* ansehen */
	 {2.3f, 2.9f},    /* amt */
	 {2.0f, 2.8f},    /* bildung */
	 {2.1f, 2.3f},    /* rechtschaffenheit */
	 {2.6f, 3.0f},    /* gemeinheit */
	 {2.0f, 2.4f},    /* sicherheit */
	 {2.3f, 2.7f},    /* fortpflanzung */
	 {16.0f, 24.0f}}, /* traegheit */
	/* Class 13: occupation 0x4c..0x51 */
	{{2.3f, 2.9f},    /* aps */
	 {2.1f, 2.7f},    /* unversehrtheit */
	 {2.0f, 3.0f},    /* wohnung */
	 {2.4f, 2.9f},    /* geld */
	 {2.5f, 3.0f},    /* beruf */
	 {2.1f, 3.0f},    /* vergnuegen */
	 {2.0f, 2.7f},    /* ansehen */
	 {2.3f, 2.9f},    /* amt */
	 {2.0f, 2.8f},    /* bildung */
	 {2.1f, 2.3f},    /* rechtschaffenheit */
	 {2.6f, 3.0f},    /* gemeinheit */
	 {2.0f, 2.4f},    /* sicherheit */
	 {2.3f, 2.7f},    /* fortpflanzung */
	 {16.0f, 24.0f}}, /* traegheit */
	/* Class 14: occupation 0x53..0x58 */
	{{2.0f, 3.0f},    /* aps */
	 {2.0f, 3.0f},    /* unversehrtheit */
	 {2.0f, 3.0f},    /* wohnung */
	 {2.0f, 3.0f},    /* geld */
	 {2.0f, 3.0f},    /* beruf */
	 {2.0f, 3.0f},    /* vergnuegen */
	 {2.0f, 3.0f},    /* ansehen */
	 {2.0f, 3.0f},    /* amt */
	 {2.0f, 3.0f},    /* bildung */
	 {2.0f, 3.0f},    /* rechtschaffenheit */
	 {2.0f, 3.0f},    /* gemeinheit */
	 {2.0f, 3.0f},    /* sicherheit */
	 {2.0f, 3.0f},    /* fortpflanzung */
	 {16.0f, 24.0f}}, /* traegheit */
	/* Class 15: occupation 0x59..0x5e */
	{{0.0f, 0.0f},  /* aps */
	 {0.0f, 0.0f},  /* unversehrtheit */
	 {0.0f, 0.0f},  /* wohnung */
	 {0.0f, 0.0f},  /* geld */
	 {0.0f, 0.0f},  /* beruf */
	 {0.0f, 0.0f},  /* vergnuegen */
	 {0.0f, 0.0f},  /* ansehen */
	 {0.0f, 0.0f},  /* amt */
	 {0.0f, 0.0f},  /* bildung */
	 {0.0f, 0.0f},  /* rechtschaffenheit */
	 {0.0f, 0.0f},  /* gemeinheit */
	 {0.0f, 0.0f},  /* sicherheit */
	 {0.0f, 0.0f},  /* fortpflanzung */
	 {0.0f, 0.0f}}, /* traegheit */
	/* Class 16: occupation 0x1f..0x21 */
	{{0.0f, 0.0f},  /* aps */
	 {0.0f, 0.0f},  /* unversehrtheit */
	 {0.0f, 0.0f},  /* wohnung */
	 {0.0f, 0.0f},  /* geld */
	 {0.0f, 0.0f},  /* beruf */
	 {0.0f, 0.0f},  /* vergnuegen */
	 {0.0f, 0.0f},  /* ansehen */
	 {0.0f, 0.0f},  /* amt */
	 {0.0f, 0.0f},  /* bildung */
	 {0.0f, 0.0f},  /* rechtschaffenheit */
	 {0.0f, 0.0f},  /* gemeinheit */
	 {0.0f, 0.0f},  /* sicherheit */
	 {0.0f, 0.0f},  /* fortpflanzung */
	 {0.0f, 0.0f}}, /* traegheit */
};
#endif
#include "spiel.h"
#if defined(REBREW_SERVER) /* the clients link their own twin of this function */
/* Client-only (TL 0x500c80, discarded): copies the game clock. The clock is the 14-byte block at
 * g_current_year, which gm_AllocGebaeude copies whole; the client keeps the same block at 0x7f4c00.
 * The client has it before gm_CompareGameTime; defined before gm_Open, any function changes gm_Open's
 * standalone compile, so it follows gm_Open. */
void gm_GetGameTime(struct blk14* out)
{
	*out = *(struct blk14*) &(*(int*) (&gm_ClockTimestampNow));
}
#endif

/* ADDRESS: GOLDDETL 0x004ec9c0 */
/* ADDRESS: SERVERDE 0x10014570 */
/* ADDRESS: GOLDDE 0x004fe7f0 */
void gm_ResetAllEntities(void)
{
	int i;
	EntityQueryRecord* entity_cursor;
	for (i = 0; i < 0x100; i++) {
		entity_cursor = (EntityQueryRecord*) spiel_BuildingStateData.lpGebaeudeINST + i;
		if (entity_cursor->type != 0) {
			gm_FreeGebaeude((unsigned char*) entity_cursor);
		}
	}
	{
		int* dst;
		int n;
		dst = (int*) spiel_BuildingStateData.lpGebaeudeINST;
		for (n = 0; n < 0x2a40; n++) {
			*dst++ = 0;
		}
	}
}

/* ADDRESS: GOLDDETL 0x004eca00 */
/* ADDRESS: SERVERDE 0x100145b0 */
/* ADDRESS: GOLDDE 0x004fe830 */
void gm_CleanupObjectEntities(void)
{
	int i;
	void* dynamic;
	void* existing;
	void* static_ptr;
	char* list_head;

	for (i = 0; i < 0x5008; i++) {
		if (*(unsigned short*) ((char*) gm_QueryBaseRegistry.lpObjekteINST + i * 0x43) != 0) {
			gm_ResolveEntityById(
				&dynamic,
				&existing,
				&static_ptr,
				*(int*) ((char*) gm_QueryBaseRegistry.lpObjekteINST + i * 0x43 + 6)
			);
			if (dynamic != NULL) {
				list_head = (char*) dynamic + 0x5d;
			}
			else if (existing != NULL) {
				list_head = (char*) existing + 0x14;
			}
			else if (static_ptr != NULL) {
				list_head = (char*) static_ptr + 0x178;
			}
			else {
				list_head = NULL;
			}
			if (list_head != NULL) {
				gm_RemoveObjectByType(
					(int) list_head,
					*(unsigned short*) ((char*) gm_QueryBaseRegistry.lpObjekteINST + i * 0x43)
				);
			}
			else {
				gm_ClearObjektResources((LinkedNode*) ((char*) gm_QueryBaseRegistry.lpObjekteINST + i * 0x43));
				*(unsigned short*) ((char*) gm_QueryBaseRegistry.lpObjekteINST + i * 0x43) = 0;
				gm_ActiveObjectCount--;
			}
		}
	}
	memset(gm_QueryBaseRegistry.lpObjekteINST, 0, 0x14f218);
}

#if !defined(REBREW_SERVER)
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x005013c0 */
int gm_MatchCraftedItemKind(unsigned short* id)
{
	int t[16] = {1, 3, 4, 0xb, 0xd, 0xe, 0x12, 0x13, 0x15, 0x16, 0x1a, 0x1b, 0x1c, 0x1f, 0x21, 0};
	OBJECT_PROTOTYPE* o;
	int i;

	i = 0;
	o = &((OBJECT_PROTOTYPE*) lpObjektePROT)[*id];
	while (t[i] != 0) {
		if (o->kind == t[i]) {
			return t[i];
		}
		i++;
	}
	return 0;
}
#endif

/* ADDRESS: GOLDDETL 0x004ecad0 */
/* ADDRESS: GOLDDE 0x004fe900 */
int gm_FindObjektPrototypeByName(char* name)
{
	int i;

	for (i = 0; i < 0x2dc; i++) {
		if (strcmpi(name, (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[i] + 1) == 0) {
			return i;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004ecb10 */
/* ADDRESS: GOLDDE 0x004fe940 */
int gm_IsRawItem(int i)
{
	OBJECT_PROTOTYPE* e;

	e = &((OBJECT_PROTOTYPE*) lpObjektePROT)[i];
	if ((*(char*) &e->kind) == 1 || (*(char*) &e->kind) == 0x1a || (*(char*) &e->kind) == 0xb ||
		(*(char*) &e->kind) == 0x1c || (*(char*) &e->kind) == 0x1b || (*(char*) &e->kind) == 3 ||
		(*(char*) &e->kind) == 4) {
		return 1;
	}
	return 0;
}
#else
int gm_IsRawItem(int item)
{
	char kind;

	kind = lpObjektePROT[item * 0x41];
	if (kind == 1 || kind == 0x1a || kind == 0xb || kind == 0x1c || kind == 0x1b || kind == 3 || kind == 4) {
		return 1;
	}
	return 0;
}
#endif

/* Finds a record in the entity table by ID. Searches the
 * global entity records for a matching entity ID. Returns
 * pointer or NULL. */

/* ADDRESS: GOLDDETL 0x004ecb50 */
/* ADDRESS: SERVERDE 0x10014680 */
/* ADDRESS: GOLDDE 0x004fe980 */
Record* gm_FindRecordById(int id)
{
	int i;
	Record* entity_cursor;

	i = 0;
	entity_cursor = (Record*) gm_QueryBaseRegistry.lpObjekteINST;
	while (i < 0x5008) {
		if (entity_cursor->type != 0 && entity_cursor->entity_id == id) {
			return (Record*) ((char*) gm_QueryBaseRegistry.lpObjekteINST + i * 0x43);
		}
		i++;
		entity_cursor = (Record*) ((char*) entity_cursor + 0x43);
	}
	return (Record*) 0;
}

/* Frees the inventory objects and linked item chains of all active entities. */

/* ADDRESS: GOLDDETL 0x004ecb90 */
/* ADDRESS: SERVERDE 0x100146c0 */
/* ADDRESS: GOLDDE 0x004fe9c0 */
void gm_CleanupAllEntities(void)
{
	int ent;
	ent = (int) gm_StartFilteredEntitySearch(1, 6);
	if (ent) {
		do {
			((void (*)(unsigned char*)) gm_FreeGebaeude)((unsigned char*) ent);
			ent = (int) gm_FindNextFilteredEntity();
		} while (ent);
	}
	if (*(char**) &gm_QueryBaseRegistry.lpGebaeudePROT) {
		m_FreeTracked(*(char**) &gm_QueryBaseRegistry.lpGebaeudePROT);
		*(char**) &gm_QueryBaseRegistry.lpGebaeudePROT = 0;
	}
	if (spiel_BuildingStateData.lpGebaeudeINST) {
		m_FreeTracked(spiel_BuildingStateData.lpGebaeudeINST);
		spiel_BuildingStateData.lpGebaeudeINST = 0;
	}
	if (lpObjektePROT) {
		m_FreeTracked(lpObjektePROT);
		lpObjektePROT = 0;
	}
	if (gm_QueryBaseRegistry.lpObjekteINST) {
		m_FreeTracked(gm_QueryBaseRegistry.lpObjekteINST);
		gm_QueryBaseRegistry.lpObjekteINST = 0;
	}
}

/* Tears down all game entities, including buildings, citizens, and objects. */

/* ADDRESS: GOLDDETL 0x004ecc20 */
/* ADDRESS: SERVERDE 0x10014750 */
/* ADDRESS: GOLDDE 0x004fea50 */
int gm_ResolveEntityById(void** dynamic, void** existing, void** static_ptr, int entity_id)
{
	EntityQueryRecord* query_cursor;
	int i;
	char* entity_cursor;

	if (lpObjektePROT == NULL) {
		return 0;
	}
	if (dynamic != NULL) {
		*dynamic = NULL;
	}
	if (existing != NULL) {
		*existing = NULL;
	}
	if (static_ptr != NULL) {
		*static_ptr = NULL;
		entity_cursor = (char*) &spiel_ActorSlots.gm_EntitySlotTable;
		for (i = 0; i < 0x300; i++) {
			if (*(unsigned short*) entity_cursor != 0xffff && *(int*) (entity_cursor + 4) == entity_id) {
				*static_ptr = entity_cursor;
				return 3;
			}
			entity_cursor += 0x21c;
		}
	}
	if (dynamic != NULL) {
		query_cursor = (EntityQueryRecord*) spiel_BuildingStateData.lpGebaeudeINST;
		for (i = 0; i < 0x100; i++, query_cursor++) {
			if (query_cursor->type != 0 && query_cursor->entity_id == entity_id) {
				*dynamic = query_cursor;
				return 1;
			}
		}
	}
	if (existing != NULL) {
		entity_cursor = (char*) gm_QueryBaseRegistry.lpObjekteINST;
		for (i = 0; i < gm_ActiveObjectCount; entity_cursor += 0x43) {
			if (*(unsigned short*) entity_cursor != 0) {
				if (*(int*) (entity_cursor + 2) == entity_id) {
					*existing = entity_cursor;
					return 2;
				}
				i++;
			}
		}
	}
	return 0;
}

#if !defined(REBREW_SERVER)
typedef struct {
	char used;
	char pad[0x2f3];
} TOWN_RECORD_2F4;

/* SIZE 0x2f4 */
/* ADDRESS: GOLDDETL 0x004ecd00 */
void gm_UpdateAllTownSeasonPrices(void)
{
	int i;

	for (i = 0; i < 4; i++) {
		if (((TOWN_RECORD_2F4*) gm_TownBaseBlock.gm_TownTable)[i].used == 0) {
			break;
		}
		gm_UpdateTownSeasonPrices(i, ((char*) &gm_ClockTimestampNow));
	}
}

/* ADDRESS: GOLD 0x004feb60 */
/* ADDRESS: GOLDTL 0x005016f0 */
/* ADDRESS: GOLDDETL 0x004ecd30 */
/* ADDRESS: GOLDDE 0x004feb60 */
void gm_InitTownGoodsTable(int which)
{
	char* def;
	char* dst;
	unsigned char kind;
	int i;

	i = 0;
	dst = (char*) ((int) ((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) + 0x30) + which * 0x2a90;
	do {
		def = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) (dst - 0x30)]);
		*(int*) (dst - 0x24) = *(int*) (((int) gm_ProducerInitDataTable + 0x30) - 0x24 + i * 0x80);
		*(int*) dst = *(int*) (((int) gm_ProducerInitDataTable + 0x30) + i * 0x80);
		kind = *(volatile unsigned char*) def;
		if (kind != 0x17 && kind != 0x25) {
			*(float*) (dst - 0x10) = gm_CalcTownSlotTargetStock(which, i);
		}
		else {
			*(int*) (dst + 4) = gm_CalcTownSlotProductionSupply(which, i);
		}
		*(float*) (dst + 8) = eval_ObjektPreis2Credits(*(unsigned short*) (dst - 0x30), 100);
		*(int*) (dst - 0xc) = *(int*) (dst - 0x10);
		i++;
		dst += 0x80;
	} while (i < 0x55);
}

/* ADDRESS: GOLDTL 0x005017a0 */
/* ADDRESS: GOLDDETL 0x004ecde0 */
void gm_UpdateMarketStockSlots(int arg)
{
	typedef struct {
		int v[32];
	} B32;

	int init[8];
	char buf[128];
	char* t;
	char* x;
	char* y;
	char* z2;
	char* s;
	int i;
	int k;
	int n;
	int v;
	unsigned char c;

	init[0] = 0x92;
	init[1] = 0x93;
	init[2] = 0x94;
	init[3] = 0x95;
	init[4] = 0x96;
	init[5] = 0x97;
	init[6] = 0x2db;
	init[7] = 0;

	gm_MarketEntity = (char*) gm_StartFilteredEntitySearch(1, 5, 10);
	if (gm_MarketEntity == 0) {
		return;
	}

	t = ((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) + arg * 0x2a90;
	if (arg == gm_ActiveTownIndex) {
		for (i = 0; i < 0x55; i++) {
			*(int*) (t + i * 0x80 + 4) = 0;
		}

		x = (char*) gm_StartFilteredEntitySearch(1, 6);
		while (x != 0) {
			if (*(char*) (((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + *(unsigned char*) x * 0x24d) != 10) {
				y = (char*) gm_QueryEntities(*(int*) (x + 0x5d), 1, 0, 0xff);
				for (i = 0; y != 0 && i < 0x55; i++) {
					if (*(unsigned short*) (t + i * 0x80) != 0 &&
						gm_QueryEntities(*(int*) (y + 0x14), 1, 0, *(unsigned short*) (t + i * 0x80)) != 0) {
						*(int*) (t + i * 0x80 + 4) = 1;
						s = lpObjektePROT + *(unsigned short*) (t + i * 0x80) * 0x41;
						for (n = 0; n < 0x55; n++) {
							for (k = 0; k < 4; k++) {
								if (*(unsigned short*) (t + n * 0x80) == *(unsigned short*) (s + 0x2e + k * 2)) {
									*(int*) (t + n * 0x80 + 4) = 1;
								}
							}
						}
					}
				}
			}
			x = (char*) gm_FindNextFilteredEntity();
		}

		for (i = 0; i < 0x55; i++) {
			*(B32*) buf = *(B32*) (((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) + arg * 0x2a90 + i * 0x80);
			x = (char*)
				gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, *(unsigned short*) (t + i * 0x80 + 0x3c));
			if (x != 0) {
				y = (char*) gm_QueryEntities(*(int*) (x + 0x14), 1, 0, 0xff);
				if (y == 0) {
					v = cm_SendSellObjekt(*(int*) (x + 2), -1, 0xff, 1, gm_ActiveTownIndex, 0);
					while (cm_GetCommandStatus(v) == 0) {
						cm_StepCommandQueue();
					}
					y = (char*) cm_GetCommandResult(v);
				}

				if (*(int*) (t + i * 0x80 + 4) != 0) {
					if (gm_QueryEntities(*(int*) (y + 0x14), 1, 0, *(unsigned short*) (t + i * 0x80)) == 0) {
						v = cm_SendSellObjekt(
							*(int*) (y + 2),
							-1,
							*(unsigned short*) (t + i * 0x80),
							1,
							gm_ActiveTownIndex,
							0
						);
						while (cm_GetCommandStatus(v) == 0) {
							cm_StepCommandQueue();
						}
					}
				}
				else {
					z2 = (char*) gm_QueryEntities(*(int*) (y + 0x14), 1, 0, *(unsigned short*) (t + i * 0x80));
					if (z2 != 0) {
						v = cm_SendSellObjekt(
							-1,
							*(int*) (y + 2),
							*(unsigned short*) (t + i * 0x80),
							*(int*) (z2 + 0xe),
							gm_ActiveTownIndex,
							0
						);
						while (cm_GetCommandStatus(v) == 0) {
							cm_StepCommandQueue();
						}
					}
				}

				cm_SendUpdateSlot80(buf, arg);
			}
		}

		for (i = 0; init[i] != 0; i++) {
			int j;

			j = 0;
			x = (char*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, init[i]);
			if (x != 0) {
				y = (char*) gm_QueryEntities(*(int*) (x + 0x14), 1, 0, 0xff);
				if (y != 0) {
					y = (char*) gm_QueryEntities(*(int*) (y + 0x14), 1, 5);
					while (y != 0) {
						j++;
						y = (char*) gm_NextEntityQueryMatch();
					}

					x = (char*) gm_QueryEntities(*(int*) (x + 0x14), 1, 4, 0x11);
					if (x != 0 && *(unsigned char*) (x + 0x1c) < j) {
						j -= *(unsigned char*) (x + 0x1c);
						cm_BeginPacketFieldDelta(x, *(int*) (x + 2));
						cm_AppendPacketFieldValue(1, 1, x - cm_AttrDeltaBase + 0x1c, &j);
						cm_RequestChangeAttribute();
					}
				}
			}
		}
	}
	else {
		x = (char*) gm_FindKind47ByOwner(arg);
		if (x == 0) {
			return;
		}
		y = (char*) gm_QueryEntities(*(int*) (x + 0x5d), 2, 0, 0x1db, 6);
		if (y == 0) {
			return;
		}
		z2 = (char*) gm_QueryEntities(*(int*) (x + 0x5d), 2, 0, 0x1dc, 6);
		if (z2 == 0) {
			return;
		}

		cm_BeginCommandSync();
		for (i = 0; i < 0x55; i++) {
			*(B32*) buf = *(B32*) (((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) + arg * 0x2a90 + i * 0x80);
			if (*(unsigned short*) buf != 0) {
				s = (char*) gm_QueryEntities(*(int*) (y + 0x14), 1, 0, *(unsigned short*) buf);
				if (s == 0) {
					s = (char*) gm_QueryEntities(*(int*) (z2 + 0x14), 1, 0, *(unsigned short*) buf);
				}
				if (s != 0) {
					if (*(unsigned char*) (buf + 0x28) == 0) {
						c = (unsigned char) gm_RandomMod(0xff);
						*(unsigned char*) (buf + 0x28) = c;
					}
					else {
						*(unsigned char*) (buf + 0x28) += gm_RandomMod(8) + 0x18;
						c = *(unsigned char*) (buf + 0x28);
					}
					*(int*) (buf + 4) = c <= 0x80;
				}
				else {
					*(int*) (buf + 4) = 0;
				}
				cm_SendUpdateSlot80(buf, arg);
			}
		}

		cm_EndCommandSync();
		while (cm_AreQueuedCommandsDone() == 0) {
			cm_StepCommandQueue();
		}
	}
}
#endif /* !REBREW_SERVER */

/* Mark available market items and their four related IDs, allocate missing
 * objects and refresh counts. Each market has 85 slots of 0x80 bytes.
 * See docs/msvc6-allocator.md for the stack slots. */
/* ADDRESS: SERVERDE 0x10014830 */
/* ADDRESS: GOLDDE 0x004ff190 */
/* ADDRESS: GOLDTL 0x00501d20 */
/* ADDRESS: GOLDDETL 0x004ed360 */
void gm_ObjectsAvailble(int season)
{
	unsigned int counted_item_ids[8];
	char* market_slots;
	void* entity;
	void* inventory;
	unsigned short* result;
	unsigned short* child_match;
	char* item_def;
	int item_index;
	int related_slot;
	int related_index;
	int match_count;

	counted_item_ids[0] = 0x92;
	counted_item_ids[1] = 0x93;
	counted_item_ids[2] = 0x94;
	counted_item_ids[3] = 0x95;
	counted_item_ids[4] = 0x96;
	counted_item_ids[5] = 0x97;
	counted_item_ids[6] = 0x2db;
	counted_item_ids[7] = 0;

	gm_MarketEntity = (char*) gm_StartFilteredEntitySearch(1, 5, 0xa);
	if (gm_MarketEntity == 0) {
#if defined(REBREW_SERVER)
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 0x7cf, "gm_ObjectsAvailble(): Kein Markt", 1);
#endif
		return;
	}

	market_slots = ((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) + season * 0x2a90;
	if (season != gm_ActiveTownIndex) {
		return;
	}
	for (item_index = 0; item_index < 0x55; item_index++) {
		*(int*) (market_slots + item_index * 0x80 + 4) = 0;
	}

	entity = gm_StartFilteredEntitySearch(1, 6);
	while (entity != 0) {
		if (*(char*) (((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + *(unsigned char*) entity * 0x24d) != '\n') {
			inventory = gm_QueryEntities(*(int*) ((char*) entity + 0x5d), 1, 0, 0xff);
			for (item_index = 0; inventory != 0 && item_index < 0x55; item_index++) {
				if (*(unsigned short*) (market_slots + item_index * 0x80) != 0 &&
					gm_QueryEntities(
						*(int*) ((char*) inventory + 0x14),
						1,
						0,
						*(unsigned short*) (market_slots + item_index * 0x80)
					) != 0) {
					*(int*) (market_slots + item_index * 0x80 + 4) = 1;
					item_def = lpObjektePROT + *(unsigned short*) (market_slots + item_index * 0x80) * 0x41;
					for (related_slot = 0; related_slot < 0x55; related_slot++) {
						for (related_index = 0; related_index < 4; related_index++) {
							if (*(unsigned short*) (market_slots + related_slot * 0x80) ==
								*(unsigned short*) (item_def + 0x2e + related_index * 2)) {
								*(int*) (market_slots + related_slot * 0x80 + 4) = 1;
							}
						}
					}
				}
			}
		}
		entity = gm_FindNextFilteredEntity();
	}

	for (item_index = 0; item_index < 0x55; item_index++) {
		result = (unsigned short*) gm_QueryEntities(
			*(int*) (gm_MarketEntity + 0x5d),
			1,
			0,
			*(unsigned short*) (market_slots + item_index * 0x80 + 0x3c)
		);
		if (result != 0) {
			result = (unsigned short*) gm_QueryEntities(*(int*) ((char*) result + 0x14), 1, 0, 0xff);
			if (*(int*) (market_slots + item_index * 0x80 + 4) != 0) {
				if (gm_QueryEntities(
						*(int*) ((char*) result + 0x14),
						1,
						0,
						*(unsigned short*) (market_slots + item_index * 0x80)
					) == 0) {
					gm_AllocObjekt(
						*(int*) ((char*) result + 2),
						*(unsigned short*) (market_slots + item_index * 0x80),
						1
					);
				}
			}
		}
	}

	for (item_index = 0; counted_item_ids[item_index] != 0; item_index++) {
		match_count = 0;
		result =
			(unsigned short*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, counted_item_ids[item_index]);
		if (result != 0) {
			child_match = (unsigned short*) gm_QueryEntities(*(int*) ((char*) result + 0x14), 1, 0, 0xff);
			if (child_match != 0) {
				child_match = (unsigned short*) gm_QueryEntities(*(int*) ((char*) child_match + 0x14), 1, 5);
				while (child_match != 0) {
					match_count++;
					child_match = (unsigned short*) gm_NextEntityQueryMatch();
				}
				result = (unsigned short*) gm_QueryEntities(*(int*) ((char*) result + 0x14), 1, 4, 0x11);
				if (result != 0 && *(unsigned char*) ((char*) result + 0x1c) != match_count) {
					*(unsigned char*) ((char*) result + 0x1c) = (unsigned char) match_count;
				}
			}
		}
	}
}

/* Client-only item-category helpers (discarded; see gm_CompareGameTime). */
#if !defined(REBREW_SERVER)
#include "Units/d2.v1/d2_storage.h"
#endif

extern unsigned char gm_FilterBuildingType;
extern int gm_FilterBuildingId;
extern short gm_FilterOwnerSlot;
extern short gm_FilterBuildingSlot;
extern unsigned char gm_FilterBuildingCategory;
void d3sm_Destroy(char* param);
unsigned short* gm_SetupEntityQuery(unsigned char*);
int gv_AllocGraveyardField(char* geb);
void gv_SpawnEntities(char* geb, int param);
void gm_SetBuildingWorkerLimits(unsigned char* geb);
void gm_AllocBuildingDefaults(unsigned char* geb);
#if defined(REBREW_SERVER) /* the clients link their own twin of this function */
int gm_GetItemCategory(unsigned short* item)
{
	int kinds[16] = {1, 3, 4, 0xb, 0xd, 0xe, 0x12, 0x13, 0x15, 0x16, 0x1a, 0x1b, 0x1c, 0x1f, 0x21, 0};
	char* def;
	int i;

	i = 0;
	def = lpObjektePROT + *item * 0x41;
	while (kinds[i] != 0) {
		if (*def == kinds[i]) {
			return kinds[i];
		}
		i++;
	}
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 1302, "gm_GetItemCategory(): item not found", 1);
	return 0;
}

/* Client-only (TL 0x501490, discarded): the item type whose name is name, or 0. The client calls the
 * case-insensitive compare by its old name, strcmpi. */
int gm_FindItemTypeByName(char* name)
{
	int i;

	for (i = 0; i < 0x2dc; i++) {
		if (strcmpi(name, lpObjektePROT + i * 0x41 + 1) == 0) {
			return i;
		}
	}
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 1319, "gm_FindItemTypeByName(): unknown item", 1);
	return 0;
}
#endif

#if defined(REBREW_SERVERDE)
#include "season_slots.h"
int cm_SendMarktSlotDelta(void* o, unsigned char who);
#endif
#if defined(REBREW_SERVERDE) || !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004ff450 */
/* ADDRESS: GOLDTL 0x00501fe0 */
/* ADDRESS: GOLDDETL 0x004ed620 */
/* ADDRESS: GOLDDE 0x004ff450 */
void cm_SendRandomMarktSlotDelta(int town_index)
{
	MARKET_STOCK_SLOT copy;
	MARKET_STOCK_SLOT* row;
	int n;
	int r;

	if (gm_RandomMod(2) == 0) {
		return;
	}
	for (n = gm_RandomMod(2); n > 0; n--) {
		r = gm_RandomMod(0x54);
		row = &((MARKET_STOCK_SLOT*) (((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) +
									  gm_ActiveTownIndex * 0x2a90))[r];
		if (row->objekt_id != 0 && row->active != 0) {
			copy = *row;
			if (gm_RandomMod(1) != 0) {
				copy.price_factor = copy.basis * 1.5;
				copy.price = eval_ObjektPreis2Credits(row->objekt_id, 100) * 1.5;
			}
			else {
				copy.price_factor = copy.basis * 0.5;
				copy.price = eval_ObjektPreis2Credits(row->objekt_id, 100) * 0.5;
			}
			cm_SendMarktSlotDelta(&copy, gm_ActiveTownIndex);
		}
	}
}
#endif

#if !defined(REBREW_SERVER)
/* Recomputes the wage/price curves of one town row: each curve is a list of
 * (year, value) points in gm_TownTable; the current date (from the given time
 * source) selects and interpolates a segment by month, the result is scaled by
 * the row's factor, and then every goods cell of the row is refreshed. */
typedef struct {
	int key;
	int val;
} CurvePt;

/* SIZE 0x2f4 */
typedef struct {
	char pad_000[0x64];
	CurvePt a[10];
	CurvePt b[10];
	char pad_104[0x2f4 - 0x104];
} CurveRow;

typedef struct {
	char day;
	char month;
	short year;
	char b4;
	char b5;
	short x6;
	short x8;
} Stamp;

/* ADDRESS: GOLDTL 0x005020e0 */
/* ADDRESS: GOLDDETL 0x004ed720 */
void gm_UpdateTownSeasonPrices(int town_index, char* time_source)
{
	Stamp stamp;
	int year;
	int last_curve_index;
	int year_index;
	int slot_index;
	OBJECT_PROTOTYPE* proto;
	int unscaled_curve_value;

	gm_PackGameTime((int*) time_source, (char*) &stamp);
	year = stamp.year;

	for (last_curve_index = 0; last_curve_index < 9; last_curve_index++) {
		if (((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].a[last_curve_index].key >=
			((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].a[last_curve_index + 1].key) {
			break;
		}
	}
	if (last_curve_index >= 9) {
		last_curve_index = 9;
	}
	for (year_index = 0; year_index < last_curve_index; year_index++) {
		if (((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].a[year_index].key >= year) {
			break;
		}
	}
	if (year_index >= last_curve_index - 1) {
		spiel_MarketCoreArea.gm_SeasonTable[town_index].population =
			((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].a[last_curve_index - 1].val;
	}
	else if (year == ((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].a[year_index].key) {
		spiel_MarketCoreArea.gm_SeasonTable[town_index].population =
			((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].a[year_index].val;
		spiel_MarketCoreArea.gm_SeasonTable[town_index].population +=
			(stamp.month + (year - ((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].a[year_index].key) * 12) *
			(((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].a[year_index + 1].val -
			 ((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].a[year_index].val) /
			((((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].a[year_index + 1].key -
			  ((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].a[year_index].key) *
			 12);
	}
	else if (year_index > 0) {
		spiel_MarketCoreArea.gm_SeasonTable[town_index].population =
			((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].a[year_index - 1].val;
		spiel_MarketCoreArea.gm_SeasonTable[town_index].population +=
			(stamp.month +
			 (year - ((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].a[year_index - 1].key) * 12) *
			(((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].a[year_index].val -
			 ((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].a[year_index - 1].val) /
			((((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].a[year_index].key -
			  ((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].a[year_index - 1].key) *
			 12);
	}
	else {
		spiel_MarketCoreArea.gm_SeasonTable[town_index].population =
			((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].a[0].val;
	}
	unscaled_curve_value = spiel_MarketCoreArea.gm_SeasonTable[town_index].population;
	spiel_MarketCoreArea.gm_SeasonTable[town_index].population =
		spiel_MarketCoreArea.gm_SeasonTable[town_index].population_scale * unscaled_curve_value / 1000;

	for (last_curve_index = 0; last_curve_index < 9; last_curve_index++) {
		if (((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].b[last_curve_index].key >=
			((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].b[last_curve_index + 1].key) {
			break;
		}
	}
	if (last_curve_index >= 9) {
		last_curve_index = 9;
	}
	for (year_index = 0; year_index < last_curve_index; year_index++) {
		if (((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].b[year_index].key >= year) {
			break;
		}
	}
	if (year_index >= last_curve_index - 1) {
		spiel_MarketCoreArea.gm_SeasonTable[town_index].unk_08 =
			((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].b[last_curve_index - 1].val;
	}
	else {
		if (year == ((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].b[year_index].key) {
			spiel_MarketCoreArea.gm_SeasonTable[town_index].unk_08 =
				(stamp.month +
				 (year - ((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].b[year_index].key) * 12) *
					(((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].b[year_index + 1].val -
					 ((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].b[year_index].val) /
					((((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].b[year_index + 1].key -
					  ((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].b[year_index].key) *
					 12) +
				((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].b[year_index].val;
		}
		else if (year_index > 0) {
			spiel_MarketCoreArea.gm_SeasonTable[town_index].unk_08 =
				(stamp.month +
				 (year - ((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].b[year_index - 1].key) * 12) *
					(((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].b[year_index].val -
					 ((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].b[year_index - 1].val) /
					((((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].b[year_index].key -
					  ((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].b[year_index - 1].key) *
					 12) +
				((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].b[year_index - 1].val;
		}
		else {
			spiel_MarketCoreArea.gm_SeasonTable[town_index].unk_08 =
				((CurveRow*) gm_TownBaseBlock.gm_TownTable)[town_index].b[0].val;
		}
	}
	unscaled_curve_value = spiel_MarketCoreArea.gm_SeasonTable[town_index].unk_08;
	spiel_MarketCoreArea.gm_SeasonTable[town_index].unk_08 =
		spiel_MarketCoreArea.gm_SeasonTable[town_index].unk_0c * unscaled_curve_value / 1000;
	for (slot_index = 0; slot_index < 85; slot_index++) {
		proto = &(
			(OBJECT_PROTOTYPE*) lpObjektePROT
		)[spiel_MarketCoreArea.gm_SeasonTable[town_index].slots[slot_index].objekt_id];
		if ((*(char*) &proto->kind) != 0x17 && (*(char*) &proto->kind) != 0x25) {
			spiel_MarketCoreArea.gm_SeasonTable[town_index].slots[slot_index].basis_stock =
				(((double) gm_CalcTownSlotTargetStock(town_index, slot_index) -
				  spiel_MarketCoreArea.gm_SeasonTable[town_index].slots[slot_index].basis_stock) *
					 0.5 +
				 spiel_MarketCoreArea.gm_SeasonTable[town_index].slots[slot_index].basis_stock);
		}
		if (town_index == gm_ActiveTownIndex) {
			spiel_MarketCoreArea.gm_SeasonTable[town_index].slots[slot_index].production_supply =
				gm_CalcTownSlotProductionSupply(town_index, slot_index);
		}
		else {
			spiel_MarketCoreArea.gm_SeasonTable[town_index].slots[slot_index].production_supply =
				spiel_MarketCoreArea.gm_SeasonTable[town_index].slots[slot_index].supply_stock;
		}
		spiel_MarketCoreArea.gm_SeasonTable[town_index].slots[slot_index].price =
			gm_CalcMarketSlotPrice(town_index, slot_index);
		if (spiel_MarketCoreArea.gm_SeasonTable[town_index].slots[slot_index].entries[0].kind) {
			spiel_MarketCoreArea.gm_SeasonTable[town_index].slots[slot_index].basis_stock =
				spiel_MarketCoreArea.gm_SeasonTable[town_index].slots[slot_index].production_supply;
		}
		spiel_MarketCoreArea.gm_SeasonTable[town_index].slots[slot_index].produced_count = 0;
		spiel_MarketCoreArea.gm_SeasonTable[town_index].slots[slot_index].consumed_count = 0;
		spiel_MarketCoreArea.gm_SeasonTable[town_index].slots[slot_index].market_bought_count = 0;
		spiel_MarketCoreArea.gm_SeasonTable[town_index].slots[slot_index].market_sold_count = 0;
	}
	if (nt_ClientSocket == -1) {
		gm_UpdateMarketStockSlots(town_index);
		cm_SendRandomMarktSlotDelta(town_index);
	}
}

/* ADDRESS: GOLDTL 0x00502450 */
/* ADDRESS: GOLDDETL 0x004eda90 */
int gm_CalcTownSlotTargetStock(int a, int b)
{
	unsigned short w;
	OBJECT_PROTOTYPE* o;

	w = spiel_MarketCoreArea.gm_SeasonTable[a].slots[b].objekt_id;
	o = &((OBJECT_PROTOTYPE*) lpObjektePROT)[w];
	if ((*(char*) &o->kind) == 0x17 || (*(char*) &o->kind) == 0x25) {
		return 0;
	}
	if (a == 0) {
		return (gm_CityPopulation * spiel_MarketCoreArea.gm_SeasonTable[0].slots[b].demand_factor * 0.0025 + 0.5);
	}
	return (
		spiel_MarketCoreArea.gm_SeasonTable[a].population *
		spiel_MarketCoreArea.gm_SeasonTable[a].slots[b].demand_factor * 0.0005
	);
}

/* ADDRESS: GOLDTL 0x005024e0 */
/* ADDRESS: GOLDDETL 0x004edb20 */
/* ADDRESS: GOLDDE 0x004ff950 */
int gm_CalcTownSlotProductionSupply(int a, int b)
{
	char* c;
	int sum;
	int j;
	unsigned char* e;

	sum = 0;
	c = (char*) &spiel_MarketCoreArea.gm_SeasonTable[a].slots[b].objekt_id;
	if (c[0x40] == 0) {
		return 0;
	}
	for (j = 0; j < 4; j++) {
		if (c[0x40 + j * 8] != 0) {
			for (e = (unsigned char*) gm_StartFilteredEntitySearch(1, 5, *(unsigned char*) (c + 0x40 + j * 8)); e != 0;
				 e = gm_FindNextFilteredEntity()) {
				sum = (sum + *(float*) (c + 0x44 + j * 8));
			}
		}
	}
	sum = (sum * 0.5);
	if (*(float*) (c + 0x24) != 0.0f) {
		sum = (*(float*) (c + 0x24) / *(float*) (c + 0x20) * sum);
	}
	return sum;
}

/* Slot price of one season slot: stock against the slot's base rate, clamped
 * to 0.25..5 and moved 0.4 of the way from the slot's last price. */
/* ADDRESS: GOLDTL 0x005025a0 */
/* ADDRESS: GOLDDETL 0x004edbe0 */
float gm_CalcMarketSlotPrice(int season, int slot)
{
	char* def;
	char* store;
	char* e;
	int id;
	float stock;
	float last;
	GM_PRICE_RATIO scale;
	double price;

	id = ((MARKET_STOCK_TABLE*) spiel_MarketCoreArea.gm_SeasonTable)[season].slots[slot].objekt_id;
	def = lpObjektePROT + id * 0x41;
	store = gm_FindCityItemHolder(id);
	if (store == 0 && season != gm_ActiveTownIndex) {
		e = gm_FindKind47ByOwner(season);
		if (e != 0) {
			store = (char*) gm_QueryEntities(((BUILDING_RECORD*) e)->object_list_head.s32, 2, 0, 0x1db, 6);
		}
	}
	stock = 0.0f;
	if (store != 0) {
		e = (char*) gm_QueryEntities(((OBJECT_INSTANCE*) store)->children, 1, 0, id);
		if (e != 0) {
			stock = *(int*) (e + 0xe);
		}
		last = ((MARKET_STOCK_TABLE*) spiel_MarketCoreArea.gm_SeasonTable)[season].slots[slot].price;
		scale = ((MARKET_STOCK_TABLE*) spiel_MarketCoreArea.gm_SeasonTable)[season].slots[slot].price_factor /
				((MARKET_STOCK_TABLE*) spiel_MarketCoreArea.gm_SeasonTable)[season].slots[slot].basis;
		scale *=
			((stock > ((MARKET_STOCK_TABLE*) spiel_MarketCoreArea.gm_SeasonTable)[season].slots[slot].basis &&
			  *def != 0x17)
				 ? (float) (((MARKET_STOCK_TABLE*) spiel_MarketCoreArea.gm_SeasonTable)[season].slots[slot].basis /
							(stock < 1.0 ? 1.0 : stock))
				 : 1.0f);
		stock = scale > 0.25 ? scale : 0.25;
		stock = stock < 5.0 ? stock : 5.0;
		price = (eval_ObjektPreis2Credits(id, 100) * stock - last) * 0.4f +
				((MARKET_STOCK_TABLE*) spiel_MarketCoreArea.gm_SeasonTable)[season].slots[slot].price;
		if (((MARKET_STOCK_TABLE*) spiel_MarketCoreArea.gm_SeasonTable)[season].slots[slot].price <= 0.0f) {
			if (eval_ObjektPreis2Credits(id, 100) < 512.0f) {
				return 512.0f;
			}
			else {
				price = eval_ObjektPreis2Credits(id, 100);
			}
		}
		return price;
	}
	return eval_ObjektPreis2Credits(id, 100);
}

/* ADDRESS: GOLDDETL 0x004eddc0 */
/* ADDRESS: GOLDDE 0x004ffbf0 */
float gm_CalcMarketSlotPriceByObjektId(int a, int id)
{
	int i;

	for (i = 0; i < 0x55; i++) {
		if (((MARKET_STOCK_SLOT*) (((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) + a * 0x2a90))[i].objekt_id ==
			id) {
			return gm_CalcMarketSlotPrice(a, i);
		}
	}
	return -1.0f;
}
#endif /* !REBREW_SERVER */
#if defined(REBREW_SERVERDE)
#endif

/* Client-only season-table helpers (TL 0x5016f0, 0x502450; discarded). The 5 x 0x2a90 season tables are
 * the server's market tables (0x1009b760, 54480 bytes). The client's at 0x85ab80 sit at the offset
 * gm_MarketSlots (0x85ab90) and g_entity_type_table (0x868050) have, and gm_GetSeasonPrice reads them.
 * 0x5016f0 sits before gm_ObjectsAvailble in the client; placed there, its lpObjektePROT reference
 * would become the TU's first and change gm_ObjectsAvailble's registers (as for TL 0x5013c0). */

#if defined(REBREW_SERVER) /* the clients link their own twin of this function */
/* Client-only (TL 0x502450, discarded): the season's production base of slot's item: 0 for kinds 0x17 and
 * 0x25; in season 0 the scale at the 0x10035410 block's first dword (the client's 0x773d4c, the same block
 * at the same offset as sim's scan cursor) times the slot's +8 float times 0.0025, rounded; else the
 * season's header count times that float times 0.0005. */
extern char g_gap_10035410[28];
int gm_GetSlotBase(int season, int slot)
{
	char* cell;
	char* def;
	unsigned short id;

	cell = (char*) &(*(char**) ((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10)) + season * 0x2a90 + slot * 0x80;
	id = *(unsigned short*) cell;
	def = lpObjektePROT + id * 0x40 + id;
	if (*def == 0x17 || *def == 0x25) {
		return 0;
	}
	if (season == 0) {
		return (int) (*(float*) g_gap_10035410 *
						  *(float*) ((char*) &(*(char**) ((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10)) + 8 +
									 slot * 0x80) *
						  0.0025 +
					  g_const_half);
	}
	return (int) (*(int*) ((char*) &(*(char**) ((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10)) - 0x10 +
						   season * 0x2a90) *
				  *(float*) (cell + 8) * 0.0005);
}

/* Client-only (TL 0x5016f0, discarded): refreshes season's 0x55 slots from gm_ProducerInitDataTable (fields
 * +0xc and +0x30), their base (gm_GetSlotBase, or gm_GetSlotProduction for kinds 0x17 and 0x25) and
 * their production value. */
void gm_RefreshSeasonSlots(int season)
{
	int gm_GetSlotProduction(int player, int slot);
	char* cell;
	char* def;
	int slot;
	int v;

	for (slot = 0; slot < 0x55; slot++) {
		cell =
			(char*) &(*(char**) ((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10)) + season * 0x2a90 + slot * 0x80;
		def = lpObjektePROT + *(unsigned short*) cell * 0x40 + *(unsigned short*) cell;
		*(int*) (cell + 0xc) = *(int*) ((char*) &gm_ProducerInitDataTable + 0xc + slot * 0x80);
		*(int*) (cell + 0x30) = *(int*) ((char*) &gm_ProducerInitDataTable + 0x30 + slot * 0x80);
		if (*def == 0x17 || *def == 0x25) {
			*(int*) (cell + 0x34) = gm_GetSlotProduction(season, slot);
		}
		else {
			v = gm_GetSlotBase(season, slot);
			*(float*) (cell + 0x20) = (float) v;
		}
		*(float*) (cell + 0x38) = (float) eval_ObjektPreis2Credits(*(unsigned short*) cell, 100);
		*(int*) (cell + 0x24) = *(int*) (cell + 0x20);
	}
}

/* Client-only: production of slot b of player a's building slots, summed
 * over the items they hold (discarded). */
int gm_GetSlotProduction(int player, int slot)
{
	char* cell;
	unsigned char* e;
	int sum;
	int j;

	sum = 0;
	cell = (char*) &(*(char**) ((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10)) + player * 0x2a90 + slot * 0x80;
	if (cell[0x40] == 0) {
		return 0;
	}
	for (j = 0; j < 4; j++) {
		if (cell[0x40 + j * 8] != 0) {
			for (e = (unsigned char*) gm_StartFilteredEntitySearch(1, 5, *(unsigned char*) (cell + 0x40 + j * 8));
				 e != 0;
				 e = gm_FindNextFilteredEntity()) {
				sum = (int) (sum + *(float*) (cell + 0x44 + j * 8));
			}
		}
	}
	sum = (int) (sum * 0.5);
	if (*(float*) (cell + 0x24) != g_const_0_0) {
		sum = (int) (*(float*) (cell + 0x24) / *(float*) (cell + 0x20) * sum);
	}
	return sum;
}
#endif

/* Client-only (TL 0x5025a0, discarded): the price of season's slot: its item's production value times
 * the slot's +0x24/+0x20 ratio, scaled by +0x20 over the stock in the item's tavern (or the season's
 * kind-47 building's 0x1db store) when that exceeds +0x20, clamped to 0.25..5, moved 0.4 of the way
 * from the slot's last price (+0x38); with no last price, at least 512. */
/* The five season tables, 0x10 bytes before gm_MarketSlots (server catalog gm_SeasonalMarketTables at 0x1009b760). */
#define gm_SEASON_TABLES                                                                                               \
	((unsigned char (*)[0x2a90])((char*) &(*(char**) ((char*) &spiel_MarketCoreArea.gm_SeasonTable + 0x10)) - 0x10))

#if defined(REBREW_SERVER) /* the clients link their own twin of this function */
float gm_GetSlotPrice(int season, int slot)
{
	char* gm_FindTavernServing(int item);
	void* gm_FindKind47ByOwner(int owner);
	char* def;
	char* store;
	char* e;
	int id;
	float stock;
	float last;
	float factor;
	float ratio;
	double x;
	double scale;

	id = *(unsigned short*) &gm_SEASON_TABLES[season][0x10 + slot * 0x80];
	def = lpObjektePROT + id * 0x40 + id;
	store = gm_FindTavernServing(id);
	if (store == 0 && season != gm_ActiveTownIndex) {
		e = (char*) gm_FindKind47ByOwner(season);
		if (e != 0) {
			store = (char*) gm_QueryEntities(*(int*) (e + 0x5d), 2, 0, 0x1db, 6);
		}
	}
	stock = 0;
	if (store != 0) {
		e = (char*) gm_QueryEntities(*(int*) (store + 0x14), 1, 0, id);
		if (e != 0) {
			stock = (float) *(int*) (e + 0xe);
		}
		x = *(float*) &gm_SEASON_TABLES[season][0x34 + slot * 0x80] /
			*(float*) &gm_SEASON_TABLES[season][0x30 + slot * 0x80];
		last = *(float*) &gm_SEASON_TABLES[season][0x48 + slot * 0x80];
		if (stock > *(float*) &gm_SEASON_TABLES[season][0x30 + slot * 0x80] && *def != 0x17) {
			factor = *(float*) &gm_SEASON_TABLES[season][0x30 + slot * 0x80] / (stock < 1.0 ? 1.0 : stock);
		}
		else {
			factor = 1.0f;
		}
		x *= factor;
		ratio = x > 0.25 ? x : 0.25;
		scale = ratio < 5.0 ? ratio : 5.0;
		x = ((float) eval_ObjektPreis2Credits(id, 100) * (stock = (float) scale) - last) * 0.4f +
			*(float*) &gm_SEASON_TABLES[season][0x48 + slot * 0x80];
		if (*(float*) &gm_SEASON_TABLES[season][0x48 + slot * 0x80] <= g_const_0_0) {
			return (float) eval_ObjektPreis2Credits(id, 100) < 512.0f ? 512.0f
																	  : (float) eval_ObjektPreis2Credits(id, 100);
		}
		return (float) x;
	}
	return (float) eval_ObjektPreis2Credits(id, 100);
}
#endif

#undef gm_SEASON_TABLES

#if defined(REBREW_SERVER) /* the clients link their own twin of this function */
/* Client-only (TL 0x502780, discarded): gm_GetSlotPrice of the slot holding item id in season, or -1. */
float gm_GetObjektPrice(int season, int id)
{
	int i;

	for (i = 0; i < 0x55; i++) {
		if (*(unsigned short*) ((char*) &(*(char**) ((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10)) +
								season * 0x2a90 + i * 0x80) == id) {
			return gm_GetSlotPrice(season, i);
		}
	}
	return g_const_neg_1_0;
}
#else

/* Find the item in the market's 0x55 stock slots. */

#include "season_slots.h"
#endif

/* ADDRESS: SERVERDE 0x10014af0 */
/* ADDRESS: GOLDTL 0x005027d0 */
/* ADDRESS: GOLDDETL 0x004ede10 */
/* ADDRESS: GOLDDE 0x004ffc40 */
char* gm_FindSlotById(int market_table_index, int item_id)
{
	int slot_index;

	for (slot_index = 0; slot_index < 0x55; slot_index++) {
#if defined(REBREW_SERVER)
		if (*(unsigned short*) ((int) ((char*) spiel_MarketCoreArea.gm_SeasonTable) + 0x10 +
								market_table_index * 0x2a90 + slot_index * 0x80) == item_id) {
			return (char*) ((int) ((char*) spiel_MarketCoreArea.gm_SeasonTable) + 0x10 + market_table_index * 0x2a90 +
							slot_index * 0x80);
		}
#else
		if (((MARKET_STOCK_SLOT*) (((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) +
								   market_table_index * 0x2a90))[slot_index]
				.objekt_id == item_id) {
			return (char*) &((MARKET_STOCK_SLOT*) (((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) +
												   market_table_index * 0x2a90))[slot_index];
		}
#endif
	}
	return 0;
}

#if defined(REBREW_SERVER)
/* Client-only: map distance between two tile positions (discarded). */
double gm_GetTileDistance(int x1, int y1, int x2, int y2)
{
	double sqrt(double x);
	double dx;
	double dy;

	dx = (double) x1 - (double) x2;
	dy = (double) y1 - (double) y2;
	if (dx < 0) {
		dx = -dx;
	}
	if (dy < 0) {
		dy = -dy;
	}
	return sqrt(dx * dx + dy * dy) * 2.90816330909729;
}
#else
#pragma intrinsic(fabs, sqrt)
/* ADDRESS: GOLDDETL 0x004ede60 */
/* ADDRESS: GOLDDE 0x004ffc90 */
double gm_GetTileDistance(int x1, int y1, int x2, int y2)
{
	double dx;
	double dy;

	dx = fabs((double) x1 - (double) x2);
	dy = fabs((double) y1 - (double) y2);
	return sqrt(dx * dx + dy * dy) * 2.9081633f;
}
#endif
/* ADDRESS: SERVER 0x10016290 */
/* ADDRESS: GOLDTL 0x00502850 */
/* ADDRESS: GOLD 0x004ffcc0 */
/* ADDRESS: GOLDDETL 0x004ede90 */
/* ADDRESS: SERVERDE 0x10014b40 */
/* ADDRESS: GOLDDE 0x004ffcc0 */
void* gm_NextEntityQueryMatch(void)
{
	unsigned short* current;
	unsigned short* matched_ent;
	unsigned short cur_id;
	char is_match;

	current = gm_QueryCursor;
	matched_ent = (unsigned short*) 0;
	is_match = 0;
	if (current == (unsigned short*) 0) {
		return (void*) current;
	}
	if (gm_QueryActive != 0) {
		gm_QueryActive = 0;
		if (gm_ObjectQueryIncludeChildren != 0 && *(int*) ((char*) current + 0x14) != 0) {
			((int*) spiel_DiplomacyRecords.g_8f9500)[gm_QueryBaseRegistry.gm_QueryMatchCount] =
				*(int*) ((char*) current + 0x14);
			gm_QueryBaseRegistry.gm_QueryMatchCount++;
		}
	}
	while (gm_ObjectQueryVisitedCount < gm_ActiveObjectCount) {
		if (current == (unsigned short*) 0) {
			break;
		}
		if (is_match != 0) {
			break;
		}
		while (*current == 0) {
			current = (unsigned short*) ((char*) current + 0x43);
			gm_QueryCursor = current;
		}
		if (gm_ObjectQueryAllowUnfilteredMatch != 0) {
			is_match = 1;
		}
		if (gm_ObjectQueryIdFilter != 0x7fff) {
			cur_id = *current;
			if (cur_id != gm_ObjectQueryIdFilter) {
				goto lab_nomatch;
			}
			is_match = 1;
		}
		if (gm_ObjectQueryOwnerFilter != -1) {
			if (*(int*) ((char*) current + 2) == gm_ObjectQueryOwnerFilter) {
				is_match = 1;
			}
			else {
				goto lab_nomatch;
			}
		}
		if (gm_ObjectQueryTypeFilter != 0xffff) {
			unsigned short res;
			res = gm_GetEntityType((short*) current);
			if (res == gm_ObjectQueryTypeFilter) {
				is_match = 1;
				current = gm_QueryCursor;
				goto lab_395;
			}
			is_match = 0;
			current = gm_QueryCursor;
			goto lab_3bc;
		}
	lab_395:
		if (gm_QueryFilterState != 0xff) {
			unsigned int eid;
			char* tbl;
			eid = (unsigned int) *current;
			tbl = lpObjektePROT;
			tbl += eid * 0x40;
			is_match = (unsigned char) tbl[eid] == gm_QueryFilterState;
		}
		goto lab_3bc;
	lab_nomatch:
		is_match = 0;
	lab_3bc:
		if (gm_ObjectQueryScanArray != 0) {
			if (is_match != 0) {
				matched_ent = current;
			}
			current = (unsigned short*) ((char*) current + 0x43);
			gm_ObjectQueryVisitedCount++;
			gm_QueryCursor = current;
		}
		else {
			if (is_match != 0) {
				matched_ent = current;
			}
			current = *(unsigned short**) ((char*) current + 0x3f);
			gm_QueryCursor = current;
			if (current != (unsigned short*) 0) {
				int fld;
				fld = *(int*) ((char*) current + 0x14);
				if (fld != 0 && gm_ObjectQueryIncludeChildren != 0) {
					((int*) spiel_DiplomacyRecords.g_8f9500)[gm_QueryBaseRegistry.gm_QueryMatchCount] = fld;
					goto lab_43e;
				}
			}
			else {
				if (gm_ObjectQueryIncludeChildren != 0 && gm_QueryBaseRegistry.gm_QueryMatchCount != 0) {
					current =
						(unsigned short*) spiel_DiplomacyRecords.g_8f94fc[gm_QueryBaseRegistry.gm_QueryMatchCount];
					gm_QueryBaseRegistry.gm_QueryMatchCount--;
					gm_QueryCursor = current;
					if (*(int*) ((char*) current + 0x14) != 0) {
						((int*) spiel_DiplomacyRecords.g_8f9500)[gm_QueryBaseRegistry.gm_QueryMatchCount] =
							*(int*) ((char*) current + 0x14);
					lab_43e:
						gm_QueryBaseRegistry.gm_QueryMatchCount++;
					}
				}
			}
		}
	}
	return (void*) matched_ent;
}

#if !defined(REBREW_SERVER)
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00502a20 */
int* gm_FindNextQueryItem(void)
{
	register char hit;
	unsigned short* next;
	int match_count;
	int active_count;
	unsigned char inc_children;

	hit = 0;
	if (!lpObjektePROT) {
		return 0;
	}
	if (!gm_QueryCursor) {
		return (int*) gm_QueryCursor;
	}
	active_count = gm_ActiveObjectCount;
	inc_children = gm_ObjectQueryIncludeChildren;
	if (gm_QueryActive) {
		gm_QueryActive = 0;
		if (inc_children && *(int*) ((char*) gm_QueryCursor + 0x14)) {
			match_count = gm_QueryBaseRegistry.gm_QueryMatchCount;
			spiel_DiplomacyRecords.g_8f9500[match_count] = *(int*) ((char*) gm_QueryCursor + 0x14);
			match_count++;
			gm_QueryBaseRegistry.gm_QueryMatchCount = match_count;
		}
		else {
			match_count = gm_QueryBaseRegistry.gm_QueryMatchCount;
		}
		if (*gm_QueryCursor) {
			gm_ObjectQueryVisitedCount = 1;
		}
		goto match;
	}
	if (gm_ObjectQueryScanArray) {
		gm_QueryCursor = (unsigned short*) ((char*) gm_QueryCursor + 0x43);
		if (*gm_QueryCursor) {
			(gm_ObjectQueryVisitedCount)++;
		}
		if (gm_ObjectQueryVisitedCount < active_count) {
			while (1) {
				if (*gm_QueryCursor) {
					break;
				}
				gm_QueryCursor = (unsigned short*) ((char*) gm_QueryCursor + 0x43);
			}
		}
	}
	if (gm_ObjectQueryVisitedCount >= active_count) {
		return 0;
	}
	if (!gm_ObjectQueryScanArray) {
		gm_QueryCursor = *(unsigned short**) ((char*) gm_QueryCursor + 0x3f);
		if (gm_QueryCursor) {
			if (inc_children && *(int*) ((char*) gm_QueryCursor + 0x14)) {
				match_count = gm_QueryBaseRegistry.gm_QueryMatchCount;
				spiel_DiplomacyRecords.g_8f9500[match_count] = *(int*) ((char*) gm_QueryCursor + 0x14);
				match_count++;
				gm_QueryBaseRegistry.gm_QueryMatchCount = match_count;
				goto match;
			}
		}
		else {
			if (!inc_children || !(match_count = gm_QueryBaseRegistry.gm_QueryMatchCount)) {
				return 0;
			}
			next = (unsigned short*) spiel_DiplomacyRecords.g_8f94fc[match_count];
			match_count--;
			gm_QueryBaseRegistry.gm_QueryMatchCount = match_count;
			gm_QueryCursor = next;
			if (*(int*) ((char*) gm_QueryCursor + 0x14)) {
				spiel_DiplomacyRecords.g_8f9500[match_count] = *(int*) ((char*) gm_QueryCursor + 0x14);
				match_count++;
				gm_QueryBaseRegistry.gm_QueryMatchCount = match_count;
			}
			goto match;
		}
	}
	match_count = gm_QueryBaseRegistry.gm_QueryMatchCount;
match:
	if (gm_ObjectQueryVisitedCount >= active_count) {
		return 0;
	}
	while (1) {
	matchloop:
		if (gm_ObjectQueryAllowUnfilteredMatch) {
			hit = 1;
		}
		if (gm_ObjectQueryIdFilter != 0x7fff) {
			if (*gm_QueryCursor != gm_ObjectQueryIdFilter) {
				goto fail;
			}
			hit = 1;
		}
		if (gm_ObjectQueryOwnerFilter != -1) {
			if (*(int*) ((char*) gm_QueryCursor + 2) != gm_ObjectQueryOwnerFilter) {
				goto fail;
			}
			hit = 1;
		}
		if (*(volatile unsigned short*) &gm_ObjectQueryTypeFilter != 0xffff) {
			unsigned short et;
			et = gm_GetEntityType((short*) gm_QueryCursor);
			active_count = gm_ActiveObjectCount;
			match_count = gm_QueryBaseRegistry.gm_QueryMatchCount;
			inc_children = gm_ObjectQueryIncludeChildren;
			if (et != *(volatile unsigned short*) &gm_ObjectQueryTypeFilter) {
				goto fail;
			}
			hit = 1;
		}
		if (gm_QueryFilterState != 0xff) {
			if ((unsigned char) lpObjektePROT[*gm_QueryCursor * 65] == gm_QueryFilterState) {
				hit = 1;
				goto decide;
			}
			goto fail;
		}
		goto check;
	fail:
		hit = 0;
	check:
		if (hit) {
			goto decide;
		}
		if (gm_ObjectQueryScanArray) {
			gm_QueryCursor = (unsigned short*) ((char*) gm_QueryCursor + 0x43);
			if (*gm_QueryCursor) {
				(gm_ObjectQueryVisitedCount)++;
			}
			if (gm_ObjectQueryVisitedCount < active_count) {
				while (1) {
					if (*gm_QueryCursor) {
						break;
					}
					gm_QueryCursor = (unsigned short*) ((char*) gm_QueryCursor + 0x43);
				}
			}
			goto decide;
		}
		gm_QueryCursor = *(unsigned short**) ((char*) gm_QueryCursor + 0x3f);
		if (!gm_QueryCursor) {
			goto unlink;
		}
		if (inc_children && *(int*) ((char*) gm_QueryCursor + 0x14)) {
			spiel_DiplomacyRecords.g_8f9500[match_count] = *(int*) ((char*) gm_QueryCursor + 0x14);
			match_count++;
			gm_QueryBaseRegistry.gm_QueryMatchCount = match_count;
		}
	decide:
		if (gm_QueryCursor) {
			goto checkhit;
		}
	unlink:
		if (!inc_children) {
			return 0;
		}
		if (!match_count) {
			return 0;
		}
		next = (unsigned short*) spiel_DiplomacyRecords.g_8f94fc[match_count];
		match_count--;
		gm_QueryBaseRegistry.gm_QueryMatchCount = match_count;
		gm_QueryCursor = next;
		if (*(int*) ((char*) gm_QueryCursor + 0x14)) {
			spiel_DiplomacyRecords.g_8f9500[match_count] = *(int*) ((char*) gm_QueryCursor + 0x14);
			match_count++;
			gm_QueryBaseRegistry.gm_QueryMatchCount = match_count;
		}
	checkhit:
		if (hit) {
			break;
		}
		if (gm_ObjectQueryVisitedCount > active_count) {
			goto out;
		}
		if ((unsigned int) gm_QueryCursor < (unsigned int) ((char*) gm_QueryBaseRegistry.lpObjekteINST + 0x14f218)) {
			goto matchloop;
		}
	out:
		gm_QueryCursor = 0;
		break;
	}
	return (int*) gm_QueryCursor;
}
#endif

/* The clients return NULL for the invalid flag combination without a log call. */
/* ADDRESS: GOLDDETL 0x004ee060 */
/* ADDRESS: GOLDDE 0x004ffe90 */
unsigned short* gm_QueryEntities(int container_id, int arg_count, ...)
{
	int* arg_ptr;
	int i;
	unsigned char flag1;
	unsigned char flag2;

	if ((*(int*) &lpObjektePROT) == 0) {
		return (unsigned short*) 0;
	}

	gm_ObjectQueryIdFilter = 0x7fff;
	gm_ObjectQueryOwnerFilter = 0xffffffff;
	gm_ObjectQueryTypeFilter = 0xffff;
	gm_QueryFilterState = 0xff;
	gm_ObjectQueryAllowUnfilteredMatch = 0;

	flag1 = 0;
	gm_ObjectQueryScanArray = flag1;
	flag2 = 0;
	gm_ObjectQueryIncludeChildren = flag2;
	gm_QueryActive = 1;
	gm_ObjectQueryVisitedCount = 0;
	gm_QueryBaseRegistry.gm_QueryMatchCount = 0;

	if (arg_count > 0) {
		arg_ptr = &arg_count;
		i = arg_count;

		do {
			arg_ptr++;
			switch (*(unsigned char*) arg_ptr) {
			case 0:
				arg_ptr++;
				gm_ObjectQueryIdFilter = *(unsigned short*) arg_ptr;
				break;
			case 1:
				gm_ObjectQueryOwnerFilter = *(arg_ptr + 1);
				arg_ptr++;
				break;
			case 2:
				break;
			case 3:
				gm_ObjectQueryTypeFilter = *(short*) (arg_ptr + 1);
				arg_ptr++;
				break;
			case 4:
				gm_QueryFilterState = *(char*) (arg_ptr + 1);
				arg_ptr++;
				break;
			case 5:
				gm_ObjectQueryAllowUnfilteredMatch = 1;
				break;
			case 6:
				flag2 = 1;
				break;
			case 7:
				flag1 = 1;
				break;
			}
			i--;
		} while (i != 0);

		gm_ObjectQueryScanArray = flag1;
		gm_ObjectQueryIncludeChildren = flag2;

		if (flag1 != 0) {
			if (flag2 != 0) {
				return (unsigned short*) 0;
			}
			container_id = (*(int*) &gm_QueryBaseRegistry.lpObjekteINST);
			goto query_tail;
		}
	}

	if (container_id == 0) {
		return (unsigned short*) container_id;
	}

query_tail:
	gm_QueryCursor = (unsigned short*) container_id;
	return gm_NextEntityQueryMatch();
}
#else

/* Client-only: the item-list variant of gm_NextEntityQueryMatch.  It walks
 * fixed-size query records in array mode or follows their sibling links,
 * stacks child-list cursors, and applies the id, owner,
 * type and item-kind filters (discarded). */
void* gm_NextQueryItemMatch(void)
{
	unsigned short* cur;
	char match;

	match = 0;
	if (lpObjektePROT == 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
			1681,
			"gm_NextQueryItemMatch(): item table not loaded",
			1
		);
		return 0;
	}
	cur = gm_QueryCursor;
	if (cur == 0) {
		return 0;
	}
	if (gm_QueryActive != 0) {
		gm_QueryActive = 0;
		if (gm_ObjectQueryIncludeChildren != 0 && *(int*) ((char*) cur + 0x14) != 0) {
			((int*) spiel_DiplomacyRecords.g_8f9500)[gm_QueryBaseRegistry.gm_QueryMatchCount] =
				*(int*) ((char*) cur + 0x14);
			gm_QueryBaseRegistry.gm_QueryMatchCount++;
		}
		if (*cur != 0) {
			gm_ObjectQueryVisitedCount = 1;
		}
	}
	else if (gm_ObjectQueryScanArray != 0) {
		cur = (unsigned short*) ((char*) cur + 0x43);
		gm_QueryCursor = cur;
		if (*cur != 0) {
			gm_ObjectQueryVisitedCount++;
		}
		while (gm_ObjectQueryVisitedCount < gm_ActiveObjectCount && *cur == 0) {
			cur = (unsigned short*) ((char*) cur + 0x43);
			gm_QueryCursor = cur;
		}
	}
	else {
		cur = *(unsigned short**) ((char*) cur + 0x3f);
		gm_QueryCursor = cur;
		if (cur != 0) {
			if (gm_ObjectQueryIncludeChildren != 0 && *(int*) ((char*) cur + 0x14) != 0) {
				((int*) spiel_DiplomacyRecords.g_8f9500)[gm_QueryBaseRegistry.gm_QueryMatchCount] =
					*(int*) ((char*) cur + 0x14);
				gm_QueryBaseRegistry.gm_QueryMatchCount++;
			}
		}
		else {
			if (gm_ObjectQueryIncludeChildren == 0 || gm_QueryBaseRegistry.gm_QueryMatchCount == 0) {
				return 0;
			}
			cur = (unsigned short*) spiel_DiplomacyRecords.g_8f94fc[gm_QueryBaseRegistry.gm_QueryMatchCount];
			gm_QueryBaseRegistry.gm_QueryMatchCount--;
			gm_QueryCursor = cur;
			if (*(int*) ((char*) cur + 0x14) != 0) {
				((int*) spiel_DiplomacyRecords.g_8f9500)[gm_QueryBaseRegistry.gm_QueryMatchCount] =
					*(int*) ((char*) cur + 0x14);
				gm_QueryBaseRegistry.gm_QueryMatchCount++;
			}
		}
	}
	if (gm_ObjectQueryVisitedCount >= gm_ActiveObjectCount) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
			1733,
			"gm_NextQueryItemMatch(): query overflow",
			1
		);
		return 0;
	}
	for (;;) {
		match = gm_ObjectQueryAllowUnfilteredMatch != 0;
		if (gm_ObjectQueryIdFilter != 0x7fff) {
			if (*cur != gm_ObjectQueryIdFilter) {
				goto next;
			}
			match = 1;
		}
		if (gm_ObjectQueryOwnerFilter != -1) {
			if (*(int*) ((char*) cur + 2) != gm_ObjectQueryOwnerFilter) {
				goto next;
			}
			match = 1;
		}
		if (gm_ObjectQueryTypeFilter != 0xffff) {
			if (gm_GetEntityType((short*) cur) != gm_ObjectQueryTypeFilter) {
				goto next;
			}
			match = 1;
		}
		if (gm_QueryFilterState != 0xff) {
			if ((unsigned char) lpObjektePROT[*cur * 0x41] != gm_QueryFilterState) {
				goto next;
			}
			match = 1;
		}
		if (match) {
			return cur;
		}
	next:
		match = 0;
		if (gm_ObjectQueryScanArray != 0) {
			cur = (unsigned short*) ((char*) cur + 0x43);
			gm_QueryCursor = cur;
			if (*cur != 0) {
				gm_ObjectQueryVisitedCount++;
			}
			while (gm_ObjectQueryVisitedCount < gm_ActiveObjectCount && *cur == 0) {
				cur = (unsigned short*) ((char*) cur + 0x43);
				gm_QueryCursor = cur;
			}
		}
		else {
			cur = *(unsigned short**) ((char*) cur + 0x3f);
			gm_QueryCursor = cur;
			if (cur != 0) {
				if (gm_ObjectQueryIncludeChildren != 0 && *(int*) ((char*) cur + 0x14) != 0) {
					((int*) spiel_DiplomacyRecords.g_8f9500)[gm_QueryBaseRegistry.gm_QueryMatchCount] =
						*(int*) ((char*) cur + 0x14);
					gm_QueryBaseRegistry.gm_QueryMatchCount++;
				}
			}
			else {
				if (gm_ObjectQueryIncludeChildren == 0 || gm_QueryBaseRegistry.gm_QueryMatchCount == 0) {
					return 0;
				}
				cur = (unsigned short*) spiel_DiplomacyRecords.g_8f94fc[gm_QueryBaseRegistry.gm_QueryMatchCount];
				gm_QueryBaseRegistry.gm_QueryMatchCount--;
				gm_QueryCursor = cur;
				if (*(int*) ((char*) cur + 0x14) != 0) {
					((int*) spiel_DiplomacyRecords.g_8f9500)[gm_QueryBaseRegistry.gm_QueryMatchCount] =
						*(int*) ((char*) cur + 0x14);
					gm_QueryBaseRegistry.gm_QueryMatchCount++;
				}
			}
		}
		if (gm_ObjectQueryVisitedCount > gm_ActiveObjectCount ||
			(char*) cur >= (char*) gm_QueryBaseRegistry.lpObjekteINST + 0x14f218) {
			gm_QueryCursor = 0;
			return 0;
		}
	}
}

/* Initializes the query state from a list of (type, value) vararg pairs.
 * Type 0 = max id (word), 1 = owner (int), 3 = type (word), 4 = state
 * (byte), 5 = flag3, 6 = flag2, 7 = flag1. When flag1 is set the cursor
 * starts at the global query base; otherwise the container id is used.
 * Returns the first match, or NULL when no container id was given. */
/* ADDRESS: SERVERDE 0x10014d10 */
unsigned short* gm_QueryEntities(int container_id, int arg_count, int first_arg, ...)
{
	int* arg_ptr;
	int i;
	unsigned char flag1;
	unsigned char flag2;

	if (lpObjektePROT == 0) {
		return (unsigned short*) 0;
	}

	gm_ObjectQueryIdFilter = 0x7fff;
	gm_ObjectQueryOwnerFilter = 0xffffffff;
	gm_ObjectQueryTypeFilter = 0xffff;
	gm_QueryFilterState = 0xff;
	gm_ObjectQueryAllowUnfilteredMatch = 0;

	flag1 = 0;
	gm_ObjectQueryScanArray = flag1;
	flag2 = 0;
	gm_ObjectQueryIncludeChildren = flag2;
	gm_QueryActive = 1;
	gm_ObjectQueryVisitedCount = 0;
	gm_QueryBaseRegistry.gm_QueryMatchCount = 0;

	if (arg_count > 0) {
		arg_ptr = &arg_count;
		i = arg_count;

		do {
			arg_ptr++;
			switch (*(unsigned char*) arg_ptr) {
			case 0:
				arg_ptr++;
				gm_ObjectQueryIdFilter = *(unsigned short*) arg_ptr;
				break;
			case 1:
				gm_ObjectQueryOwnerFilter = *(arg_ptr + 1);
				arg_ptr++;
				break;
			case 2:
				break;
			case 3:
				gm_ObjectQueryTypeFilter = *(short*) (arg_ptr + 1);
				arg_ptr++;
				break;
			case 4:
				gm_QueryFilterState = *(char*) (arg_ptr + 1);
				arg_ptr++;
				break;
			case 5:
				gm_ObjectQueryAllowUnfilteredMatch = 1;
				break;
			case 6:
				flag2 = 1;
				break;
			case 7:
				flag1 = 1;
				break;
			}
			i--;
		} while (i != 0);
		gm_ObjectQueryScanArray = flag1;
		gm_ObjectQueryIncludeChildren = flag2;
		if (flag1 != 0) {
			if (flag2 != 0) {
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
					0xb66,
					"gm_ff_Objekt: Invalid Combination of Flags",
					1
				);
				return (unsigned short*) 0;
			}
			container_id = (int) gm_QueryBaseRegistry.lpObjekteINST;
			goto query_tail;
		}
	}
	if (container_id == 0) {
		return (unsigned short*) container_id;
	}
query_tail:
	gm_QueryCursor = (unsigned short*) container_id;
	return gm_NextEntityQueryMatch();
}
#endif
/* ADDRESS: GOLDTL 0x00502e00 */
/* ADDRESS: GOLD 0x004fffc0 */
/* ADDRESS: GOLDDETL 0x004ee190 */
/* ADDRESS: SERVERDE 0x10014e40 */
/* ADDRESS: GOLDDE 0x004fffc0 */
char* gm_AllocateObjectSlot(void)
{
	char* node;
	int i;
	char* result;
	node = (char*) gm_QueryBaseRegistry.lpObjekteINST;
	result = NULL;
	i = 0;
	while (result == NULL && i < 0x5008) {
		if (*(short*) node != 0) {
			i++;
			node += 0x43;
		}
		else {
			result = node;
		}
	}
	return result;
}
/* Removes the first node whose type id equals b from the list headed by *a.
 * Returns 0 on success, -1 if the list is empty, -2 if the id is not found.
 * Also decrements the global query limit counter. */
/* ADDRESS: GOLDDETL 0x004ee1c0 */
/* ADDRESS: GOLDDE 0x004ffff0 */
int gm_RemoveObjectByType(int a, int b)
{
	LinkedNode** head;
	LinkedNode* node;
	LinkedNode* prev;
	int index;
	head = (LinkedNode**) a;
	prev = NULL;
	if (a == NULL) {
		return -1;
	}
	node = *head;
	if (node == NULL) {
		return -1;
	}
	index = 0;
	while (node != NULL && node->type != b) {
		prev = node;
		node = node->next;
		index++;
	}
	if (node == NULL) {
		return -2;
	}
	if (node->children != NULL) {
		gm_FreeObjectListRecursive(&node->children);
	}
	gm_ClearObjektResources(node);
	if (index == 0) {
		*head = node->next;
	}
	else {
		prev->next = node->next;
	}
	node->type = 0;
	gm_ActiveObjectCount--;
	return 0;
}
/* ADDRESS: GOLDDETL 0x004ee250 */
/* ADDRESS: SERVERDE 0x10014f00 */
/* ADDRESS: GOLDDE 0x00500080 */
void gm_ClearObjektResources(LinkedNode* node)
{
#if defined(REBREW_SERVERDE)
	/* The German server keeps the client's test with the action compiled out: still a bare ret, but unlike an
       empty body it does not let compiler 9044 drop the calls in gm_RemoveLinkedNodeById and
       gm_FreeObjectListRecursive (SERVERDE 0x10014f10, 0x10014f90). lpObjektePROT is the server's lpObjektePROT. */
	if ((lpObjektePROT + node->type * 64)[node->type] == 0x1d && *(int*) ((char*) node + 0x29) != 0) {
	}
#elif !defined(REBREW_SERVER)
	if ((lpObjektePROT + node->type * 64)[node->type] == 0x1d && *(int*) ((char*) node + 0x29) != 0) {
		rt_FreeRoutePoints(*(char**) ((char*) node + 0x29));
		*(int*) ((char*) node + 0x29) = 0;
	}
#endif
}
/* Removes an id, decrements the query count; returns -1 for empty, -2 for missing. */
/* The native compiler needs the existing definition signature. Clang checks the callers' two-argument form. */
#ifdef __clang__
#define GM_REMOVE_LINKED_NODE_PARAMS int *a, int b
#else
#define GM_REMOVE_LINKED_NODE_PARAMS int a, int b, int c
#endif
/* ADDRESS: GOLDDETL 0x004ee290 */
/* ADDRESS: SERVERDE 0x10014f10 */
/* ADDRESS: GOLDDE 0x005000c0 */
int gm_RemoveLinkedNodeById(GM_REMOVE_LINKED_NODE_PARAMS)
{
	LinkedNode** head;
	LinkedNode* node;
	LinkedNode* prev;
	int index;
	head = (LinkedNode**) a;
	node = *head;
	prev = NULL;
	if (node == NULL) {
		return -1;
	}
	index = 0;
	while (node != NULL && node->entity_id != b) {
		prev = node;
		node = node->next;
		index++;
	}
	if (node == NULL) {
		return -2;
	}
	if (node->children != NULL) {
		gm_FreeObjectListRecursive(&node->children);
	}
	gm_ClearObjektResources(node);
	if (index == 0) {
		*head = node->next;
	}
	else {
		prev->next = node->next;
	}
	node->type = 0;
	gm_ActiveObjectCount--;
	return 0;
}
#undef GM_REMOVE_LINKED_NODE_PARAMS

/* ADDRESS: GOLDDETL 0x004ee310 */
/* ADDRESS: SERVERDE 0x10014f90 */
/* ADDRESS: GOLDDE 0x00500140 */
int gm_FreeObjectListRecursive(LinkedNode** head)
{
	LinkedNode* node;
	if (head == NULL) {
		return 0;
	}
	node = *head;
	if (node == NULL) {
		return -1;
	}
	do {
		*head = node->next;
		if (node->children != NULL) {
			gm_FreeObjectListRecursive((LinkedNode**) &node->children);
		}
		gm_ClearObjektResources(node);
		node = *head;
	} while (node != NULL);
	return 0;
}

#if !defined(REBREW_SERVER)
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00502fd0 */
int gm_GetDefaultObjektResult(void)
{
	return 0;
}
#endif
/* 0x1001a299 */
#include "../../Units/d3/d3_object.h"
int init_AllocateGebaeudeSceneSlot(unsigned char*);
void d3_SelectSceneContext(int, int);
char* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
void d3_TransformPoint(char*, float*, float*);
#include "Develop/DieGildeAddOn/game/ch_motion.h"
void ch_PreloadCharacterMotions(char*, int, ...);
void d3_BindEntitySceneObject(char* obj, unsigned char* ent, int kind);
#if !defined(REBREW_GOLD)
D3_OBJECT* d3_CreateSceneModelObject(D3_OBJECT*, float*, float*, char*);
#endif
void* ch_AttachTransport(char*, D3_OBJECT*);
char SelectTextureSet(D3_OBJECT*, void*, unsigned char, char);
void ch_SetVisible(char*, int);
#endif
#if defined(REBREW_GOLD)
char* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
char* d3_CreateSceneModelObject(char*, float*, float*, char*);
#define OBJ_ENTITY_ID_FIELD (*(int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 4))
#define OBJ_CREATE_MODEL(parent, pos, rot, name)                                                                       \
	((D3_OBJECT*) d3_CreateSceneModelObject((char*) (parent), pos, rot, name))
#else
#define OBJ_ENTITY_ID_FIELD (*(int*) ((char*) &spiel_ActorSlots.gm_EntitySlotTable + 0x4))
#define OBJ_CREATE_MODEL d3_CreateSceneModelObject
#endif

/* ADDRESS: GOLD 0x00500190 */
/* ADDRESS: GOLDTL 0x00502fe0 */
/* ADDRESS: GOLDDETL 0x004ee360 */
/* ADDRESS: SERVERDE 0x10014fe0 */
/* ADDRESS: GOLDDE 0x00500190 */
char* gm_AllocObjekt(int parent_id, int type, int amount)
{
	void* dynamic;
	void* existing;
	void* static_ptr;
	char* entry;
	char buffer[0x400];
	char* slot;
	char* last;
	char* head;
	char* cur;
	char* extra;
	char* child;
	int walk_id;
#ifndef REBREW_SERVER
	float position[4];
	float rotation[3];
	char* model;
	char* found;
	char* owner_entity;
	D3_OBJECT* scene;
	int universe;
	int saved_mode;
	int owner_ref;
	int choice;
	unsigned char lod;
#endif

	existing = NULL;
	dynamic = NULL;
	static_ptr = NULL;
	last = NULL;
	slot = NULL;
#ifndef REBREW_SERVER
	position[0] = 0.0f;
	position[1] = 0.0f;
	position[2] = 0.0f;
	position[3] = 0.0f;
	rotation[0] = 0.0f;
	rotation[1] = 0.0f;
	rotation[2] = 0.0f;
#endif
	if (lpObjektePROT == NULL) {
		return NULL;
	}
	if (parent_id == -1) {
#ifdef REBREW_SERVER
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
			0xcb2,
			"gm_AllocObjekt(): Versuch Objekt au\337erhalb einer Hirachie zu erzeugen",
			1
		);
#endif
		return NULL;
	}
	if (gm_ResolveEntityById(&dynamic, &existing, &static_ptr, parent_id) == 0) {
#ifdef REBREW_SERVER
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 0xcb8, "gm_AllocObjekt(): Parent not found", 1);
#endif
		return NULL;
	}
	if (dynamic != NULL) {
		head = (char*) dynamic + 0x5d;
	}
	else if (existing != NULL) {
		head = (char*) existing + 0x14;
	}
	else if (static_ptr != NULL) {
		head = (char*) static_ptr + 0x178;
	}
	else {
		return NULL;
	}
	if (head != NULL) {
		if (*(char**) head != NULL) {
			cur = *(char**) head;
			while (cur != NULL) {
				last = cur;
				cur = *(char**) (cur + 0x3f);
			}
			slot = gm_AllocateObjectSlot();
			if (slot == NULL) {
#ifdef REBREW_SERVER
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
					0xcd4,
					"gm_AllocObjekt(): Kein Platz mehr",
					1
				);
#endif
				return NULL;
			}
			*(char**) (last + 0x3f) = slot;
		}
		else {
			slot = gm_AllocateObjectSlot();
			if (slot == NULL) {
#ifdef REBREW_SERVER
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
					0xcdd,
					"gm_AllocObjekt(): Kein Platz mehr",
					1
				);
#endif
				return NULL;
			}
			*(char**) head = slot;
		}
	}

	entry = lpObjektePROT + (type << 6) + type;
	*(unsigned short*) slot = (unsigned short) type;
	sprintf(buffer, "----->ObjID= %i ObjProt= %i", gm_NextEntityId, type & 0xffff);
#ifdef REBREW_SERVER
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 0xcee, buffer, 8);
#endif
	*(int*) (slot + 2) = gm_NextEntityId;
	gm_NextEntityId++;
	if (dynamic != NULL) {
		*(int*) (slot + 0xa) = *(int*) ((char*) dynamic + 1);
	}
	else if (existing != NULL) {
		*(int*) (slot + 0xa) = *(int*) ((char*) existing + 0xa);
	}
	else if (static_ptr != NULL) {
		*(int*) (slot + 0xa) = *(int*) ((char*) static_ptr + 4);
	}
	*(int*) (slot + 6) = parent_id;
	*(int*) (slot + 0xe) = amount;
	slot[0x12] = 0x64;
	slot[0x13] = 0;
	*(int*) (slot + 0x14) = 0;
	*(int*) (slot + 0x3f) = 0;
	gm_ActiveObjectCount++;
	extra = slot + 0x1c;
	memset(extra, 0, 0x1f);

	switch (type) {
	case 0x12c:
		*(int*) extra = -1;
		*(int*) (slot + 0x20) = -1;
		*(int*) (slot + 0x24) = -1;
		*(int*) (slot + 0x28) = (*(int*) (&gm_ClockTimestampNow)) - 1;
		break;
	case 0x12d:
		*(int*) extra = -1;
		*(int*) (slot + 0x20) = -1;
		*(int*) (slot + 0x24) = -1;
		*(int*) (slot + 0x28) = -1;
		break;
	case 0xb8:
		*extra = 6;
		break;
	case 0x134:
	case 0x135:
	case 0x136:
		if (dynamic != NULL) {
			*(int*) (slot + 0xa) =
				*(int*) ((char*) &OBJ_ENTITY_ID_FIELD + *(unsigned short*) ((char*) dynamic + 0x27) * 0x21c);
		}
		else if (existing != NULL) {
			*(int*) (slot + 0xa) = *(int*) ((char*) gm_ResolveParentEntity((short*) existing) + 4);
		}
		else if (static_ptr != NULL) {
			*(int*) (slot + 0xa) = *(int*) ((char*) static_ptr + 4);
		}
		walk_id = parent_id;
		while (gm_ResolveEntityById(&dynamic, &existing, &static_ptr, walk_id) != 0) {
			if (dynamic != NULL) {
				break;
			}
			if (existing != NULL) {
				walk_id = *(int*) ((char*) existing + 6);
			}
			else if (static_ptr != NULL) {
#ifdef REBREW_SERVER
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
					0xd3d,
					"gm_AllocObjekt(): Karren in Spieler erzeugt?!?",
					1
				);
#endif
			}
		}
		slot[0x28] = 0;
		slot[0x31] = 2;
		if (dynamic != NULL) {
			*(int*) extra = *(int*) ((char*) dynamic + 1);
		}
		else {
			*(int*) extra = -1;
		}
		child = gm_AllocObjekt(*(int*) (slot + 2), 0x1dd, 1);
#ifndef REBREW_SERVER
		universe = 0;
#endif
		*(int*) (child + 0xe) = (int) *(unsigned short*) slot - 0x133;
		child[0x1c] = (char) (*slot - 0x33);
#ifndef REBREW_SERVER
		existing = gm_StartFilteredEntitySearch(1, 1, parent_id);
		if (existing != NULL && gm_CheckEntityType((unsigned char*) existing) != 0) {
			universe = init_AllocateGebaeudeSceneSlot((unsigned char*) existing);
		}
		saved_mode = d3_CurrentContextIndex;
		d3_SelectSceneContext(universe, 1);
		if (gm_CheckEntityType((unsigned char*) existing) != 0) {
			found = d3_FindSceneObject(NULL, 0x100, NULL, "dummy_TRANSPORTER");
		}
		else {
			found = d3_FindSceneObject(*(char**) ((char*) existing + 0x61), 0x100, NULL, "dummy_TRANSPORTER");
		}
		if (found != NULL) {
			d3_TransformPoint(found, (float*) (found + 0x4c), position);
		}
		else if (*(char**) ((char*) existing + 0x61) != NULL) {
			position[0] = *(float*) (*(char**) ((char*) existing + 0x61) + 0x4c);
			position[1] = *(float*) (*(char**) ((char*) existing + 0x61) + 0x50);
			position[2] = *(float*) (*(char**) ((char*) existing + 0x61) + 0x54);
		}
		else {
			position[0] = 0.0f;
			position[1] = 0.0f;
			position[2] = 0.0f;
		}
		if (type != 0x136) {
			choice = (unsigned short) gm_RandomMod(3);
			if (choice == 0) {
				model = ch_CreateAtPosition("arbeiter_KARREN", position);
			}
			else if (choice == 1) {
				model = ch_CreateAtPosition("holzfaeller_KARREN", position);
			}
			else {
				model = ch_CreateAtPosition("handwerker_KARREN", position);
			}
		}
		else {
			model = ch_CreateAtPosition("pferd_PFERD", position);
		}
		*(char**) (slot + 0x3b) = model;
		ch_PreloadCharacterMotions(model, 1, "bewegung/karren_ziehen");
		d3_BindEntitySceneObject(*(char**) (model + 0x34), (unsigned char*) slot, 1);
		sprintf(*(char**) (model + 0x34), "sp_%i", *(int*) (slot + 2));
		scene = NULL;
		if (type == 0x134) {
			scene = OBJ_CREATE_MODEL(NULL, position, rotation, "ob_KARREN_klein");
		}
		else if (type == 0x135) {
			scene = OBJ_CREATE_MODEL(NULL, position, rotation, "ob_KARREN_mittel");
		}
		else if (type == 0x136) {
			scene = OBJ_CREATE_MODEL(NULL, position, rotation, "ob_KARREN_GROSS");
		}
		if (scene != NULL) {
#ifdef REBREW_GOLD
			scene->flags2 = (scene->flags2 & ~8) | 4;
			scene->rest &= ~2;
#else
			scene->flags2 = (scene->flags2 & ~2) | 1;
			scene->flags0 &= ~0x80;
#endif
			ch_AttachTransport(model, scene);
			owner_entity = (char*) static_ptr;
			if (owner_entity == NULL && dynamic != NULL && *(unsigned short*) ((char*) dynamic + 0x27) != 0xffff) {
				owner_entity =
					spiel_ActorSlots.gm_EntitySlotTable + *(unsigned short*) ((char*) dynamic + 0x27) * 0x21c;
			}
			if (owner_entity != NULL && *(int*) (owner_entity + 0x54) != 0 &&
				(owner_entity[2] == 5 || owner_entity[2] == 6 || owner_entity[2] == 7)) {
				lod = (unsigned char) (owner_entity[0x54] + 0x67);
			}
			else {
				lod = 0;
			}
			if (lod != 0) {
				SelectTextureSet(scene, scene->kontext, lod, 1);
			}
			scene->pick_mask = 1;
			d3_BindEntitySceneObject((char*) scene, (unsigned char*) slot, 1);
		}
		if (existing != NULL && gm_CheckEntityType((unsigned char*) existing) == 0) {
			ch_SetVisible(model, 0);
			*(int*) (model + 0x30) = -1;
			*(int*) (model + 0x2c) = -1;
		}
		else if (existing != NULL && gm_CheckEntityType((unsigned char*) existing) != 0) {
			*(int*) (model + 0x2c) = *(int*) ((char*) existing + 1);
			*(int*) (model + 0x30) = -1;
		}
		else {
			*(int*) (model + 0x30) = -1;
			*(int*) (model + 0x2c) = -1;
		}
		*(int*) (slot + 0x24) = 0;
		d3_SelectSceneContext(saved_mode, 1);
#endif
		break;
	case 0x15e:
	case 0x160:
		*(int*) (slot + 0x20) = 0xf;
		break;
	case 0x174:
	case 0x176:
		*(int*) (slot + 0x20) = 6;
		break;
	case 0x24b:
	case 0x256:
	case 0x266:
		*(int*) extra = 0;
		*(int*) (slot + 0x20) = 0;
		break;
	default:
		break;
	}

	if (*entry == 0x17 || *entry == 0x20 || *entry == 0x25) {
		*(int*) extra = 0;
	}
	return slot;
}

/* 0x1003544c */

/* Adds the quantity of the given object type to the resolved parent list
 * or accumulates it into an existing entry. Returns the
 * entry pointer (or the result of gm_AllocObjekt when a new entry was
 * created). */

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x100154f0 */
int gm_AddObjekt(int parent_entity_id, int object_type, int amount)
{
	char* object_list_head;
	void* dynamic_record;
	void* existing_or_matching_object;
	void* static_slot;

	if (object_type == 0) {
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 0xdf4, "gm_AddObjekt(): obj == ob_NULL", 1);
		return 0;
	}
	if (!gm_ResolveEntityById(&dynamic_record, &existing_or_matching_object, &static_slot, parent_entity_id)) {
		char buf[0x200];
		sprintf(buf, "gm_AddObjekt(): Parent not found. ObjProt:%i Menge:%i", object_type, amount);
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 0xdfd, buf, 8);
		return 0;
	}
	if (dynamic_record != 0) {
		object_list_head = (char*) dynamic_record + 0x5d;
	}
	else if (existing_or_matching_object != 0) {
		object_list_head = (char*) existing_or_matching_object + 0x14;
	}
	else if (static_slot != 0) {
		object_list_head = (char*) static_slot + 0x178;
	}
	else {
		return 0;
	}
	existing_or_matching_object = (void*) gm_QueryEntities(*(int*) object_list_head, 1, 0, object_type);
	if (existing_or_matching_object == 0) {
		return (int) gm_AllocObjekt(parent_entity_id, object_type, amount);
	}
	*(int*) ((char*) existing_or_matching_object + 0xe) += amount;
	return (int) existing_or_matching_object;
}
#else
/* ADDRESS: GOLDTL 0x005037c0 */
/* ADDRESS: GOLD 0x00500970 */
/* ADDRESS: GOLDDETL 0x004eeb40 */
/* ADDRESS: GOLDDE 0x00500970 */
int gm_AddObjekt(int parent_entity_id, int object_type, int amount)
{
	char* object_list_head;
	void* object_entry;
	void* dynamic_record;
	void* existing_object;
	void* static_slot;
	char buf[0x200];

	if (object_type == 0) {
		return 0;
	}
	if (!gm_ResolveEntityById(
			(void**) (&dynamic_record),
			(void**) (&existing_object),
			(void**) (&static_slot),
			parent_entity_id
		)) {
		sprintf(buf, "gm_AddObjekt(): Parent not found. ObjProt:%i Menge:%i", object_type, amount);
		return 0;
	}
	if (dynamic_record != 0) {
		object_list_head = (char*) dynamic_record + 0x5d;
	}
	else if (existing_object != 0) {
		object_list_head = (char*) existing_object + 0x14;
	}
	else if (static_slot != 0) {
		object_list_head = (char*) static_slot + 0x178;
	}
	else {
		return 0;
	}
	object_entry = gm_QueryEntities(*(int*) object_list_head, 1, 0, object_type);
	if (object_entry == 0) {
		return (int) gm_AllocObjekt(parent_entity_id, object_type, amount);
	}
	*(int*) ((char*) object_entry + 0xe) += amount;
	return (int) object_entry;
}

/* ADDRESS: GOLDDETL 0x004eec10 */
/* ADDRESS: GOLDDE 0x00500a40 */
int gm_SubObjekt(int a, int b, int c)
{
	char* list_head;
	void* exi;
	void* sta;
	OBJECT_INSTANCE* r;

	if (!gm_ResolveEntityById((void**) &a, (&exi), (&sta), a)) {
		return 0;
	}
	if (a != 0) {
		list_head = (char*) a + 0x5d;
	}
	else if (exi != 0) {
		list_head = (char*) exi + 0x14;
	}
	else if (sta != 0) {
		list_head = (char*) sta + 0x178;
	}
	else {
		return 0;
	}
	r = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) list_head, 1, 0, b);
	if (r == 0) {
		return 0;
	}
	if (r->quantity < c) {
		return 0;
	}
	r->quantity -= c;
	if (r->quantity <= 0) {
		gm_RemoveObjectByType((int) list_head, b);
	}
	return 1;
}
#endif /* !REBREW_SERVER */

/* Removes the quantity of the given object type from the resolved
 * parent entity.  When the entry's count drops to zero the entry is
 * removed from the list.  Returns 1 on success, 0 on failure. */

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x100155c0 */
int gm_SubObjekt(int parent_entity_id, int object_type, int amount)
{
	char* object_list_head;
	void* dynamic_record;
	void* existing_or_matching_object;
	void* static_slot;

	if (!gm_ResolveEntityById(&dynamic_record, &existing_or_matching_object, &static_slot, parent_entity_id)) {
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 0xe2d, "gm_SubObjekt(): Parent not found", 1);
		return 0;
	}
	if (dynamic_record != 0) {
		object_list_head = (char*) dynamic_record + 0x5d;
	}
	else if (existing_or_matching_object != 0) {
		object_list_head = (char*) existing_or_matching_object + 0x14;
	}
	else if (static_slot != 0) {
		object_list_head = (char*) static_slot + 0x178;
	}
	else {
		return 0;
	}
	existing_or_matching_object = (void*) gm_QueryEntities(*(int*) object_list_head, 1, 0, object_type);
	if (existing_or_matching_object == 0) {
		return 0;
	}
	if (*(int*) ((char*) existing_or_matching_object + 0xe) < amount) {
		return 0;
	}
	*(int*) ((char*) existing_or_matching_object + 0xe) -= amount;
	if (*(int*) ((char*) existing_or_matching_object + 0xe) <= 0) {
		gm_RemoveObjectByType((int) object_list_head, object_type);
	}
	return 1;
}
#endif

/* Like gm_SubObjekt but keeps the list entry alive: a missing entry is allocated with a negative
 * count instead of failing. Returns 1.
 *
 * The query result reuses `existing_or_matching_object`, not a separate `int r`, whose own frame
 * slot shifted the whole stack layout. Reusing the resolve output gives the target's slot
 * assignment (exi = [esp+0x18]) and its lazy `push esi` before the query call. The tail is one
 * merged `if (count == 0) remove;` + `return 1`, not an early `return 1` on the non-zero path. */

/* ADDRESS: GOLDDETL 0x004eecb0 */
/* ADDRESS: SERVERDE 0x10015660 */
/* ADDRESS: GOLDDE 0x00500ae0 */
int gm_SubObjectNoKill(int parent_entity_id, int object_type, int amount)
{
	char* object_list_head;
	void* existing_or_matching_object;
	void* dynamic_record;
	void* static_slot;

	if (!gm_ResolveEntityById(&dynamic_record, &existing_or_matching_object, &static_slot, parent_entity_id)) {
#if defined(REBREW_SERVER)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
			0xe5c,
			"gm_SubObjectNoKill(): Parent not found",
			1
		);
#endif
		return 0;
	}
	if (dynamic_record != 0) {
		object_list_head = (char*) dynamic_record + 0x5d;
	}
	else if (existing_or_matching_object != 0) {
		object_list_head = (char*) existing_or_matching_object + 0x14;
	}
	else if (static_slot != 0) {
		object_list_head = (char*) static_slot + 0x178;
	}
	else {
		return 0;
	}
	existing_or_matching_object = (void*) gm_QueryEntities(*(int*) object_list_head, 1, 0, object_type);
	if (existing_or_matching_object == 0) {
		existing_or_matching_object = (void*) gm_AllocObjekt(parent_entity_id, object_type, 1);
		*(int*) ((char*) existing_or_matching_object + 0xe) = 0;
	}
	*(int*) ((char*) existing_or_matching_object + 0xe) -= amount;
	if (*(int*) ((char*) existing_or_matching_object + 0xe) == 0) {
		gm_RemoveObjectByType((int) object_list_head, object_type);
	}
	return 1;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDDETL 0x004eed60 */
/* ADDRESS: GOLDDE 0x00500b90 */
int gm_CollectTradeItemsByKind(unsigned char* p)
{
	GM_RECIPE_ENTRY* r;
	int i;
	int j;

	if (((void*) lpObjektePROT) == 0) {
		return 1;
	}
	r = 0;
	for (i = 0; i < 37; i++) {
		if (gm_RecipeTable[i].k == *p) {
			r = &gm_RecipeTable[i];
			break;
		}
	}
	if (r == 0) {
		return 1;
	}
	gm_CollectedTradeItemCount = 0;
	for (j = 0; j < 10; j++) {
		if (r->ids[j] != 0) {
			spiel_DiplomacyRecords.gm_CollectedTradeItemIds[gm_CollectedTradeItemCount++] = r->ids[j];
		}
	}
	return 0;
}

/* Collects the town buildings that stock itemId into ai_SupplyCandidates and
 * sorts them by descending season-price score. */
/* ADDRESS: GOLDTL 0x00503a70 */
/* ADDRESS: GOLDDETL 0x004eedf0 */
/* ADDRESS: GOLDDE 0x00500c20 */
/* ADDRESS: GOLD 0x00500c20 */
int gm_CollectItemSuppliers(int itemId)
{
	unsigned char* p;
	char* holder;
	char* slot;
	char* building;
	register int direct;
	int limit;
	int i;
	int j;
	AI_SUPPLY_CANDIDATE tmp;

	if (gm_QueryBaseRegistry.lpGebaeudePROT == 0) {
		return 1;
	}
	gm_SellerTotal = 0;
	p = spiel_BuildingStateData.lpGebaeudeINST;
	for (i = 0; i < 0x58; i++) {
		if (*p != 0) {
			gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].entity = 0;
			gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].holder_slot = 0;
			gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].has_lager_stock = 0;
			direct = 0;
			if ((char*) p == gm_MarketEntity) {
				holder = gm_FindCityItemHolder(itemId);
				if (holder != 0 && (slot = (char*) gm_QueryEntities(*(int*) (holder + 0x14), 1, 0, itemId)) != 0) {
					gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].entity = (char*) p;
					gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].holder = (int) holder;
					gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].holder_slot = (int) slot;
					limit = gm_GetMsgField(holder, slot) -
							((unsigned int) (gm_GetStorageSlotCapacity(holder, *(unsigned short*) slot) *
											 *(int*) (slot + 0x1c)) >>
							 2);
					gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].limit = limit;
					gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].limit =
						gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].limit < 0
							? 0
							: gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].limit;
					direct = 1;
				}
			}
			else {
				building = (char*) gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0xff);
				if (building != 0 && gm_QueryEntities(*(int*) (building + 0x14), 1, 0, itemId) != 0) {
					gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].entity = (char*) p;
					gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].has_lager_stock = 1;
					direct = 1;
				}
				holder = (char*) gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x2a);
				if (holder != 0 && (slot = (char*) gm_QueryEntities(*(int*) (holder + 0x14), 1, 0, itemId)) != 0) {
					gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].entity = (char*) p;
					gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].holder = (int) holder;
					gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].holder_slot = (int) slot;
					limit = gm_GetMsgField(holder, slot) -
							((unsigned int) (gm_GetStorageSlotCapacity(holder, *(unsigned short*) slot) *
											 *(int*) (slot + 0x1c)) >>
							 2);
					gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].limit = limit;
					gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].limit =
						gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].limit < 0
							? 0
							: gm_TradeCoreData.ai_SupplyCandidates[gm_SellerTotal].limit;
					direct = 1;
				}
			}
			if (direct) {
				gm_SellerTotal++;
			}
		}
		p += 0xa9;
	}
	for (i = 0; i < gm_SellerTotal; i++) {
		gm_TradeCoreData.ai_SupplyCandidates[i].score =
			gm_GetSeasonPrice(itemId, gm_ActiveTownIndex) *
			*(float*) (gm_TradeCoreData.ai_SupplyCandidates[i].entity + 0x49);
	}
	for (i = 0; i < gm_SellerTotal; i++) {
		for (j = i + 1; j < gm_SellerTotal; j++) {
			if (gm_TradeCoreData.ai_SupplyCandidates[j].score > gm_TradeCoreData.ai_SupplyCandidates[i].score) {
				tmp = gm_TradeCoreData.ai_SupplyCandidates[i];
				gm_TradeCoreData.ai_SupplyCandidates[i] = gm_TradeCoreData.ai_SupplyCandidates[j];
				gm_TradeCoreData.ai_SupplyCandidates[j] = tmp;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004ef090 */
/* ADDRESS: GOLDDE 0x00500ec0 */
char* gm_FindCityItemHolder(int who)
{
	char* list[8];
	int i;

	if (gm_MarketEntity == 0) {
		return 0;
	}
	list[0] = (char*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, 0x92);
	list[1] = (char*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, 0x93);
	list[2] = (char*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, 0x94);
	list[3] = (char*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, 0x95);
	list[4] = (char*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, 0x96);
	list[5] = (char*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, 0x97);
	list[6] = (char*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, 0x2db);
	list[7] = 0;
	for (i = 0; list[i] != 0; i++) {
		if (gm_QueryEntities(*(int*) (list[i] + 0x14), 2, 6, 0, who) != 0) {
			return (char*) gm_QueryEntities(*(int*) (list[i] + 0x14), 1, 0, 0x116);
		}
	}
	return 0;
}
#else

/* Client-only tavern and owner lookups (discarded). */

char* gm_FindTavernServing(int item)
{
	char* list[8];
	int i;

	if (gm_MarketEntity == 0) {
		return 0;
	}
	list[0] = (char*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, 0x92);
	list[1] = (char*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, 0x93);
	list[2] = (char*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, 0x94);
	list[3] = (char*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, 0x95);
	list[4] = (char*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, 0x96);
	list[5] = (char*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, 0x97);
	list[6] = (char*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, 0x2db);
	list[7] = 0;
	for (i = 0; list[i] != 0; i++) {
		if (gm_QueryEntities(*(int*) (list[i] + 0x14), 2, 6, 0, item) != 0) {
			return (char*) gm_QueryEntities(*(int*) (list[i] + 0x14), 1, 0, 0x116);
		}
	}
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 2513, "gm_FindTavernServing(): no tavern found", 1);
	return 0;
}
#endif

/* ADDRESS: GOLDDETL 0x004ef1d0 */
/* ADDRESS: GOLDDE 0x00501000 */
void* gm_FindKind47ByOwner(int owner)
{
	void* entry;

	entry = gm_StartFilteredEntitySearch(1, 0, 0x47);
	if (entry == 0) {
		return 0;
	}
	do {
		if (*(int*) ((char*) entry + 0x65) == owner) {
			return entry;
		}
		entry = gm_FindNextFilteredEntity();
	} while (entry != 0);
	return 0;
}

/* Scans the entity array for the next entity matching the active filter state (set up by
 * gm_StartFilteredEntitySearch). Advances the search cursor, counts inspected candidates, and
 * returns the first match or NULL once the array is exhausted.
 *
 * Byte-identical to the reference apart from relocations. The match depends on:
 *   - `match` and `end` are set before the two entry guards, which gives the reference's prologue
 *     (`push esi; xor cl,cl; lea esi,[eax+0xa900]`).
 *   - No `return` inside the pre-scan cursor loops. A return in the no-flag advance loop made msvc6
 *     merge every `return 0` into one far block; without it each entry guard keeps its own inline
 *     `xor eax,eax; pop esi; ret`, as in the reference.
 *   - Both pre-scan loops walk gm_FilterCursor itself, and the local is read from it afterwards.
 *     With a local cursor msvc6 hoisted the global load above the flag test and threaded the
 *     flag-49 loop's exit.
 *   - The scan loop is `while (match == 0)`, so its back edge is the reference's `test cl,cl; je
 *     top` with the epilogue duplicated after it.
 *   - Each filter mismatch is its own `else { match = 0; goto counted; }`. msvc6 cross-jumps the
 *     four copies into one out-of-line block, as in the reference; a shared `no_match:` label kept
 *     the block inline after the last filter.
 *   - The advance loop's odd `while (*list_head == 0 || 1)` head is load-bearing: `for (;;)` and a
 *     do/while both change the object. */

/* ADDRESS: GOLDDETL 0x004ef200 */
/* ADDRESS: SERVERDE 0x10015710 */
/* ADDRESS: GOLDDE 0x00501030 */
void* gm_FindNextFilteredEntity(void)
{
	unsigned char* list_head;
	unsigned char* end;
	unsigned char match;

	match = 0;
	end = (unsigned char*) spiel_BuildingStateData.lpGebaeudeINST + 0xa900;
	if (((char*) gm_QueryBaseRegistry.lpGebaeudePROT) == 0) {
		return 0;
	}
	if (gm_FilterSearchCount > 0x100) {
		return 0;
	}
	if (gm_FilterAtStart != 0) {
		gm_FilterAtStart = 0;
		while (gm_FilterCursor < end) {
			if (*gm_FilterCursor != 0) {
				break;
			}
			gm_FilterCursor += 0xa9;
		}
	}
	else {
		do {
			gm_FilterCursor += 0xa9;
		} while (gm_FilterCursor < end && *gm_FilterCursor == 0);
	}
	list_head = gm_FilterCursor;
	if (list_head >= end) {
		return 0;
	}
	while (match == 0) {
		if (gm_FilterAllowAny != 0) {
			match = 1;
		}
		if (gm_FilterBuildingType != 0xff) {
			if (*list_head == gm_FilterBuildingType) {
				match = 1;
			}
			else {
				match = 0;
				goto counted;
			}
		}
		if (gm_FilterBuildingId != -1) {
			if (*(int*) (list_head + 1) == gm_FilterBuildingId) {
				match = 1;
			}
			else {
				match = 0;
				goto counted;
			}
		}
		if (gm_FilterOwnerSlot != 0x7fff) {
			if (*(short*) (list_head + 0x25) == gm_FilterOwnerSlot) {
				match = 1;
			}
			else {
				match = 0;
				goto counted;
			}
		}
		if (gm_FilterBuildingSlot != 0x7fff) {
			if (*(short*) (list_head + 0x27) == gm_FilterBuildingSlot) {
				match = 1;
			}
			else {
				match = 0;
				goto counted;
			}
		}
		if (gm_FilterBuildingCategory != 0xff) {
			match =
				(*(unsigned char*) ((char*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + *list_head +
									*list_head * 588) == gm_FilterBuildingCategory);
		}
	counted:
		gm_FilterSearchCount++;
		if (match == 0) {
			while (*list_head == 0 || 1) {
				list_head += 0xa9;
				gm_FilterCursor = list_head;
				if (list_head >= end) {
					break;
				}
				if (*list_head != 0) {
					break;
				}
			}
		}
		if (list_head >= end) {
			break;
		}
	}
	if (match == 0) {
		gm_FilterCursor = 0;
		list_head = 0;
	}
	return list_head;
}
#pragma intrinsic(memcpy, memset, strcpy)
/* Initializes the filter state from a list of (type, value) vararg pairs.
 * Tags 0 and 1 select building type and ID. Tag 2 copies text.
 * Tags 3 through 5 select owner slot, linked slot and prototype category. Tag 6 allows any.
 * Returns the first filtered entity. */
/* ADDRESS: GOLDDETL 0x004ef360 */
/* ADDRESS: SERVERDE 0x10015870 */
/* ADDRESS: GOLDDE 0x00501190 */
unsigned short* gm_StartFilteredEntitySearch(int arg_count, ...)
{
	int* arg_ptr;
	int i;

	if (((char*) gm_QueryBaseRegistry.lpGebaeudePROT) == 0) {
		return (unsigned short*) 0;
	}

	gm_FilterBuildingType = 0xff;
	gm_FilterBuildingId = -1;
	gm_FilterTextDest = 0;
	gm_FilterOwnerSlot = 0x7fff;
	gm_FilterBuildingSlot = 0x7fff;
	gm_FilterBuildingCategory = 0xff;
	gm_FilterAtStart = 1;
	gm_FilterSearchCount = 0;
	gm_FilterAllowAny = 0;

	if (arg_count > 0) {
		arg_ptr = &arg_count;

		for (i = arg_count; i > 0; i--) {
			unsigned char ftype;

			arg_ptr++;
			ftype = *(unsigned char*) arg_ptr;
			switch (ftype) {
			case 0:
				gm_FilterBuildingType = *(char*) (arg_ptr + 1);
				arg_ptr++;
				break;
			case 1:
				gm_FilterBuildingId = *(arg_ptr + 1);
				arg_ptr++;
				break;
			case 2:
				arg_ptr++;
				strcpy((char*) gm_FilterTextDest, *(char**) arg_ptr);
				break;
			case 3:
				gm_FilterOwnerSlot = *(short*) (arg_ptr + 1);
				arg_ptr++;
				break;
			case 4:
				gm_FilterBuildingSlot = *(short*) (arg_ptr + 1);
				arg_ptr++;
				break;
			case 5:
				gm_FilterBuildingCategory = *(char*) (arg_ptr + 1);
				arg_ptr++;
				break;
			case 6:
				gm_FilterAllowAny = 1;
				break;
			default:
				break;
			}
		}
	}

	gm_FilterCursor = spiel_BuildingStateData.lpGebaeudeINST;
	return (unsigned short*) gm_FindNextFilteredEntity();
}
/* ADDRESS: GOLDDETL 0x004ef480 */
/* ADDRESS: SERVERDE 0x10015990 */
/* ADDRESS: GOLDDE 0x005012b0 */
char* gm_SearchStruct(void)
{
	EntityQueryRecord* entity_cursor;
	EntityQueryRecord* end;
	entity_cursor = (EntityQueryRecord*) spiel_BuildingStateData.lpGebaeudeINST;
	end = entity_cursor + 0x100;
	while (entity_cursor < end) {
		if (entity_cursor->type == 0) {
			break;
		}
		entity_cursor++;
	}
	if (entity_cursor < end) {
		return (char*) entity_cursor;
	}
	return 0;
}

/* Cleans up a building entity. Frees all contained entities
 * (workers, inventory, production slots) and resets the
 * building to an empty state. */

/* g_entity_records: base of entity array, stride 0x21c (0x87 dwords), 768 entries */

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x100159c0 */
int gm_FreeGebaeude(unsigned char* building)
{
	int* entity_scan;

	if (building == (unsigned char*) 0) {
		return -1;
	}
	if (*building == 0) {
		return -2;
	}
	switch (*building) {
	case 0x1e:
		if (*(void**) (building + 0x71) != (void*) 0) {
			m_FreeTracked(*(void**) (building + 0x71));
			*(int*) (building + 0x71) = 0;
		}
		*(int*) (building + 0x71) = 0;
		goto cleanup_loop;
	case 0x48:
	case 0x49:
	case 0x4a:
		d3sm_Destroy(*(char**) (building + 0x65));
		break;
	case 0x4b:
	case 0x4c:
	case 0x4d:
		m_FreeTracked(*(void**) (building + 0x65));
		break;
	default:
		goto cleanup_loop;
	}
	*(int*) (building + 0x65) = 0;
cleanup_loop:
	entity_scan = (int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x16c);
	do {
		if ((unsigned char*) entity_scan[1] == building) {
			entity_scan[1] = 0;
		}
		if ((unsigned char*) *entity_scan == building) {
			*entity_scan = 0;
		}
		entity_scan = entity_scan + 0x87;
	} while ((int) entity_scan < (int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x16c + 0x65400));
	if (*(int*) (building + 0x5d) != 0) {
		gm_FreeObjectListRecursive((LinkedNode**) (building + 0x5d));
	}
	*building = 0;
	return 0;
}
#else

/* ADDRESS: GOLDDETL 0x004ef4b0 */
/* ADDRESS: GOLDDE 0x005012e0 */
int gm_FreeGebaeude(unsigned char* o)
{
	int i;

	if (o == 0) {
		return -1;
	}
	if (*o == 0) {
		return -2;
	}
	if (*(unsigned short*) (o + 0x27) != 0xffff &&
		(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[*(unsigned short*) (o + 0x27)]
			   .entity_type) == 6) {
		hp_RemoveProdEntry(*(int*) (o + 1));
	}
	switch (*o) {
	case 0x1e:
		if (*(void**) (o + 0x71) != 0) {
			m_FreeTracked(*(void**) (o + 0x71));
			*(void**) (o + 0x71) = 0;
		}
		*(void**) (o + 0x71) = 0;
		break;
	case 0x48:
	case 0x49:
	case 0x4a:
		gv_FreeFieldAllocs(*(int**) (o + 0x65));
		*(void**) (o + 0x65) = 0;
		break;
	case 0x4b:
	case 0x4c:
	case 0x4d:
		m_FreeTracked(*(void**) (o + 0x65));
		*(void**) (o + 0x65) = 0;
		break;
	}
	for (i = 0; i < 768; i++) {
		if ((*(unsigned char**) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].ptr_170) ==
			o) {
			(*(unsigned char**) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].ptr_170) = 0;
		}
		if ((*(unsigned char**) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].ptr_16c) ==
			o) {
			(*(unsigned char**) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].ptr_16c) = 0;
		}
	}
	if (*(char**) (o + 0x5d) != 0) {
		gm_FreeObjectListRecursive((struct LinkedNode**) (o + 0x5d));
	}
	*o = 0;
	return 0;
}

/* ADDRESS: GOLDDETL 0x004ef5d0 */
/* ADDRESS: GOLDDE 0x00501400 */
void gm_InitBuildingStartingGoods(BUILDING_RECORD* e)
{
	OBJECT_INSTANCE* o;
	int i;
	int j;

	for (i = 0; i < 37; i++) {
		if (e->type.u8 == gm_RecipeTable[i].k) {
			o = (OBJECT_INSTANCE*) gm_QueryEntities(e->object_list_head.s32, 2, 6, 0, 0xff);
			if (o == 0) {
				o = (OBJECT_INSTANCE*) gm_AllocObjekt(e->entity_id.s32, 0xff, 1);
				if (o == 0) {
					continue;
				}
			}
			for (j = 0; j < 10; j++) {
				if (gm_RecipeTable[i].ids[j] != 0 && !gm_QueryEntities(o->children, 1, 0, gm_RecipeTable[i].ids[j])) {
					gm_AllocObjekt(o->entity_id.s32, gm_RecipeTable[i].ids[j], 2);
				}
			}
		}
	}
}
#endif /* !REBREW_SERVER */

#if defined(REBREW_SERVER)
/* Sets a building entity's default initial worker capacity, production slots, and storage based on building type. */

void gm_AllocBuildingDefaults(unsigned char* building)
{
	void* storage_container;
	int items_left;
	unsigned short* id_cursor;
	unsigned char* default_ids;

	default_ids = (unsigned char*) gm_DefaultBuildingItems[0].object_ids;
	do {
		if (*building == *(default_ids - 1)) {
			storage_container = gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0xff);
			if (storage_container != (void*) 0) {
				goto do_inner;
			}
			storage_container = gm_AllocObjekt(*(int*) (building + 1), 0xff, 1);
			if (storage_container != (void*) 0) {
			do_inner:
				items_left = 10;
				id_cursor = (unsigned short*) default_ids;
				do {
					if (*id_cursor != 0 &&
						gm_QueryEntities(*(int*) ((int) storage_container + 0x14), 1, 0, (unsigned int) *id_cursor) ==
							(void*) 0) {
						gm_AllocObjekt(*(int*) ((int) storage_container + 2), (unsigned int) *id_cursor, 2);
					}
					id_cursor = id_cursor + 1;
					items_left = items_left - 1;
				} while (items_left != 0);
			}
			else {
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
					0x107f,
					"gm_AllocGebaeude(): Missing potential....",
					1
				);
			}
		}
		default_ids = default_ids + 0x15;
	} while ((int) default_ids < (int) ((char*) gm_DefaultBuildingItems + 0x30a));
}
#endif

/* Sets worker limits for a building based on its type and
 * upgrade level. Reads from the building type table. */

/* ADDRESS: GOLDDETL 0x004ef680 */
/* ADDRESS: SERVERDE 0x10015b60 */
/* ADDRESS: GOLDDE 0x005014b0 */
void gm_SetBuildingWorkerLimits(unsigned char* building)
{
	unsigned char* entry;
	unsigned char* query_result;
	int type;

	type = building[0];
	entry = (unsigned char*) (((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + type + type * 588);
	query_result = (unsigned char*) gm_QueryEntities(*(int*) (building + 0x5d), 2, 0, 0x2a, 6);
	if (query_result != 0) {
		if (entry[0x23d] == 0 && entry[0x23e] == 0 && entry[0x23f] != 0) {
			query_result[0x1c] = entry[0x23f];
		}
		else {
			query_result[0x1c] = (unsigned char) (entry[0x23d] < 2 ? 2 : entry[0x23d]);
			query_result[0x1d] = (unsigned char) (entry[0x23e] < 2 ? 2 : entry[0x23e]);
		}
	}
	query_result = (unsigned char*) gm_QueryEntities(*(int*) (building + 0x5d), 2, 0, 0x116, 6);
	if (query_result != 0) {
		if (entry[0x23d] == 0 && entry[0x23e] == 0 && entry[0x23f] != 0) {
			query_result[0x1c] = entry[0x23f];
		}
	}
}

#if !defined(REBREW_SERVER)
#pragma optimize("y", off)
/* Client (GOLDTL) building allocator. Sibling of the server body in
 * Develop/DieGildeAddOn/game/spiel.c, which shares the field layout but not the
 * client's prototype-name selection. */
void gm_AssignBuildingResidents(char*, int);
#pragma pack(push, 1)
typedef struct {
	unsigned char unknown00[0x23];
	unsigned short components[0x40];
	unsigned char unknowna3[0x1aa];
} BuildingProto5043d0;

/* Building name table row: default name, then twelve instance names. */
typedef struct {
	char* name;
	char* unknown04;
	char* alias[12];
} BUILDING_NAME_ROW;

/* SIZE 0x38 */
/* Plot record allocated for type 0x1e. */
typedef struct {
	unsigned char unknown00[0xd];
	unsigned char owner;
	unsigned char unknown0e[6];
	int value;
} PlotRecord5043d0;

/* SIZE 0x18 */
#pragma pack(pop)
#else

#pragma optimize("y", off)
#endif
/* Allocates a building entity for a prototype type and owner slot and fills in
 * its type defaults: name, the object ids of its prototype record, its room
 * layout, the owner's position block and the per-type fields. */
/* ADDRESS: GOLDTL 0x005043d0 */
/* ADDRESS: GOLDDETL 0x004ef750 */
/* ADDRESS: GOLD 0x00501580 */
/* ADDRESS: GOLDDE 0x00501580 */
/* ADDRESS: SERVERDE 0x10015c30 */
char* gm_AllocGebaeude(unsigned char geb_type, unsigned short owner)
{
#if !defined(REBREW_SERVER)
	char tmp[0x100];
	char names[12][0x40];
	unsigned int type;
	BuildingProto5043d0* rec;
	BuildingProto5043d0* prototypes;
	BUILDING_RECORD* geb;
	unsigned short comp;
	char* obj;
	OBJECT_PROTOTYPE* proto;
	char* q;
	int i;
	int j;
	int n;
	int room_mode;

	prototypes = (BuildingProto5043d0*) gm_QueryBaseRegistry.lpGebaeudePROT;
	if (prototypes == 0) {
		return 0;
	}
	room_mode = 0;
	geb = (BUILDING_RECORD*) gm_SearchStruct();
	if (geb == 0) {
		return 0;
	}
	type = geb_type;
	rec = &prototypes[(unsigned char) type];
	geb->type.c = geb_type;
	{
		char buf[0x400];

		sprintf(buf, "----->GebID= %i GebProt= %i", gm_NextEntityId, (unsigned char) type);
	}
	geb->entity_id.s32 = gm_NextEntityId;
	gm_NextEntityId = gm_NextEntityId + 1;
	geb->owner_slot_index.u16 = owner;
	geb->slot_index.u16 = owner;
	geb->interior_object_id = 0;
	geb->f_2b = 0;
	geb->f_2f = 0;
	geb->object_list_head.s32 = 0;
	geb->scene_object.s32 = 0;
	geb->f_30 = 0;
	geb->ai_budget_allowance = 0x7d00;
	geb->wage_percent = 0x64;
	geb->work_intensity_level = 2;
	geb->goods_price_percent = 0x64;
	geb->trade_price_multiplier.s32 = 0x3f800000;
	geb->condition_percent.c = 0x64;
	geb->smoke_script_id = -1;
	if (owner != 0xffff) {
		if (((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[owner].entity_state == 6) {
			hp_AddProdSetting((char*) geb);
		}
	}
	memset(((char*) geb) + 0x99, 0, 0x10);
	geb->f_a5 = -1;
	geb->f_99 |= 1;
	{
		int fill_len = 0x30;
		char* fill_dst = ((char*) geb) + 0x65;

		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
		mov edi, fill_dst    ; edi = destination
		mov ebx, fill_len    ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short fill_end   ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	fill_end:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
	}
	n = 0;
	if (*((BUILDING_NAME_ROW*) &txt_TextTable.txt_TextEntries[TXT_BUILDING_NAMES])[(unsigned char) type].alias[0] !=
		0) {
		strcpy(
			((char*) geb) + 5,
			((BUILDING_NAME_ROW*) &txt_TextTable.txt_TextEntries[TXT_BUILDING_NAMES])[(unsigned char) type].name
		);
	}
	else {
		geb->name_first_byte.c = ""[0];
	}
	for (i = 0; i < 12; i++) {
		if (*((BUILDING_NAME_ROW*) &txt_TextTable.txt_TextEntries[TXT_BUILDING_NAMES])[(unsigned char) type].alias[i] ==
			0) {
			continue;
		}
		strcpy(
			tmp,
			((BUILDING_NAME_ROW*) &txt_TextTable.txt_TextEntries[TXT_BUILDING_NAMES])[(unsigned char) type].alias[i]
		);
		for (j = 0; j < 0x100; j++) {
			if (spiel_BuildingStateData.lpGebaeudeINST[j * 0xa9] != 0 &&
				strcmp(spiel_BuildingStateData.lpGebaeudeINST + j * 0xa9 + 5, tmp) == 0) {
				break;
			}
		}
		if (j < 0x100) {
			continue;
		}
		if (strlen(tmp) < 0x20) {
			strcpy(names[n++], tmp);
		}
		else {
			char msg[0x200];

			sprintf(msg, "Building name too long: %s", tmp);
		}
	}
	if (n != 0) {
		strcpy(((char*) geb) + 5, names[gm_RandomMod(n) & 0xffff]);
	}
	for (i = 0; i < 0x40; i++) {
		comp = rec->components[i];
		if (comp == 0) {
			break;
		}
		if (comp != 0xffff) {
			proto = &((OBJECT_PROTOTYPE*) lpObjektePROT)[comp & 0x7fff];
			/* NOLINTNEXTLINE(bugprone-branch-clone): the split test gives room_mode its native register. */
			if (proto->kind == 2) {
				room_mode = 1;
			}
			else if (proto->kind == 6) {
				room_mode = 1;
			}
			if ((comp & 0x8000) != 0) {
				/* One arm per kind: the compiler merges the two equal arms. */
				if (proto->kind != 2) {
					if (proto->kind != 6) {
						if (room_mode == 0) {
							gm_AllocObjekt(geb->entity_id.s32, comp & 0x7fff, 1);
						}
					}
					else {
						room_mode = 1;
						gm_AllocRaum((char*) geb, comp & 0x7fff);
					}
				}
				else {
					room_mode = 1;
					gm_AllocRaum((char*) geb, comp & 0x7fff);
				}
			}
		}
	}
	q = (char*) gm_QueryEntities(geb->object_list_head.s32, 1, 4, 2);
	while (q != 0) {
		if (*(unsigned short*) q != 0xfd) {
			geb->interior_object_id = *(unsigned short*) q;
			break;
		}
		q = gm_NextEntityQueryMatch();
	}
	q = (char*) gm_SetupEntityQuery((char*) geb);
	if (q != 0) {
		geb->interior_object_id = *(unsigned short*) q;
	}
	if (gm_CheckEntityType((char*) geb) != 0) {
		geb->f_30 = 0x1388;
	}
	switch ((unsigned char) type) {
	case 4:
	case 5:
	case 6:
	case 7:
		*(pos14_7f4c00*) (((char*) geb) + 0x69) = gm_ClockTimestampNow;
		if (owner != 0xffff) {
			geb->f_65.s32 = ((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[owner].entity_id;
		}
		else {
			geb->f_65.s32 = -1;
		}
		break;
	case 0x14:
	case 0x15:
	case 0x16:
		obj = gm_AllocObjekt(geb->entity_id.s32, 0x1b5, 1);
		if (obj != 0) {
			obj[0x22] = 0;
			obj[0x1c] = -1;
			obj[0x1d] = -1;
			*(int*) (obj + 0x1e) = -1;
		}
		break;
	case 0x47:
		geb->f_30 = 0x13880;
		break;
	case 0x1e:
		geb->plant_map.s32 = (int) m_alloc(0x600, "f3_gm:PlantMap");
		for (i = 0; i < 0x40; i++) {
			(*(PlotRecord5043d0**) (((char*) geb) + 0x71))[i].owner = 0xff;
			(*(PlotRecord5043d0**) (((char*) geb) + 0x71))[i].value = 0;
		}
	case 0x1f:
	case 0x20:
		geb->f_30 = 0x64;
		geb->trade_price_multiplier.s32 = 0x3f4ccccd;
		break;
	case 0x35:
	case 0x36:
	case 0x37:
		geb->f_65.s32 = 0;
		geb->f_69.u16 = 0;
		*(unsigned short*) (((char*) geb) + 0x6b) = 0;
		geb->exchange_fee_percent = 0;
		break;
	case 0xb:
	case 0xc:
	case 0xd:
		geb->f_65.s32 = -1;
		break;
	case 0xe:
	case 0xf:
	case 0x10:
		geb->f_65.s32 = 0xa;
		geb->f_69.s32 = 3;
		geb->exchange_fee_percent = 5;
		break;
	case 0x48:
	case 0x49:
	case 0x4a:
		geb->f_65.s32 = (int) gv_AllocGraveyardField((char*) geb);
		gm_AssignBuildingResidents((char*) geb, 3);
		break;
	case 0x4b:
	case 0x4c:
	case 0x4d:
		obj = m_alloc(0x3c, "AHM_INFO");
		geb->f_65.s32 = (int) obj;
		*(int*) obj = -1;
		break;
	default:
		break;
	}
	if (geb->type.c == 0x26) {
		geb->interior_object_id = 0x10e;
	}
	gm_SetBuildingWorkerLimits((char*) geb);
	gm_GetBuildingTypeCategory((unsigned char) geb->type.c);
	gm_InitBuildingStartingGoods(geb);
	return (char*) geb;
#else
	char* geb;
	int count;
	/* 0x410-byte locals block: 0x400 log buffer + 4 pointer/int slots. */
	/* SIZE 0x410 */
	struct {
		char msg[0x400];
		char* dest;
		int type_id;
		char* record;
		int flag;
	} s;

	if (((char*) gm_QueryBaseRegistry.lpGebaeudePROT) == 0) {
		return NULL;
	}
	s.flag = 0;
	geb = (char*) gm_SearchStruct();
	if (geb == NULL) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
			0x10cb,
			"gm_AllocGebaeude(): geb overflow HELP !!!!!!",
			1
		);
		return NULL;
	}
	{
		char* rec;
		int nid;
		rec = ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + (unsigned char) geb_type * 0x24d;
		geb[0] = (char) geb_type;
		s.type_id = (unsigned char) geb_type;
		/* The named global, not `*(int*) 0x10030b6c`: a literal address may
		 * alias the address-taken `s`, which pins the load behind the
		 * `s.type_id` store and makes `nid` a coloured candidate.  Through the
		 * symbol the load is forwarded into the call as a scratch temporary,
		 * scheduled first, and every later scratch register (the two
		 * `lea r,[ebp-0x410]`, the counter loads) lands on the reference's.
		 * The `geb + 1` store keeps the literal: the symbol there swaps the
		 * base/index operands of the 0x600 table fill. */
		nid = gm_NextEntityId;
		s.record = rec;
		sprintf(s.msg, "----->GebID= %i GebProt= %i", nid, s.type_id);
	}
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 0x10d8, s.msg, 8);
	*(int*) (geb + 1) = gm_NextEntityId;
	gm_NextEntityId = gm_NextEntityId + 1;
	*(unsigned short*) (geb + 0x25) = (unsigned short) owner;
	*(unsigned short*) (geb + 0x27) = (unsigned short) owner;
	*(int*) (geb + 0x3d) = 0x64;
	*(int*) (geb + 0x45) = 0x64;
	geb[0x5c] = 0x64;
	*(unsigned short*) (geb + 0x29) = 0;
	*(int*) (geb + 0x2b) = 0;
	geb[0x2f] = 0;
	*(int*) (geb + 0x5d) = 0;
	*(int*) (geb + 0x61) = 0;
	*(int*) (geb + 0x30) = 0;
	*(int*) (geb + 0x39) = 0x7d00;
	*(int*) (geb + 0x41) = 2;
	*(int*) (geb + 0x49) = 0x3f800000;
	*(int*) (geb + 0x95) = -1;
	memset(geb + 0x99, 0, 0x10);
	*(int*) (geb + 0xa5) = -1;
	*(int*) (geb + 0x99) |= 1;
	/* target: mov [ebp+8],0x30; lea eax,[esi+0x65]; mov [ebp-0x10],eax; stos */
	count = 0x30;
	s.dest = geb + 0x65;
	/* The original's fill here is the 24-byte hand-written block-fill prelude (archived
	 * docs/msvc6-allocator.md Finding 19); no msvc6 C memset spelling emits it. Reproduced with
	 * ordinary named operands. */
#ifdef REBREW_SERVER
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, s.dest      ; edi = destination
		mov ebx, count       ; ebx = byte count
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
#else
	memset(s.dest, 0, count);
#endif
	/* The full-width count reuses the dead input argument slot. */
	{
		/* The target walks a pointer (`lea edi,[record+0x23]`, `add edi,2` in the for-increment)
		 * instead of indexing by the counter, and increments the pointer AHEAD of the counter. Both
		 * increments have to be in the header, or the `continue` below skips the pointer. */
		unsigned short* rec;

		count = 0;
		rec = (unsigned short*) (s.record + 0x23);
		for (; count < 0x40; count++, rec++) {
			unsigned short comp = *rec;
			char* comp_rec;
			unsigned char comp_type;

			if (comp == 0) {
				break;
			}
			if (comp == 0xffff) {
				continue;
			}
			comp_rec = (char*) lpObjektePROT + (comp & 0x7fff) * 0x41;
			/* A volatile read is not folded into `[eax+ebx]`: the reference
			 * materialises the address (`mov ecx,eax; add ecx,ebx; mov cl,[ecx]`,
			 * 0x1001765d), and those 3 bytes push the loop's `je` to rel32. */
			comp_type = *(volatile unsigned char*) comp_rec;
			if (comp_type == 2 || comp_type == 6) {
				s.flag = 1;
			}
			if (comp & 0x8000) {
				if (comp_type == 2 || comp_type == 6) {
					/* the reference repeats the store here (0x1001769f) */
					s.flag = 1;
					gm_AllocRaum(geb, comp & 0x7fff);
				}
				else if (s.flag == 0) {
					gm_AllocObjekt(*(int*) (geb + 1), comp & 0x7fff, 1);
				}
			}
		}
	}
	{
		/* A register local: the reference never stores the query pointer. */
		unsigned short* q;

		q = gm_QueryEntities(*(int*) (geb + 0x5d), 1, 4, 2);
		while (q != NULL) {
			if (*q != 0xfd) {
				*(unsigned short*) (geb + 0x29) = *q;
				break;
			}
			q = (unsigned short*) gm_NextEntityQueryMatch();
		}
		q = gm_SetupEntityQuery((unsigned char*) geb);
		if (q != NULL) {
			*(unsigned short*) (geb + 0x29) = *q;
		}
	}
	if (gm_CheckEntityType((unsigned char*) geb) != 0) {
		*(int*) (geb + 0x30) = 0x1388;
	}
	/* building-type switch (jump table 0x10017890 / byte map 0x100178bc). */
	switch (s.type_id) {
	case 4:
	case 5:
	case 6:
	case 7:
		*(struct blk14*) (geb + 0x69) = *(struct blk14*) &(*(int*) (&gm_ClockTimestampNow));
		if ((unsigned short) owner != 0xffff) {
			*(int*) (geb + 0x65) =
				*(int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 4 + (unsigned short) owner * 0x21c);
		}
		else {
			*(int*) (geb + 0x65) = -1;
		}
		break;
	case 0x14:
	case 0x15:
	case 0x16: {
		/* The reference keeps this pointer in a register: it is never stored, and the four field
		 * stores issue from the same register with no reload between them. A local whose address is
		 * never taken cannot be aliased by a store through itself; an address-taken struct member
		 * can, so the previous `s.record` spelling reloaded [ebp-8] three times. */
		char* rec = (char*) gm_AllocObjekt(*(int*) (geb + 1), 0x1b5, 1);
		if (rec != NULL) {
			rec[0x22] = 0;
			rec[0x1c] = (char) -1;
			rec[0x1d] = (char) -1;
			*(int*) (rec + 0x1e) = -1;
		}
	} break;
	case 0x47:
		*(int*) (geb + 0x30) = 0x13880;
		break;
	case 0x1e:
		/* Reload the allocation for each store because the byte field may alias the pointer. */
		*(int*) (geb + 0x71) = (int) m_alloc(0x600, "f3_gm:PlantMap");
		/* 0x40 entries of 0x18 bytes, indexed: c2 strength-reduces the index
		 * and emits the reference's `[eax+edx-0xb]` operand order. */
		for (count = 0; count < 0x40; count++) {
#if defined(REBREW_SERVERDE)
			*(char*) (0xd + count * 0x18 + *(unsigned int*) (geb + 0x71)) = (char) 0xff;
			*(int*) (0x14 + count * 0x18 + *(unsigned int*) (geb + 0x71)) = 0;
#else
			*((char*) *(int*) (geb + 0x71) + count * 0x18 + 0xd) = (char) 0xff;
			*(int*) ((char*) *(int*) (geb + 0x71) + count * 0x18 + 0x14) = 0;
#endif
		}
		/* fall through into 0x1f/0x20 stores */
	case 0x1f:
	case 0x20:
		*(int*) (geb + 0x30) = 0x64;
		*(int*) (geb + 0x49) = 0x3f4ccccd;
		break;
	case 0x35:
	case 0x36:
	case 0x37:
		*(int*) (geb + 0x65) = 0;
		*(unsigned short*) (geb + 0x69) = 0;
		*(unsigned short*) (geb + 0x6b) = 0;
		*(int*) (geb + 0x6d) = 0;
		break;
	case 0xb:
	case 0xc:
	case 0xd:
		*(int*) (geb + 0x65) = -1;
		break;
	case 0xe:
	case 0xf:
	case 0x10:
		*(int*) (geb + 0x65) = 0xa;
		*(int*) (geb + 0x69) = 3;
		*(int*) (geb + 0x6d) = 5;
		break;
	case 0x48:
	case 0x49:
	case 0x4a:
		*(int*) (geb + 0x65) = gv_AllocGraveyardField(geb);
		gv_SpawnEntities(geb, 3);
		break;
	case 0x4b:
	case 0x4c:
	case 0x4d: {
		char* rec = (char*) m_alloc(0x3c, "AHM_INFO");
		*(int*) (geb + 0x65) = (int) rec;
		*(int*) rec = -1;
	} break;
	}
	if (geb[0] == 0x26) {
		*(unsigned short*) (geb + 0x29) = 0x10e;
	}
	gm_SetBuildingWorkerLimits((unsigned char*) geb);
	gm_GetBuildingTypeCategory((unsigned char) geb[0]);
	gm_AllocBuildingDefaults((unsigned char*) geb);
	return geb;
#endif /* !REBREW_SERVER */
}
#pragma optimize("", on)
#if defined(REBREW_SERVER)
#include "building_prototype.h"
#include "object_prototype.h"
#endif
/* ADDRESS: GOLDTL 0x005049a0 */
/* ADDRESS: GOLDDETL 0x004efd20 */
void* gm_FindBuildingPrimarySlot(unsigned char* building)
{
	BUILDING_PROTOTYPE* type;
	unsigned short* slot;
	void* found;
	int category;
	int item;
	int i;

	found = 0;
	category = gm_GetBuildingTypeCategory(building[0]);
	type = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[building[0]];
	if (category != 1 && category != 7 && category != 8) {
		if (category == 4) {
			return gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, 0xf7);
		}
		if (gm_CheckEntityType(building) != 0) {
			return gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, 0xfd);
		}
		slot = type->components;
		for (i = 0; i < 0x40; i++, slot++) {
			if (*slot != 0xffff) {
				item = *slot & 0x7fff;
				if (((OBJECT_PROTOTYPE*) lpObjektePROT)[item].kind == 2 && item != 0xfd) {
					found = gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, item);
					break;
				}
			}
		}
		return found;
	}

	if (type->category == 0x1d) {
		found = gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, 0x205);
	}
	else if (type->category == 0x16) {
		found = gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, 0x12e);
	}
	else if (type->category == 4) {
		found = gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, 0x54);
	}
	else if (type->category == 0x1f) {
		found = gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, 0xfd);
	}
	if (found == 0) {
		slot = type->components;
		for (i = 0; i < 0x40; i++, slot++) {
			if (*slot != 0xffff) {
				item = *slot & 0x7fff;
				if (((OBJECT_PROTOTYPE*) lpObjektePROT)[item].kind == 2 && item != 0xfd) {
					return gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, item);
				}
			}
		}
	}
	return found;
}
#if defined(REBREW_SERVER)
#undef gm_QueryEntities
#undef lpObjektePROT
#endif

/* ADDRESS: GOLDDETL 0x004efeb0 */
/* ADDRESS: SERVERDE 0x10016040 */
/* ADDRESS: GOLDDE 0x00501ce0 */
unsigned short* gm_SetupEntityQuery(unsigned char* entity)
{
	char* type_entry;
	int result;
	unsigned short* query_cursor;

	gm_GetBuildingTypeCategory((int) *entity);
	type_entry = (char*) (((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + (unsigned int) *entity * 0x24d);
	result = gm_CheckEntityType(entity);
	if (result != 0) {
		return (unsigned short*) gm_QueryEntities(*(int*) (entity + 0x5d), 1, 0, 0xfd);
	}
	if (*type_entry == 4) {
		return (unsigned short*) gm_QueryEntities(*(int*) (entity + 0x5d), 1, 0, 0x54);
	}
	query_cursor = (unsigned short*) gm_QueryEntities(*(int*) (entity + 0x5d), 1, 4, 2);
	while (query_cursor != (unsigned short*) 0 && *query_cursor == 0xfd) {
		query_cursor = gm_NextEntityQueryMatch();
	}
	return query_cursor;
}

/* Maps a building type ID to its category (production, storage, service, etc.). */

/* ADDRESS: GOLDDETL 0x004eff50 */
/* ADDRESS: SERVERDE 0x100160e0 */
/* ADDRESS: GOLDDE 0x00501d80 */
int gm_GetBuildingTypeCategory(int building_type)
{
	switch (*(unsigned char*) (((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + building_type * 0x24d)) {
	case 0xb:
	case 0xc:
	case 0xd:
		return 2;
	case 0x13:
		return 7;
	case 4:
	case 5:
	case 9:
		return 8;
	case 8:
	case 0xe:
	case 0x12:
	case 0x14:
	case 0x15:
	case 0x16:
	case 0x1d:
	case 0x1f:
	case 0x20:
		return 1;
	case 1:
	case 3:
	case 6:
	case 0xf:
		return 3;
	case 7:
		return 4;
	case 0x17:
	case 0x18:
	case 0x19:
	case 0x1a:
		return 5;
	case 2:
	case 0x1e:
		return 6;
	case 0x21:
		return 9;
	default:
		return 0;
	}
}

#if !defined(REBREW_SERVER)
/* SIZE 0x10 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} Vec4;

/* ADDRESS: GOLDDETL 0x004f0010 */
/* ADDRESS: GOLDDE 0x00501e40 */
unsigned char* gm_FindNearestBuildingByKind(BUILDING_RECORD* me, int kind)
{
	float best_d;
	Vec4 a;
	Vec4 b;
	unsigned char* best;
	BUILDING_RECORD* e;
	unsigned char* rec;
	float dx;
	float dy;
	float dz;
	float d;

	best = 0;
	best_d = 1.0e8f;
	if (me == 0 || me->scene_object.p == 0) {
		return 0;
	}
	for (e = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 6); e != 0; e = gm_FindNextFilteredEntity()) {
		rec = (unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[e->type.u8];
		if (!gm_CheckEntityType((unsigned char*) e) && !gm_IsWarehouse((unsigned char*) e) && e->scene_object.p != 0 &&
			e != me && (((BUILDING_PROTOTYPE*) rec)->category) == kind) {
			d3_TransformPoint(e->scene_object.p, (float*) (e->scene_object.p + 0x4c), &a.x);
			d3_TransformPoint(me->scene_object.p, (float*) (me->scene_object.p + 0x4c), &b.x);
			dx = a.x - b.x;
			dy = a.y - b.y;
			dz = a.z - b.z;
			d = sqrt(dx * dx + dy * dy + dz * dz);
			if (d < best_d) {
				best_d = d;
				best = (unsigned char*) e;
			}
		}
	}
	return best;
}

/* ADDRESS: GOLDTL 0x00504db0 */
/* ADDRESS: GOLDDETL 0x004f0130 */
/* ADDRESS: GOLDDE 0x00501f60 */
unsigned char* gm_FindNearestEligibleEntity(unsigned char* self, int kind)
{
	float best;
	unsigned char* r;
	unsigned char* e;
	float* a;
	float* b;
	float dx;
	float dy;
	float dz;
	float d;

	best = 1e8f;
	r = 0;
	for (e = (unsigned char*) gm_StartFilteredEntitySearch(1, 6); e != 0; e = gm_FindNextFilteredEntity()) {
		if (gm_CheckEntityType(e) != 0) {
			continue;
		}
		if (gm_IsWarehouse(e) != 0) {
			continue;
		}
		a = ((BUILDING_RECORD*) e)->scene_object.fp;
		if (a == 0 || e == self || *e != kind || ((BUILDING_RECORD*) e)->slot_index.u16 != 0xffff) {
			continue;
		}
		b = *(float**) (self + 0x61);
		dx = a[0x13] - b[0x13];
		dy = a[0x14] - b[0x14];
		dz = a[0x15] - b[0x15];
		d = sqrt(dz * dz + dy * dy + dx * dx);
		if (d < best) {
			best = d;
			r = e;
		}
	}
	return r;
}
#else

/* Client-only: nearest free building of `kind` to `self` (discarded). */
unsigned char* gm_FindNearestOfKind(unsigned char* self, int kind)
{
	double sqrt(double x);
	int gm_IsWarehouse(unsigned char* building);
	float best;
	unsigned char* found;
	unsigned char* e;
	float* a;
	float* b;
	float dx;
	float dy;
	float dz;
	float d;

	best = 1e8f;
	found = 0;
	for (e = (unsigned char*) gm_StartFilteredEntitySearch(1, 6); e != 0; e = gm_FindNextFilteredEntity()) {
		if (gm_CheckEntityType(e) != 0 || gm_IsWarehouse(e) != 0) {
			continue;
		}
		a = *(float**) (e + 0x61);
		if (a == 0 || e == self || *e != kind || *(unsigned short*) (e + 0x27) != 0xffff) {
			continue;
		}
		b = *(float**) (self + 0x61);
		dx = a[0x13] - b[0x13];
		dy = a[0x14] - b[0x14];
		dz = a[0x15] - b[0x15];
		d = (float) sqrt(dz * dz + dy * dy + dx * dx);
		if (d < best) {
			best = d;
			found = e;
		}
	}
	return found;
}
#endif

/* Searches a specific entity table (type 0x67) for a matching
 * entry. Used for specialized entity lookups. */

/* ADDRESS: GOLDDETL 0x004f01f0 */
/* ADDRESS: SERVERDE 0x100161a0 */
/* ADDRESS: GOLDDE 0x00502020 */
void* gm_SearchTable67(int id)
{
	char* query_cursor;
	int i;

	i = 0;
	query_cursor = (char*) spiel_BuildingStateData.lpGebaeudeINST;
	for (; i < 256; i++, query_cursor += 0xa9) {
		if (*(char*) query_cursor == 0) {
			continue;
		}
		if (*(int*) (query_cursor + 1) != id) {
			continue;
		}
		return (void*) (spiel_BuildingStateData.lpGebaeudeINST + i * 0xa9);
	}
	return 0;
}

#if defined(REBREW_SERVER)
#endif
/* ADDRESS: GOLDDETL 0x004f0230 */
/* ADDRESS: GOLDDE 0x00502060 */
int gm_FindGebaeudePrototypeByName(const char* name)
{
	int i;

	for (i = 0; i < 0x58; i++) {
		if (strcmpi(name, (char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[i] + 1) == 0) {
			return i;
		}
	}
	return 0;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x00504ef0 */
/* ADDRESS: GOLDDETL 0x004f0270 */
/* ADDRESS: GOLDDE 0x005020a0 */
int gm_FindBuildingPrototypesByCategory(int type, int* out)
{
	int n;
	int i;

	n = 0;
	for (i = 0; i < 0x58; i++) {
		if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[i].category == type) {
			out[n] = i;
			n++;
		}
	}
	return n;
}

/* Location record: 0x24d-byte entries in the g_868050 table. */
typedef struct Loc {
	unsigned char kind; /* 0x000 */
	char pad1[0x0c];
	unsigned char xd;      /* 0x00d */
	char pad_e[0x158];     /* 0x00e..0x165 */
	unsigned char x166;    /* 0x166 */
	char pad167[0xbc];     /* 0x167..0x222 */
	unsigned char list[6]; /* 0x223 */
	char pad229[0x24];     /* 0x229..0x24c */
} Loc;

/* SIZE 0x24d */
/* ADDRESS: GOLDTL 0x00504f30 */
/* ADDRESS: GOLDDETL 0x004f02b0 */
unsigned int gm_CanBuildBuildingType(int buildingType, int playerIndex)
{
	Loc* rec;
	unsigned char* rb;
	int arr[8];
	int type;
	int slot;
	int loc;
	int n;
	int j;
	int i;
	int lvl;

	type = gm_GetBuildingTypeCategory(buildingType);
	rec = &((Loc*) gm_QueryBaseRegistry.lpGebaeudePROT)[buildingType];
	slot = gm_MapBuildingCatToGuildSlot(rec->kind);
	loc = gm_CheckStatLevel(playerIndex, slot);
	if (playerIndex == 0xffff) {
		return 0;
	}
	rb = (unsigned char*) ((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[playerIndex]);
	if (gm_AllEntitiesControllable != 0 && (rb[2] == 6 || rb[2] == 7)) {
		return 1;
	}
	if (type == 1) {
		for (i = 0; i < 6; i++) {
			if (rec->list[i] == 0) {
				break;
			}
			if (loc == rec->list[i]) {
				return 1;
			}
		}
		n = gm_FindBuildingPrototypesByCategory(rec->kind, arr);
		for (j = 0; j < n; j++) {
			rec = &((Loc*) gm_QueryBaseRegistry.lpGebaeudePROT)[arr[j]];
			for (i = 0; i < 6; i++) {
				if (rec->list[i] == 0) {
					break;
				}
				if (loc == rec->list[i]) {
					return 2;
				}
			}
		}
		return 0;
	}
	if (type == 2) {
		return 0;
	}
	if (type == 3) {
		if (rb[0x166] == 0x0f) {
			if (rec->kind == 1 || rec->kind == 0x0f || rec->kind == 6) {
				return 1;
			}
		}
		if (rb[0x166] == 0x0a && rec->kind == 3) {
			return 1;
		}
		return 0;
	}
	if (type == 7) {
		if (rec->kind == 0x13) {
			for (i = 0; i < 6; i++) {
				if (rec->list[i] == 0) {
					break;
				}
				if (loc == rec->list[i]) {
					return 1;
				}
			}
			n = gm_FindBuildingPrototypesByCategory(0x13, arr);
			for (j = 0; j < n; j++) {
				rec = &((Loc*) gm_QueryBaseRegistry.lpGebaeudePROT)[arr[j]];
				for (i = 0; i < 6; i++) {
					if (rec->list[i] == 0) {
						break;
					}
					if (loc == rec->list[i]) {
						return 2;
					}
				}
			}
		}
		return 0;
	}
	if (type == 4) {
		for (i = 0; i < 6; i++) {
			if (rec->list[i] == 0) {
				break;
			}
			if (loc == rec->list[i]) {
				return 1;
			}
		}
		return 0;
	}
	if (type == 6) {
		lvl = 0;
		switch (buildingType) {
		case 4:
			lvl = 1;
			break;
		case 5:
			lvl = 3;
			break;
		case 6:
		case 75:
		case 76:
		case 77:
			lvl = 4;
			break;
		case 7:
			lvl = 5;
			break;
		}
		return (rb[0x0d] < lvl) + 1;
	}
	if (type == 8) {
		for (i = 0; i < 6; i++) {
			if (rec->list[i] == 0) {
				break;
			}
			if (loc == rec->list[i]) {
				return 1;
			}
		}
		n = gm_FindBuildingPrototypesByCategory(rec->kind, arr);
		for (j = 0; j < n; j++) {
			rec = &((Loc*) gm_QueryBaseRegistry.lpGebaeudePROT)[arr[j]];
			for (i = 0; i < 6; i++) {
				if (rec->list[i] == 0) {
					break;
				}
				if (loc == rec->list[i]) {
					return 2;
				}
			}
		}
		return 0;
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x00505340 */
/* ADDRESS: GOLDDETL 0x004f06c0 */
/* ADDRESS: GOLDDE 0x005024f0 */
int gm_IsWarehouse(unsigned char* e)
{
	return ((char) ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*e].category) == 10;
}
#else

/* Client-only building-type queries (discarded). */

int gm_ListTypesOfKind(int kind, int* out)
{
	int n;
	int i;

	n = 0;
	for (i = 0; i < 0x58; i++) {
		if ((unsigned char) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT)[i * 0x24d] == kind) {
			out[n] = i;
			n++;
		}
	}
	return n;
}

int gm_IsWarehouse(unsigned char* building)
{
	return ((char*) gm_QueryBaseRegistry.lpGebaeudePROT)[*building * 0x24d] == 10;
}
#endif

/* Returns non-zero if an entity's type field matches the expected class. */

/* ADDRESS: GOLDDETL 0x004f06f0 */
/* ADDRESS: SERVERDE 0x100161e0 */
/* ADDRESS: GOLDDE 0x00502520 */
int gm_CheckEntityType(unsigned char* entity_ptr)
{
	char* type_entry;

	if (entity_ptr == NULL) {
		return 0;
	}
	type_entry = (char*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + (unsigned int) *entity_ptr * 0x24d;
	if (*type_entry == 0x0b || *type_entry == 0x0d || *type_entry == 0x0c || *type_entry == 0x10 ||
		*type_entry == 0x1c || *type_entry == 0x1d || *type_entry == 0x1f) {
		return 1;
	}
	return 0;
}

/* SIZE 0x8 */
typedef struct {
	int ware;
	int icon;
} WareIcon;

/* ADDRESS: GOLDDETL 0x004f0740 */
/* ADDRESS: GOLDDE 0x00502570 */
int gm_GetWareIconId(unsigned short* slot)
{
	WareIcon icons[55] = {{0x13, 1},     {0x54, 2},     {0x15, 4},     {0x18, 0xd},   {0x14, 9},     {0x16, 0x18},
						  {0x17, 0xf},   {0x37, 0},     {0x12, 0x19},  {9, 1},        {0xcf, 0x20},  {0xd6, 0x1b},
						  {0xdd, 0x1f},  {0x120, 0xa},  {0x12e, 0x1c}, {0x10e, 0x1d}, {0x110, 1},    {0x114, 0x1e},
						  {0x139, 0x1e}, {0x138, 1},    {0x137, 0x1d}, {0xf2, 0xe},   {0xe6, 0x21},  {0xe5, 0x21},
						  {0xf0, 0xb},   {0xf7, 0x1c},  {0xb7, 0x15},  {0xba, 0x1a},  {0xbb, 5},     {0x4d, 7},
						  {0x5c, 0x14},  {0x60, 0x12},  {0x65, 0x1a},  {0x145, 2},    {0x146, 0x15}, {0x14c, 0x16},
						  {0x74, 0x20},  {0x85, 0x20},  {0x118, 0x20}, {0x9b, 0x20},  {0xa5, 0x1c},  {0xf3, 0x22},
						  {0x205, 0x23}, {0x21b, 0x24}, {0x211, 0x25}, {0x276, 0x26}, {0x28a, 0x27}, {0x27f, 0x28},
						  {0x24b, 0x29}, {0x256, 0x2a}, {0x266, 9},    {0x2c, 0x20},  {0x2d, 0x20},  {0x33, 0x20},
						  {0, -1}};
	OBJECT_PROTOTYPE* w;
	int i;

	w = &((OBJECT_PROTOTYPE*) lpObjektePROT)[*slot];
	if (w->kind == 2 || w->kind == 6) {
		for (i = 0; icons[i].ware != 0; i++) {
			if (icons[i].ware == *slot) {
				return icons[i].icon + 0x60e;
			}
		}
	}
	return -1;
}
#if defined(REBREW_SERVER)
#undef lpObjektePROT

/* ADDRESS: SERVERDE 0x10016230 */
void gm_AssignBuildingOwner(unsigned char* building, unsigned short new_owner, unsigned int owner_slot)
{
	char building_class;
	unsigned short prev_owner;
	unsigned char* owner_building;
	int loop_count;
	unsigned short* obj_iter;
	char* type_entry;
	int owner_index;

	type_entry = ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + *building * 0x24d;
	*(unsigned short*) (building + 0x25) = new_owner;
	if (owner_slot != 0xffff) {
		prev_owner = *(unsigned short*) (building + 0x27);
		if ((prev_owner != 0xffff) && (PTR_10035A10(prev_owner) == (unsigned char**) building)) {
			PTR_10035A10(prev_owner) = 0;
		}
		*(unsigned short*) (building + 0x27) = (unsigned short) owner_slot;
		if (*type_entry == '\x02') {
			owner_building = (unsigned char*) PTR_10035A10(owner_slot & 0xffff);
			if ((owner_building == 0) || (*owner_building <= *building)) {
				PTR_10035A10(owner_slot & 0xffff) = (unsigned char**) building;
			}
		}
		owner_index = owner_slot;
		if (((BYTE_100358A2(owner_index) == '\x06') || (BYTE_100358A2(owner_index) == '\a')) &&
			(loop_count = (int) gm_FindEntityByOwner((int) building), loop_count != 0)) {
			*(unsigned char*) (loop_count + 0x165) = 0;
			*(unsigned int*) (loop_count + 0x1b4) = *(unsigned int*) (loop_count + 0x1b4) & 0xfffffffe;
			building_class = *type_entry;
			if ((building_class == '\x05') || (building_class == '\t')) {
				*(unsigned int*) (loop_count + 0x16c) = 0;
			}
		}
		loop_count = 0x5008;
		obj_iter = (unsigned short*) gm_QueryBaseRegistry.lpObjekteINST;
		do {
			if (((*(unsigned short*) obj_iter != 0) &&
				 (*(lpObjektePROT + *(unsigned short*) obj_iter * 0x41) == '\x1d')) &&
				(*(unsigned int*) ((unsigned char*) obj_iter + 0x1c) == *(unsigned int*) (building + 1))) {
				*(unsigned int*) ((unsigned char*) obj_iter + 0xa) = DWORD_100358A4(owner_index);
				if (*(unsigned int*) ((unsigned char*) obj_iter + 0x14) != 0) {
					*(unsigned int*) (*(unsigned int*) ((unsigned char*) obj_iter + 0x14) + 0xa) =
						DWORD_100358A4(owner_index);
				}
			}
			obj_iter = (unsigned short*) ((unsigned char*) obj_iter + 0x43);
			loop_count = loop_count - 1;
		} while (loop_count != 0);
	}
}
#else
/* Preserve the native compiler declaration order. */
/* clang-format off */
#include "object_prototype.h"
#include "building_prototype.h"
/* clang-format on */

#pragma pack(push, 1)
/* SIZE 0x65 */
typedef struct {
	unsigned char type;
	int key;
	char pad5[0x20];
	unsigned short owner;
	unsigned short slot;
	char pad29[0x38];
	int placed;
} Estate;

/* SIZE 0xe */
typedef struct {
	char pad0[0xa];
	int id;
} Link;

/* SIZE 0x1d0 */
typedef struct Model {
	char pad0[0x34];
	struct Model* body;
	char pad38[0x50];
	int res;
	char pad8c[0x98];
	struct Model** parts;
	char pad128[0xa4];
	int visible;
} Model;

/* SIZE 0x43 */
typedef struct {
	unsigned short kind;
	char pad2[8];
	int id;
	char pade[6];
	Link* link;
	char pad18[4];
	int key;
	char pad20[0x1b];
	Model* model;
	char pad3f[4];
} Obj;
#pragma pack(pop)

/* SIZE 0x21c */
typedef struct {
	char pad0[2];
	unsigned char type;
	char pad3;
	int id;
	char pad8[0x4c];
	int scene;
	char pad58[0x118];
	Estate* best;
	char pad174[0xa8];
} Entity;

/* SIZE 0x170 */
typedef struct {
	char pad0[0x165];
	char busy;
	char pad166[6];
	int task;
	char pad170[0x44];
	int flags;
} Figure;

void gm_UpdateResidenceOwnerDecor(unsigned char* building);
char* gm_FindBuildingOwner(int building);
int d3_GetContextIndex(int);
void ch_EnsureCharacterMeshes(char*);
void d3_DestroyEntityWimpelNodes(char* e);
void d3_CreateEntityFlagPennant(Estate*);

/* ADDRESS: GOLDTL 0x00505840 */
/* ADDRESS: GOLDDETL 0x004f0bc0 */
/* ADDRESS: GOLDDE 0x005029f0 */
/* ADDRESS: GOLD 0x005029f0 */
unsigned char d3_CollectEntityStageMeshNode(char* obj, char* list)
{
	unsigned int idx;
	char ch;

	idx = *(unsigned int*) (obj + 0x48) & 0xffffff;
	ch = *(char*) (obj + 0x4b);
	if (ch == 1 && (*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[idx].kind) == 0x21) {
		*(unsigned int*) (list + 0x100 + *(unsigned int*) (list + 0x200) * 4) = idx;
		*(char**) (list + *(unsigned int*) (list + 0x200) * 4) = obj;
		*(unsigned int*) (list + 0x200) = *(unsigned int*) (list + 0x200) + 1;
	}
	return *(int*) (list + 0x200) < 0x40 ? 1 : 0;
}

/* SIZE 0x204 */
typedef struct {
	int ids[64];
	int vals[64];
	int count;
} Hits;

#if !defined(REBREW_GOLD)
void d3_EnumObjectsUniverse(int scene, int node, int flags, int (*cb)(void), Hits* out);
#endif
void d3_SetSubtreeVisible(int id, int on);
/* ADDRESS: GOLDDETL 0x004f0c30 */
/* ADDRESS: GOLDDE 0x00502a60 */
void d3_UpdateEntityStageMeshes(int unused, int who, int id)
{
	int want[5];
	Hits hits;
	int t;
	int i;
	int k;

	if ((*(int*) &sv_SelectedBuilding) == who) {
		for (i = 0; i < 5; i++) {
			t = (int) ((float) (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].levels[i] *
								0.023809524f) -
					   0.5f) +
				i * 6 + 0x17f;
			if (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].levels[i] == 0) {
				t = 0;
			}
			want[i] = t;
		}
		memset(&hits, 0, sizeof(hits));
		d3_EnumObjectsUniverse(d3_ActiveScene, 0, 0xc0, (int (*)(void)) d3_CollectEntityStageMeshNode, &hits);
		for (k = 0; k < hits.count; k++) {
			d3_SetSubtreeVisible(hits.ids[k], 0);
			for (i = 0; i < 5; i++) {
				if (hits.vals[k] == want[i]) {
					d3_SetSubtreeVisible(hits.ids[k], 1);
				}
			}
		}
	}
}
/* ADDRESS: GOLDTL 0x005059b0 */
/* ADDRESS: GOLD 0x00502b60 */
/* ADDRESS: GOLDDETL 0x004f0d30 */
/* ADDRESS: GOLDDE 0x00502b60 */
void gm_AssignBuildingOwner(Estate* building, unsigned short owner, int slot)
{
	char* rec;
	Entity* slot_ent;
	Figure* fig;
	Obj* obj;
	Model* model;
	int saved;
	int sc;
	int i;

	rec = (char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[building->type];
	building->owner = owner;
	if (slot == 0xffff) {
		return;
	}
	if (building->slot != slot) {
		if (building->slot != 0xffff &&
			((Entity*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[building->slot].type == 6) {
			hp_RemoveProdEntry(building->key);
		}
		if (((Entity*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot].type == 6) {
			hp_AddProdSetting((char*) building);
		}
	}
	if (building->slot != 0xffff &&
		((Entity*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[building->slot].best == building) {
		((Entity*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[building->slot].best = 0;
	}
	building->slot = slot;
	if (((char) (((BUILDING_PROTOTYPE*) rec)->category)) == 2) {
		gm_UpdateResidenceOwnerDecor((unsigned char*) building);
		if (((char) (((BUILDING_PROTOTYPE*) rec)->category)) == 2) {
			if (((Entity*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[building->slot].best == 0 ||
				((Entity*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[building->slot].best->type <=
					building->type) {
				((Entity*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[building->slot].best = building;
			}
		}
	}
	if (((Entity*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot].type == 6 ||
		((Entity*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot].type == 7) {
		fig = (Figure*) gm_FindBuildingOwner((int) building);
		if (fig != 0) {
			fig->busy = 0;
			fig->flags &= ~1;
			if (((char) (((BUILDING_PROTOTYPE*) rec)->category)) == 5 ||
				((char) (((BUILDING_PROTOTYPE*) rec)->category)) == 9) {
				fig->task = 0;
			}
		}
	}
	obj = ((Obj*) gm_QueryBaseRegistry.lpObjekteINST);
	for (i = 0x5008; i != 0; i--) {
		if (obj->kind != 0 && (*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[obj->kind].kind) == 0x1d &&
			obj->key == building->key) {
			obj->id = ((Entity*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot].id;
			if (obj->link != 0) {
				obj->link->id = ((Entity*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot].id;
			}
			saved = d3_CurrentContextIndex;
			model = obj->model;
			if (((Entity*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot].scene != 0 &&
				(((Entity*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot].type == 5 ||
				 ((Entity*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot].type == 6 ||
				 ((Entity*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot].type == 7)) {
				sc = ((Entity*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot].scene - 0x599;
			}
			else {
				sc = 0;
			}
			d3_SelectSceneContext(d3_GetContextIndex(model->res), 1);
			if (model->body->visible == 0) {
				ch_EnsureCharacterMeshes((char*) model);
			}
			SelectTextureSet((D3_OBJECT*) *model->parts, (void*) (*model->parts)->visible, (unsigned char) sc, 1);
			d3_SelectSceneContext(saved, 1);
		}
		obj++;
	}
	slot_ent = &((Entity*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot];
	if (slot_ent != ((Entity*) gm_CityEntity) && building->placed != 0 &&
		(slot_ent->type == 6 || slot_ent->type == 7 || slot_ent->type == 5)) {
		saved = d3_CurrentContextIndex;
		d3_SelectSceneContext(0, 1);
		d3_DestroyEntityWimpelNodes((char*) building);
		d3_CreateEntityFlagPennant(building);
		d3_SelectSceneContext(saved, 1);
		return;
	}
	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	d3_DestroyEntityWimpelNodes((char*) building);
	d3_SelectSceneContext(saved, 1);
}

/* ADDRESS: GOLDDETL 0x004f1000 */
/* ADDRESS: GOLDDE 0x00502e30 */
void gm_UpdateResidenceOwnerDecor(unsigned char* e)
{
	void* list[32];
	void* q;
	int n;
	int i;

	n = 0;
	if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[e[0]].category == 2) {
		q = gm_QueryEntities(*(int*) (e + 0x5d), 1, 4, 2);
		while (q != 0) {
			list[n++] = q;
			q = gm_NextEntityQueryMatch();
		}
		for (i = 0; i < n; i++) {
			d3_UpdateEntityStageMeshes((int) e, (int) list[i], *(unsigned short*) (e + 0x27));
		}
	}
}
#endif /* !REBREW_SERVER */

#pragma pack(push, 1)
typedef struct {
	unsigned char pad0[0x223];
	unsigned char subkind1;
	unsigned char subkind2;
	unsigned char pad225[0x22f - 0x225];
	unsigned char kind1;
	unsigned char kind2;
	unsigned char pad231[0x24d - 0x231];
} BUILDING_TYPE_INFO;

typedef struct {
	unsigned short id;
	unsigned char pad02[0x162];
	unsigned char subkind;
	unsigned char kind;
	unsigned char pad166[6];
	unsigned char* owner;
	unsigned char pad170[0x21c - 0x170];
} BUILDING_SLOT_ENTRY;

#pragma pack(pop)
typedef struct {
	int count;
	int workers[24];
	int other[12];
	int special;
} BUILDING_SLOTS;

/* ADDRESS: GOLDTL 0x00505d00 */
/* ADDRESS: GOLDDETL 0x004f1080 */
int gm_CollectBuildingObjectSlots(unsigned char* building, BUILDING_SLOTS* out)
{
	BUILDING_TYPE_INFO* type;
	int n1;
	int n2;
	int n3;
	int count;
	int i;

	type = &((BUILDING_TYPE_INFO*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT))[building[0]];
	out->count = 0;
	for (i = 0; i < 0x18; i++) {
		out->workers[i] = 0xffff;
	}
	for (i = 0; i < 0xc; i++) {
		out->other[i] = 0xffff;
	}
	out->special = 0xffff;
	n1 = 0;
	n2 = 0;
	n3 = 0;
	count = 0;
	for (i = 0; i < 0x300; i++) {
		if (((BUILDING_SLOT_ENTRY*) spiel_ActorSlots.gm_EntitySlotTable)[i].owner == building) {
			if (type->kind1 == ((BUILDING_SLOT_ENTRY*) spiel_ActorSlots.gm_EntitySlotTable)[i].kind) {
				out->workers[n1++] = ((BUILDING_SLOT_ENTRY*) spiel_ActorSlots.gm_EntitySlotTable)[i].id;
			}
			else if (type->kind2 == ((BUILDING_SLOT_ENTRY*) spiel_ActorSlots.gm_EntitySlotTable)[i].kind) {
				out->workers[12 + n2++] = ((BUILDING_SLOT_ENTRY*) spiel_ActorSlots.gm_EntitySlotTable)[i].id;
			}
			else if (
				type->subkind1 != 0 && type->subkind2 != 0 &&
				(type->subkind1 == ((BUILDING_SLOT_ENTRY*) spiel_ActorSlots.gm_EntitySlotTable)[i].subkind ||
				 type->subkind2 == ((BUILDING_SLOT_ENTRY*) spiel_ActorSlots.gm_EntitySlotTable)[i].subkind)
			) {
				out->special = i;
			}
			else {
				out->other[n3++] = ((BUILDING_SLOT_ENTRY*) spiel_ActorSlots.gm_EntitySlotTable)[i].id;
			}
			count++;
		}
	}
	out->count = count;
	return count;
}

#if !defined(REBREW_SERVER)
/* SIZE 0x8 */
typedef struct {
	unsigned short slot;
	char pad2[2];
	int id;
} Unit;

/* SIZE 0x88 */
typedef struct {
	char pad0[0x52];
	pos14_7f4c00 stamp;
	char pad60[0x24];
	int event;
} Order;

/* ADDRESS: GOLDDETL 0x004f11a0 */
/* ADDRESS: GOLDDE 0x00502fd0 */
void gm_BuyBuilding(int search, int buyer, int price, Order* o, int notify)
{
	BUILDING_PROTOTYPE* office;
	char msg[0x100];
	Estate* s;
	Unit* u;

	s = (Estate*) gm_StartFilteredEntitySearch(1, 1, search);
	u = (Unit*) gm_LookupEntityRecordById(buyer);
	office = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[s->type];
	cm_SendLogAction((int) "buy_building");
	if (s->owner != 0xffff) {
		io_FormatTextBuffer(msg, 0x17e6, s, u->slot, price);
		he_MessageBoxQuickjump(
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[s->owner].entity_id,
			-1,
			msg,
			0,
			0x5ff,
			s->key,
			-1,
			0,
			"_NACHRICHTEN_HS_30"
		);
		cm_RequestTransferCurrencyNoKill(
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[s->owner].entity_id,
			buyer,
			((char) gm_ActiveTownIndex),
			price
		);
		cm_SendSetGebBesitzer(s->key, u->id, u->id);
		if (notify != 0 && office->category == 2) {
			cm_RequestSetWohnsitz(u->id, s->key);
		}
	}
	else {
		cm_RequestMoveCredits(-1, buyer, ((char) gm_ActiveTownIndex), price);
		cm_SendSetGebBesitzer(s->key, u->id, u->id);
		if (notify != 0 && office->category == 2) {
			cm_RequestSetWohnsitz(u->id, s->key);
		}
	}
	if (o != 0) {
		o->stamp = (*&gm_ClockTimestampNow);
		gm_AddTime((GAME_TIMESTAMP*) &o->stamp, 0, 0, 1);
		o->event = cm_SendSetHE(-1, (unsigned char*) o);
	}
	cm_RequestChangeBits(s->key, 0x5a, 2, 0, 2);
	cm_SendTraceEnd((int) "buy_building");
}
#endif /* !REBREW_SERVER */

/* ADDRESS: GOLDDETL 0x004f1380 */
/* ADDRESS: SERVERDE 0x10016370 */
/* ADDRESS: GOLDDE 0x005031b0 */
char* gm_AllocRaum(char* geb, int obj_id)
{
	char* obj;
	char* row;
	char* scan;
	char* query_result;
	char* sub;
	char* slot;
	char* prod;
	int i;
	int comp;
	int alloc_count;

	if (lpObjektePROT == NULL || ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) == NULL ||
		gm_ActiveObjectCount + 0x40 >= 0x5008) {
		return NULL;
	}

	/* The volatile read pins the geb+1 load below the callee-save pushes, so
	 * obj_id claims esi and geb claims edi as the reference has them
	 * (prologue IDX 12-18, 672 -> 677). */
	obj = (char*) gm_AllocObjekt(*(volatile int*) (geb + 1), obj_id, 1);
	/* `row` before `i` is required: it frees ebp for the row base, which is
	 * the byte that the advance-first scan below otherwise costs. */
	row = ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + (unsigned char) geb[0] * 0x24d;
	i = 0;

	/* Skip past the caller's own component id in the type row. Advancing the cursor before the
	 * read, not reading `scan + 2`, makes msvc6 split the row base and the cursor into `lea
	 * ebp,[eax+edx*4]` plus `lea eax,[ebp+0x23]` as in the reference. */
	scan = row + 0x23;
	comp = *(unsigned short*) scan & 0x7fff;
	if (comp != obj_id) {
		do {
			scan += 2;
			comp = *(unsigned short*) scan & 0x7fff;
			i++;
		} while (comp != obj_id);
	}
	i++;

	while (i < 0x40) {
		unsigned short raw = *(unsigned short*) (row + i * 2 + 0x23);
		if (raw == 0) {
			break;
		}
		if (raw != 0xffff) {
			int id = raw & 0x7fff;
			char* def = lpObjektePROT + (id << 6) + id;
			if (def[0] == 2 || def[0] == 6) {
				i = 0x40;
			}
			else if (raw & 0x8000) {
				gm_AllocObjekt(*(int*) (obj + 2), id, 1);
			}
		}
		i++;
	}

	query_result = (char*) gm_QueryEntities(*(int*) (obj + 0x14), 1, 0, 0x2a);
	if (query_result != NULL) {
		/* Source field first: the reference loads geb[1]/obj[2] before it
		 * stores the constant 2 at query_result+0xe (IDX 89/126). */
		*(int*) (query_result + 6) = *(int*) (geb + 1);
		*(int*) (query_result + 0xe) = 2;
		if (row[0x23d] == 0 && row[0x23e] == 0 && row[0x23f] != 0) {
			query_result[0x1c] = row[0x23f];
		}
		else {
			query_result[0x1c] = (char) ((unsigned char) row[0x23d] < 2 ? 2 : (unsigned char) row[0x23d]);
			query_result[0x1d] = (char) ((unsigned char) row[0x23e] < 2 ? 2 : (unsigned char) row[0x23e]);
		}
	}

	query_result = (char*) gm_QueryEntities(*(int*) (obj + 0x14), 2, 0, 0x116, 6);
	if (query_result != NULL) {
		*(int*) (query_result + 6) = *(int*) (obj + 2);
		*(int*) (query_result + 0xe) = 2;
		if (row[0x23d] == 0 && row[0x23e] == 0 && row[0x23f] != 0) {
			query_result[0x1c] = (char) ((unsigned char) row[0x23f] < 6 ? 6 : (unsigned char) row[0x23f]);
		}
		else {
			query_result[0x1c] = (char) ((unsigned char) row[0x23d] < 6 ? 6 : (unsigned char) row[0x23d]);
			query_result[0x1d] = (char) ((unsigned char) row[0x23e] < 6 ? 6 : (unsigned char) row[0x23e]);
		}
	}

	if ((*(unsigned short*) obj >= 0x92 && *(unsigned short*) obj <= 0x97) || *(unsigned short*) obj == 0x2db) {
		slot = (char*) &(*(char**) ((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10)) +
			   (unsigned int) gm_ActiveTownIndex * 0x2a90;
		query_result = (char*) gm_QueryEntities(*(int*) (obj + 0x14), 1, 0, 0x116);
		if (query_result != NULL) {
			query_result[0x1c] = 0xc;
			query_result[0x1d] = 0;
			*(int*) (query_result + 0xe) = 3;
		}
		else {
			ReportMessage("gm_AllocRaum(): ob_LAGERFLAECHE_ALLGEMEIN is missing in ob_MARKTSTAND!");
		}

		sub = (char*) gm_AllocObjekt(*(int*) (obj + 2), 0xff, 1);
		alloc_count = 0;
		prod = (char*) &gm_ProducerInitDataTable;
		slot += 4;
		/* Signed bound: the reference ends the walk with `jl`, so the limit compare must be on int,
		 * not on the pointer (which would emit `jb`). Testing at the bottom keeps the reference's
		 * rotation (the loop always runs at least once). */
		do {
			if (*(unsigned short*) (slot + 0x38) == *(unsigned short*) obj && *(int*) slot != 0) {
				if (alloc_count < 0x10) {
					gm_AllocObjekt(*(int*) (sub + 2), *(unsigned short*) prod, 1);
					alloc_count++;
				}
				else {
#ifdef REBREW_SERVER
					LogMessageInternal(
						"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
						0x16a6,
						"gm_AllocRaum(): Too many objects in 'Marktstand'...",
						1
					);
#endif
				}
			}
			prod += 0x80;
			slot += 0x80;
		} while ((int) prod < (int) ((char*) &gm_ProducerInitDataTable + 0x2a80));
	}

	return obj;
}

#if defined(REBREW_SERVER) /* the clients link their own twin of this function */
/* ADDRESS: SERVERDE 0x10016640 */
int gm_RemoveObjectWrapper(int entity_record, unsigned int obj_type)
{
	int remove_result;

	remove_result = gm_RemoveObjectByType(entity_record + 0x5d, obj_type);
	if (remove_result == -2) {
		return -3;
	}
	return 0;
}
#else

/* ADDRESS: GOLDDETL 0x004f1650 */
/* ADDRESS: GOLDDE 0x00503480 */
int gm_RemoveObjectWrapper(void* object, int type)
{
	return gm_RemoveObjectByType((int) ((char*) object + 0x5d), type) == -2 ? -3 : 0;
}

/* ADDRESS: GOLDDETL 0x004f1680 */
/* ADDRESS: GOLDDE 0x005034b0 */
void gm_RemoveClientEntityLink(char* p)
{
	int save;
	char* q;
	char* r;
	char* e;

	save = d3_CurrentContextIndex;
	q = *(char**) (p + 0x24);
	if (q != 0 && (q[0x78] & 2)) {
		((HE_ACTION_RECORD*) q)->pending_command_id = cm_SendSetHE(-1, q);
	}
	r = *(char**) (p + 0x3b);
	if (r != 0) {
		d3_SelectSceneContext(d3_GetContextIndex(((CH_CHARACTER_RECORD*) r)->scene_context_handle), 1);
		ch_DestroyCharacter(r);
		d3_SelectSceneContext(save, 1);
	}
	e = (char*) gm_EntityAccumulate(p);
	if (e != 0) {
		gm_RemoveLinkedNodeById((int*) (e + 0x5d), *(int*) (p + 2));
	}
}

/* ADDRESS: GOLDTL 0x00506380 */
/* ADDRESS: GOLD 0x00503530 */
/* ADDRESS: GOLDDETL 0x004f1700 */
/* ADDRESS: GOLDDE 0x00503530 */
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor)
{
	unsigned char* rec;
	ENTITY_SLOT* geb;
	int result;
	int found;
	int i;
	unsigned char ch;
	unsigned short id;
	result = 0;
	rec = 0;
	if (building != 0) {
		rec =
			(((unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[(unsigned int) *building]));
		found = gm_CheckStatLevel(playerIndex, gm_MapBuildingCatToGuildSlot(*rec));
		if (*rec == 0x1d) {
			return gm_GetBuildingUiFlags(
				(((char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[playerIndex])),
				building,
				object
			);
		}
		switch (*rec) {
		case 33:
			if (*(unsigned short*) (building + 0x25) == playerIndex) {
				result |= 0x3c;
			}
			if (*(unsigned short*) (building + 0x27) == playerIndex) {
				result |= 0x620;
			}
			break;
		case 2:
		case 30:
			if (*(unsigned short*) (building + 0x25) == playerIndex) {
				result |= 0x3c;
			}
			if (*(unsigned short*) (building + 0x27) == playerIndex) {
				result |= 0x5661;
			}
			break;
		case 9:
			result = 1;
			if (*(unsigned short*) (building + 0x25) == playerIndex) {
				result |= 0x403c;
			}
			if (*(unsigned short*) (building + 0x27) != playerIndex) {
				break;
			}
			result |= 0x54e1;
			for (i = 0; i < 6; i++) {
				if (rec[0x223 + i] == 0) {
					break;
				}
				if (found == rec[0x223 + i]) {
					result |= 0x2200;
					break;
				}
			}
			break;
		case 4:
			if (*(unsigned short*) (building + 0x25) == playerIndex) {
				result |= 0x50bd;
			}
			if (*(unsigned short*) (building + 0x27) != playerIndex) {
				break;
			}
			result |= 0x44e1;
			for (i = 0; i < 6; i++) {
				if (rec[0x223 + i] == 0) {
					break;
				}
				if (found == rec[0x223 + i]) {
					result |= 0x2200;
					break;
				}
			}
			break;
		case 5:
		case 8:
		case 14:
		case 18:
		case 20:
		case 21:
		case 22:
		case 32:
			result = 0x81;
			if (*(unsigned short*) (building + 0x25) == playerIndex) {
				result |= 0x103c;
			}
			if (*(unsigned short*) (building + 0x27) != playerIndex) {
				break;
			}
			result |= 0x460;
			for (i = 0; i < 6; i++) {
				if (rec[0x223 + i] == 0) {
					break;
				}
				if (found == rec[0x223 + i]) {
					result |= 0x2200;
					break;
				}
			}
			result |= 0x4000;
			break;
		case 23:
		case 24:
		case 25:
		case 26:
			result = 0x5081;
			if ((*rec == 0x17 && *((unsigned char*) &(
									   (ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								   )[playerIndex] +
								   0x169) == 0x1e) ||
				(*rec == 0x18 && *((unsigned char*) &(
									   (ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								   )[playerIndex] +
								   0x169) == 0x1f) ||
				(*rec == 0x19 && *((unsigned char*) &(
									   (ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								   )[playerIndex] +
								   0x169) == 0x20) ||
				(*rec == 0x1a && *((unsigned char*) &(
									   (ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								   )[playerIndex] +
								   0x169) == 0x21)) {
				result |= 0x270;
			}
			break;
		case 11:
		case 12:
		case 13:
		case 17:
		case 31:
			if (object == 0 || *(unsigned short*) (building + 0x27) == playerIndex) {
				result = 0x81;
			}
			if (*(unsigned short*) (building + 0x25) == playerIndex) {
				result |= 0x403c;
			}
			if (*(unsigned short*) (building + 0x27) == playerIndex) {
				result |= 0x5670;
			}
			if (object != 0 && *object == 0xfd) {
				result |= 0x4001;
			}
			break;
		case 16:
			if (*(unsigned short*) (building + 0x27) == playerIndex) {
				result |= 0x54e1;
				for (i = 0; i < 6; i++) {
					if (rec[0x223 + i] == 0) {
						break;
					}
					if (found == rec[0x223 + i]) {
						result |= 0x2200;
						break;
					}
				}
			}
			if (*(unsigned short*) (building + 0x25) == playerIndex) {
				result |= 0x3c;
			}
			break;
		case 1:
		case 3:
		case 15:
			geb = (ENTITY_SLOT*) ((
				(char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[playerIndex]
			));
			if (*rec != 3) {
				result = 0x5081;
			}
			ch = geb->f_166.u8;
			if (ch == 0xf || ch == 0xe || ch == 0xd) {
				result |= 0x502;
			}
			if (ch == 0xf || ch == 0xe || ch == 0xd) {
				result |= 0x200;
			}
			if (*rec == 3) {
				if (ch == 0xa) {
					result |= 0x30;
				}
			}
			else if (ch == 0xf) {
				result |= 0x30;
			}
			if (object != 0 && *object == 0x114 && ch == 0) {
				result &= 0xffffbffe;
			}
			break;
		case 19:
			if (*(unsigned short*) (building + 0x25) == playerIndex) {
				result |= 0x50bd;
			}
			if (*(unsigned short*) (building + 0x27) != playerIndex) {
				break;
			}
			result |= 0x44e1;
			for (i = 0; i < 6; i++) {
				if (rec[0x223 + i] == 0) {
					break;
				}
				if (found == rec[0x223 + i]) {
					result |= 0x2200;
					break;
				}
			}
			break;
		case 6:
			geb = (ENTITY_SLOT*) ((
				(char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[playerIndex]
			));
			result = 0x5001;
			if (*(unsigned short*) (building + 0x25) == playerIndex) {
				result |= 0x3c;
			}
			if (*(unsigned short*) (building + 0x27) == playerIndex) {
				result |= 0x5660;
			}
			if (geb->f_166.u8 == 0xf) {
				result |= 0x30;
			}
			break;
		case 28:
			geb = (ENTITY_SLOT*) ((
				(char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[playerIndex]
			));
			if (gm_MapEntityStatRange(geb->occupation_code.u8) == 8) {
				result = 1;
				break;
			}
			if (gm_StartFilteredEntitySearch(2, 5, 9, 4, geb->entity_index.u16) != 0) {
				result = 1;
			}
			break;
		case 10:
			result = 1;
			break;
		case 7:
			result = 1;
			if (object != 0 && (*object == 0xe6 || *object == 0xe5)) {
				result |= 0x1000;
			}
			if (*(unsigned short*) (building + 0x25) == playerIndex) {
				result |= 0x103c;
			}
			if (*(unsigned short*) (building + 0x27) == playerIndex) {
				result |= 0x4460;
				for (i = 0; i < 6; i++) {
					if (rec[0x223 + i] == 0) {
						break;
					}
					if (found == rec[0x223 + i]) {
						result |= 0x2200;
						break;
					}
				}
			}
			else if (object != 0 && *object != 0xf3) {
				result |= 0x5000;
			}
			break;
		}
	}
	else if (actor != 0) {
		if (*(int*) (actor + 0x16c) != 0 && *(unsigned short*) (*(int*) (actor + 0x16c) + 0x27) == playerIndex) {
			result = 0x800;
		}
	}
	else if (object != 0) {
		id = *object;
		if (*(((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[(unsigned int) id])) == 6) {
			if (id >= 0x91 && id <= 0x97) {
				result = 1;
			}
			else {
				result = 0xffffffff;
			}
			result |= 0x4000;
		}
		else if (id >= 0x91 && id <= 0x97) {
			result = 1;
		}
		else if (id == 0xfd) {
			result = 0x4001;
		}
		else {
			result = 0xffffffff;
		}
	}
	if (object != 0) {
		id = *object;
		if (id == 0x27f || id == 0x21b || id == 0x28a || id == 0x120) {
			result |= 0x5000;
		}
		if (id == 0x12e) {
			result |= 0x4000;
		}
	}
	if (gm_AllEntitiesControllable != 0) {
		result = 0xffffffff;
		if (building != 0 && (*rec == 3 || *rec == 0x21)) {
			result = 0xfffffffe;
		}
	}
	if (building != 0 && *(unsigned short*) (building + 0x27) == 0xffff) {
		result = 0;
	}
	return result;
}

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
void d2_NoOp(unsigned short*);
#define gm_PlayerActionCleanupNoop d2_NoOp
#endif
/* ADDRESS: GOLDDETL 0x004f1df0 */
/* ADDRESS: GOLDDE 0x00503c20 */
void gm_CleanupPlayerActions(unsigned short* e)
{
	if (e != 0 && *e != 0xffff) {
		he_AssignActionSlot(0, 0, *e, 0);
		he_ClearEntityActions(e);
		he_CancelEntityActions0x23(e);
		gm_PlayerActionCleanupNoop(e);
		amt_ClearEntityOffices((char*) e);
	}
}
#endif /* !REBREW_SERVER */
/* Keep the original diagnostic source coordinates. */
#line 3464

/* Clears a specific entity reference field, removing the link from an entity. */

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x10016670 */
void gm_RemoveEntityLink(int entity)
{
	int parent_entity;

	parent_entity = (int) gm_EntityAccumulate((void*) entity);
	if (parent_entity != 0) {
		gm_RemoveLinkedNodeById((int*) (parent_entity + 0x5d), *(int*) (entity + 2));
	}
}

/* 0x1000b990 */

/* Initialises an entity when it is a valid (non-empty) record. */

void gm_InitEntityIfValid(short* entity)
{
	if (entity != 0 && *(unsigned short*) entity != 0xffff) {
		amt_ClearEntityOffices((char*) entity);
	}
}
#endif

/* 0x1001a299 */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x100166c0 */
void gm_KillSpieler(unsigned int index, int removeMode)
{
	char buffer[0x200];
	char* entity;
	int entity_id;
	int j;
	int* base_cursor;
	int* base;

	entity = (char*) &spiel_ActorSlots.gm_EntitySlotTable + index * 0x21c;
	entity_id = *(int*) (entity + 4);
	if (*(unsigned char*) (entity + 2) != 0xf) {
		entity[8] = 0;
		*(short*) (entity + 0x28) = *(short*) &gm_ClockTimestampNow;
		gm_InitEntityIfValid((short*) entity);
		entity[2] = 0xf;
	}
	gm_FreeObjectListRecursive((LinkedNode**) (entity + 0x178));
	if (removeMode != 0) {
		if (*(unsigned short*) entity != 0xffff) {
			gm_ActiveCharacterCount--;
		}
		base = (int*) &g_entity_ref_table;
		do {
			base_cursor = base;
			for (j = 0; j < 8; j++) {
#if defined(REBREW_SERVERDE)
				if (*(volatile int*) base_cursor == *(volatile int*) (entity + 4)) {
#else
				if (*base_cursor == *(int*) (entity + 4)) {
#endif
					*base_cursor = -1;
				}
				base_cursor++;
			}
			base = (int*) ((char*) base + 0x21c);
		} while ((int) base < (int) ((char*) &g_entity_ref_table + 0x65400));
		memset(entity, 0, 0x21c);
		*(unsigned short*) entity = 0xffff;
#if defined(REBREW_SERVERDE)
		*(int*) ((char*) &g_entity_id_field + index * 0x21c) = -1;
#else
		*(int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4 + index * 0x21c) = -1;
#endif
		base_cursor = (int*) ((char*) &g_entity_ref_table + index * 0x21c);
#if defined(REBREW_SERVERDE)
		j = 8;
		do {
			base_cursor[8 - j] = -1;
		} while (--j);
#else
		for (j = 0; j < 8; j++) {
			base_cursor[j] = -1;
		}
#endif
		if (removeMode == 1) {
			sprintf(buffer, "gm_KillSpieler: Killing Player <id = %i> permanently", entity_id);
		}
	}
	else {
		sprintf(buffer, "gm_KillSpieler: Killing Player <id = %i>, holding data", entity_id);
	}
}

/* Initializes entity slots to default/empty values. Zeros
 * link fields and sets capacity counters. */
#else
/* Per-slot id list at slot + 0x5c: GOLDDETL lea edi,[ebp+0x79cd9c] at 0x4f1feb,
 * GOLDTL lea edi,[ebp+0x7f4cfc] at 0x506c6b, GOLD and GOLDDE lea edi,[ebp+0x770bdc]
 * at 0x503e1b. gm_EntitySlotTable + 0x5c + v12 is scheduled differently. */
void he_NotifyStraftatExpired(void*, void*);

/* ADDRESS: GOLDTL 0x00506ab0 */
/* ADDRESS: GOLD 0x00503c60 */
/* ADDRESS: GOLDDETL 0x004f1e30 */
/* ADDRESS: GOLDDE 0x00503c60 */
void gm_KillSpieler(int slotIndex, int removeMode)
{
	char* e;
	int entity_id;
	int slot_offset;
	char buf[512];
	char* ent;
	char* p;
	char* e2;
	int* cursor;
	int* link;
	unsigned int* unused_ptr;
	int idx;
	int expired_count;
	int crime_id;

	slot_offset = slotIndex * 0x21c;
	ent = ((char*) spiel_ActorSlots.gm_EntitySlotTable) + slot_offset;
	entity_id = *(int*) (ent + 4);
	if (ent[2] != 0x0f) {
		ent[8] = 0;
		*(unsigned short*) (ent + 0x28) = *(unsigned short*) &gm_ClockTimestampNow;
		gm_CleanupPlayerActions((unsigned short*) ent);
		ent[2] = 0x0f;
		e = 0;
		expired_count = 0;
		idx = 0;
		p = ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 2;
		do {
			if (*p == 0x06) {
				e = ((char*) spiel_ActorSlots.gm_EntitySlotTable) + idx * 0x21c;
				break;
			}
			p += 0x21c;
			idx += 1;
		} while ((int) p < (int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x65402));
		idx = *(int*) (ent + 4);
		cursor = (int*) ((char*) ((Rec2d_9a3800*) gesetz_Storage.cm_CrimeRecords) + 0x16);
		do {
			if (*cursor == idx) {
				crime_id = *(int*) ((char*) cursor - 0x16);
				link = (int*) ((Pair_99f800*) gesetz_Storage.cm_CrimeEvidenceLinks);
				do {
					if (link[1] == crime_id) {
						if (e != 0 && *(int*) (e + 4) == *link) {
							expired_count += 1;
						}
						link[1] = -1;
						*link = -1;
					}
					link += 2;
				} while ((int) link < (int) &((Pair_99f800*) gesetz_Storage.cm_CrimeEvidenceLinks)[0x800]);
				cursor[-1] = -1;
				*cursor = -1;
				*(int*) ((char*) cursor - 0x16) = -1;
			}
			cursor = (int*) ((char*) cursor + 0x2d);
		} while ((int) cursor < (int) ((char*) ((Rec2d_9a3800*) gesetz_Storage.cm_CrimeRecords) + 0x5a16));
		if (expired_count != 0 && e != 0 && e != ent) {
			he_NotifyStraftatExpired(e, ent);
		}
	}
	gm_FreeObjectListRecursive((LinkedNode**) (ent + 0x178));
	if (*(int*) (ent + 0x184) != 0) {
		ch_DestroyCharacter(*(char**) (ent + 0x184));
		*(int*) (ent + 0x184) = 0;
	}
	e2 = *(char**) (ent + 0x170);
	if (e2 != 0) {
		if (((char*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) e2 * 0x24d] == 1 &&
			*(unsigned char*) (e2 + 0x65) > 0) {
			e2[0x65] -= 1;
		}
		*(int*) (ent + 0x170) = 0;
	}
	*(int*) (ent + 0x16c) = 0;
	if (removeMode != 0) {
		if (*(unsigned short*) ent != 0xffff) {
			gm_ActiveCharacterCount -= 1;
		}
		cursor = (int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x5c);
		do {
			idx = 8;
			link = cursor;
			do {
				if (*link == *(int*) (ent + 4)) {
					*link = -1;
				}
				link += 1;
				idx -= 1;
			} while (idx != 0);
			cursor += 0x87;
		} while ((int) cursor < (int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x6545c));
		cursor = (int*) ent;
		for (idx = 0; idx < 0x87; idx++) {
			cursor[idx] = 0;
		}
		*(unsigned short*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + slot_offset) = 0xffff;
		*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + slot_offset + 4) = -1;
		for (idx = 0; idx < 8; idx++) {
			((int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + slot_offset + 0x5c))[idx] = -1;
		}
		if (removeMode != 1) {
			return;
		}
		sprintf(buf, "gm_KillSpieler: Killing Player <id = %i> permanently", entity_id);
		return;
	}
	sprintf(buf, "gm_KillSpieler: Killing Player <id = %i>, holding data", entity_id);
}
#endif

/* ADDRESS: GOLDDETL 0x004f2050 */
/* ADDRESS: SERVERDE 0x100167e0 */
/* ADDRESS: GOLDDE 0x00503e80 */
void gm_KillAllSpieler(void)
{
	int i;
	char* ptr;

	for (i = 0; i < 0x300; i++) {
		gm_KillSpieler(i, 2);
	}

	ptr = (char*) spiel_ActorSlots.g_entity_base;
	do {
		memset(ptr, 0, 0xAC);
		*(short*) ptr = (short) 0xFFFF;
		ptr = ptr + 0xAC;
#if defined(REBREW_SERVER)
	} while ((int) ptr < (int) ((char*) spiel_MarketCoreArea.gm_SeasonTable));
#else
	} while ((int) ptr < (int) ((char*) &d2_DepTreeCount));
#endif

	gm_ActiveCharacterCount = 0;
	gm_NextNonHumanFamilyId = 0;
	gm_CurrentHumanFamilyCount = 0;
}

#if !defined(REBREW_SERVER)
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00506d30 */
int gm_GetEntityCount(void)
{
	return gm_ActiveCharacterCount;
}

/* ADDRESS: GOLDTL 0x00506d40 */
int gm_GetDynastyCounter(void)
{
	return gm_NextNonHumanFamilyId;
}
#endif

#endif /* !REBREW_SERVER */

#if defined(REBREW_SERVER)
/* Client-only (TL 0x506d50, discarded): the 6-byte gm_InitialStatProfiles record of stat, record 0 for stat 0x5f
 * and above (the client's table at 0x699398, spiel .data at the round-18 offset). */
typedef struct {
	short w[3];
} STAT_REC;

STAT_REC gm_GetStatRecord(int stat)
{
	if (stat >= 0x5f) {
		return ((STAT_REC*) gm_InitialStatProfiles)[0];
	}
	return ((STAT_REC*) gm_InitialStatProfiles)[stat];
}
#else
/* ADDRESS: GOLDDE 0x00503ee0 */
CharacterStatRecord gm_GetStatRecord(int idx)
{
	if (idx >= 0x5f) {
		return gm_CharacterStatRecords[0];
	}
	return gm_CharacterStatRecords[idx];
}

#if !defined(REBREW_GOLD)
CharacterStatRecord gm_GetCategoryStatTemplate(int idx)
{
	if (idx >= 0x23) {
		return gm_CategoryStatTemplates[0];
	}
	return gm_CategoryStatTemplates[idx];
}
#endif

/* gm_IsInRange: r=gm_MapEntityStatRange(a); return 0 for 0xa <= r <= 0xe, otherwise 2. */
/* ADDRESS: GOLD 0x00503f30 */
/* ADDRESS: GOLDDE 0x00503f30 */
/* ADDRESS: GOLDTL 0x00506df0 */
/* ADDRESS: GOLDDETL 0x004f2100 */
int gm_IsInRange(int a)
{
	int r;
	r = gm_MapEntityStatRange(a);
	if (r >= 0xa && r <= 0xe) {
		return 0;
	}
	return 2;
}
#endif /* !REBREW_SERVER */

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x10016840 */
int gm_IsInRange(int x)
{
	int stat_range;
	stat_range = gm_MapEntityStatRange(x);
	if (stat_range >= 10 && stat_range <= 14) {
		return 0;
	}
	return 2;
}
#else

#if !defined(REBREW_GOLD)
int gm_GetDefaultStatRangeResult(void)
{
	return 2;
}
#endif
#endif /* !REBREW_SERVER */

/* Returns non-zero if a value is within [min, max]. */

/* Returns non-zero if an entity type is of the expected entity class. */

/* ADDRESS: GOLDDETL 0x004f2120 */
/* ADDRESS: SERVERDE 0x10016860 */
/* ADDRESS: GOLDDE 0x00503f50 */
int gm_EntityClassCheck(int type)
{
	switch (type) {
	case 5:
	case 6:
	case 13:
	case 14:
	case 25:
	case 26:
		return 2;
	case 1:
	case 2:
	case 3:
	case 4:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 15:
	case 16:
	case 17:
	case 18:
	case 19:
	case 20:
	case 21:
	case 22:
	case 23:
	case 24:
		return 0;
	default:
		return 2;
	}
}

#if !defined(REBREW_SERVER)
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00506e70 */
int gm_HasEntityClassOrGrade(unsigned int entity_id, int count, ...)
{
	unsigned char* entity_slot;
	va_list values;
	int value_index;
	int found;

	found = 0;
	entity_slot = spiel_ActorSlots.gm_EntitySlotTable + (entity_id & 0xffff) * 0x21c;
	if (count <= -1) {
		return found;
	}
	va_start(values, count);
	for (value_index = 0; value_index < count; value_index++) {
		if (found) {
			break;
		}
		{
			int value;
			value = va_arg(values, int);
			/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
			if (entity_slot[0x166] == value) {
				found = 1;
			}
			else if (entity_slot[0x169] == value) {
				found = 1;
			}
		}
	}
	va_end(values);
	return found;
}

typedef struct {
	char pad0[0x164];
	unsigned char b164;
	char pad165[0x21c - 0x165];
} ENTITY_KIND_SLOT_VIEW;

/* SIZE 0x21c */
/* ADDRESS: GOLDTL 0x00506ee0 */
int gm_EntityKindMatchesAny(unsigned short entity_id, int kind_count, ...)
{
	ENTITY_KIND_SLOT_VIEW record;
	va_list kinds;
	int matches;
	int kind_index;

	matches = 0;
	record = ((ENTITY_KIND_SLOT_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[entity_id];
	if (kind_count <= -1) {
		return matches;
	}
	va_start(kinds, kind_count);
	for (kind_index = 0; kind_index < kind_count; kind_index++) {
		if (record.b164 == va_arg(kinds, int)) {
			matches = 1;
			break;
		}
	}
	va_end(kinds);
	return matches;
}

/* ADDRESS: GOLDTL 0x00506f70 */
int gm_MapClassToBuildingCategory(int k)
{
	switch (k) {
	case 1:
		return 0xf;
	case 7:
		return 4;
	case 6:
		return 7;
	case 2:
		return 0x17;
	case 3:
		return 0x18;
	case 4:
		return 0x19;
	case 5:
		return 0x1a;
	}
	return 0;
}
#endif

/* ADDRESS: GOLD 0x00503fa0 */
/* ADDRESS: GOLDTL 0x00506fd0 */
/* ADDRESS: GOLDDETL 0x004f2170 */
/* ADDRESS: GOLDDE 0x00503fa0 */
int gm_JobToBuildingCategory(int a)
{
	int k;

	k = gm_MapEntityStatRange(a);
	if (k == 0) {
		return 0;
	}
	switch (k) {
	case 11:
		return 0x4;
	case 9:
		return 0x5;
	case 7:
		return 0x7;
	case 6:
		return 0x8;
	case 8:
		return 0x9;
	case 5:
		return 0xe;
	case 12:
		return 0x10;
	case 1:
		return 0x12;
	case 10:
		return 0x13;
	case 2:
		return 0x14;
	case 3:
		return 0x15;
	case 4:
		return 0x16;
	case 13:
		return 0x1d;
	case 16:
		return 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x00504050 */
/* ADDRESS: GOLDTL 0x00507080 */
/* ADDRESS: GOLDDETL 0x004f2220 */
/* ADDRESS: GOLDDE 0x00504050 */
int gm_MapZunftToBuildingCategory(int zunft)
{
	switch (zunft) {
	case 11:
		return 0x4;
	case 9:
		return 0x5;
	case 7:
		return 0x7;
	case 6:
		return 0x8;
	case 8:
		return 0x9;
	case 5:
		return 0xe;
	case 12:
		return 0x10;
	case 1:
		return 0x12;
	case 10:
		return 0x13;
	case 2:
		return 0x14;
	case 3:
		return 0x15;
	case 4:
		return 0x16;
	case 13:
		return 0x1d;
	case 16:
		return 0;
	}
	return 0;
}
#endif /* !REBREW_SERVER */

/* ADDRESS: GOLDTL 0x00507130 */
/* ADDRESS: GOLDDETL 0x004f22d0 */
int gm_GetJobTrainingAttributes(int skill, int* first, int* second)
{
	switch (skill) {
	case 11:
		*first = 2;
		*second = 3;
		return 1;
	case 9:
		*first = 0;
		*second = 4;
		return 1;
	case 7:
		*first = 4;
		*second = 1;
		return 1;
	case 6:
		*first = 0;
		*second = 1;
		return 1;
	case 8:
		*first = 0;
		*second = 3;
		return 1;
	/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
	case 1:
		*first = 1;
		*second = 0;
		return 1;
	case 5:
		*first = 1;
		*second = 0;
		return 1;
	case 12:
		*first = 3;
		*second = 2;
		return 1;
	case 3:
		*first = 1;
		*second = 0;
		return 1;
	case 10:
		*first = 3;
		*second = 2;
		return 1;
	/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
	case 2:
		*first = 1;
		*second = 0;
		return 1;
	case 14:
	case 15:
	case 16:
		*first = 1;
		*second = 0;
		return 1;
	case 4:
		*first = 1;
		*second = 2;
		return 1;
	case 13:
		*first = 2;
		*second = 0;
		return 1;
	}
	*first = 1;
	*second = 0;
	return 1;
}

/* ADDRESS: GOLD 0x00504290 */
/* ADDRESS: GOLDTL 0x005072c0 */
/* ADDRESS: GOLDDETL 0x004f2460 */
/* ADDRESS: GOLDDE 0x00504290 */
int gm_JobToBuildingType(int a)
{
	int k;

	k = gm_MapEntityStatRange(a);
	if (k == 0) {
		return 0;
	}
	switch (k) {
	case 11:
		return 0xb;
	case 9:
		return 0xe;
	case 7:
		return 0x14;
	case 6:
		return 0x17;
	case 8:
		return 0x1a;
	case 5:
		return 0x21;
	case 12:
		return 0x27;
	case 1:
		return 0x29;
	case 10:
		return 0x2c;
	case 2:
		return 0x2f;
	case 3:
		return 0x32;
	case 4:
		return 0x35;
	case 13:
		return 0x48;
	case 15:
		return 0x51;
	case 14:
		return 0x4e;
	}
	return 0;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x00507380 */
/* ADDRESS: GOLDDETL 0x004f2520 */
/* ADDRESS: GOLDDE 0x00504350 */
int gm_GetItemGuild(int k)
{
	if (k >= 1 && k <= 6) {
		return 7;
	}
	if (k >= 0x28 && k <= 0x2d) {
		return 7;
	}
	if (k >= 0x23 && k <= 0x27) {
		return 2;
	}
	if (k >= 0x2e && k <= 0x33) {
		return 3;
	}
	if (k >= 0x3a && k <= 0x3f) {
		return 4;
	}
	if (k >= 0x40 && k <= 0x45) {
		return 5;
	}
	/* NOLINTNEXTLINE(misc-redundant-expression): the native range is empty */
	if (k >= 0xd && k <= 6) {
		return 6;
	}
	return 0;
}
#endif /* !REBREW_SERVER */

/* Client-only office, profession and skill tables (discarded). */

#if defined(REBREW_SERVER) /* the clients link their own twin of this function */
int gm_EntityHasOffice(unsigned short slot, int n, ...)
{
	unsigned char* e;
	int* role;
	int found;
	int i;

	found = 0;
	e = spiel_ActorSlots.gm_EntitySlotTable + slot * 0x21c;
	if (n <= -1) {
		return found;
	}
	role = &n + 1;
	for (i = 0; i < n && !found; i++, role++) {
		if (e[0x166] == *role || e[0x169] == *role) {
			found = 1;
		}
	}
	return found;
}

int gm_EntityHasProfession(unsigned short slot, int n, ...)
{
	unsigned char profession;
	int* wanted;
	int found;
	int i;

	found = 0;
	profession = spiel_ActorSlots.gm_EntitySlotTable[slot * 0x21c + 0x164];
	if (n <= -1) {
		return found;
	}
	wanted = &n + 1;
	for (i = 0; i < n; i++, wanted++) {
		if (profession == *wanted) {
			found = 1;
			break;
		}
	}
	return found;
}

/* Client-only (TL 0x506ee0, discarded): 1 when slot's kind byte (+0x164) equals one of the n ints that
 * follow. */
int gm_SlotKindIsOneOf(unsigned short slot, int n, ...)
{
	struct SLOT_COPY {
		unsigned char head[0x164];
		unsigned char kind;
		unsigned char tail[0x21c - 0x165];
	} rec;
	va_list ap;
	int r;
	int i;

	r = 0;
	rec = ((struct SLOT_COPY*) spiel_ActorSlots.gm_EntitySlotTable)[slot];
	if (n <= -1) {
		return r;
	}
	va_start(ap, n);
	for (i = 0; i < n; i++) {
		if (rec.kind == va_arg(ap, int)) {
			r = 1;
			break;
		}
	}
	va_end(ap);
	return r;
}

int gm_GetGuildBuildingKind(int guild)
{
	switch (guild) {
	case 1:
		return 0xf;
	case 7:
		return 4;
	case 6:
		return 7;
	case 2:
		return 0x17;
	case 3:
		return 0x18;
	case 4:
		return 0x19;
	case 5:
		return 0x1a;
	}
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal(
		"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
		3888,
		"gm_GetGuildBuildingKind(): kind not found",
		1
	);
	return 0;
}

int gm_GetStatBuildingKind(int stat)
{
	int range;

	range = gm_MapEntityStatRange(stat);
	if (range == 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
			3899,
			"gm_GetStatBuildingKind(): range not found",
			1
		);
		return 0;
	}
	switch (range) {
	case 11:
		return 0x4;
	case 9:
		return 0x5;
	case 7:
		return 0x7;
	case 6:
		return 0x8;
	case 8:
		return 0x9;
	case 5:
		return 0xe;
	case 12:
		return 0x10;
	case 1:
		return 0x12;
	case 10:
		return 0x13;
	case 2:
		return 0x14;
	case 3:
		return 0x15;
	case 4:
		return 0x16;
	case 13:
		return 0x1d;
	case 16:
		return 0;
	}
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal(
		"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
		3933,
		"gm_GetStatBuildingKind(): kind not found",
		1
	);
	return 0;
}

int gm_GetRangeBuildingKind(int range)
{
	switch (range) {
	case 11:
		return 0x4;
	case 9:
		return 0x5;
	case 7:
		return 0x7;
	case 6:
		return 0x8;
	case 8:
		return 0x9;
	case 5:
		return 0xe;
	case 12:
		return 0x10;
	case 1:
		return 0x12;
	case 10:
		return 0x13;
	case 2:
		return 0x14;
	case 3:
		return 0x15;
	case 4:
		return 0x16;
	case 13:
		return 0x1d;
	case 16:
		return 0;
	}
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal(
		"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
		3970,
		"gm_GetRangeBuildingKind(): kind not found",
		1
	);
	return 0;
}

int gm_GetItemGuild(int item)
{
	if (item >= 1 && item <= 6) {
		return 7;
	}
	if (item >= 0x28 && item <= 0x2d) {
		return 7;
	}
	if (item >= 0x23 && item <= 0x27) {
		return 2;
	}
	if (item >= 0x2e && item <= 0x33) {
		return 3;
	}
	if (item >= 0x3a && item <= 0x3f) {
		return 4;
	}
	if (item >= 0x40 && item <= 0x45) {
		return 5;
	}
	/* NOLINTNEXTLINE(misc-redundant-expression): the native range is empty */
	if (item >= 0xd && item <= 6) {
		return 6;
	}
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 4005, "gm_GetItemGuild(): guild not found", 1);
	return 0;
}
#else

/* ADDRESS: GOLD 0x005043d0 */
/* ADDRESS: GOLDTL 0x00507400 */
/* ADDRESS: GOLDDETL 0x004f25a0 */
/* ADDRESS: GOLDDE 0x005043d0 */
int gm_GetRangeStatId(int k, int b)
{
	int d;

	if (k == 0) {
		return 0;
	}
	d = b - 1;
	switch (k) {
	case 11:
		return 0x6 - d;
	case 9:
		return 0xc - d;
	case 7:
		return 0x12 - d;
	case 6:
		return 0x18 - d;
	case 8:
		return 0x1e - d;
	case 5:
		return 0x27 - d;
	case 12:
		return 0x2d - d;
	case 1:
		return 0x33 - d;
	case 10:
		return 0x39 - d;
	case 2:
		return 0x3f - d;
	case 3:
		return 0x45 - d;
	case 4:
		return 0x4b - d;
	case 13:
		return 0x51 - d;
	case 15:
		return 0x5e - d;
	case 14:
		return 0x58 - d;
	case 16:
		return 0;
	}
	return 0;
}
#endif /* !REBREW_SERVER */

#if defined(REBREW_SERVER) /* the clients link their own twin of this function */
int gm_GetRangeStatId(int range, int level)
{
	int d;

	if (range == 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
			4017,
			"gm_GetRangeStatId(): range not found",
			1
		);
		return 0;
	}
	d = level - 1;
	switch (range) {
	case 11:
		return 0x6 - d;
	case 9:
		return 0xc - d;
	case 7:
		return 0x12 - d;
	case 6:
		return 0x18 - d;
	case 8:
		return 0x1e - d;
	case 5:
		return 0x27 - d;
	case 12:
		return 0x2d - d;
	case 1:
		return 0x33 - d;
	case 10:
		return 0x39 - d;
	case 2:
		return 0x3f - d;
	case 3:
		return 0x45 - d;
	case 4:
		return 0x4b - d;
	case 13:
		return 0x51 - d;
	case 15:
		return 0x5e - d;
	case 14:
		return 0x58 - d;
	case 16:
		return 0;
	}
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 4056, "gm_GetRangeStatId(): stat not found", 1);
	return 0;
}
#endif

/* Returns the occupation code when its group matches stat_id.
 * Otherwise reads the group byte from the table entry, or returns zero. */

/* ADDRESS: GOLDDETL 0x004f2680 */
/* ADDRESS: SERVERDE 0x100168b0 */
/* ADDRESS: GOLDDE 0x005044b0 */
int gm_CheckStatLevel(int entity_idx, int stat_id)
{
	int idx;
	int val;
	int result;

	idx = entity_idx * 0x21c;
	val = gm_MapEntityStatRange((int) ((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x164))[idx]);
	if (val == stat_id) {
		return (unsigned int) ((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x164))[idx];
	}
	result = (int) gm_GetEntityTableEntry((char*) spiel_ActorSlots.gm_EntitySlotTable + idx);
	if (result == 0) {
		return 0;
	}
	return (unsigned int) *(unsigned char*) (result + 0x74 + stat_id);
}

#if !defined(REBREW_SERVER)
/* Entity slot table viewed as entity records. */
#define ENTITY_VIEW(i) (((ENTITY_RECORD_VIEW*) ((char*) (&spiel_ActorSlots.gm_EntitySlotTable)))[i])
/* ADDRESS: GOLDTL 0x00507540 */
/* ADDRESS: GOLD 0x00504510 */
/* ADDRESS: GOLDDETL 0x004f26e0 */
/* ADDRESS: GOLDDE 0x00504510 */
float gm_CalcActionCompletionTime(int entity_slot_index, int* completion_time)
{
	int opposite_stat_index;
	int mapped_stat_range;
	int n;
	int d;
	unsigned short current_hour;
	float skill_value;
	float base_effort;
	float fd;
	float ratio;

	opposite_stat_index = gm_GetOppositeStatIndex(ENTITY_VIEW(entity_slot_index).stat_category);
	if (opposite_stat_index == 0 || opposite_stat_index >= 6) {
		return 0.0f;
	}
	mapped_stat_range = gm_MapEntityStatRange(ENTITY_VIEW(entity_slot_index).stat_category);
	if (mapped_stat_range == 0xb) {
		skill_value = gm_GetEntitySkill((char*) &ENTITY_VIEW(entity_slot_index), 2);
	}
	else if (mapped_stat_range == 0xc) { /* NOLINT(bugprone-branch-clone): keep native branches. */
		skill_value = gm_GetEntitySkill((char*) &ENTITY_VIEW(entity_slot_index), 3);
	}
	else if (mapped_stat_range == 0xa) {
		skill_value = gm_GetEntitySkill((char*) &ENTITY_VIEW(entity_slot_index), 3);
	}
	else if (mapped_stat_range == 8) {
		skill_value = gm_GetEntitySkill((char*) &ENTITY_VIEW(entity_slot_index), 0);
	}
	else if (mapped_stat_range == 9) {
		skill_value = gm_GetEntitySkill((char*) &ENTITY_VIEW(entity_slot_index), 4);
	}
	else {
		skill_value = gm_GetEntitySkill((char*) &ENTITY_VIEW(entity_slot_index), 1);
	}
	if (!(skill_value > 0.25f)) {
		skill_value = 0.25f;
	}
	base_effort = (float) opposite_stat_index * 16.0f + 72.0f;
	n = (base_effort / (skill_value + 1.0f));
	{
		GAME_TIMESTAMP duration_time;
		GAME_TIMESTAMP current_time;
		GAME_TIMESTAMP zero_time;
		memset(&duration_time, 0, sizeof(duration_time));
		memset(&current_time, 0, sizeof(current_time));
		memset(&zero_time, 0, sizeof(zero_time));

		duration_time.unit_0 = ((double) n * 0.041666666666666664);
		duration_time.hour = (int) fmod(n, 24.0);
		if ((float) duration_time.hour > 21.0f) {
			duration_time.unit_0++;
			duration_time.hour = (int) ((float) duration_time.hour - 21.0f + 7.0f);
		}
		else if ((float) duration_time.hour < 7.0f) {
			duration_time.hour += 6;
		}
		d = ENTITY_VIEW(entity_slot_index).value_174;
		current_hour = gm_ClockTimestampNow.b;
		current_time.unit_0 = d;
		current_time.hour = current_hour;
		if (gm_CompareGameTime(&current_time, &duration_time) < 0) {
			n = gm_GetElapsedMinutes(&zero_time, &current_time);
			fd = gm_GetElapsedMinutes(&zero_time, &duration_time);
			ratio = n / fd;
			gm_AddTime(&duration_time, gm_ClockTimestampNow.a * 24 + current_hour, 0, 0);
			gm_AddTime(&duration_time, -current_hour - d * 24, 0, 0);
			*(GAME_TIMESTAMP*) completion_time = duration_time;
			return ratio;
		}
	}
	return 1.0f;
}

/* ADDRESS: GOLDDETL 0x004f2960 */
/* ADDRESS: GOLDDE 0x00504790 */
void gm_SetEntityLevel(int id, int nk)
{
	unsigned char* o;
	int a;
	int b;

	if (nk != ((unsigned char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id])[0x164]) {
		*(int*) ((unsigned char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id] + 0x174) = 0;
	}
	o = (unsigned char*) gm_GetEntityTableEntry(
		(char*) ((unsigned char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id])
	);
	if (o != 0 && (((unsigned char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id])[2] == 6 ||
				   ((unsigned char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id])[2] == 7 ||
				   ((unsigned char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id])[2] == 5)) {
		a = gm_MapEntityStatRange(
			((unsigned char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id])[0x164]
		);
		o[a + 0x74] = ((unsigned char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id])[0x164];
		b = gm_MapEntityStatRange(nk);
		if (nk < o[b + 0x74] || o[b + 0x74] == 0) {
			o[b + 0x74] = nk;
		}
		d2_BuildingUiRefreshNeeded = 1;
	}
	((unsigned char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id])[0x164] = nk;
}

/* ADDRESS: GOLD 0x00504840 */
/* ADDRESS: GOLDTL 0x00507870 */
/* ADDRESS: GOLDDETL 0x004f2a10 */
/* ADDRESS: GOLDDE 0x00504840 */
int gm_ApplyPromotionRoleChange(ENTITY_SLOT* e)
{
	int v;

	v = 0;
	if (e->home_building.p != 0 && *e->home_building.p == 0x20) {
		v = 0xc;
	}
	else if (e->home_building.p != 0 && *e->home_building.p == 0x1f) {
		v = 0xb;
	}
	else {
		v = e->role_id.u8 - 1;
	}
	cm_BeginPacketFieldDelta((char*) e, e->entity_id.s32);
	cm_AppendCommandSyncField(1, 1, 0x165, (char*) &v);
	cm_SendSetAttribute();
	v = 0;
	cm_BeginPacketFieldDelta((char*) e, e->entity_id.s32);
	cm_AppendCommandSyncField(4, 1, 0x174, (char*) &v);
	cm_SendSetAttribute();
	return -1;
}
#undef ENTITY_VIEW
#endif /* !REBREW_SERVER */

/* Client-only building-kind and guild-hall helpers (discarded). */

#if defined(REBREW_SERVER)
int gm_GetKindStatRange(int kind)
{
	switch (kind) {
	case 4:
		return 0xb;
	case 5:
		return 9;
	case 7:
		return 7;
	case 8:
		return 6;
	case 9:
		return 8;
	case 14:
		return 5;
	case 16:
		return 0xc;
	case 18:
		return 1;
	case 19:
		return 0xa;
	case 20:
		return 2;
	case 21:
		return 3;
	case 22:
		return 4;
	case 29:
		return 0xd;
	case 31:
		return 0xe;
	case 32:
		return 0xf;
	}
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 4123, "gm_GetKindStatRange(): range not found", 1);
	return 0;
}
#else
/* ADDRESS: GOLD 0x005048e0 */
/* ADDRESS: GOLDTL 0x00507910 */
/* ADDRESS: GOLDDETL 0x004f2ab0 */
/* ADDRESS: GOLDDE 0x005048e0 */
int gm_MapBuildingCatToGuildSlot(int k)
{
	switch (k) {
	case 4:
		return 0xb;
	case 5:
		return 9;
	case 7:
		return 7;
	case 8:
		return 6;
	case 9:
		return 8;
	case 14:
		return 5;
	case 16:
		return 0xc;
	case 18:
		return 1;
	case 19:
		return 0xa;
	case 20:
		return 2;
	case 21:
		return 3;
	case 22:
		return 4;
	case 29:
		return 0xd;
	case 31:
		return 0xe;
	case 32:
		return 0xf;
	}
	return 0;
}
#endif

/* Client-only (TL 0x5079f0, discarded): 1 when the guild has a guild hall. */
/* ADDRESS: GOLDDETL 0x004f2b90 */
/* ADDRESS: GOLDDE 0x005049c0 */
int gm_HasGuildHall(int guild)
{
	char* gm_GetGuildHall(int guild);

	return gm_GetGuildHall(guild) != 0;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDDETL 0x004f2bb0 */
/* ADDRESS: GOLDDE 0x005049e0 */
void* gm_FindBuildingTreasury(unsigned char* e)
{
	void* r;
	int t;
	unsigned char c;
	char* o;

	r = 0;
	t = gm_GetBuildingTypeCategory(e[0]);
	if (t == 5) {
		c = ((unsigned char*) &(
			(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
		)[gm_LocalPlayerSlot])[0x169];
		if (c == 0x1e) {
			o = gm_GetGuildHall(2);
		}
		else if (c == 0x1f) {
			o = gm_GetGuildHall(3);
		}
		else if (c == 0x20) {
			o = gm_GetGuildHall(4);
		}
		else if (c == 0x21) {
			o = gm_GetGuildHall(5);
		}
		else {
			o = 0;
		}
		if (o != 0) {
			r = (char*) gm_QueryEntities(((BUILDING_RECORD*) o)->object_list_head.s32, 2, 6, 0, 0x142);
		}
	}
	else if (t == 3) {
		o = gm_GetGuildHall(1);
		r = (char*) gm_QueryEntities(((BUILDING_RECORD*) o)->object_list_head.s32, 2, 6, 0, 0x115);
	}
	return r;
}
#endif /* !REBREW_SERVER */

#if defined(REBREW_SERVER)
void gm_RingGuildHallBell(int guild)
{
	char* gm_GetGuildHall(int guild);
	char* hall;

	hall = gm_GetGuildHall(guild);
	if (guild == 1) {
		gm_QueryEntities(*(int*) (hall + 0x5d), 2, 6, 0, 0x115);
	}
	else {
		gm_QueryEntities(*(int*) (hall + 0x5d), 2, 6, 0, 0x142);
	}
}
#else
/* ADDRESS: GOLDDETL 0x004f2c50 */
/* ADDRESS: GOLDDE 0x00504a80 */
char* gm_FindPublicTreasury(int building_slot)
{
	char* building;

	building = gm_GetGuildHall(building_slot);
	if (building_slot == 1) {
		return (char*) gm_QueryEntities(((BUILDING_RECORD*) building)->object_list_head.s32, 2, 6, 0, 0x115);
	}
	else {
		return (char*) gm_QueryEntities(((BUILDING_RECORD*) building)->object_list_head.s32, 2, 6, 0, 0x142);
	}
}
#endif

/* Maps an occupation code to its group.
 * Codes 0 and 82, and out-of-range codes, return zero. */

/* ADDRESS: GOLDDETL 0x004f2ca0 */
/* ADDRESS: SERVERDE 0x10016910 */
/* ADDRESS: GOLDDE 0x00504ad0 */
int gm_MapEntityStatRange(int stat_id)
{
	switch (stat_id) {
	case 0:
		return 0;
	case 1:
	case 2:
	case 3:
	case 4:
	case 5:
	case 6:
		return 0xb;
	case 7:
	case 8:
	case 9:
	case 10:
	case 0xb:
	case 0xc:
		return 9;
	case 0xd:
	case 0xe:
	case 0xf:
	case 0x10:
	case 0x11:
	case 0x12:
		return 7;
	case 0x13:
	case 0x14:
	case 0x15:
	case 0x16:
	case 0x17:
	case 0x18:
		return 6;
	case 0x19:
	case 0x1a:
	case 0x1b:
	case 0x1c:
	case 0x1d:
	case 0x1e:
		return 8;
	case 0x1f:
	case 0x20:
	case 0x21:
		return 0x10;
	case 0x22:
	case 0x23:
	case 0x24:
	case 0x25:
	case 0x26:
	case 0x27:
		return 5;
	case 0x28:
	case 0x29:
	case 0x2a:
	case 0x2b:
	case 0x2c:
	case 0x2d:
		return 0xc;
	case 0x2e:
	case 0x2f:
	case 0x30:
	case 0x31:
	case 0x32:
	case 0x33:
		return 1;
	case 0x34:
	case 0x35:
	case 0x36:
	case 0x37:
	case 0x38:
	case 0x39:
		return 10;
	case 0x3a:
	case 0x3b:
	case 0x3c:
	case 0x3d:
	case 0x3e:
	case 0x3f:
		return 2;
	case 0x40:
	case 0x41:
	case 0x42:
	case 0x43:
	case 0x44:
	case 0x45:
		return 3;
	case 0x46:
	case 0x47:
	case 0x48:
	case 0x49:
	case 0x4a:
	case 0x4b:
		return 4;
	case 0x4c:
	case 0x4d:
	case 0x4e:
	case 0x4f:
	case 0x50:
	case 0x51:
		return 0xd;
	case 0x59:
	case 0x5a:
	case 0x5b:
	case 0x5c:
	case 0x5d:
	case 0x5e:
		return 0xf;
	case 0x53:
	case 0x54:
	case 0x55:
	case 0x56:
	case 0x57:
	case 0x58:
		return 0xe;
	default:
		return 0;
	}
}

#if defined(REBREW_SERVER)
/* Client-only: the stat range of an item pair id (discarded). */
int gm_MapItemPairRange(unsigned int item)
{
	switch (item) {
	case 0:
		return 0;
	case 1:
	case 2:
		return 0xb;
	case 3:
	case 4:
		return 0x7;
	case 5:
	case 6:
		return 0x6;
	case 7:
	case 8:
		return 0x8;
	case 13:
	case 14:
		return 0x5;
	case 15:
	case 16:
		return 0xc;
	case 17:
	case 18:
		return 0x1;
	case 19:
	case 20:
		return 0xa;
	case 21:
	case 22:
		return 0x2;
	case 23:
	case 24:
		return 0x3;
	case 25:
	case 26:
		return 0x4;
	case 27:
	case 28:
		return 0xd;
	case 31:
	case 32:
		return 0xe;
	case 33:
	case 34:
		return 0xf;
	}
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 4326, "gm_MapItemPairRange(): pair not found", 1);
	return 0;
}
#else
/* ADDRESS: GOLD 0x00504c00 */
/* ADDRESS: GOLDTL 0x00507c30 */
/* ADDRESS: GOLDDETL 0x004f2dd0 */
/* ADDRESS: GOLDDE 0x00504c00 */
int gm_MapEntityToCategorySlot(unsigned int k)
{
	switch (k) {
	case 0:
		return 0;
	case 1:
	case 2:
		return 0xb;
	case 3:
	case 4:
		return 0x7;
	case 5:
	case 6:
		return 0x6;
	case 7:
	case 8:
		return 0x8;
	case 13:
	case 14:
		return 0x5;
	case 15:
	case 16:
		return 0xc;
	case 17:
	case 18:
		return 0x1;
	case 19:
	case 20:
		return 0xa;
	case 21:
	case 22:
		return 0x2;
	case 23:
	case 24:
		return 0x3;
	case 25:
	case 26:
		return 0x4;
	case 27:
	case 28:
		return 0xd;
	case 31:
	case 32:
		return 0xe;
	case 33:
	case 34:
		return 0xf;
	}
	return 0;
}
#endif

/* Returns the opposite index for paired stats, e.g. strength to weakness, charisma to shyness. Used
 * for character stat balancing. */

/*
 * Mirrors/reverses an index's position within its group of 6 consecutive values:
 *   groupStart -> groupStart+5, groupStart+1 -> groupStart+4, etc. Returns 0 if the index doesn't
 *   belong to any known group.
 */
/* ADDRESS: GOLDDETL 0x004f2eb0 */
/* ADDRESS: SERVERDE 0x10016a40 */
/* ADDRESS: GOLDDE 0x00504ce0 */
int gm_GetOppositeStatIndex(int stat_id)
{
	int result;

	result = 0;

	/* Group 1-6 (section A, row 1) */
	if ((stat_id >= 1) && (stat_id <= 6)) {
		return 7 - stat_id;
	}
	/* Group 7-12 (section A, row 2) */
	if ((stat_id >= 7) && (stat_id <= 12)) {
		return 13 - stat_id;
	}
	/* Group 34-39 (section B, row 1) */
	if ((stat_id >= 34) && (stat_id <= 39)) {
		return 40 - stat_id;
	}
	/* Group 40-45 (section B, row 2) */
	if ((stat_id >= 40) && (stat_id <= 45)) {
		return 46 - stat_id;
	}
	/* Group 46-51 (section B, row 3) */
	if ((stat_id >= 46) && (stat_id <= 51)) {
		return 52 - stat_id;
	}
	/* Group 58-63 (section B, row 5) */
	if ((stat_id >= 58) && (stat_id <= 63)) {
		return 64 - stat_id;
	}
	/* Group 64-69 (section B, row 6) */
	if ((stat_id >= 64) && (stat_id <= 69)) {
		return 70 - stat_id;
	}
	/* Group 70-75 (section B, row 7) */
	if ((stat_id >= 70) && (stat_id <= 75)) {
		return 76 - stat_id;
	}
	/* Group 13-18 (section A, row 3) */
	if ((stat_id >= 13) && (stat_id <= 18)) {
		return 19 - stat_id;
	}
	/* Group 52-57 (section B, row 4) */
	if ((stat_id >= 52) && (stat_id <= 57)) {
		return 58 - stat_id;
	}
	/* Group 25-30 (section A, row 5) */
	if ((stat_id >= 25) && (stat_id <= 30)) {
		return 31 - stat_id;
	}
	/* Group 19-24 (section A, row 4) */
	if ((stat_id >= 19) && (stat_id <= 24)) {
		return 25 - stat_id;
	}
	/* Group 76-81 (section C, row 1) */
	if ((stat_id >= 76) && (stat_id <= 81)) {
		return 82 - stat_id;
	}
	/* Group 89-94 (section C, row 3) */
	if ((stat_id >= 89) && (stat_id <= 94)) {
		return 95 - stat_id;
	}
	/* Group 83-88 (section C, row 2) */
	if ((stat_id >= 83) && (stat_id <= 88)) {
		result = 89 - stat_id;
	}
	return result;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDDETL 0x004f2fd0 */
/* ADDRESS: GOLDDE 0x00504e00 */
int gm_GetScaledEntitySkill(char* entity, int index)
{
	return (gm_GetEntitySkill(entity, index) * 252.0f);
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00507e50 */
float gm_GetEntitySkillSquared(char* entity, int index)
{
	float t;

	t = gm_GetEntitySkill(entity, index);
	return t * t;
}
#endif

/* ADDRESS: GOLDTL 0x00507e70 */
/* ADDRESS: GOLDDETL 0x004f2ff0 */
/* ADDRESS: GOLDDE 0x00504e20 */
float gm_CalcSkillDuelScore(char* attacker, char* defender, int skill_index)
{
	float attacker_skill;
	float defender_skill;
	float duel_score_component;

	attacker_skill = gm_GetEntitySkill(attacker, skill_index);
	defender_skill = gm_GetEntitySkill(defender, skill_index);
	duel_score_component = (attacker_skill - defender_skill * defender_skill) * 0.6f + 0.4f;
	return (duel_score_component + ((attacker_skill * attacker_skill - defender_skill) * 0.4f + 0.6f)) * 0.5f;
}
#endif /* !REBREW_SERVER */

/* Client-only: blends two weights 60/40 both ways and averages (discarded). */
/* ADDRESS: GOLDTL 0x00507ed0 */
/* ADDRESS: GOLDDETL 0x004f3050 */
/* ADDRESS: GOLDDE 0x00504e80 */
float gm_BlendWeights(float a, float b)
{
	return (((a - b * b) * 0.6f + 0.4f) + ((a * a - b) * 0.4f + 0.6f)) * 0.5f;
}

#if !defined(REBREW_SERVER)
/* SIZE 0x1d0 */
typedef struct {
	unsigned short id;
	char pad2[0x2c - 2];
	unsigned int skills;
	char pad30[0x80 - 0x30];
	unsigned char level[5];
	char pad85[0x1cc - 0x85];
	unsigned int flags;
} ENTITY_SKILL_VIEW;

/* ADDRESS: GOLDTL 0x00507f10 */
/* ADDRESS: GOLDDETL 0x004f3090 */
/* ADDRESS: GOLDDE 0x00504ec0 */
float gm_GetEntitySkill(char* entity, int skill_index)
{
	ENTITY_SKILL_VIEW* entity_view;
	float skill_value;
	float bonus;
	float penalty;
	HE_ACTION_RECORD* modifier;

	entity_view = (ENTITY_SKILL_VIEW*) entity;
	penalty = 0.0f;
	if (entity_view == 0 || skill_index >= 5) {
		return -1.0f;
	}
	skill_value = entity_view->level[skill_index] * 0.003968254f;
	if (skill_index != 1) {
		bonus = 0.0f;
		for (modifier = he_StartHandlungSearch(2, 2, entity_view->id, 0, 0x82); modifier != 0;
			 modifier = he_fn_Handlung()) {
			if (modifier->f_ac.u8[0] == skill_index) {
				bonus += *(float*) &modifier->f_b0;
			}
			else if (modifier->f_ac.u8[1] == skill_index) {
				bonus += modifier->f_b4.f32;
			}
		}
		if (gm_HasActiveSpecialObject(entity, 0x2c4) == 1) {
			bonus *= 0.5f;
		}
		skill_value += bonus;
	}
	if (skill_index == 3) {
		skill_value += gm_HasActiveSpecialObject(entity, 0x15a) * 0.16666667f;
	}
	switch (skill_index) {
	case 0:
		penalty =
			((entity_view->skills >> 20) & 7) * 0.0555f + ((entity_view->skills >> 4) & 0xf) * 0.03333333432674408;
		break;
	case 1:
		penalty = ((entity_view->skills >> 8) & 0xf) * 0.03333333432674408;
		penalty += ((entity_view->skills >> 20) & 7) * 0.0555f;
		break;
	case 2:
		penalty = ((entity_view->skills >> 17) & 7) * 0.055500001654028894;
		penalty += ((entity_view->skills >> 25) & 0xf) * 0.03333333432674408;
		break;
	case 3:
		penalty = ((entity_view->skills >> 8) & 0xf) * 0.03333333432674408;
		penalty += ((entity_view->skills >> 25) & 0xf) * 0.03333333432674408;
		break;
	case 4:
		penalty =
			((entity_view->skills >> 12) & 3) * 0.16666667f + ((entity_view->skills >> 4) & 0xf) * 0.03333333432674408;
		break;
	}
	skill_value -= penalty;
	if (skill_index == 4) {
		if (entity_view->flags & 0x400) {
			skill_value += 0.5f;
		}
	}
	else if (skill_index == 3) {
		if (entity_view->flags & 0x200) {
			skill_value += 0.5f;
		}
	}
	else if (skill_index == 2) {
		if (entity_view->flags & 0x800) {
			skill_value += 0.5f;
		}
	}
	skill_value = (1.0f < skill_value ? 1.0f : skill_value) > 0.0f ? (1.0f < skill_value ? 1.0f : skill_value) : 0.0f;
	if (he_HasNoActiveAction0x9b(entity) == 0) {
		if (gm_HasActiveSpecialObject(entity, 0x2c4) == 0) {
			return skill_value * 0.5f;
		}
		return skill_value * 0.75f;
	}
	return skill_value;
}
#endif /* !REBREW_SERVER */

/* Client-only (TL 0x508220, discarded): copies the 12-byte record of kind (0..9) from the table at
 * gm_SeasonHoursAndAfflictionKinds + 8, record 0 and result 0 for kind 10 and above. The client's copy of the table
 * (0x696540..0x6965d8) holds the same 152 bytes; the server keeps it unreferenced in spiel_data.c. */
typedef struct {
	unsigned int v[3];
} KIND_REC;

#if defined(REBREW_SERVER)
extern unsigned int gm_SeasonHoursAndAfflictionKinds[38];
int gm_GetKindRecord(int kind, KIND_REC* out)
{
	if (kind >= 10) {
		*out = ((KIND_REC*) (gm_SeasonHoursAndAfflictionKinds + 8))[0];
		return 0;
	}
	*out = ((KIND_REC*) (gm_SeasonHoursAndAfflictionKinds + 8))[kind];
	return 1;
}
#else
/* ADDRESS: GOLDDETL 0x004f33a0 */
/* ADDRESS: GOLDDE 0x005051d0 */
int gm_GetKindRecord(int idx, SeasonKindRecord* out)
{
	if (idx >= 10) {
		*out = gm_SeasonKindRecords[0];
		return 0;
	}
	*out = gm_SeasonKindRecords[idx];
	return 1;
}

typedef struct {
	unsigned int b0 : 4;
	unsigned int b4 : 4;
	unsigned int b8 : 4;
	unsigned int b12 : 2;
	unsigned int b14 : 3;
	unsigned int b17 : 3;
	unsigned int b20 : 3;
	unsigned int b23 : 2;
	unsigned int b25 : 4;
} DISEASE_FLAGS;

/* ADDRESS: GOLD 0x00505230 */
/* ADDRESS: GOLDTL 0x00508280 */
/* ADDRESS: GOLDDETL 0x004f3400 */
/* ADDRESS: GOLDDE 0x00505230 */
int gm_ApplyRandomDisease(char* entity, unsigned int* selectionOut, float* valueOut)
{
	DISEASE_FLAGS flags;
	int avail[8];
	SeasonKindRecord s;
	DISEASE_FLAGS v;
	int n;
	int i;
	int id;
	int r;
	int cost;
	float f;

	avail[0] = 0;
	avail[1] = 0;
	avail[2] = 0;
	avail[3] = 0;
	avail[4] = 0;
	avail[5] = 0;
	avail[6] = 0;
	avail[7] = 0;
	flags = *(DISEASE_FLAGS*) (entity + 0x2c);
	if (flags.b4 == 0) {
		avail[0] = 1;
	}
	if (flags.b8 == 0) {
		avail[1] = 1;
	}
	if (flags.b12 == 0) {
		avail[2] = 1;
	}
	if (flags.b14 == 0) {
		avail[3] = 1;
	}
	if (flags.b17 == 0) {
		avail[4] = 1;
	}
	if (flags.b20 == 0) {
		avail[5] = 1;
	}
	if (flags.b23 == 0) {
		avail[6] = 1;
	}
	if (flags.b25 == 0) {
		avail[7] = 1;
	}
	i = gm_RandomMod(8) & 0xffff;
	n = 8;
	do {
		if (avail[i] == 1) {
			goto found;
		}
		n--;
		i = (i + 1) % 8;
	} while (n != 0);
fail:
	return 0;
found:
	if (i == -1) {
		goto fail;
	}
	if (i >= 8) {
		goto fail;
	}
	flags = *(DISEASE_FLAGS*) (entity + 0x2c);
	id = i + 2;
	if (gm_GetKindRecord(id, &s) == 0) {
		goto fail;
	}
	r = gm_RandomMod(s.flags);
	cost = ((float) r * s.value);
	if (selectionOut != 0) {
		*selectionOut = r != 0 ? id : 0;
	}
	if (r == 0) {
		goto fail;
	}
	if (id == 2) {
		flags.b4 = r;
	}
	else if (id == 3) {
		flags.b8 = r;
	}
	else if (id == 4) {
		flags.b12 = r;
	}
	else if (id == 5) {
		flags.b14 = r;
	}
	else if (id == 6) {
		flags.b17 = r;
	}
	else if (id == 7) {
		flags.b20 = r;
	}
	else if (id == 8) {
		flags.b23 = r;
	}
	else if (id == 9) {
		flags.b25 = r;
	}
	v = flags;
	cm_BeginPacketFieldDelta(entity, *(int*) (entity + 4));
	cm_AppendPacketFieldDelta(4, 1, 0x2c, &v);
	cm_RequestChangeAttribute();
	f = gm_ApplyEntityHealthDelta(*(unsigned short*) entity, -cost);
	if (valueOut != 0) {
		*valueOut = f;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x004f3610 */
/* ADDRESS: GOLDDE 0x00505440 */
float gm_ApplyPlagueInfection(char* p)
{
	SeasonKindRecord s;
	int r;
	int flags;
	int nf;

	flags = *(int*) (p + 0x2c);
	if (flags & 0xf) {
		return 0.0f;
	}
	if (!gm_GetKindRecord(1, &s)) {
		return 0.0f;
	}
	r = gm_RandomMod(s.flags);
	if (r == 0) {
		return 0.0f;
	}
	nf = ((r ^ flags) & 0xf) ^ flags;
	cm_BeginPacketFieldDelta(p, *(int*) (p + 4));
	cm_AppendPacketFieldDelta(4, 1, 0x2c, &nf);
	cm_RequestChangeAttribute();
	return gm_ApplyEntityHealthDelta(*(unsigned short*) p, -(int) (r * s.value));
}

typedef struct ENTITY_DEFECT_WORD {
	unsigned int reserved_low : 4;
	unsigned int mode2 : 4;
	unsigned int mode3 : 4;
	unsigned int mode4 : 2;
	unsigned int mode5 : 3;
	unsigned int reserved_high : 15;
} ENTITY_DEFECT_WORD;

/* ADDRESS: GOLDTL 0x00508540 */
/* ADDRESS: GOLDDETL 0x004f36c0 */
/* ADDRESS: GOLDDE 0x005054f0 */
int gm_ApplyRandomEntityDefect(int* rec, int unused, void* out)
{
	int avail[4];
	int sel[4];
	int r;
	int left;
	int mode;
	int flags;
	ENTITY_DEFECT_WORD encoded;
	int value;
	int amount;

	avail[0] = 0;
	avail[1] = 0;
	avail[2] = 0;
	avail[3] = 0;
	sel[0] = 2;
	sel[1] = 3;
	sel[2] = 4;
	sel[3] = 5;
	flags = rec[0xb];
	if ((flags & 0xf0) == 0) {
		avail[0] = 1;
	}
	if ((flags & 0xf00) == 0) {
		avail[1] = 1;
	}
	if ((flags & 0x3000) == 0) {
		avail[2] = 1;
	}
	if ((flags & 0x1c000) == 0) {
		avail[3] = 1;
	}
	r = gm_RandomMod(4);
	left = 4;
	do {
		if (avail[r] == 1) {
			break;
		}
		left--;
		r = (r + 1) % 4;
		if (left == 0) {
			return 0;
		}
	} while (1);
	if (r == -1) {
		return 0;
	}
	mode = sel[r];
	if (gm_GetKindRecord(mode, (SeasonKindRecord*) avail) == 0) {
		return 0;
	}
	r = gm_RandomMod(((double) (unsigned int) avail[2] * 0.5));
	if (r == 0) {
		return 0;
	}
	amount = ((float) r * *(float*) &avail[1]);
	memcpy(&encoded, rec + 0xb, sizeof(encoded));
	if (mode == 2) {
		encoded.mode2 = r;
	}
	else if (mode == 3) {
		encoded.mode3 = r;
	}
	else if (mode == 4) {
		encoded.mode4 = r;
	}
	else if (mode == 5) {
		encoded.mode5 = r;
	}
	memcpy(&value, &encoded, sizeof(value));
	cm_BeginPacketFieldDelta((char*) rec, rec[1]);
	cm_AppendPacketFieldDelta(4, 1, 0x2c, &value);
	cm_RequestChangeAttribute();
	gm_ApplyEntityHealthDelta(*(short*) rec, -amount);
	return mode;
}

typedef struct {
	unsigned int b0 : 14;
	unsigned int b14 : 3;
	unsigned int b17 : 3;
	unsigned int b20 : 3;
	unsigned int b23 : 2;
} AFFLICTION_FLAGS;

/* Picks the first free animation slot from a random start, updates the four
 * packed flags fields for the chosen slot and hands the record to the pool. */
/* ADDRESS: GOLDTL 0x005086f0 */
/* ADDRESS: GOLDDETL 0x004f3870 */
/* ADDRESS: GOLDDE 0x005056a0 */
unsigned int gm_ApplyRandomAffliction(unsigned short* objectContext)
{
	int ids[4];
	int avail[4];
	AFFLICTION_FLAGS flags;
	AFFLICTION_FLAGS v;
	int id;
	int i;
	int n;
	int value;

	avail[0] = 0;
	avail[1] = 0;
	avail[2] = 0;
	avail[3] = 0;
	ids[0] = 5;
	ids[1] = 6;
	ids[2] = 7;
	ids[3] = 8;
	flags = *(AFFLICTION_FLAGS*) ((char*) objectContext + 0x2c);
	if (flags.b14 == 0) {
		avail[0] = 1;
	}
	if (flags.b17 == 0) {
		avail[1] = 1;
	}
	if (flags.b20 == 0) {
		avail[2] = 1;
	}
	if (flags.b23 == 0) {
		avail[3] = 1;
	}
	i = gm_RandomMod(4) & 0xffff;
	n = 4;
	while (1) {
		if (avail[i] == 1) {
			break;
		}
		n--;
		i = (i + 1) % 4;
		if (n == 0) {
			return 0;
		}
	}
	if (i == -1) {
		return 0;
	}
	id = ids[i];
	if (gm_GetKindRecord(id, (SeasonKindRecord*) avail) == 0) {
		return 0;
	}
	value = gm_RandomMod(((double) (unsigned int) avail[2] * 0.5)) & 0xffff;
	if (value == 0) {
		return 0;
	}
	n = ((float) value * *(float*) &avail[1]);
	flags = *(AFFLICTION_FLAGS*) ((char*) objectContext + 0x2c);
	/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
	if (id == 5) {
		flags.b23 = value;
	}
	else if (id == 6) {
		flags.b17 = value;
	}
	else if (id == 7) {
		flags.b20 = value;
	}
	else if (id == 8) {
		flags.b23 = value;
	}
	v = flags;
	cm_BeginPacketFieldDelta((char*) objectContext, ((ENTITY_SLOT*) objectContext)->entity_id.s32);
	cm_AppendPacketFieldDelta(4, 1, 0x2c, &v);
	cm_RequestChangeAttribute();
	gm_ApplyEntityHealthDelta(*objectContext, -n);
	return id;
}

/* ADDRESS: GOLDDETL 0x004f3a10 */
/* ADDRESS: GOLDDE 0x00505840 */
int gm_CureRandomAffliction(char* o)
{
	int has[8];
	unsigned int flags;
	unsigned int f;
	int result;
	int i;
	int k;
	int idx;

	result = 0;
	has[0] = 0;
	has[1] = 0;
	has[2] = 0;
	has[3] = 0;
	has[4] = 0;
	has[5] = 0;
	has[6] = 0;
	has[7] = 0;
	if ((*(unsigned int*) (o + 0x2c) & 0xf0) > 0) {
		has[0] = 1;
	}
	if ((*(unsigned int*) (o + 0x2c) & 0xf00) > 0) {
		has[1] = 1;
	}
	if ((*(unsigned int*) (o + 0x2c) & 0x3000) > 0) {
		has[2] = 1;
	}
	if ((*(unsigned int*) (o + 0x2c) & 0x1c000) > 0) {
		has[3] = 1;
	}
	if ((*(unsigned int*) (o + 0x2c) & 0xe0000) > 0) {
		has[4] = 1;
	}
	if ((*(unsigned int*) (o + 0x2c) & 0x700000) > 0) {
		has[5] = 1;
	}
	if ((*(unsigned int*) (o + 0x2c) & 0x1800000) > 0) {
		has[6] = 1;
	}
	if ((*(unsigned int*) (o + 0x2c) & 0x1e000000) > 0) {
		has[7] = 1;
	}
	i = gm_RandomMod(8);
	idx = -1;
	for (k = 8; k != 0;) {
		if (has[i] == 1) {
			idx = i;
			break;
		}
		k--;
		i = (i + 1) % 8;
	}
	if (idx == -1) {
		return 0;
	}
	f = *(unsigned int*) (o + 0x2c);
	if (idx == 0) {
		f &= ~0xf0;
		result = 2;
	}
	else if (idx == 1) {
		f &= ~0xf00;
		result = 3;
	}
	else if (idx == 2) {
		f &= ~0x3000;
		result = 4;
	}
	else if (idx == 3) {
		f &= ~0x1c000;
		result = 5;
	}
	else if (idx == 4) {
		f &= ~0xe0000;
		result = 6;
	}
	else if (idx == 5) {
		f &= ~0x700000;
		result = 7;
	}
	else if (idx == 6) {
		f &= ~0x1800000;
		result = 8;
	}
	else if (idx == 7) {
		f &= ~0x1e000000;
		result = 9;
	}
	flags = f;
	cm_BeginPacketFieldDelta(o, *(int*) (o + 4));
	cm_AppendPacketFieldDelta(4, 1, 0x2c, &flags);
	cm_RequestChangeAttribute();
	return result;
}

/* ADDRESS: GOLDDETL 0x004f3ba0 */
/* ADDRESS: GOLDDE 0x005059d0 */
int gm_ConsumeRandomEntitySlotBit(ENTITY_SLOT* o)
{
	int has[4];
	unsigned int flags;
	unsigned int f;
	int result;
	int i;
	int k;
	int idx;

	result = 0;
	has[0] = 0;
	has[1] = 0;
	has[2] = 0;
	has[3] = 0;
	if ((o->affliction_flags.u32 & 0xf0) > 0) {
		has[0] = 1;
	}
	if ((o->affliction_flags.u32 & 0xf00) > 0) {
		has[1] = 1;
	}
	if ((o->affliction_flags.u32 & 0x3000) > 0) {
		has[2] = 1;
	}
	if ((o->affliction_flags.u32 & 0x1c000) > 0) {
		has[3] = 1;
	}
	i = gm_RandomMod(4);
	idx = -1;
	for (k = 4; k != 0;) {
		if (has[i] == 1) {
			idx = i;
			break;
		}
		k--;
		i = (i + 1) % 4;
	}
	if (idx == -1) {
		return 0;
	}
	f = o->affliction_flags.u32;
	if (idx == 0) {
		f &= ~0xf0;
		result = 2;
	}
	else if (idx == 1) {
		f &= ~0xf00;
		result = 3;
	}
	else if (idx == 2) {
		f &= ~0x3000;
		result = 4;
	}
	else if (idx == 3) {
		f &= ~0x1c000;
		result = 5;
	}
	flags = f;
	cm_BeginPacketFieldDelta((char*) o, o->entity_id.s32);
	cm_AppendPacketFieldDelta(4, 1, 0x2c, &flags);
	cm_RequestChangeAttribute();
	return result;
}

/* ADDRESS: GOLDDETL 0x004f3ca0 */
/* ADDRESS: GOLDDE 0x00505ad0 */
int gm_ClearRandomSicknessBit(ENTITY_SLOT* o)
{
	int has[4];
	unsigned int flags;
	unsigned int f;
	int result;
	int i;
	int k;
	int idx;

	result = 0;
	has[0] = 0;
	has[1] = 0;
	has[2] = 0;
	has[3] = 0;
	if ((o->affliction_flags.u32 & 0xe0000) > 0) {
		has[0] = 1;
	}
	if ((o->affliction_flags.u32 & 0x700000) > 0) {
		has[1] = 1;
	}
	if ((o->affliction_flags.u32 & 0x1800000) > 0) {
		has[2] = 1;
	}
	if ((o->affliction_flags.u32 & 0xf00) > 0) {
		has[3] = 1;
	}
	i = gm_RandomMod(4);
	idx = -1;
	for (k = 4; k != 0;) {
		if (has[i] == 1) {
			idx = i;
			break;
		}
		k--;
		i = (i + 1) % 4;
	}
	if (idx == -1) {
		return 0;
	}
	f = o->affliction_flags.u32;
	if (idx == 0) {
		f &= ~0xe0000;
		result = 6;
	}
	else if (idx == 1) {
		f &= ~0x700000;
		result = 7;
	}
	else if (idx == 2) {
		f &= ~0x1800000;
		result = 8;
	}
	else if (idx == 3) {
		f &= ~0xf00;
		result = 3;
	}
	flags = f;
	cm_BeginPacketFieldDelta((char*) o, o->entity_id.s32);
	cm_AppendPacketFieldDelta(4, 1, 0x2c, &flags);
	cm_RequestChangeAttribute();
	return result;
}
#endif /* !REBREW_SERVER */

/* Client-only (TL 0x508c30, discarded): fills arr with 0..n-1 and swaps n/2 + max(n/4, 1) random
 * distinct pairs. */
/* ADDRESS: GOLDTL 0x00508c30 */
/* ADDRESS: GOLDDETL 0x004f3db0 */
/* ADDRESS: GOLDDE 0x00505be0 */
void gm_ShuffleBytes(unsigned char n, unsigned char* arr)
{
	unsigned char i;
	int k;
	unsigned char cnt;
	unsigned char a;
	unsigned char b;
	unsigned char t;

	for (i = 0; i < n; i++) {
		arr[i] = i;
	}
	if (n < 2) {
		return;
	}
	k = n / 4 > 1 ? n / 4 : 1;
	i = 0;
	cnt = n / 2 + k;
	while (i < cnt) {
		a = (unsigned char) gm_RandomMod(n);
		b = (unsigned char) gm_RandomMod(n);
		if (a != b) {
			t = arr[a];
			arr[a] = arr[b];
			arr[b] = t;
			i++;
		}
	}
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDDETL 0x004f3e70 */
/* ADDRESS: GOLDDE 0x00505ca0 */
void gm_GenerateShuffledIndices(unsigned char n, int* arr)
{
	int i;
	int j;
	int cnt;
	unsigned int a;
	unsigned int b;
	int t;

	for (i = 0; i < n; i++) {
		arr[i] = i;
	}
	if (n < 2) {
		return;
	}
	cnt = (n >> 1) + ((n & 0xfc) > 4 ? n >> 2 : 1);
	j = 0;
	while (j < cnt) {
		a = gm_RandomMod(n);
		b = gm_RandomMod(n);
		if (a != b) {
			t = arr[a];
			arr[a] = arr[b];
			arr[b] = t;
			j++;
		}
	}
}

/* ADDRESS: GOLDDETL 0x004f3f00 */
/* ADDRESS: GOLDDE 0x00505d30 */
void gm_RandomizeIntArray(unsigned int n, int* arr)
{
	unsigned int c;
	int cnt;
	int j;
	unsigned int a;
	unsigned int b;
	int t;

	if (n < 2) {
		return;
	}
	c = n >> 2;
	if (c <= 1) {
		c = 1;
	}
	cnt = (n >> 1) + c;
	j = 0;
	while (j < cnt) {
		a = gm_RandomMod(n);
		b = gm_RandomMod(n);
		if (a != b) {
			t = arr[a];
			arr[a] = arr[b];
			arr[b] = t;
			j++;
		}
	}
}
#endif /* !REBREW_SERVER */

/* Produces a random delta for stat variation during entity creation or level-up events. */

/* PROVEN (msvc6: float-cast compare with fcomp [const], shared ternary call) */

/* ADDRESS: GOLDDETL 0x004f3f70 */
/* ADDRESS: SERVERDE 0x10016b60 */
/* ADDRESS: GOLDDE 0x00505da0 */
char gm_RandomStatModifier(char stat_value)
{
	char result;

	/* The volatile byte read keeps the parameter's low byte in bl; the mask
	 * below then reloads the full dword and homes it in the parameter slot,
	 * which is what fild reads. A plain read lets msvc6 fold both into one
	 * dword load. */
	result = *(volatile char*) &stat_value;
	if (result == 0) {
		result = (char) (gm_RandomMod(0x2a) + 0x15);
	}
	else {
		result += (char) gm_RandomMod((float) (*(int*) &stat_value & 0xff) >= g_const_42_0 ? 0xb : 6);
	}
	return result;
}

/* Looks up an integer ID in the global entity table. Returns a pointer to the matching entity, or 0 if not found. */
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
/* ADDRESS: SERVERDE 0x10016bb0 */
/* ADDRESS: GOLDDE 0x00505df0 */
int gm_LookupEntityRecordById(int search_id)
{
	char* base_cursor;
	int i;
	i = 0;
	base_cursor = (char*) &(*(int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4));
	while ((int) base_cursor <
		   (int) ((char*) &(*(int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + 0x65400)) {
		if (*(unsigned short*) (base_cursor - 4) != 0xFFFF) {
			if (*(int*) base_cursor == search_id) {
				return i * 0x21C + (int) spiel_ActorSlots.gm_EntitySlotTable;
			}
		}
		base_cursor += 0x21C;
		i++;
	}
	return 0;
}
#endif
#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)

/* ADDRESS: GOLDTL 0x00508e40 */
/* ADDRESS: GOLDDETL 0x004f3fc0 */
int gm_LookupEntityRecordById(int id)
{
	int i;
	int a;

	for (i = 0, a = (int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4);
		 a < (int) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + 0x65400);
		 a += 0x21c, i++) {
		if (*(unsigned short*) (a - 4) != 0xffff && *(int*) a == id) {
			return (int) ((int) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) - 4) + i * 540);
		}
	}
	return 0;
}
#endif
/* Client-only age, rank and family helpers (discarded). */

#if defined(REBREW_SERVER)
float gm_GetEntityAge(int slot)
{
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 4547, "gm_GetEntityAge(): enter", 1);
	return (float) *(unsigned short*) (spiel_ActorSlots.gm_EntitySlotTable + 0xa + (slot & 0xffff) * 0x21c);
}
#else
/* ADDRESS: GOLDTL 0x00508e80 */
/* ADDRESS: GOLDDETL 0x004f4000 */
/* ADDRESS: GOLDDE 0x00505e30 */
float gm_GetEntityAge(unsigned short a)
{
	return *(unsigned short*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0xa) + a * 540);
}
#endif

#if defined(REBREW_SERVER)
int gm_GetOfficeRank(unsigned short slot, int skip_parent)
{
	int amt_GetRoleTemplate(int role, void* out);
	int tmpl[6];
	unsigned short* parent;
	int rank;
	int up;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 4561, "gm_GetOfficeRank(): enter", 1);
	if (*(int*) (spiel_ActorSlots.gm_EntitySlotTable + 4 + slot * 0x21c) == -1 ||
		spiel_ActorSlots.gm_EntitySlotTable[8 + slot * 0x21c] == 0) {
		return 0;
	}
	if (amt_GetRoleTemplate(spiel_ActorSlots.gm_EntitySlotTable[0x166 + slot * 0x21c], tmpl) == 0) {
		return 1;
	}
	rank = (tmpl[2] & 0xff) + 1;
	if ((char) tmpl[2] == 10 || skip_parent != 0) {
		return rank;
	}
	parent = (unsigned short*) gm_LookupEntityRecordById(*(int*) (spiel_ActorSlots.gm_EntitySlotTable + 0x60 +
																  slot * 0x21c));
	if (parent == 0) {
		return rank;
	}
	up = gm_GetOfficeRank(*parent, 1);
	if (rank > up) {
		return rank;
	}
	return gm_GetOfficeRank(*parent, 1);
}
#else
/* ADDRESS: GOLDTL 0x00508eb0 */
/* ADDRESS: GOLD 0x00505e60 */
/* ADDRESS: GOLDDE 0x00505e60 */
/* ADDRESS: GOLDDETL 0x004f4030 */
int amt_GetEffectiveRoleLevel(unsigned short id, int skip_parent)
{
	Rec18_68da68 rec;
	int level;
	ENTITY_SLOT* entity;
	int idx;

	idx = id * 0x21c;
	if (*(int*) ((int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + idx) == -1 ||
		*(unsigned char*) (((int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + 0x4) + idx) <=
			0) {
		return 0;
	}
	if (!amt_GetRoleTemplate(
			*(unsigned char*) (((int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + 0x162) + idx),
			&rec
		)) {
		return 1;
	}
	level = (*(unsigned int*) ((char*) &rec + 8) & 0xff) + 1;
	if ((char) *(unsigned int*) ((char*) &rec + 8) == '\n') {
		return level;
	}
	if (skip_parent != 0) {
		return level;
	}
	entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(
		*(int*) (((int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + 0x5c) + idx)
	);
	if (entity != 0) {
		if (level > amt_GetEffectiveRoleLevel(entity->entity_index.u16, 1)) {
			return level;
		}
		return amt_GetEffectiveRoleLevel(entity->entity_index.u16, 1);
	}
	return level;
}
#endif

#if defined(REBREW_SERVER)
int gm_GetCouncilRank(unsigned short slot, int skip_parent)
{
	int amt_GetRoleTemplate(int role, void* out);
	int tmpl[6];
	unsigned short* parent;
	int rank;
	int up;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 4592, "gm_GetCouncilRank(): enter", 1);
	if (*(int*) (spiel_ActorSlots.gm_EntitySlotTable + 4 + slot * 0x21c) == -1 ||
		spiel_ActorSlots.gm_EntitySlotTable[8 + slot * 0x21c] == 0) {
		return 0;
	}
	if (amt_GetRoleTemplate(spiel_ActorSlots.gm_EntitySlotTable[0x167 + slot * 0x21c], tmpl) == 0) {
		return 1;
	}
	rank = (tmpl[2] & 0xff) + 1;
	if ((char) tmpl[2] == 10 || skip_parent != 0) {
		return rank;
	}
	parent = (unsigned short*) gm_LookupEntityRecordById(*(int*) (spiel_ActorSlots.gm_EntitySlotTable + 0x60 +
																  slot * 0x21c));
	if (parent == 0) {
		return rank;
	}
	up = gm_GetCouncilRank(*parent, 1);
	if (rank > up) {
		return rank;
	}
	return gm_GetCouncilRank(*parent, 1);
}
#else
/* ADDRESS: GOLDTL 0x00508f80 */
/* ADDRESS: GOLDDETL 0x004f4100 */
/* ADDRESS: GOLDDE 0x00505f30 */
int gm_GetEntityOfficeRank(unsigned short slotId, int directOnly)
{
	Rec18_68da68 rec;
	int value;
	ENTITY_SLOT* entity;
	int idx;

	idx = slotId * 0x21c;
	if (*(int*) ((int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + idx) == -1 ||
		*(unsigned char*) (((int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + 0x4) + idx) <=
			0) {
		return 0;
	}
	if (!amt_GetRoleTemplate(
			*(unsigned char*) (((int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + 0x163) + idx),
			&rec
		)) {
		return 1;
	}
	value = (*(unsigned int*) ((char*) &rec + 8) & 0xff) + 1;
	if ((char) *(unsigned int*) ((char*) &rec + 8) == '\n') {
		return value;
	}
	if (directOnly != 0) {
		return value;
	}
	entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(
		*(int*) (((int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + 0x5c) + idx)
	);
	if (entity != 0) {
		if (value > gm_GetEntityOfficeRank(entity->entity_index.u16, 1)) {
			return value;
		}
		return gm_GetEntityOfficeRank(entity->entity_index.u16, 1);
	}
	return value;
}
#endif

#pragma pack(push, 1)
typedef struct {
	unsigned char day;
	unsigned char month;
	short year;
	int time;
	short rest;
} PACKED_TIME;
#pragma pack(pop)

#if defined(REBREW_SERVER)
/* Client-only (TL 0x509050, discarded): a packed date for an entity, from its age record (+0x28, or
 * the current year once +8 is set) less its +0xa word, with day and month drawn from its +0x30 seed. */
void gm_GetEntityDate(char* entity, PACKED_TIME* out)
{
	void gm_PackGameTime(int* src, char* dst);
	struct blk14 time;
	PACKED_TIME packed;
	unsigned int seed;
	int year;

	time = *(struct blk14*) &(*(int*) (&gm_ClockTimestampNow));
	year = time.a;
	if (entity[8] == 0) {
		year = *(short*) (entity + 0x28);
	}
	year -= *(unsigned short*) (entity + 0xa);
	time.a = year;
	gm_PackGameTime(&time.a, (char*) &packed);
	seed = *(unsigned int*) (entity + 0x30) ^ packed.year;
	packed.month = (unsigned char) (((seed >> 3) % 13 + year % 11) % 12 + 1);
	packed.day = (unsigned char) ((seed >> 5) % 28 + 1);
	*out = packed;
}
#else
/* ADDRESS: GOLD 0x00506000 */
/* ADDRESS: GOLDTL 0x00509050 */
/* ADDRESS: GOLDDETL 0x004f41d0 */
/* ADDRESS: GOLDDE 0x00506000 */
void gm_GetEntityDate(ENTITY_SLOT* entity, PACKED_TIME* out)
{
	struct blk14 time;
	PACKED_TIME packed;
	unsigned int seed;
	int year;

	time = *(struct blk14*) &gm_ClockTimestampNow;
	year = time.a;
	if (entity->health.c == 0) {
		year = entity->season_born;
	}
	year -= entity->profession_type;
	time.a = year;
	gm_PackGameTime(&time.a, (char*) &packed);
	seed = entity->f_30 ^ packed.year;
	packed.month = (((seed >> 3) % 13 + year % 11) % 12 + 1);
	packed.day = ((seed >> 5) % 28 + 1);
	*out = packed;
}
#endif

#if defined(REBREW_SERVER)
int gm_GetBirthday(char* entity, unsigned char* out)
{
	void gm_PackGameTime(int* src, char* dst);
	int time[4];
	char packed[12];
	unsigned int seed;
	int age;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 4659, "gm_GetBirthday(): enter", 1);
	if (entity[8] != 0) {
		return 0;
	}
	age = *(short*) (entity + 0x28);
	time[0] = age;
	gm_PackGameTime(time, packed);
	seed = *(unsigned int*) (entity + 0x30) ^ *(short*) (packed + 2);
	out[1] = (unsigned char) (((seed >> 3) % 7 + age % 19) % 12 + 1);
	out[0] = (unsigned char) ((seed >> 5) % 28 + 1);
	*(short*) (out + 2) = *(short*) (packed + 2);
	return 1;
}
#else
#pragma pack(push, 1)
typedef struct {
	int a;
	int b;
	short c;
} GM_PACKED_BIRTH_TIME;

#pragma pack(pop)
/* ADDRESS: GOLDTL 0x00509120 */
/* ADDRESS: GOLDDETL 0x004f42a0 */
/* ADDRESS: GOLDDE 0x005060d0 */
int gm_CalcPersonBirthDate(ENTITY_SLOT* person, char* outDate)
{
	int gameTime[4];
	char packed[12];
	unsigned int seed;
	int age;

	if (person->health.c != 0) {
		return 0;
	}
	gameTime[0] = person->season_born;
	age = gameTime[0];
	gm_PackGameTime(gameTime, packed);
	seed = *(short*) (packed + 2) ^ person->f_30;
	packed[1] = (((seed >> 3) % 7 + age % 0x13) % 0xc + 1);
	packed[0] = ((seed >> 5) % 0x1c + 1);
	*(GM_PACKED_BIRTH_TIME*) outDate = *(GM_PACKED_BIRTH_TIME*) packed;
	return 1;
}

typedef struct {
	unsigned short id;
	short pad;
	int count;
	float ratio;
	float vc;
	float v10;
	float v14;
	float v18;
	float comb;
	int points;
} PLAYER_RANK_ROW;

/* ADDRESS: GOLDTL 0x005091d0 */
/* ADDRESS: GOLD 0x00506180 */
/* ADDRESS: GOLDDE 0x00506180 */
/* ADDRESS: GOLDDETL 0x004f4350 */
void gm_RankPlayers(int* pn, PLAYER_RANK_ROW* rows)
{
	int max;
	char buf[0x100];
	int n;
	int i;
	int j;
	int sum;
	int cnt;
	int tmp[6];
	int v;
	float fsum;
	float fpts;
	float statValue;
	unsigned char* p;
	PLAYER_RANK_ROW* q;
	PLAYER_RANK_ROW* r;
	int off;

	max = 0;
	i = 0;
	n = 0;
	q = rows;
	p = (unsigned char*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x2);
	do {
		if (n >= 8) {
			break;
		}
		if (*p == 6 || *p == 7 || *p == 5) {
			q->id = i;
			n++;
			q++;
		}
		p += 0x21c;
		i++;
	} while ((int) p < ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x65402));
	*pn = n;
	if (n == 0) {
		return;
	}
	for (i = 0; i < *pn; i++) {
		r = rows + i;
		sum = 0;
		off = r->id * 0x21c;
		p = (unsigned char*) (off + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x80));
		for (j = 0; j < 5; j++) {
			sum += *p++;
		}
		r->v18 = (float) sum * 0.0007936508f;
		r->vc =
			(float) *(unsigned char*) (off + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0xd)) * 0.11111111f;
		amt_GetRoleTemplate(
			*(unsigned char*) (off + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x166)),
			(Rec18_68da68*) tmp
		);
		statValue = (tmp[2] & 0xff);
		amt_GetRoleTemplate(
			*(unsigned char*) (r->id * 0x21c + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x169)),
			(Rec18_68da68*) tmp
		);
		r->v10 = ((float) (tmp[2] & 0xff) + statValue) * 0.07692308f;
		fsum = 0.0f;
		j = 0;
		cnt = 0;
		for (p = (unsigned char*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x2);
			 (int) p < ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x65402);
			 j++, p += 0x21c) {
			if (j == r->id) {
				continue;
			}
			if (*(unsigned short*) (p - 2) == 0xffff) {
				continue;
			}
			if (*p == 6 || *p == 7 || *p == 5 || *p == 4) {
				fsum += gm_CalcEntityFavor(r->id, j, 1);
				cnt++;
			}
		}
		r->v14 = fsum * 0.01f / (float) cnt;
		v = gm_CalcPersonWealth(r->id);
		if (v > 1) {
			v = gm_CalcPersonWealth(r->id);
		}
		else {
			v = 1;
		}
		r->count = v;
		if (v > max) {
			max = v;
		}
	}
	fpts = (float) max * 0.0001f;
	for (i = 0; i < *pn; i++) {
		r = rows + i;
		r->ratio = (float) r->count / (float) max;
		fsum = r->vc;
		fsum += r->v10;
		fsum += r->v14;
		fsum *= 0.15f;
		fsum += r->ratio * 0.3f;
		r->comb = fsum + r->v18 * 0.25f;
		r->points = (fpts * r->comb);
		sprintf(
			buf,
			"player %i: sum:%f points:%i verm\xf6gen:%i vermoegen_trend:%f ansehen:%f talente:%f amt:%f",
			i,
			(double) r->comb,
			r->points,
			r->count,
			(double) r->ratio,
			(double) r->v14,
			(double) r->v18,
			(double) r->v10
		);
	}
}
#endif /* !REBREW_SERVER */

#if defined(REBREW_SERVER)
int gm_CanMarry(char* subject, char* candidate)
{
	int sim_IsUnderage(int slot);
	char* other;
	int age_diff;
	int i;
	int first;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 4682, "gm_CanMarry(): enter", 1);
	age_diff = (unsigned char) candidate[0x58] - (unsigned char) subject[0x58];
	if (candidate[8] == 0) {
		return 0;
	}
	for (i = 0; i < 8; i++) {
		if (*(int*) (subject + 0x5c + i * 4) == *(int*) (candidate + 4)) {
			break;
		}
	}
	if (i < 8) {
		if (i == 1 || i == 2) {
			return 0;
		}
		if (i != 0) {
			return sim_IsUnderage(*(unsigned short*) candidate) == 0;
		}
		first = 2;
	}
	else {
		if (age_diff != 0 || *(unsigned short*) (subject + 0x50) != *(unsigned short*) (candidate + 0x50)) {
			return 0;
		}
		first = 3;
	}
	for (i = 3; i < 8; i++) {
		if (*(int*) (subject + 0x5c + i * 4) == -1) {
			continue;
		}
		other = (char*) gm_LookupEntityRecordById(*(int*) (subject + 0x5c + i * 4));
		if (other != 0 && sim_IsUnderage(*(unsigned short*) other) == 0 && other[8] != 0) {
			return 0;
		}
	}
	if (first > 2) {
		other = (char*) gm_LookupEntityRecordById(*(int*) (subject + 0x5c));
		if (other != 0 && other[8] != 0) {
			return 0;
		}
	}
	return 1;
}
#else
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00509480 */
int gm_IsEligibleHeir(char* a, char* b)
{
	ENTITY_SLOT* other;
	int* refs;
	int* p;
	int age_diff;
	int i;
	int first;

	age_diff = (unsigned char) b[0x58] - (unsigned char) a[0x58];
	if (b[8] == 0) {
		return 0;
	}
	i = 0;
	refs = (int*) (a + 0x5c);
	for (p = refs; i < 8; i++, p++) {
		if (*p == *(int*) (b + 4)) {
			break;
		}
	}
	if (i < 8) {
		if (i == 1 || i == 2) {
			return 0;
		}
		if (i == 0) {
			first = 2;
		}
		else {
			if (gm_CheckEntityAgeLimit(*(unsigned short*) b) == 0) {
				goto allow;
			}
			return 0;
		}
	}
	else {
		if (age_diff != 0 || *(unsigned short*) (a + 0x50) != *(unsigned short*) (b + 0x50)) {
			return 0;
		}
		first = 3;
	}
	for (i = 3, p = (int*) (a + 0x5c) + 3; i < 8; i++, p++) {
		if (*p == -1) {
			continue;
		}
		other = (ENTITY_SLOT*) gm_LookupEntityRecordById(*p);
		if (other != 0 && gm_CheckEntityAgeLimit(other->entity_index.u16) == 0 && (unsigned char) other->health.c > 0) {
			break;
		}
	}
	if (i < 8) {
		return 0;
	}
	if (first > 2) {
		other = (ENTITY_SLOT*) gm_LookupEntityRecordById(*refs);
		if (other != 0 && (unsigned char) other->health.c > 0) {
			return 0;
		}
	}
allow:
	return 1;
}
#endif
#endif

/* Resolves a flagged kind 5, 6 or 7 entity to a table entry.
 * The low four bits at offset 0x50 select a 172-byte record. */

#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
short* gm_GetEntityTableEntry(char* param)
{
	char type;
	int table_index;

	type = param[2];
	if (type == 6 || type == 7 || type == 5) {
		if ((*(unsigned short*) (param + 0x50) & 0x8000) != 0) {
			table_index = *(unsigned short*) (param + 0x50) & 0xf;
			if (table_index >= 0 && table_index < 0x10) {
			}
			if (table_index >= 0 && table_index < 0x10) {
				return (short*) (&spiel_ActorSlots.g_entity_base[table_index * 0xac]);
			}
		}
	}
	return (short*) 0;
}
#else
/* ADDRESS: GOLDTL 0x00509570 */
/* ADDRESS: GOLD 0x00506430 */
/* ADDRESS: GOLDDETL 0x004f4600 */
/* ADDRESS: SERVERDE 0x10016bf0 */
/* ADDRESS: GOLDDE 0x00506430 */
short* gm_GetEntityTableEntry(char* param)
{
	char type;
	int table_index;

	type = param[2];
	table_index = ((type == 6 || type == 7 || type == 5) && (*(unsigned short*) (param + 0x50) & 0x8000))
					  ? (*(short*) (param + 0x50) & 0xf)
					  : -1;
	if (table_index < 0 || table_index >= 16) {
		return (short*) 0;
	}
	return (short*) (&spiel_ActorSlots.g_entity_base[table_index * 0xac]);
}
#endif

#if !defined(REBREW_SERVER)
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x005095c0 */
int gm_GetDefaultEntityResult(void)
{
	return 1;
}
#endif
#endif /* !REBREW_SERVER */

#if defined(REBREW_SERVER)
/* Client-only: number of living children; non-zero when one is of age
 * (discarded). */
int gm_CountChildren(char* entity, int* count_out)
{
	char* child;
	int has_child_over_eleven;
	int count;
	int child_slot_index;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 4781, "gm_CountChildren(): enter", 1);
	has_child_over_eleven = 0;
	count = 0;
	for (child_slot_index = 0; child_slot_index < 5; child_slot_index++) {
		child = (char*) gm_LookupEntityRecordById(*(int*) (entity + 0x68 + child_slot_index * 4));
		if (child != 0 && *(unsigned char*) (child + 8) > 0) {
			count++;
			if (*(unsigned short*) (child + 0xa) > 0xb) {
				has_child_over_eleven = 1;
			}
		}
	}
	if (count_out != 0) {
		*count_out = count;
	}
	return has_child_over_eleven;
}
#else
/* ADDRESS: GOLDDETL 0x004f4650 */
/* ADDRESS: GOLDDE 0x00506480 */
int gm_CountChildren(char* e, int* out_count)
{
	int flag;
	int count;
	int i;
	ENTITY_SLOT* o;

	flag = 0;
	count = 0;
	for (i = 0; i < 5; i++) {
		o = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (e + 0x68 + i * 4));
		if (o != 0 && o->health.u8 > 0) {
			count++;
			if (o->profession_type > 0xb) {
				flag = 1;
			}
		}
	}
	if (out_count != 0) {
		*out_count = count;
	}
	return flag;
}

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity.h"
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <string.h>

extern void* gm_ResetMissionEntry(void* entity);
extern void he_FreeActionsByKind(void* entity);
extern char* gm_FindOrAllocHeadSet(int a, int b);

/* ADDRESS: GOLDTL 0x00509620 */
/* ADDRESS: GOLD 0x005064d0 */
/* ADDRESS: GOLDDETL 0x004f46a0 */
/* ADDRESS: GOLDDE 0x005064d0 */
int gm_TransferDynastyEstate(int sourceId, int targetId)
{
	int counter;
	int owner;
	unsigned short q_slot;
	unsigned short p_slot;
	int value;
	EntityStruct rec_a;
	EntityStruct rec_b;
	EntityStruct* p;
	EntityStruct* q;
	unsigned char* ep;
	char* found;
	char* node;
	char* dst;
	int i;
	int level;
	int rank;
	char* item;
	unsigned short obj_type;

	p = (EntityStruct*) gm_LookupEntityRecordById(sourceId);
	if (p == 0) {
		return -1;
	}
	gm_ResetMissionEntry(p);

	i = 0;
	counter = 0x100;
	do {
		ep = spiel_BuildingStateData.lpGebaeudeINST + i * 0xa9;
		if (*ep != 0) {
			if (gm_GetBuildingTypeCategory(*ep & 0xff) == 2) {
				if (((BUILDING_RECORD*) ep)->slot_index.u16 == p->entity_index) {
					owner = *(unsigned short*) gm_CityEntity;
					gm_AssignBuildingOwner((Estate*) ep, owner, owner);
				}
			}
		}
		i++;
		counter--;
	} while (counter != 0);

	p_slot = p->entity_index;
	value = gm_CalcPersonWealth(p_slot);
	q = (EntityStruct*) gm_LookupEntityRecordById(targetId);
	if (q == 0) {
		return -2;
	}
	he_FreeActionsByKind(p);
	he_ClearEntityActions(p);
	he_ClearEntityActions(q);
	q_slot = q->entity_index;
	if (p->max_hp != q->max_hp) {
		q->max_hp = p->max_hp;
	}
	amt_ClearEntityOffices((char*) p);

	memcpy(&rec_a, q, 0x21c);
	rec_a.entity_id = p->entity_id;
	obj_type = p->entity_index;
	rec_a.entity_index = obj_type;
	rec_a.entity_state = p->entity_state;
	rec_a.is_active = p->is_active;
	rec_a.current_building = p->current_building;

	rank = gm_MapEntityStatRange(((char*) q)[0x164] & 0xff);
	if (rank != 0) {
		found = (char*) gm_GetEntityTableEntry((char*) p);
		if (found != 0) {
			level = gm_CheckStatLevel(obj_type, rank);
			if (level != 0) {
				if (gm_GetOppositeStatIndex(level) < gm_GetOppositeStatIndex(((char*) q)[0x164] & 0xff)) {
					found[rank + 0x74] = ((char*) q)[0x164];
				}
				else {
					rec_a.age = p->age;
				}
			}
		}
	}
	else {
		rec_a.age = p->age;
	}

	if (p->gender == rec_a.gender) {
		strcpy((char*) &rec_a + 0x1f4, (char*) p + 0x1f4);
		rec_a.target_id = p->target_id;
	}
	else {
		*((char*) &rec_a + 0x1f4) = 0;
		item = gm_FindOrAllocHeadSet(rec_a.gender & 0xff, rec_a.age & 0xff);
		if (item != 0) {
			strcpy((char*) &rec_a + 0x1f4, item + 4);
			rec_a.target_id = *(int*) (item + 0x34) + 0x639;
		}
	}

	rec_b = *p;
	rec_b.entity_id = q->entity_id;
	rec_b.entity_index = q->entity_index;
	rec_b.entity_state = 9;

	memcpy(&spiel_ActorSlots.gm_EntitySlotTable[p_slot * 0x21c], &rec_a, 0x21c);
	memcpy(&spiel_ActorSlots.gm_EntitySlotTable[q_slot * 0x21c], &rec_b, 0x21c);

	node = *(char**) &spiel_ActorSlots.gm_EntitySlotTable[0x178 + p_slot * 0x21c];
	while (node != 0) {
		*(int*) (node + 6) = *(int*) &spiel_ActorSlots.gm_EntitySlotTable[4 + p_slot * 0x21c];
		node = *(char**) (node + 0x3f);
	}
	node = *(char**) &spiel_ActorSlots.gm_EntitySlotTable[0x178 + q_slot * 0x21c];
	while (node != 0) {
		*(int*) (node + 6) = *(int*) &spiel_ActorSlots.gm_EntitySlotTable[4 + q_slot * 0x21c];
		node = *(char**) (node + 0x3f);
	}

	dst = &spiel_ActorSlots.gm_EntitySlotTable[0x5c];
	counter = 0x300;
	do {
		char* ent = dst;
		level = 8;
		do {
			if (*(int*) ent == sourceId) {
				*(int*) ent = targetId;
			}
			else if (*(int*) ent == targetId) {
				*(int*) ent = sourceId;
			}
			ent += 4;
			level--;
		} while (level != 0);
		dst += 0x21c;
		counter--;
	} while (counter != 0);

	node = *(char**) ((char*) &rec_b + 0x178);
	while (node != 0) {
		obj_type = *(unsigned short*) node;
		if (obj_type != 0) {
			if ((*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[obj_type].kind) == 9) {
				gm_AddObjekt(rec_a.entity_id, obj_type, *(int*) (node + 0xe));
			}
		}
		node = *(char**) (node + 0x3f);
	}

	*(int*) &spiel_ActorSlots.gm_EntitySlotTable[0x1a8 + p_slot * 0x21c] = value;
	*(int*) &spiel_ActorSlots.gm_EntitySlotTable[0x194 + p_slot * 0x21c] = 4;
	*(int*) &spiel_ActorSlots.gm_EntitySlotTable[0x1c8 + p_slot * 0x21c] = 0;
	gm_KillSpieler(rec_b.entity_index, 0);
	return p_slot;
}

#include "Develop/DieGildeAddOn/game/he_message_header.h"

/* ADDRESS: GOLDTL 0x005099e0 */
/* ADDRESS: GOLD 0x00506890 */
/* ADDRESS: GOLDDETL 0x004f4a60 */
/* ADDRESS: GOLDDE 0x00506890 */
void gm_TransferEntityBuildings(void* fromEntity, void* toEntity)
{
	int gv_FindEntityGraveyardSlot(void*, void**, void**);
	int gm_GetEntitySlotIndex(int, void*);
	void gv_RequestAddCandidateToOfficePool(void*, void*, int, int);
	void gv_SendSetGraveOwner(void*, void*, int, int);
	void cm_SendSetGebBesitzer(int, int, int);
	int gm_SumTreasury(char*);
	int gm_CalcPersonWealth(unsigned short);
	void cm_RequestChangeAttribute(void);
	void io_FormatTextBuffer(char*, int, ...);
	BUILDING_RECORD* ent;
	int cnt;
	void* found;
	int type;
	int flag;
	int i;
	unsigned char pkt[0xf8];
	char buf[0x800];
	void* list[0x80];
	char out[0x1000];
	int j;

	cnt = 0;
	flag = 0;
	if (gv_FindEntityGraveyardSlot(fromEntity, (void**) &ent, &found)) {
		gv_RequestAddCandidateToOfficePool(
			fromEntity,
			ent,
			*(int*) found,
			gm_GetEntitySlotIndex((int) ent->f_65.vp, found)
		);
		if (toEntity != 0 && toEntity != (void*) gm_CityEntity &&
			*(int*) ((char*) found + 4) == *(int*) ((char*) fromEntity + 4)) {
			gv_SendSetGraveOwner(toEntity, ent, *(int*) found, gm_GetEntitySlotIndex((int) ent->f_65.vp, found));
		}
	}
	ent = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 4, *(unsigned short*) fromEntity);
	while (ent != 0) {
		type = gm_GetBuildingTypeCategory(ent->type.u8);
		if (type == 2) {
			cm_SendSetGebBesitzer(ent->entity_id.s32, *(int*) (gm_CityEntity + 4), *(int*) (gm_CityEntity + 4));
		}
		else {
			cm_SendSetGebBesitzer(ent->entity_id.s32, *(int*) ((char*) toEntity + 4), *(int*) ((char*) toEntity + 4));
			flag = 1;
		}
		if (toEntity == (void*) gm_CityEntity && type != 2 && (((unsigned char*) ent)[0x5a] & 1) == 0) {
			pkt[4] = 0x1b;
			((HE_MESSAGE_HEADER*) pkt)->f_8.s32 = *(int*) (gm_CityEntity + 4);
			((HE_MESSAGE_HEADER*) pkt)->f_c.s32 = -1;
			pkt[0x36] = 2;
			*(int*) (pkt + 0x58) = ent->entity_id.s32;
			*(int*) (pkt + 0x5c) = gm_CalculateGebaeudeValue((char*) ent, *((signed char*) ent + 0x5c));
			cm_SendCopyEntityData(pkt);
			for (i = 0; i < 0x300; i++) {
				if (*(int*) ((char*) ((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + i * 0x21c +
							 0x168) == (int) ent) {
					if (*(int*) ((char*) ((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + i * 0x21c) !=
						*(int*) ((char*) fromEntity + 4)) {
						memset(pkt, 0, 0xf8);
						pkt[4] = 0x31;
						((HE_MESSAGE_HEADER*) pkt)->f_8.s32 = *(int*) (gm_CityEntity + 4);
						((HE_MESSAGE_HEADER*) pkt)->f_c.s32 = ent->entity_id.s32;
						*(int*) (pkt + 0x28) = *(int*) &gm_ClockTimestampNow;
						*(int*) (pkt + 0x2c) = *(int*) ((char*) &gm_ClockTimestampNow + 4);
						pkt[0x36] = 1;
						*(int*) (pkt + 0x30) = *(int*) ((char*) &gm_ClockTimestampNow + 8);
						*(unsigned short*) (pkt + 0x34) = *(unsigned short*) ((char*) &gm_ClockTimestampNow + 12);
						*(int*) (pkt + 0x58) =
							*(int*) ((char*) ((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + i * 0x21c);
						cm_SendCopyEntityData(pkt);
					}
				}
			}
		}
		list[cnt] = ent;
		cnt++;
		ent = (BUILDING_RECORD*) gm_FindNextFilteredEntity();
	}
	if (toEntity != (void*) gm_CityEntity) {
		int amount;
		int newState;

		amount = gm_SumTreasury(fromEntity);
		newState = 4 + (*((unsigned char*) fromEntity + 2) == 5);
		cm_RequestMoveCredits(*(int*) ((char*) toEntity + 4), -1, gm_ActiveTownIndex, amount);
		amount = gm_CalcPersonWealth(*(unsigned short*) fromEntity);
		cm_BeginPacketFieldDelta(toEntity, *(int*) ((char*) toEntity + 4));
		cm_AppendPacketFieldValue(4, 1, (int) toEntity - (int) cm_AttrDeltaBase + 0x1a8, &amount);
		if (flag != 0 && (*((unsigned char*) toEntity + 2) == 3 || *((unsigned char*) toEntity + 2) == 8 ||
						  *((unsigned char*) toEntity + 2) == 9)) {
			cm_AppendPacketFieldDelta(1, 1, (int) toEntity - (int) cm_AttrDeltaBase + 2, &newState);
		}
		cm_RequestChangeAttribute();
	}
	if (*((unsigned char*) toEntity + 2) != 6 && *((unsigned char*) toEntity + 2) != 7) {
		if ((*((unsigned char*) fromEntity + 2) == 6 || *((unsigned char*) fromEntity + 2) == 7 ||
			 *((unsigned char*) fromEntity + 2) == 5) &&
			toEntity == (void*) gm_CityEntity) {
			for (i = 0; i < 0x300; i++) {
				if ((*(unsigned char*) ((char*) ((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) +
										i * 0x21c - 2) == 6 ||
					 *(unsigned char*) ((char*) ((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) +
										i * 0x21c - 2) == 7) &&
					*(int*) ((char*) ((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + i * 0x21c) !=
						*(int*) ((char*) fromEntity + 4)) {
					io_FormatTextBuffer(buf, 0x1c4d, *(unsigned short*) fromEntity);
					he_PostEntityMessage(
						*(int*) ((char*) ((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + i * 0x21c),
						-1,
						(int) buf,
						0,
						0x5fe,
						"_NACHRICHTEN_HS_70"
					);
				}
			}
			return;
		}
		for (i = 0; i < 0x300; i++) {
			for (j = 0; j < 8; j++) {
				if ((*(unsigned char*) (i * 0x21c +
										(char*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable +
																		0x2))) == 6 ||
					 *(unsigned char*) (i * 0x21c +
										(char*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable +
																		0x2))) == 7) &&
					*(int*) ((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + i * 0x21c + j * 4 + 0x5c) ==
						*(int*) ((char*) fromEntity + 4)) {
					io_FormatTextBuffer(buf, 0x1c4e, *(unsigned short*) fromEntity);
					he_PostEntityMessage(
						*(int*) ((char*) ((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + i * 0x21c),
						-1,
						(int) buf,
						0,
						0x5f4,
						"_NACHRICHTEN_HS_63"
					);
					i = 0x300;
				}
			}
		}
		return;
	}
	io_FormatTextBuffer(out, 0x1c4a, *(unsigned short*) fromEntity);
	if (cnt != 0) {
		io_FormatTextBuffer(buf, 0x1c4b);
		strcat(out, buf);
		for (flag = 0; flag < cnt; flag++) {
			if (flag >= 6) {
				if (flag < cnt) {
					io_FormatTextBuffer(buf, 0xb6, cnt - flag);
					strcat(out, buf);
				}
				break;
			}
			if (((((unsigned char**) list)[flag])[0x5a] & 1) == 0) {
				io_FormatTextBuffer(buf, (int) "%1G$A", list[flag]);
			}
			strcat(out, buf);
		}
	}
	io_FormatTextBuffer(buf, 0x1c4c, gm_SumTreasury(fromEntity));
	strcat(out, buf);
	he_PostEntityMessage(*(int*) ((char*) toEntity + 4), -1, (int) out, 1, 0x5ff, "_NACHRICHTEN_HS_63");
}

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	int x28;
	int x2c;
	int x30;
	short x34;
	unsigned char x36;
	char pad37[0x21];
	int x58;
	int x5c;
	int x60;
	char pad64[0x94];
} LIQUIDATE_PACKET; /* 0xf8 bytes */

/* ADDRESS: GOLDTL 0x00509fc0 */
/* ADDRESS: GOLD 0x00506e70 */
/* ADDRESS: GOLDDE 0x00506e70 */
/* ADDRESS: GOLDDETL 0x004f5040 */
void gm_LiquidateEntityAssets(ENTITY_SLOT* subjectRecord, char* reportText, int resetAttributes)
{
	char buf[0x800];
	int list[128];
	int stop;
	int p;
	int prev;
	int n;
	int best;
	int score;
	int bit;
	int mask;
	BUILDING_PROTOTYPE* proto;
	int i;
	int r;
	float h;
	char* sp;
	char* q;

	prev = 0;
	stop = (int) subjectRecord->current_building.up;
	n = 0;
	best = 0;
	sp = gm_CityEntity;
	p = (int) gm_StartFilteredEntitySearch(1, 3, subjectRecord->entity_index.u16);
	if (p != 0) {
		do {
			int cur = 0;

			proto = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) p];
			bit = 0;
			mask = 0;

			if (proto->category > 0x1f) {
				mask = 1 << (proto->category - 0x20);
			}
			else {
				bit = 1 << proto->category;
			}
			if ((gm_ResidenceBuildingMaskLo & bit) != 0) {
				goto L_score;
			}
			if ((gm_ResidenceBuildingMaskHi & mask) != 0) {
				goto L_score;
			}
			goto L_else;
		L_score:
			score = gm_CalculateGebaeudeValue((char*) p, *(char*) (p + 0x5c));
			if (score > best) {
				if (prev != 0) {
					list[n] = prev;
					n++;
					cur = prev;
				}
				prev = p;
				best = score;
			}
			else {
				list[n] = p;
				n++;
				cur = p;
			}
			goto L_send;
		L_else:
			if (p == stop) {
				goto L_next;
			}
			if (bit != 4) {
				goto L_next;
			}
			list[n] = p;
			n++;
			cur = p;
		L_send:
			if (cur != 0) {
				LIQUIDATE_PACKET pkt;

				cm_SendSetGebBesitzer(*(int*) (cur + 1), *(int*) (sp + 4), *(int*) (sp + 4));
				pkt.type = 0x1b;
				pkt.x8 = *(int*) (gm_CityEntity + 4);
				pkt.xc = -1;
				pkt.x36 = 2;
				pkt.x58 = *(int*) (cur + 1);
				pkt.x5c = gm_CalculateGebaeudeValue((char*) cur, *(char*) (cur + 0x5c));
				cm_SendCopyEntityData(&pkt);
				q = ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4);
				do {
					if (*(int*) (q + 0x168) == cur && *(int*) q != subjectRecord->entity_id.s32) {
						memset(&pkt, 0, sizeof(pkt));
						pkt.type = 0x31;
						pkt.x8 = *(int*) (gm_CityEntity + 4);
						pkt.xc = *(int*) (cur + 1);
						pkt.x28 = *(int*) &gm_ClockTimestampNow;
						pkt.x2c = *(int*) ((char*) &gm_ClockTimestampNow + 0x4);
						pkt.x30 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
						pkt.x36 = 1;
						pkt.x34 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
						pkt.x58 = *(int*) q;
						cm_SendCopyEntityData(&pkt);
					}
					q += 0x21c;
				} while ((int) q < (int) spiel_ActorSlots.g_entity_base + 0x4);
			}
		L_next:
			p = (int) gm_FindNextFilteredEntity();
		} while (p != 0);
	}
	r = gm_SumTreasury((char*) subjectRecord);
	cm_RequestMoveCredits(*(int*) (sp + 4), -1, gm_ActiveTownIndex, r);
	p = (int) gm_QueryEntities(subjectRecord->linked_list_head, 1, 5);
	while (p != 0) {
		cm_SendRemoveLinkedObject(subjectRecord->entity_id.s32, -1, *(int*) (p + 2));
		p = (int) gm_NextEntityQueryMatch();
	}
	cm_RequestMoveCredits(
		subjectRecord->entity_id.s32,
		-1,
		gm_ActiveTownIndex,
		gm_ConvertUnitsToAmount(0x5dc, gm_ActiveTownIndex)
	);
	if (resetAttributes != 0) {
		unsigned char ui_pos, ui_b0a, ui_b0b, ui_b34;
		int ui_f08, ui_f0c, ui_f14, ui_f30, ui_z1, ui_z2, ui_z3, ui_z4, ui_z5, ui_z6;

		ui_pos = 100;
		ui_f08 = 0x10;
		ui_f14 = 3;
		ui_f30 = 0;
		ui_z1 = 0;
		ui_z2 = 0;
		ui_z3 = 0;
		ui_z4 = 0;
		ui_b0b = 0;
		ui_b0a = 0;
		ui_f0c = -1;
		ui_z5 = 0;
		ui_z6 = 0;
		cm_BeginPacketFieldDelta((char*) subjectRecord, subjectRecord->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, ((int) subjectRecord + (8 - (int) cm_AttrDeltaBase)), (char*) &ui_pos);
		cm_AppendPacketFieldDelta(2, 1, ((int) subjectRecord + (10 - (int) cm_AttrDeltaBase)), (char*) &ui_f08);
		cm_AppendPacketFieldDelta(4, 1, ((int) subjectRecord + (0x194 - (int) cm_AttrDeltaBase)), (char*) &ui_f14);
		cm_AppendPacketFieldDelta(4, 1, ((int) subjectRecord + (0x198 - (int) cm_AttrDeltaBase)), (char*) &ui_f30);
		cm_AppendPacketFieldDelta(4, 1, ((int) subjectRecord + (0x19c - (int) cm_AttrDeltaBase)), (char*) &ui_z1);
		cm_AppendPacketFieldDelta(4, 1, ((int) subjectRecord + (0x1a0 - (int) cm_AttrDeltaBase)), (char*) &ui_z2);
		cm_AppendPacketFieldDelta(4, 1, ((int) subjectRecord + (0x1a4 - (int) cm_AttrDeltaBase)), (char*) &ui_z3);
		cm_AppendPacketFieldDelta(4, 1, ((int) subjectRecord + (0x1a8 - (int) cm_AttrDeltaBase)), (char*) &ui_z4);
		cm_AppendPacketFieldDelta(1, 1, ((int) subjectRecord + (0x1b0 - (int) cm_AttrDeltaBase)), (char*) &ui_b0b);
		cm_AppendPacketFieldDelta(1, 1, ((int) subjectRecord + (0x1b1 - (int) cm_AttrDeltaBase)), (char*) &ui_b0a);
		cm_RequestChangeBits(subjectRecord->entity_id.s32, 0x1c8, 4, 0x800000, 0);
		cm_RequestChangeAttribute();
		cm_BeginPacketFieldDelta((char*) subjectRecord, subjectRecord->entity_id.s32);
		for (i = 0; i < 8; i++) {
			cm_AppendPacketFieldDelta(
				4,
				1,
				((i * 4 + 0x5c - (int) cm_AttrDeltaBase) + (int) subjectRecord),
				(char*) &ui_f0c
			);
		}
		cm_AppendPacketFieldDelta(4, 1, ((int) subjectRecord + (0x24 - (int) cm_AttrDeltaBase)), (char*) &ui_z5);
		ui_f0c = 0;
		cm_AppendPacketFieldDelta(4, 1, ((int) subjectRecord + (0x2c - (int) cm_AttrDeltaBase)), (char*) &ui_f0c);
		cm_AppendPacketFieldDelta(2, 1, ((int) subjectRecord + (0x28 - (int) cm_AttrDeltaBase)), (char*) &ui_z6);
		cm_RequestChangeAttribute();
		cm_RequestChangeFloat(subjectRecord->entity_id.s32, 0x7c, -subjectRecord->f_7c.f32);
		h = gm_RandomQuadratic();
		cm_RequestChangeFloat(subjectRecord->entity_id.s32, 0x14, h * 7.0f + 30.0f - subjectRecord->pos_y);
		cm_RequestChangeFloat(subjectRecord->entity_id.s32, 0x1c, 1000.0f - subjectRecord->scale.f32);
		cm_RequestChangeFloat(subjectRecord->entity_id.s32, 0x18, 1000.0f - subjectRecord->pos_z.f32);
		cm_RequestChangeFloat(subjectRecord->entity_id.s32, 0x20, 12.0f - subjectRecord->rotation.f32);
		cm_BeginPacketFieldDelta((char*) subjectRecord, subjectRecord->entity_id.s32);
		for (i = 0; i < 5; i++) {
			ui_b34 = 0;
			cm_AppendCommandSyncField(1, 1, (i - (int) cm_AttrDeltaBase) + 0x80 + (int) subjectRecord, (char*) &ui_b34);
		}
		cm_SendSetAttribute();
	}
	io_FormatTextBuffer(
		reportText,
		0x1c4f,
		subjectRecord->entity_index.u16,
		gm_ConvertUnitsToAmount(0x5dc, gm_ActiveTownIndex)
	);
	if (prev != 0) {
		io_FormatTextBuffer(buf, (int) "%1G$A", prev);
		strcat(reportText, buf);
	}
	if (stop != 0) {
		io_FormatTextBuffer(buf, (int) "%1G$A", stop);
		strcat(reportText, buf);
	}
	if (n == 0) {
		return;
	}
	io_FormatTextBuffer(buf, 0x1c50);
	strcat(reportText, buf);
	for (i = 0; i < n; i++) {
		if (i < 6) {
			io_FormatTextBuffer(buf, (int) "%1G$A", list[i]);
			strcat(reportText, buf);
		}
		else {
			if (i < n) {
				io_FormatTextBuffer(buf, 0xb6, n - i);
				strcat(reportText, buf);
			}
			return;
		}
	}
}

typedef struct {
	unsigned short id;
	unsigned char x2;
	char pad3;
	int x4;
	char pad8[0x54];
	int x5c;
	int x60;
	int x64;
	int x68[5];
	char pad7c[0x1a0];
} Ent21c;
/* ADDRESS: GOLDDETL 0x004f5790 */
/* ADDRESS: GOLDDE 0x005075c0 */
int gm_CanDeleteEntity(unsigned char* p)
{
	int id;
	int i;
	int j;
	int found;
	int cnt;

	if (p[2] == 6 || p[2] == 7) {
		return 0;
	}
	id = *(int*) (p + 4);
	for (i = 0; i < 768; i++) {
		found = 0;
		cnt = 0;
		if (((Ent21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x4 != id &&
			(((Ent21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x2 == 6 ||
			 ((Ent21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x2 == 7)) {
			if (((Ent21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x5c == id ||
				((Ent21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x60 == id ||
				((Ent21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x64 == id) {
				return 0;
			}
			for (j = 0; j < 5; j++) {
				if (((Ent21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x68[j] == id) {
					found |= 1;
					cnt++;
				}
				else if (((Ent21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x68[j] != -1) {
					cnt++;
				}
			}
			if (found && cnt < 5) {
				return 0;
			}
		}
	}
	if (0x300 - gm_ActiveCharacterCount < 0x20) {
		return 1;
	}
	for (i = 0; i < 512; i++) {
		if (((Rec2d_9a3800*) gesetz_Storage.cm_CrimeRecords)[i].x12 == id &&
			((Rec2d_9a3800*) gesetz_Storage.cm_CrimeRecords)[i].x25 != 0) {
			return 0;
		}
	}
	return 1;
}
#endif /* !REBREW_SERVER */

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x10016c40 */
int gm_ChangePlayerIdentityImpl(int from_id, int to_id, int unused)
{
	int counter;
	int owner;
	unsigned short to_slot;
	unsigned short chain;
	int link;
	char rec_a[0x21c];
	char rec_b[0x21c];
	char* from_ent;
	char* to_ent;
	char* ent;
	char* stat_ent;
	char* obj;
	char* dst;
	int i;
	int level;
#if defined(REBREW_SERVERDE)
	int inner_cnt;
#endif
	int range;
	unsigned short obj_type;

	(void) unused;

	from_ent = (char*) gm_LookupEntityRecordById(from_id);
	if (from_ent == NULL) {
		return -1;
	}

	i = 0;
	counter = 0x100;
	do {
		ent = (char*) spiel_BuildingStateData.lpGebaeudeINST + i * 0xa9;
		if (*ent != 0) {
			if (gm_GetBuildingTypeCategory(*ent & 0xff) == 2) {
				if (*(unsigned short*) (ent + 0x27) == *(unsigned short*) from_ent) {
					owner = *gm_CityEntity;
					gm_AssignBuildingOwner((void*) ent, owner, owner);
				}
			}
		}
		i++;
		counter--;
	} while (counter != 0);

	chain = *(unsigned short*) from_ent;
	link = gm_CalcPersonWealth(chain);
	to_ent = (char*) gm_LookupEntityRecordById(to_id);
	if (to_ent == NULL) {
		return -2;
	}
	to_slot = *(unsigned short*) to_ent;
	if (*(unsigned short*) (from_ent + 0x50) != *(unsigned short*) (to_ent + 0x50)) {
		*(unsigned short*) (to_ent + 0x50) = *(unsigned short*) (from_ent + 0x50);
	}
	amt_ClearEntityOffices(from_ent);

	memcpy(rec_a, to_ent, 0x21c);
	*(int*) (rec_a + 4) = *(int*) (from_ent + 4);
	*(unsigned short*) rec_a = *(unsigned short*) from_ent;
	rec_a[2] = from_ent[2];
	rec_a[0xd] = from_ent[0xd];
	*(int*) (rec_a + 0x170) = *(int*) (from_ent + 0x170);

	range = gm_MapEntityStatRange(to_ent[0x164] & 0xff);
	if (range != 0) {
		stat_ent = (char*) gm_GetEntityTableEntry(from_ent);
		if (stat_ent != NULL) {
			level = gm_CheckStatLevel(*(unsigned short*) from_ent, range);
			if (level != 0) {
				if (gm_GetOppositeStatIndex(level) < gm_GetOppositeStatIndex(to_ent[0x164] & 0xff)) {
					stat_ent[range + 0x74] = to_ent[0x164];
				}
				else {
					rec_a[0x164] = from_ent[0x164];
				}
			}
		}
	}
	else {
		rec_a[0x164] = from_ent[0x164];
	}

	memcpy(rec_b, from_ent, 0x21c);
	*(int*) (rec_b + 4) = *(int*) (to_ent + 4);
	*(unsigned short*) rec_b = *(unsigned short*) to_ent;
	rec_b[2] = 9;

	memcpy((char*) spiel_ActorSlots.gm_EntitySlotTable + chain * 0x21c, rec_a, 0x21c);
	memcpy((char*) spiel_ActorSlots.gm_EntitySlotTable + to_slot * 0x21c, rec_b, 0x21c);

	obj = *(char**) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x178 + chain * 0x21c);
	while (obj != NULL) {
		*(int*) (obj + 6) =
			*(int*) ((char*) &(*(int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + chain * 0x21c);
		obj = *(char**) (obj + 0x3f);
	}
	obj = *(char**) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x178 + to_slot * 0x21c);
	while (obj != NULL) {
		*(int*) (obj + 6) =
			*(int*) ((char*) &(*(int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + to_slot * 0x21c);
		obj = *(char**) (obj + 0x3f);
	}

	dst = (char*) &g_entity_ref_table;
	counter = 0x300;
	do {
		ent = dst;
#if defined(REBREW_SERVERDE)
		inner_cnt = 8;
		do {
			if (*(int*) ent == from_id) {
				*(int*) ent = to_id;
			}
			else if (*(int*) ent == to_id) {
				*(int*) ent = from_id;
			}
			ent += 4;
			inner_cnt--;
		} while (inner_cnt != 0);
#else
		level = 8;
		do {
			if (*(int*) ent == from_id) {
				*(int*) ent = to_id;
			}
			else if (*(int*) ent == to_id) {
				*(int*) ent = from_id;
			}
			ent += 4;
			level--;
		} while (level != 0);
#endif
		dst += 0x21c;
		counter--;
	} while (counter != 0);

	obj = *(char**) (rec_b + 0x178);
	while (obj != NULL) {
		obj_type = *(unsigned short*) obj;
		if (obj_type != 0) {
			if (lpObjektePROT[(obj_type << 6) + obj_type] == 9) {
				gm_AddObjekt(*(int*) (rec_a + 4), obj_type, *(int*) (obj + 0xe));
			}
		}
		obj = *(char**) (obj + 0x3f);
	}

	*(int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x1a8 + chain * 0x21c) = link;
	*(int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x194 + chain * 0x21c) = 4;
	*(int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x1c8 + chain * 0x21c) = 0;
	gm_KillSpieler(*(unsigned short*) rec_b, 0);

	return chain;
}
#endif
/* 0x10035430 */

#pragma intrinsic(memcpy, memset, strlen, strcpy)
#if defined(REBREW_SERVER)
extern const float gm_InitialTraitRanges[];
/* ADDRESS: SERVERDE 0x10016f60 */
unsigned short gm_AllocSpieler(
	int type,
	int mother_id,
	int father_id,
	int initial_age,
	int location,
	int occupation_code,
	int worker_role_id,
	int gender_selector
)
{
	char* slot;
	char* mother;
	char* father;
	char work[0x400];
	int idx;
	int j;
	int i;
	int rnd;
	int n;
	double blend;
	double scale;
	int trait_byte;
	int* trait_home;
	int best_father;
	int best_mother;
	float acc;
	float age;
	float decay;
	float* src;
	float* dst;
	char* stat;
	char cv;
	float decay_citizen;

	/* find a free slot: first by id word == 0xffff, then by state byte == 0xf */
	for (idx = 0; idx < 0x300; idx++) {
		if (*(unsigned short*) (spiel_ActorSlots.gm_EntitySlotTable + idx * 0x21c) == 0xffff) {
			break;
		}
	}
	if (idx == 0x300) {
		for (idx = 0; idx < 0x300; idx++) {
			if (*(unsigned char*) (spiel_ActorSlots.gm_EntitySlotTable + 0x2 + idx * 0x21c) == 0xf) {
				break;
			}
		}
	}
	if (*(unsigned char*) (spiel_ActorSlots.gm_EntitySlotTable + 0x2 + idx * 0x21c) == 0xf) {
		gm_ActiveCharacterCount--;
	}
	if (idx == 0x300) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
			0x2614,
			"gm_AllocSpieler: array overflow...",
			1
		);
		return 0xffff;
	}
	slot = (char*) spiel_ActorSlots.gm_EntitySlotTable + idx * 0x21c;
	memset(slot, 0, 0x21c);
	/* The reference stores 0xffff here before the -1 fills. msvc6 dead-store-eliminates it against
	 * the id store further down unless the two are not provably the same location: with `*(unsigned
	 * short*) (g_slot_table + idx * 0x21c) = idx` below, both stores survive (spelling that store
	 * through `slot` removes this one). The reference's disassembly keeps both, so the scaled-index
	 * form is the reconstruction, not a trick.
	 *
	 * The -1 fills are addressed off the scaled index, not off slot: the reference keeps idx *
	 * 0x21c live in edx and reuses it as the base for both. */
	*(unsigned short*) (spiel_ActorSlots.gm_EntitySlotTable + idx * 0x21c) = 0xffff;
	*(int*) (spiel_ActorSlots.gm_EntitySlotTable + 0x4 + idx * 0x21c) = -1;
	/* The -1 fills here, on the no-parent path and on the parent path, and
	 * the 0x1b4 clear near the end are loops in the source: msvc6 turns
	 * each into rep stosd or a run of stores, but the destination stays its
	 * own register candidate, which is what the reference shows
	 * (`lea edx,[edx+0x100358fc]; ...; mov edi,edx` at 0x100188fa, `lea
	 * edi` before `mov ecx,8` at 0x10019455).  The same fills written as
	 * memset() compile the destination straight into edi and shift the
	 * allocation of the whole function (shapes 197). */
	for (i = 0; i < 8; i++) {
		*(int*) (spiel_ActorSlots.gm_EntitySlotTable + 0x5c + idx * 0x21c + i * 4) = -1;
	}
#if defined(REBREW_SERVERDE)
	gm_ActiveCharacterCount++;
#endif
	*(unsigned short*) slot = (unsigned short) idx;
	slot[2] = (char) type;
	*(int*) (slot + 0x170) = 0;
	*(int*) (slot + 0x16c) = 0;
	*(int*) (slot + 0x1f0) = 0;
	*(int*) (slot + 0x210) = -1;
	slot[0x215] = 0;
#if !defined(REBREW_SERVERDE)
	gm_ActiveCharacterCount++;
#endif
	slot[0x216] = 0;
	slot[0x217] = 0;
	slot[ENTITY_METHOD_ELIGIBILITY_OFFSET] = 1;
	sprintf(work, "----->SpID= %i playermode= %i", gm_NextEntityId, type);
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 0x2637, work, 8);
	*(int*) (slot + 4) = gm_NextEntityId;
	gm_NextEntityId++;
#if defined(REBREW_SERVERDE)
	*(int*) (slot + 0x1e4) = 0x3f800000; /* 1.0f */
	slot[8] = 0x64;
	*(unsigned short*) (slot + 0xa) = (unsigned short) initial_age;
	slot[0x164] = (char) occupation_code;
	slot[0x166] = 0;
	slot[0x165] = (char) worker_role_id;
	slot[0x1f4] = 0;
	*(int*) (slot + 0x190) = 4;
	*(int*) (slot + 0x194) = 0;
	slot[0xd] = 1;
	*(int*) (slot + 0x18c) = -1;
	*(int*) (slot + 0x20c) = -1;
#else
	*(int*) (slot + 0x1e4) = 0x3f800000; /* 1.0f */
	slot[0x164] = (char) occupation_code;
	slot[8] = 0x64;
	*(unsigned short*) (slot + 0xa) = (unsigned short) initial_age;
	slot[0x166] = 0;
	slot[0x165] = (char) worker_role_id;
	slot[0x1f4] = 0;
	*(int*) (slot + 0x190) = 4;
	*(int*) (slot + 0x194) = 0;
	slot[0xd] = 1;
	*(int*) (slot + 0x18c) = -1;
	*(int*) (slot + 0x20c) = -1;
#endif
	if (slot[2] == 3 || slot[2] == 0x10 || slot[2] == 0x13) {
		*(int*) (slot + 0x1e8) = 1;
		slot[0xd] = 2;
	}
	if (slot[2] == 0x10) {
		/* entity type 0x10: citizen with randomized traits from ahm */
		char* ent;
#if defined(REBREW_SERVERDE)
		unsigned short u_idx;
#endif

		ent = ahm_InitRandomEntity();
		slot[2] = 3;
		if (ent != (char*) 0) {
#if defined(REBREW_SERVERDE)
			u_idx = (unsigned short) gm_RandomMod(8);
			idx = u_idx;
#else
			idx = gm_RandomMod(8) & 0xffff;
#endif
			*(int*) (slot + 0x1f0) = *(int*) ent;
			slot[0x164] = ent[0xd4];
			slot[9] = ent[0xd5];
			slot[0xc] = ent[0xd6];
			strcpy(slot + 0x30, ent + 4);
			strcpy(slot + 0x40, ent + 0x14);
			strcpy(slot + 0x1f4, ent + 0xd7);
			*(struct traits5*) (slot + 0x80) = *(struct traits5*) (ent + 0x24);
			memcpy(slot + 0x88, ent + 0x2c, 0xa8);
			*(float*) (slot + 0x1d0) = (float) ((float) gm_RandomFloat01() * 0.5f) + gm_InitialPietyMinimum;
			n = gm_NextNonHumanFamilyId;
			*(int*) (slot + 0x1c) = 0x447a0000; /* 1000.0f */
			*(unsigned short*) (slot + 0x50) = (unsigned short) n;
			gm_NextNonHumanFamilyId = n + 1;
			blend = gm_RandomQuadratic() * 7.0f;
			*(int*) (slot + 0x20) = 0x41400000; /* 12.0f */
			*(float*) (slot + 0x14) = (float) blend + 30.0f;
			*(float*) (slot + 0x10) =
				(float) ((double) (*(float*) (slot + 0x1c) * 0.33f) +
						 (double) (unsigned short) gm_RandomMod((unsigned short) (int) (*(float*) (slot + 0x1c) *
																						g_const_0_2)) -
						 (double) (*(float*) (slot + 0x1c) * 0.1f));
			*(float*) (slot + 0x18) = *(float*) (slot + 0x1c);
			if (idx < 2) {
				slot[0x217] = 0x58;
			}
			else if (idx < 4) {
				slot[0x217] = 0x5c;
			}
			*(unsigned char*) (slot + 0x217) = idx < 6 ? 0xc2 : 0x3c;
			age = (float) *(unsigned short*) (slot + 0xa);
			if (age > *(float*) (slot + 0x20)) {
				decay_citizen = *(float*) (slot + 0x14);
				acc = *(float*) (slot + 0x1c);
				for (n = (int) (age - *(float*) (slot + 0x20)); n > 0; n--) {
					acc = acc - decay_citizen + decay_citizen / acc;
				}
#if defined(REBREW_SERVERDE)
				if (!(acc > 1.0f)) {
					acc = 1.0f;
				}
#else
				if (acc <= 1.0f) {
					acc = 1.0f;
				}
#endif
				*(float*) (slot + 0x1c) = acc;
				return *(unsigned short*) slot;
			}
			return *(unsigned short*) slot;
		}
		/* ahm_InitRandomEntity returned NULL: fall through */
	}
	if (slot[2] == 0x15 || slot[2] == 0x16) {
		InitNewDynastyEntity(slot[2] & 0xff, (void*) mother_id, (unsigned short) initial_age, slot);
		return *(unsigned short*) slot;
	}

	/* building-type location field.  The entry is a pointer local, as in
	 * gm_CheckEntityType (spiel6.c, RELOC): the reference forms its address
	 * with lea and loads the byte separately (0x10018c7b), where a byte
	 * local folds the address into the load. */
	if (location != 0) {
		unsigned char* type_entry;

		type_entry = (unsigned char*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) +
					 (unsigned int) *(unsigned char*) location * 0x24d;
		if (*type_entry != 1) {
			if (*type_entry > 3 && *type_entry < 0x17 && *type_entry != 0xa && *type_entry != 0xf &&
				*type_entry != 0x11) {
				*(int*) (slot + 0x16c) = location;
			}
		}
		else {
			*(int*) (slot + 0x170) = location;
		}
	}
	slot[0xd] = slot[0x166] != 0 ? 2 : 1;
	if (type != 6 && type != 7 && type < 0xa) {
		slot[0x1b0] = (char) gm_RandomMod(8);
	}
	if (gender_selector == 2) {
		slot[9] = (char) gm_RandomMod((unsigned short) gender_selector);
	}
	else {
		slot[9] = (char) gender_selector;
	}
	if (type < 4 || type == 0xb) {
		if (worker_role_id != 0) {
			location = gm_EntityClassCheck(worker_role_id);
			if (location != 2) {
				slot[9] = (char) location;
			}
		}
		else if (occupation_code != 0) {
			location = gm_IsInRange(occupation_code);
			if (location != 2) {
				slot[9] = (char) location;
			}
		}
	}
	mother = (char*) gm_LookupEntityRecordById(mother_id);
	father = (char*) gm_LookupEntityRecordById(father_id);
	if (mother == (char*) 0 || father == (char*) 0) {
		/* no usable parent pair: generate the traits from the type tables */
		slot[0x164] = (char) occupation_code;
		slot[0x166] = 0;
		slot[0x165] = (char) worker_role_id;
		n = gm_MapEntityStatRange(occupation_code & 0xff);
		rnd = gm_RandomMod(8) & 0xffff;
		/* four-way class/rank pick (reference 0x10019228..0x100192b3). The outer test is slot[2] ==
		 * 3; each arm then splits on the stat range being 0xb/0xc. Each leaf is spelled "base +
		 * (rnd < K ? V : 0)", which emits the reference's setge / dec / and V / add base; the
		 * equivalent ">= K ? 0 : V" compiles to setl / and ~V. */
		if (slot[2] != 3) {
			if (n == 0xb || n == 0xc) {
				*(unsigned char*) (slot + 0x217) = rnd < 4 ? 0x4e : 0x56;
			}
			else {
				if (rnd < 3) {
					slot[0x217] = 0x3e;
				}
				else {
					*(unsigned char*) (slot + 0x217) = rnd < 6 ? 0x56 : 0x4e;
				}
			}
		}
		else {
			if (n == 0xb || n == 0xc) {
				if (rnd < 3) {
					slot[0x217] = 0x58;
				}
				else {
					*(unsigned char*) (slot + 0x217) = rnd < 6 ? 0x5c : 0xc2;
				}
			}
			else {
				if (rnd < 3) {
					slot[0x217] = 0x3c;
				}
				else {
					*(unsigned char*) (slot + 0x217) = rnd < 6 ? 0x5c : 0x58;
				}
			}
		}
		/* 14-iteration trait interpolation from the trait table */
		dst = (float*) (slot + 0x88);
		src = (float*) ((int) gm_InitialTraitRanges + n * 0x70);
		for (i = 0xe; i != 0; i--) {
			dst[0] = (float) (gm_RandomFloat01() * (double) (src[1] - src[0]) + src[0]);
			dst[2] = (float) ((double) (gm_RandomMod(0xa) & 0xffff) + gm_InitialTraitThirdComponentBase);
			dst[1] = (float) ((double) dst[0] * gm_InitialAttributeScale);
			src += 2;
			dst += 3;
		}
		*(float*) (slot + 0x124) =
			(float) ((gm_RandomFloat01() + gm_InitialExtraTraitBias) * gm_InitialExtraTraitScale);
		*(float*) (slot + 0x128) = (float) ((double) *(float*) (slot + 0x124) * gm_InitialAttributeScale);
		/* symmetric sympathy-matrix init: both [j][id] and [id][j] */
		for (j = 0; j < 0x300; j++) {
			*(char*) (((char*) (&spiel_DiplomacyRecords.gm_EntityRelationMatrix)) + *(unsigned short*) slot +
					  j * 0x300) = (char) (gm_RandomMod(0x40) - 0x20);
			*(char*) (((char*) (&spiel_DiplomacyDeltaStore.gm_RelationDeltaMatrix)) + *(unsigned short*) slot +
					  j * 0x300) = 0;
			*(char*) (((char*) (&spiel_DiplomacyRecords.gm_EntityRelationMatrix)) +
					  ((*(unsigned short*) slot * 3) << 8) + j) = (char) (gm_RandomMod(0x40) - 0x20);
			*(char*) (((char*) (&spiel_DiplomacyDeltaStore.gm_RelationDeltaMatrix)) +
					  ((*(unsigned short*) slot * 3) << 8) + j) = 0;
		}
		slot[0xc] = (char) gm_RandomMod(2);
		*(float*) (slot + 0x1d0) = (float) ((float) gm_RandomFloat01() * 0.5f) + gm_InitialPietyMinimum;
		/* Stat modifiers through the second draw belong to this path only:
		 * the two-parent path's mutual block jumps past them to the shared
		 * draw (reference jmp 0x10019572 at 0x100191e9), having set its own
		 * counters, parent ids and 1000.0f fields already. */
		if (worker_role_id != 0 && occupation_code == 0) {
			for (i = 0; i < 5; i++) {
				slot[0x80 + i] =
					(char) gm_RandomStatModifier(gm_AlternateStatProfiles[*(unsigned char*) (slot + 0x165) * 6 + i]);
			}
		}
		else {
			for (i = 0; i < 5; i++) {
				slot[0x80 + i] =
					(char) gm_RandomStatModifier(gm_InitialStatProfiles[*(unsigned char*) (slot + 0x164) * 6 + i]);
			}
		}

		if (type != 6 && type != 7) {
			slot[0xd] = gm_InitialStatProfiles[*(unsigned char*) (slot + 0x164) * 6 + 5];
		}
		for (i = 0; i < 8; i++) {
			*(int*) (slot + 0x5c + i * 4) = -1;
		}
		*(int*) (slot + 0x64) = father_id;
		slot[0x58] = 1;
		if (father != (char*) 0) {
			slot[0x58] = (char) (father[0x58] + 1);
			for (i = 3; i < 8; i++) {
				if (*(int*) (father + i * 4 + 0x5c) == -1) {
					*(int*) (father + i * 4 + 0x5c) = *(int*) (slot + 4);
					break;
				}
			}
		}
		if (type == 6 || type == 7 || type == 5) {
			/* The reference loads the family counter once and reuses it for the
			 * bound test and the update: `mov eax,[0x10035430]; cmp eax,0x10;
			 * jl ...; mov edx,eax; or dh,0x80; inc eax; mov [ebp+0x50],dx;
			 * mov [0x10035430],eax` at 0x100194c5.  Reading the global twice
			 * emitted a 16-bit load for the store and a second 32-bit load for
			 * the increment. */
			n = gm_CurrentHumanFamilyCount;
			if (n >= 0x10) {
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
					0x27f0,
					"gm_AllocSpieler(): gm_CurrentHumanFamilyCount overflow",
					1
				);
				return 0xffff;
			}
			*(unsigned short*) (slot + 0x50) = (unsigned short) (n | 0x8000);
			gm_CurrentHumanFamilyCount = n + 1;
		}
		else if (type >= 0xa) {
			*(unsigned short*) (slot + 0x50) = 0x7fff;
		}
		else {
			/* Same single-load shape on the other counter (0x100194d8). */
			location = gm_NextNonHumanFamilyId;
			*(unsigned short*) (slot + 0x50) = (unsigned short) location;
			gm_NextNonHumanFamilyId = location + 1;
		}
		*(int*) (slot + 0x1c) = 0x447a0000; /* 1000.0f */
		*(float*) (slot + 0x14) = (float) (gm_RandomQuadratic() * 7.0f) + 30.0f;
		*(int*) (slot + 0x20) = 0x41400000; /* 12.0f */
		*(float*) (slot + 0x10) =
			(float) ((double) (*(float*) (slot + 0x1c) * 0.33f) +
					 (double) (unsigned short) gm_RandomMod((unsigned short) (int) (*(float*) (slot + 0x1c) *
																					g_const_0_2)) -
					 (double) (*(float*) (slot + 0x1c) * 0.1f));
		*(float*) (slot + 0x18) = *(float*) (slot + 0x1c);
		/* first of two discarded gm_RandomMod(0x10) draws (0x1001956a); the
		 * second, at draw_tail, is the one both paths reach */
		gm_RandomMod(0x10);
		goto draw_tail;
	}
	/* Round 194: the parent-wins chain is ONE fault, not the five the
	 * round-429 census implied, and not 344 bytes; the chain proper is
	 * ref 0x10018d5d-0x10018e0b, 45 instructions / 174 bytes, and OURS IS
	 * ALSO 174 bytes with an EQUAL byte multiset and an EQUAL kind
	 * multiset.  Zero instruction-length difference: it is a pure
	 * load-hoist repeated in all four arms.  The reference pairs each
	 * LOAD with its own STORE (verified 0x10018d93: `mov dl,[esi+0xc]` /
	 * `mov [ebp+0xc],dl` / `mov eax,[esi+0x1d0]` / `mov [ebp+0x1d0],eax` /
	 * `mov cl,[esi+0x217]` / `mov [ebp+0x217],cl`); msvc6 hoists all three
	 * loads above all three stores because `slot` and `mother`/`father`
	 * are independent heap pointers it cannot prove non-aliasing for:
	 * shapes 86b's mechanism seen from the LOAD side.  The STORES were
	 * already in reference order on both sides; only the loads moved, so
	 * do not re-diagnose this by reading store order.
	 * Volatile-qualifying the six parent reads pins them: aligned
	 * 662 -> 670, hunks 178 -> 166, insert/delete 117 -> 106, the chain
	 * going 17/45 -> 33/45 text-identical with the reference's exact
	 * LOAD,STORE pairing in all four arms, at real body 3689 both ways
	 * (byte-neutral).  It costs **+2 linked**, so it is NOT applied.
	 * Residue after it was 10 branch displacements all off by a constant
	 * -3, inherited from upstream rather than from this chain.
	 * ALSO CORRECTED: this file's header claimed a 20-variant CFLAGS sweep
	 * where "every one scores identically".  False: `/Ow` is heavily
	 * load-bearing (766 -> 317 without it) while `/Oa` is entirely inert. */
	slot[0xd] = 1;
	if (mother[2] == 6 || mother[2] == 7 ||
		mother[2] == 5) { /* NOLINT(bugprone-branch-clone): Preserve native stores. */
		slot[0xc] = mother[0xc];
		*(int*) (slot + 0x1d0) = *(int*) (mother + 0x1d0);
		slot[0x217] = mother[0x217];
	}
	else if (
		father[2] == 6 || father[2] == 7 || father[2] == 5
	) { /* NOLINT(bugprone-branch-clone): Preserve native stores. */
		slot[0xc] = father[0xc];
		*(int*) (slot + 0x1d0) = *(int*) (father + 0x1d0);
		slot[0x217] = father[0x217];
	}
	else if (*(unsigned char*) (mother + 0xd) >= *(unsigned char*) (father + 0xd)) {
		slot[0xc] = mother[0xc];
		*(int*) (slot + 0x1d0) = *(int*) (mother + 0x1d0);
		slot[0x217] = mother[0x217];
	}
	else {
		slot[0xc] = father[0xc];
		*(int*) (slot + 0x1d0) = *(int*) (father + 0x1d0);
		slot[0x217] = father[0x217];
	}
	/* 14-iteration parent trait interpolation; the 0x88/0x84/0x80 triple is
	 * float, not byte: the reference stores them with fstp dword */
	for (i = 0; i < 0xe; i++) {
		float rnd01;

		rnd01 = gm_RandomFloat01();
		*(float*) (slot + 0x88 + i * 0xc) = (float) ((float) (1.0 - rnd01) * *(float*) (father + 0x88 + i * 0xc) +
													 rnd01 * *(float*) (mother + 0x88 + i * 0xc));
		*(float*) (slot + 0x90 + i * 0xc) =
			(float) ((double) (gm_RandomMod(0xa) & 0xffff) + gm_InitialTraitThirdComponentBase);
		*(float*) (slot + 0x8c + i * 0xc) =
			(float) ((double) *(float*) (slot + 0x88 + i * 0xc) * gm_InitialAttributeScale);
	}
	/* The reference draws this pair at 0x10018e77, AFTER the 14-iteration
	 * trait loop; the no-parent twin at 0x1001931b already sits after
	 * its own loop, and that asymmetry is what exposed the difference.
	 * Defined above the loop, [0x124] pins its schedule across it. */
	scale = (gm_RandomFloat01() + gm_InitialExtraTraitBias) * gm_InitialExtraTraitScale;
	*(float*) (slot + 0x124) = (float) scale;
	*(float*) (slot + 0x128) = (float) (scale * gm_InitialAttributeScale);
	/* find the best trait index of each parent (quirky +1 indexing) */
	best_mother = 0;
	best_father = 0;
	/* mother first: the reference compares through the mother pointer and
	 * keeps the father byte pointer as the induction (0x10018eb9) */
	for (i = 1; i < 5; i++) {
		if (*(unsigned char*) (mother + 0x80 + i) > *(unsigned char*) (mother + 0x80 + best_mother)) {
			best_mother = i;
		}
		if (*(unsigned char*) (father + 0x80 + i) > *(unsigned char*) (father + 0x80 + best_father)) {
			best_father = i;
		}
	}
	/* per-trait selection: father best / mother best / interpolation */
	trait_home = &trait_byte;
	for (i = 0; i < 5; i++) {
		float weight;

		weight = (float) gm_RandomFloat01();
		if (i == best_father) {
			slot[0x80 + i] = (char) ((double) (*(unsigned char*) (father + 0x80 + i) * 0.5f));
		}
		else if (i == best_mother) {
			slot[0x80 + i] = (char) ((double) (*(unsigned char*) (mother + 0x80 + i) * 0.5f));
		}
		else {
			/* The father byte goes through an int with a memory home, which makes msvc6 emit fimul
			 * (shapes 82); without the (double) casts the mother term compiles to fild + fmul
			 * [weight] and all three arms share the reference's tail fmul (0x10018f5e). */
			*trait_home = *(unsigned char*) (father + 0x80 + i);
			slot[0x80 + i] =
				(char) ((float) ((1.0 - weight) * trait_byte + *(unsigned char*) (mother + 0x80 + i) * weight) * 0.5f);
		}
	}
	/* no gm_RandomMod(2) / gm_RandomFloat01 pair here: on the two-parent
	 * path 0xc and 0x1d0 were already copied from whichever parent won the
	 * checks above (reference 0x10018d96..0x10018df9).  The randomized pair
	 * belongs only to the no-parent path at 0x1001939a. */
	/* record both parents and hook the child into their ref arrays */
	*(int*) (slot + 0x60) = mother_id;
	*(int*) (slot + 0x64) = father_id;
	for (i = 3; i < 8; i++) {
		*(int*) (slot + 0x5c + i * 4) = -1;
	}
	for (i = 3; i < 8; i++) {
		int ref;

		ref = *(int*) (mother + i * 4 + 0x5c);
		if (ref == -1) {
			*(int*) (mother + i * 4 + 0x5c) = *(int*) (slot + 4);
			break;
		}
		if (((char*) gm_LookupEntityRecordById(ref))[2] == 0xf) {
			*(int*) (mother + i * 4 + 0x5c) = *(int*) (slot + 4);
			break;
		}
	}
	for (i = 3; i < 8; i++) {
		int ref;

		ref = *(int*) (father + i * 4 + 0x5c);
		if (ref == -1) {
			*(int*) (father + i * 4 + 0x5c) = *(int*) (slot + 4);
			break;
		}
		if (((char*) gm_LookupEntityRecordById(ref))[2] == 0xf) {
			*(int*) (father + i * 4 + 0x5c) = *(int*) (slot + 4);
			break;
		}
	}
	*(int*) (slot + 0x7c) = 0;
	if (father[2] == 6 || father[2] == 7 || father[2] == 5) {
		*(unsigned short*) (slot + 0x50) = *(unsigned short*) (father + 0x50);
		slot[0x58] = (char) (father[0x58] + 1);
		*(int*) (slot + 0x54) = *(int*) (father + 0x54);
	}
	else {
		*(unsigned short*) (slot + 0x50) = *(unsigned short*) (mother + 0x50);
		slot[0x58] = (char) (mother[0x58] + 1);
		*(int*) (slot + 0x54) = *(int*) (mother + 0x54);
	}
	*(int*) (slot + 0x1c) = 0x447a0000; /* 1000.0f */
	*(float*) (slot + 0x14) = (float) ((gm_RandomQuadratic() * 7.0f + 30.0f) * gm_ChildBaselineDecayWeight +
									   (*(float*) (father + 0x14) + *(float*) (mother + 0x14)) * g_const_0_2);
	*(int*) (slot + 0x20) = 0x41400000; /* 12.0f */
	*(float*) (slot + 0x10) =
		(float) ((double) (*(float*) (slot + 0x1c) * 0.33f) +
				 (double) (unsigned short) gm_RandomMod((unsigned short) (int) (*(float*) (slot + 0x1c) *
																				g_const_0_2)) -
				 (double) (*(float*) (slot + 0x1c) * 0.1f));
	*(float*) (slot + 0x18) = *(float*) (slot + 0x1c);
	/* Symmetric sympathy-matrix init: both [j][id] and [id][j].  The index
	 * is written into each store rather than held in a local: msvc6 then
	 * shares the sum as its own CSE, loads the id into a scratch register and
	 * forms the index with lea into a callee-saved one, as the reference does
	 * (0x100190fc).  A named index local takes the id load directly and adds,
	 * 2 bytes shorter per loop. */
	for (j = 0; j < 0x300; j++) {
		*(char*) (((char*) (&spiel_DiplomacyRecords.gm_EntityRelationMatrix)) + *(unsigned short*) slot + j * 0x300) =
			(char) (gm_RandomMod(0x40) - 0x20);
		*(char*) (((char*) (&spiel_DiplomacyDeltaStore.gm_RelationDeltaMatrix)) + *(unsigned short*) slot + j * 0x300) =
			0;
		*(char*) (((char*) (&spiel_DiplomacyRecords.gm_EntityRelationMatrix)) + ((*(unsigned short*) slot * 3) << 8) +
				  j) = (char) (gm_RandomMod(0x40) - 0x20);
		*(char*) (((char*) (&spiel_DiplomacyDeltaStore.gm_RelationDeltaMatrix)) + ((*(unsigned short*) slot * 3) << 8) +
				  j) = 0;
	}
	/* mutual sympathy between the new entity and each parent.  The value is a
	 * char: the reference computes it with `mov cl,0x7f; sub cl,al` and
	 * stores cl, where an int temporary adds a movsx per store. */
	*(char*) (((char*) (&spiel_DiplomacyRecords.gm_EntityRelationMatrix)) + ((*(unsigned short*) slot * 3) << 8) +
			  *(unsigned short*) mother) = (char) (0x7f - gm_RandomMod(0x20));
	*(char*) (((char*) (&spiel_DiplomacyRecords.gm_EntityRelationMatrix)) + ((*(unsigned short*) mother * 3) << 8) +
			  *(unsigned short*) slot) = (char) (0x7f - gm_RandomMod(0x20));
	*(char*) (((char*) (&spiel_DiplomacyRecords.gm_EntityRelationMatrix)) + ((*(unsigned short*) slot * 3) << 8) +
			  *(unsigned short*) father) = (char) (0x7f - gm_RandomMod(0x20));
	*(char*) (((char*) (&spiel_DiplomacyRecords.gm_EntityRelationMatrix)) + ((*(unsigned short*) father * 3) << 8) +
			  *(unsigned short*) slot) = (char) (0x7f - gm_RandomMod(0x20));
draw_tail:
	gm_RandomMod(0x10);
	age = (float) *(unsigned short*) (slot + 0xa);
	if (age > *(float*) (slot + 0x20)) {
		acc = *(float*) (slot + 0x14);
		decay = *(float*) (slot + 0x1c);
		for (n = (int) (age - *(float*) (slot + 0x20)); n > 0; n--) {
			decay = decay - acc + acc / decay;
		}
#if defined(REBREW_SERVERDE)
		if (!(decay > 1.0f)) {
			decay = 1.0f;
		}
#else
		if (decay <= 1.0f) {
			decay = 1.0f;
		}
#endif
		*(float*) (slot + 0x1c) = decay;
	}
	memset(slot + 0x1b4, 0, 0x10);
	ahm_ResetEntityState(slot);
	if (slot[2] == 3 || slot[2] == 4 || slot[2] == 2 || slot[2] == 0x13) {
		rnd = gm_RandomMod(3) & 0xffff;
		/* through a pointer local: the reference loads, forms the address
		 * with lea and stores separately (0x10019619..0x1001962a); an
		 * indexed `+= 0x2a` folds into one add byte ptr, 10 bytes shorter */
		stat = slot + 0x82 + rnd;
		*stat = (char) (*stat + 0x2a);
	}
	if (idx == 0xffff) {
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 0x286c, "gm_AllocSpieler: bug", 1);
	}
	sprintf(work, "----->PlayerID= %i PlayerName= %s", gm_NextEntityId, slot + 0x30);
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 0x2888, work, 8);
	return idx;
}
#else
#define B(p, o) (*(unsigned char*) ((char*) (p) + (o)))
#define W(p, o) (*(unsigned short*) ((char*) (p) + (o)))
#define D(p, o) (*(int*) ((char*) (p) + (o)))
#define F(p, o) (*(float*) ((char*) (p) + (o)))
typedef struct {
	float value;  /* +0x0 */
	float factor; /* +0x4 */
	float target; /* +0x8 */
} CLIENT_SPIELER_SKILL;

typedef struct {
	unsigned short index;            /* +0x000 */
	unsigned char kind;              /* +0x002 */
	char pad_3;                      /* +0x003 */
	int id;                          /* +0x004 */
	unsigned char f_8;               /* +0x008 */
	unsigned char f_9;               /* +0x009 */
	unsigned short age;              /* +0x00a */
	unsigned char f_c;               /* +0x00c */
	unsigned char f_d;               /* +0x00d */
	char pad_e[2];                   /* +0x00e */
	float f_10;                      /* +0x010 */
	float f_14;                      /* +0x014 */
	float f_18;                      /* +0x018 */
	float f_1c;                      /* +0x01c */
	float f_20;                      /* +0x020 */
	char pad_24[0xc];                /* +0x024 */
	char first_name[0x10];           /* +0x030 */
	char surname[0x10];              /* +0x040 */
	char pad_50[0xc];                /* +0x050 */
	int family[8];                   /* +0x05c */
	char pad_7c[0xc];                /* +0x07c */
	CLIENT_SPIELER_SKILL skills[14]; /* +0x088 */
	char pad_130[0x34];              /* +0x130 */
	unsigned char f_164;             /* +0x164 */
	unsigned char f_165;             /* +0x165 */
	unsigned char f_166;             /* +0x166 */
	char pad_167[5];                 /* +0x167 */
	char* f_16c;                     /* +0x16c */
	char* f_170;                     /* +0x170 */
	char pad_174[0x18];              /* +0x174 */
	int f_18c;                       /* +0x18c */
	int f_190;                       /* +0x190 */
	int f_194;                       /* +0x194 */
	char pad_198[0x4c];              /* +0x198 */
	float f_1e4;                     /* +0x1e4 */
	int f_1e8;                       /* +0x1e8 */
	char pad_1ec[4];                 /* +0x1ec */
	int f_1f0;                       /* +0x1f0 */
	char icon[0x18];                 /* +0x1f4 */
	int f_20c;                       /* +0x20c */
	int f_210;                       /* +0x210 */
	char pad_214;                    /* +0x214 */
	unsigned char f_215;             /* +0x215 */
	unsigned char f_216;             /* +0x216 */
	unsigned char f_217;             /* +0x217 */
	unsigned char f_218;             /* +0x218 */
	char pad_219[3];                 /* +0x219 */
} CLIENT_SPIELER;

#define S(p) ((CLIENT_SPIELER*) (p))
int gm_EntityQuerySum(int);
int gm_LookupWeaponSpec(int);
/* ADDRESS: GOLDTL 0x0050a7e0 */
/* ADDRESS: GOLDDETL 0x004f5860 */
/* ADDRESS: GOLD 0x00507690 */
/* ADDRESS: GOLDDE 0x00507690 */
unsigned short gm_AllocClientSpieler(
	int type,
	int mother_id,
	int father_id,
	int arg4,
	char* location,
	int arg6,
	int arg7,
	int arg8
)
{
	char work[0x400];
	int best_father;
	int best_mother;
	int idx;
	int count;
	int rnd;
	int n;
	char* father;
	int t;
	char* slot;
	char* mother;
	char* p;
	float weight;
	float age;
	float acc;
	float decay;
	float loss;

	for (idx = 0; idx < 0x300; idx++) {
		if (W(((char*) spiel_ActorSlots.gm_EntitySlotTable) + idx * 0x21c, 0) == 0xffff) {
			break;
		}
	}
	if (idx == 0x300) {
		for (idx = 0; idx < 0x300; idx++) {
			if (B(((char*) spiel_ActorSlots.gm_EntitySlotTable) + idx * 0x21c, 2) == 0xf) {
				break;
			}
		}
	}
	if (B(((char*) spiel_ActorSlots.gm_EntitySlotTable) + idx * 0x21c, 2) == 0xf) {
		gm_ActiveCharacterCount--;
	}
	if (idx == 0x300) {
		return -1;
	}
	memset(&S(((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx], 0, sizeof(CLIENT_SPIELER));
	S(((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].index = 0xffff;
	S(((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id = -1;
	gm_ActiveCharacterCount++;
	for (n = 0; n < 8; n++) {
		S(((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].family[n] = -1;
	}
	slot = (char*) &S(((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx];
	S(slot)->index = idx;
	S(slot)->kind = type;
	S(slot)->f_170 = 0;
	S(slot)->f_16c = 0;
	S(slot)->f_1f0 = 0;
	S(slot)->f_210 = -1;
	S(slot)->f_215 = 0;
	S(slot)->f_216 = 0;
	S(slot)->f_217 = 0;
	S(slot)->f_218 = 1;
	sprintf(work, "----->SpID= %i playermode= %i", gm_NextEntityId, type);
	S(slot)->id = gm_NextEntityId;
	gm_NextEntityId++;
	S(slot)->f_1e4 = 1.0f;
	S(slot)->f_8 = 0x64;
	S(slot)->age = arg4;
	S(slot)->f_164 = arg6;
	S(slot)->f_166 = 0;
	S(slot)->f_165 = arg7;
	S(slot)->icon[0] = 0;
	S(slot)->f_190 = 4;
	S(slot)->f_194 = 0;
	S(slot)->f_d = 1;
	S(slot)->f_18c = -1;
	S(slot)->f_20c = -1;
	if (S(slot)->kind == 3 || S(slot)->kind == 0x10 || S(slot)->kind == 0x13) {
		S(slot)->f_1e8 = 1;
		S(slot)->f_d = 2;
	}
	if (S(slot)->kind == 0x10) {
		char* ent;

		ent = gm_PickUnusedPresetCharacter();
		S(slot)->kind = 3;
		if (ent != 0) {
			rnd = gm_RandomMod(8) & 0xffff;
			D(slot, 0x54) = 0x59a;
			D(slot, 0x1f0) = ((PRESET_CHARACTER_VIEW*) ent)->f_0;
			B(slot, 0x164) = ((PRESET_CHARACTER_VIEW*) ent)->f_d4;
			B(slot, 9) = ((PRESET_CHARACTER_VIEW*) ent)->f_d5;
			B(slot, 0xc) = ((PRESET_CHARACTER_VIEW*) ent)->f_d6;
			strcpy(slot + 0x30, ent + 4);
			strcpy(slot + 0x40, ent + 0x14);
			strcpy(S(slot)->icon, ent + 0xd7);
			memcpy(slot + 0x80, ent + 0x24, 5);
			memcpy(slot + 0x88, ent + 0x2c, 0xa8);
			F(slot, 0x1d0) = (float) gm_RandomFloat01() * 0.5f + 0.25f;
			D(slot, 0x18c) = gm_FindHeadIconIndex(ent + 0xd7) + 0x639;
			D(slot, 0x1c) = 0x447a0000;
			W(slot, 0x50) = (unsigned short) gm_NextNonHumanFamilyId;
			gm_NextNonHumanFamilyId++;
			F(slot, 0x14) = gm_RandomQuadratic() * 7.0f + 30.0f;
			D(slot, 0x20) = 0x41400000;
			F(slot, 0x10) =
				((double) (F(slot, 0x1c) * 0.33f) + (double) (gm_RandomMod((F(slot, 0x1c) * 0.2)) & 0xffff) -
				 (double) (F(slot, 0x1c) * 0.1f));
			D(slot, 0x18) = D(slot, 0x1c);
			if (rnd < 2) {
				B(slot, 0x217) = 0x58;
			}
			else if (rnd < 4) {
				B(slot, 0x217) = 0x5c;
			}
			B(slot, 0x217) = rnd < 6 ? 0xc2 : 0x3c;
			age = (float) S(slot)->age;
			if (age > S(slot)->f_20) {
				loss = S(slot)->f_14;
				acc = S(slot)->f_1c;
				for (n = (int) (age - S(slot)->f_20); n > 0; n--) {
					acc = acc - loss + loss / acc;
				}
				if (!(acc > 1.0f)) {
					acc = 1.0f;
				}
				F(slot, 0x1c) = acc;
				return W(slot, 0);
			}
			return W(slot, 0);
		}
	}
	if (B(slot, 2) == 0x15 || B(slot, 2) == 0x16) {
		amt_InitRulerEntity(B(slot, 2), mother_id, arg4, slot);
		return W(slot, 0);
	}
	if (location != 0) {
		unsigned char* type_entry;

		type_entry = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[B(location, 0)].category;
		if (*type_entry != 1) {
			if (*type_entry > 3 && *type_entry < 0x17 && *type_entry != 0xa && *type_entry != 0xf &&
				*type_entry != 0x11) {
				D(slot, 0x16c) = (int) location;
			}
		}
		else {
			D(slot, 0x170) = (int) location;
		}
	}
	B(slot, 0xd) = B(slot, 0x166) != 0 ? 2 : 1;
	if (type != 6 && type != 7 && type < 0xa) {
		B(slot, 0x1b0) = (char) gm_RandomMod(8);
	}
	if (arg8 == 2) {
		B(slot, 9) = (char) gm_RandomMod(arg8);
	}
	else {
		B(slot, 9) = (char) arg8;
	}
	if (type < 4 || type == 0xb) {
		if (arg7 != 0) {
			t = gm_EntityClassCheck(arg7);
			if (t != 2) {
				B(slot, 9) = (char) t;
			}
		}
		else if (arg6 != 0) {
			t = gm_IsInRange(arg6);
			if (t != 2) {
				B(slot, 9) = (char) t;
			}
		}
	}
	D(slot, 0x54) = 0x59a;
	if (gm_AllEntitiesControllable) {
		D(slot, 0x194) = 0xa;
		D(slot, 0x190) = 0xa;
	}
	mother = (char*) gm_LookupEntityRecordById(mother_id);
	father = (char*) gm_LookupEntityRecordById(father_id);
	if (mother != 0 && father != 0) {
		double scale;

		B(slot, 0xd) = 1;
		if (B(mother, 2) != 6 && B(mother, 2) != 7 && B(mother, 2) != 5) {
			if (B(father, 2) != 6 && B(father, 2) != 7 && B(father, 2) != 5) {
				if (B(mother, 0xd) >= B(father, 0xd)) {
					B(slot, 0xc) = B(mother, 0xc);
					D(slot, 0x1d0) = D(mother, 0x1d0);
					B(slot, 0x217) = B(mother, 0x217);
				}
				else {
					B(slot, 0xc) = B(father, 0xc);
					D(slot, 0x1d0) = D(father, 0x1d0);
					B(slot, 0x217) = B(father, 0x217);
				}
			}
			else {
				B(slot, 0xc) = B(father, 0xc);
				D(slot, 0x1d0) = D(father, 0x1d0);
				B(slot, 0x217) = B(father, 0x217);
			}
		}
		else {
			B(slot, 0xc) = B(mother, 0xc);
			D(slot, 0x1d0) = D(mother, 0x1d0);
			B(slot, 0x217) = B(mother, 0x217);
		}
		for (n = 0; n < 0xe; n++) {
			float r;

			r = gm_RandomFloat01();
			S(slot)->skills[n].value = (float) (1.0 - r) * S(father)->skills[n].value + r * S(mother)->skills[n].value;
			F(slot, 0x90 + n * 0xc) = ((double) (gm_RandomMod(0xa) & 0xffff) + 900.0);
			F(slot, 0x8c + n * 0xc) = ((double) F(slot, 0x88 + n * 0xc) * 0.001);
		}
		scale = (gm_RandomFloat01() + 2.0) * 8.0;
		F(slot, 0x124) = (float) scale;
		F(slot, 0x128) = (float) (scale * 0.001);
		best_mother = 0;
		best_father = 0;
		for (n = 1; n < 5; n++) {
			if (B(mother, 0x80 + n) > B(mother, 0x80 + best_mother)) {
				best_mother = n;
			}
			if (B(father, 0x80 + n) > B(father, 0x80 + best_father)) {
				best_father = n;
			}
		}
		for (n = 0; n < 5; n++) {
			weight = gm_RandomFloat01();
			if (n == best_father) {
				B(slot, 0x80 + n) = (char) (B(father, 0x80 + n) * 0.5f);
			}
			else if (n == best_mother) {
				B(slot, 0x80 + n) = (char) (B(mother, 0x80 + n) * 0.5f);
			}
			else {
				B(slot, 0x80 + n) =
					(char) ((float) ((float) (1.0 - weight) * B(father, 0x80 + n) + B(mother, 0x80 + n) * weight) *
							0.5f);
			}
		}
		D(slot, 0x60) = mother_id;
		D(slot, 0x64) = father_id;
		for (n = 3; n < 8; n++) {
			D(slot, 0x5c + n * 4) = -1;
		}
		for (n = 3; n < 8; n++) {
			if (D(mother, 0x5c + n * 4) == -1) {
				D(mother, 0x5c + n * 4) = D(slot, 4);
				break;
			}
			if (B(gm_LookupEntityRecordById(D(mother, 0x5c + n * 4)), 2) == 0xf) {
				D(mother, 0x5c + n * 4) = D(slot, 4);
				break;
			}
		}
		for (n = 3; n < 8; n++) {
			if (D(father, 0x5c + n * 4) == -1) {
				D(father, 0x5c + n * 4) = D(slot, 4);
				break;
			}
			if (B(gm_LookupEntityRecordById(D(father, 0x5c + n * 4)), 2) == 0xf) {
				D(father, 0x5c + n * 4) = D(slot, 4);
				break;
			}
		}
		D(slot, 0x7c) = 0;
		if (B(father, 2) != 6 && B(father, 2) != 7 && B(father, 2) != 5) {
			W(slot, 0x50) = W(mother, 0x50);
			B(slot, 0x58) = (char) (B(mother, 0x58) + 1);
			D(slot, 0x54) = D(mother, 0x54);
		}
		else {
			W(slot, 0x50) = W(father, 0x50);
			B(slot, 0x58) = (char) (B(father, 0x58) + 1);
			D(slot, 0x54) = D(father, 0x54);
		}
		D(slot, 0x1c) = 0x447a0000;
		F(slot, 0x14) = ((gm_RandomQuadratic() * 7.0f + 30.0f) * 0.6f + (F(father, 0x14) + F(mother, 0x14)) * 0.2);
		D(slot, 0x20) = 0x41400000;
		F(slot, 0x10) =
			((double) (F(slot, 0x1c) * 0.33f) + (double) (gm_RandomMod((F(slot, 0x1c) * 0.2)) & 0xffff) -
			 (double) (F(slot, 0x1c) * 0.1f));
		D(slot, 0x18) = D(slot, 0x1c);
		for (n = 0; n < 0x300; n++) {
			spiel_DiplomacyRecords.gm_EntityRelationMatrix[n][W(slot, 0)] = gm_RandomMod(0x40) - 0x20;
			spiel_DiplomacyDeltaStore.gm_RelationDeltaMatrix[n][W(slot, 0)] = 0;
			spiel_DiplomacyRecords.gm_EntityRelationMatrix[W(slot, 0)][n] = gm_RandomMod(0x40) - 0x20;
			spiel_DiplomacyDeltaStore.gm_RelationDeltaMatrix[W(slot, 0)][n] = 0;
		}
		spiel_DiplomacyRecords.gm_EntityRelationMatrix[W(slot, 0)][W(mother, 0)] = 0x7f - gm_RandomMod(0x20);
		spiel_DiplomacyRecords.gm_EntityRelationMatrix[W(mother, 0)][W(slot, 0)] = 0x7f - gm_RandomMod(0x20);
		spiel_DiplomacyRecords.gm_EntityRelationMatrix[W(slot, 0)][W(father, 0)] = 0x7f - gm_RandomMod(0x20);
		spiel_DiplomacyRecords.gm_EntityRelationMatrix[W(father, 0)][W(slot, 0)] = 0x7f - gm_RandomMod(0x20);
		if (B(father, 2) != 6 && B(father, 2) != 7 && B(father, 2) != 5) {
			strcpy(S(slot)->surname, S(mother)->surname);
		}
		else {
			strcpy(S(slot)->surname, S(father)->surname);
		}
	}
	else {
		char* dst;

		B(slot, 0x164) = arg6;
		B(slot, 0x166) = 0;
		B(slot, 0x165) = arg7;
		n = gm_MapEntityStatRange(B(slot, 0x164));
		rnd = gm_RandomMod(8) & 0xffff;
		if (B(slot, 2) != 3) {
			if (n != 0xb && n != 0xc) {
				if (rnd < 3) {
					B(slot, 0x217) = 0x3e;
				}
				else {
					B(slot, 0x217) = rnd < 6 ? 0x56 : 0x4e;
				}
			}
			else {
				B(slot, 0x217) = rnd < 4 ? 0x4e : 0x56;
			}
		}
		else {
			if (n != 0xb && n != 0xc) {
				if (rnd < 3) {
					B(slot, 0x217) = 0x3c;
				}
				else {
					B(slot, 0x217) = rnd < 6 ? 0x5c : 0x58;
				}
			}
			else {
				if (rnd < 3) {
					B(slot, 0x217) = 0x58;
				}
				else {
					B(slot, 0x217) = rnd < 6 ? 0x5c : 0xc2;
				}
			}
		}
		dst = slot + 0x88;
		p = (char*) gm_InitialTraitRanges + n * 0x70;
		for (n = 0xe; n != 0; n--) {
			F(dst, 0) = (gm_RandomFloat01() * (double) (F(p, 4) - F(p, 0)) + F(p, 0));
			F(dst, 8) = ((double) (gm_RandomMod(0xa) & 0xffff) + 900.0);
			F(dst, 4) = ((double) F(dst, 0) * 0.001);
			p += 8;
			dst += 0xc;
		}
		F(slot, 0x124) = ((gm_RandomFloat01() + 2.0) * 8.0);
		F(slot, 0x128) = ((double) F(slot, 0x124) * 0.001);
		for (n = 0; n < 0x300; n++) {
			spiel_DiplomacyRecords.gm_EntityRelationMatrix[n][W(slot, 0)] = gm_RandomMod(0x40) - 0x20;
			spiel_DiplomacyDeltaStore.gm_RelationDeltaMatrix[n][W(slot, 0)] = 0;
			spiel_DiplomacyRecords.gm_EntityRelationMatrix[W(slot, 0)][n] = gm_RandomMod(0x40) - 0x20;
			spiel_DiplomacyDeltaStore.gm_RelationDeltaMatrix[W(slot, 0)][n] = 0;
		}
		B(slot, 0xc) = (char) gm_RandomMod(2);
		F(slot, 0x1d0) = (float) gm_RandomFloat01() * 0.5f + 0.25f;
		if (arg7 != 0 && arg6 == 0) {
			for (n = 0; n < 5; n++) {
				B(slot, 0x80 + n) = gm_RandomStatModifier(B((char*) gm_CategoryStatTemplates + B(slot, 0x165) * 6, n));
			}
		}
		else {
			for (n = 0; n < 5; n++) {
				B(slot, 0x80 + n) = gm_RandomStatModifier(B((char*) gm_CharacterStatRecords + B(slot, 0x164) * 6, n));
			}
		}
		if (type != 6 && type != 7) {
			B(slot, 0xd) = B((char*) gm_CharacterStatRecords + 5, B(slot, 0x164) * 6);
		}
		for (n = 0; n < 8; n++) {
			D(slot, 0x5c + n * 4) = -1;
		}
		D(slot, 0x64) = father_id;
		B(slot, 0x58) = 1;
		if (father != 0) {
			B(slot, 0x58) = (char) (B(father, 0x58) + 1);
			for (n = 3; n < 8; n++) {
				if (D(father, 0x5c + n * 4) == -1) {
					D(father, 0x5c + n * 4) = D(slot, 4);
					break;
				}
			}
		}
		if (type != 6 && type != 7 && type != 5) {
			if (type >= 0xa) {
				W(slot, 0x50) = 0x7fff;
			}
			else {
				W(slot, 0x50) = (unsigned short) gm_NextNonHumanFamilyId;
				gm_NextNonHumanFamilyId++;
			}
		}
		else {
			if (gm_CurrentHumanFamilyCount >= 0x10) {
				return -1;
			}
			W(slot, 0x50) = (gm_CurrentHumanFamilyCount | 0x8000);
			p = (char*) gm_GetEntityTableEntry(slot);
			if (p != 0) {
				D(p, 0x88) = 0xbf800000;
				W(p, 0) = W(slot, 0x50);
			}
			if (type == 7 || type == 5) {
				int id;

				for (id = 0x59a; id < 0x5a2; id++) {
					int used;

					used = 0;
					for (n = 0; n < 0x300; n++) {
						if (D(((char*) spiel_ActorSlots.gm_EntitySlotTable) + n * 0x21c, 0x54) == id) {
							used = 1;
							break;
						}
					}
					if (!used) {
						D(slot, 0x54) = id;
						break;
					}
				}
			}
			gm_CurrentHumanFamilyCount++;
		}
		D(slot, 0x1c) = 0x447a0000;
		F(slot, 0x14) = gm_RandomQuadratic() * 7.0f + 30.0f;
		D(slot, 0x20) = 0x41400000;
		F(slot, 0x10) =
			((double) (F(slot, 0x1c) * 0.33f) + (double) (gm_RandomMod((F(slot, 0x1c) * 0.2)) & 0xffff) -
			 (double) (F(slot, 0x1c) * 0.1f));
		D(slot, 0x18) = D(slot, 0x1c);
		strncpy(
			slot + 0x40,
			((char**) ((char*) txt_TextTable.txt_TextEntries + 0xfb8))[gm_RandomMod(0x95) & 0xffff],
			0xf
		);
	}
	if (B(slot, 9) == 0) {
		strncpy(
			slot + 0x30,
			((char**) ((char*) txt_TextTable.txt_TextEntries + 0xa9c))[gm_RandomMod(0xbf) & 0xffff],
			0xf
		);
	}
	else {
		strncpy(
			slot + 0x30,
			((char**) ((char*) txt_TextTable.txt_TextEntries + 0xdb0))[gm_RandomMod(0x70) & 0xffff],
			0xf
		);
	}
	age = (float) S(slot)->age;
	if (age > S(slot)->f_20) {
		D(&acc, 0) = D(slot, 0x14);
		decay = S(slot)->f_1c;
		for (n = (int) (age - S(slot)->f_20); n > 0; n--) {
			decay = decay - acc + acc / decay;
		}
		if (!(decay > 1.0f)) {
			decay = 1.0f;
		}
		F(slot, 0x1c) = decay;
	}
	ch_AssignHeadIcon(slot);
	memset(slot + 0x1b4, 0, 0x10);
	ahm_ResetEntityState(slot);
	if (B(slot, 2) == 3 || B(slot, 2) == 4 || B(slot, 2) == 2 || B(slot, 2) == 0x13) {
		rnd = gm_RandomMod(3) & 0xffff;
		p = slot + 0x82 + rnd;
		*p = *p + 0x2a;
	}
	sprintf(work, "----->PlayerID= %i PlayerName= %s", gm_NextEntityId, slot + 0x30);
	return idx;
}

#if !defined(REBREW_GOLD)
typedef struct {
	char c0;
	int d4;
	int d8;
} GM_RESET_RECORD;

/* ADDRESS: GOLDTL 0x0050b700 */
void gm_ClearRecordState(GM_RESET_RECORD* p)
{
	p->c0 = 0;
	p->d4 = 0;
	p->d8 = 0;
}
#endif
#undef B
#undef W
#undef D
#undef F
#undef S
#endif
/* Client-only unit conversions (TL 0x50b710, 0x50b750, 0x50b780, 0x50b7a0; discarded). An item's
 * amount per trade unit is gm_ItemAmountPerTradeUnit[id - 61], 16 entries of 32 for item ids 61..76; the
 * client addresses the table as 0x6995bc, 61 dwords below it, and nothing else reads it. */

#if defined(REBREW_SERVER)
int gm_AmountToUnits(int amount, unsigned char type)
{

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 5592, "gm_AmountToUnits(): enter", 1);
	return (int) ((float) amount / gm_ItemAmountPerTradeUnit
									   [*(unsigned short*) &((unsigned int*) ((char*) gm_TownBaseBlock.gm_TownTable +
																			  0x54))[type * 189] -
										61] +
				  0.5);
}
#else
/* ADDRESS: GOLDDETL 0x004f6780 */
/* ADDRESS: GOLDDE 0x005085b0 */
int gm_AmountToUnits(int a, unsigned char k)
{
	return (
		(float) a / gm_CurrencyUnitValues
						[*(unsigned short*) (((char*) gm_TownBaseBlock.gm_TownTable + 0x54) + k * 0x2f4) -
						 GM_FIRST_CURRENCY_TYPE] +
		0.5
	);
}
#endif

#if defined(REBREW_SERVER)
int gm_UnitsToAmount(int units, unsigned char type)
{

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 5602, "gm_UnitsToAmount(): enter", 1);
	return units *
		   gm_ItemAmountPerTradeUnit
			   [*(unsigned short*) &((unsigned int*) ((char*) gm_TownBaseBlock.gm_TownTable + 0x54))[type * 189] - 61];
}
#else
/* ADDRESS: GOLDTL 0x0050b750 */
/* ADDRESS: GOLDDETL 0x004f67c0 */
/* ADDRESS: GOLD 0x005085f0 */
/* ADDRESS: GOLDDE 0x005085f0 */
int gm_ConvertUnitsToAmount(int value, unsigned char index)
{
	unsigned short e;

	e = *(unsigned short*) ((int) gm_TownBaseBlock.gm_TownTable + 0x54 + index * 756);
	return *(int*) (((int) gm_CharacterStatRecords + 0x224) + e * 4) * value;
}
#endif

#if defined(REBREW_SERVER)
int gm_UnitsToAmountById(int units, int id)
{

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 5611, "gm_UnitsToAmountById(): enter", 1);
	return units * gm_ItemAmountPerTradeUnit[id - 61];
}
#else
/* ADDRESS: GOLD 0x00508620 */
/* ADDRESS: GOLDTL 0x0050b780 */
/* ADDRESS: GOLDDETL 0x004f67f0 */
/* ADDRESS: GOLDDE 0x00508620 */
int gm_TradeUnitsToAmount(int a, int b)
{
	return a * gm_CurrencyUnitValues[b - GM_FIRST_CURRENCY_TYPE];
}
#endif

#if defined(REBREW_SERVER)
int gm_AmountToUnitsById(int amount, int id)
{

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 5620, "gm_AmountToUnitsById(): enter", 1);
	return amount / gm_ItemAmountPerTradeUnit[id - 61];
}
#else
/* ADDRESS: GOLD 0x00508640 */
/* ADDRESS: GOLDTL 0x0050b7a0 */
/* ADDRESS: GOLDDETL 0x004f6810 */
/* ADDRESS: GOLDDE 0x00508640 */
int gm_AmountToTradeUnits(int a, int b)
{
	return a / gm_CurrencyUnitValues[b - GM_FIRST_CURRENCY_TYPE];
}
#endif

/* ADDRESS: GOLDDETL 0x004f6830 */
/* ADDRESS: GOLDDE 0x00508660 */
int gm_QueryEntitySum(int entity, unsigned char obj_type)
{
	short* ent;
	int total;

	total = 0;
	ent = gm_QueryEntities(entity, 1, 4, 9);
	if (ent != (short*) 0) {
		do {
			if ((short) ((unsigned int*) ((char*) gm_TownBaseBlock.gm_TownTable + 0x54))[obj_type * 189] == *ent) {
				total = total + *(int*) (ent + 7);
			}
			ent = gm_NextEntityQueryMatch();
		} while (ent != (short*) 0);
	}
	return total;
}

#if !defined(REBREW_SERVER)
#if !defined(REBREW_GOLDDETL) && !defined(REBREW_GOLDDE)
/* The value of the matches does not depend on the town index the callers pass. gm_SumContainerCredits has the
 * same code; the linker keeps one of the two outside the English T&L client, the German editions the later one. */
/* ADDRESS: GOLDTL 0x0050b810 */
/* ADDRESS: GOLD 0x005086b0 */
int gm_SumQueryEntryValues(int list, unsigned char town)
{
	OBJECT_INSTANCE* entry;
	int total;

	total = 0;
	entry = (OBJECT_INSTANCE*) gm_QueryEntities(list, 1, 4, 9);
	while (entry != 0) {
		total = total + entry->quantity;
		entry = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
	}
	return total;
}
#endif
#else

/* Client-only store and manufacturer queries (discarded). */

int gm_SumStoreCount(int store)
{
	void* entry;
	int total;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 5651, "gm_SumStoreCount(): enter", 1);
	total = 0;
	entry = gm_QueryEntities(store, 1, 4, 9);
	while (entry != 0) {
		total = total + *(int*) ((char*) entry + 0xe);
		entry = gm_NextEntityQueryMatch();
	}
	return total;
}
#endif

#if defined(REBREW_SERVER)
float gm_GetManufacturerRating(int item)
{
	unsigned char* type;
	char* def;
	float sum;
	int i;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 5670, "gm_GetManufacturerRating(): enter", 1);
	sum = g_const_0_0;
	type = (unsigned char*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) +
		   spiel_DiplomacyDeltaStore.gm_ObjektNr2MinimalHersteller[item] * 0x24d;
	for (i = 0; i < 2; i++) {
		sum += type[0x233 + i] * 896.0f * (1.0 / 720.0);
	}
	def = lpObjektePROT + item * 0x41;
	return sum * *(int*) (def + 0x22) / (int) *(unsigned short*) (def + 0x36);
}
#else
/* ADDRESS: GOLDTL 0x0050b840 */
/* ADDRESS: GOLDDETL 0x004f6880 */
/* ADDRESS: GOLDDE 0x005086b0 */
float gm_CalcGoodBaseValue(int goodId)
{
	float acc;
	int i;
	int buildingType;

	buildingType = ((int*) ((int) spiel_DiplomacyDeltaStore.gm_RelationDeltaMatrix + 0x90000))[goodId];
	acc = 0.0f;
	for (i = 0; i < 2; i++) {
		acc += ((unsigned char*) gm_QueryBaseRegistry.lpGebaeudePROT)[buildingType * 0x24d + 0x233 + i] * 896.0f *
			   0.0013888888888888887;
	}
	return acc * ((OBJECT_PROTOTYPE*) lpObjektePROT)[goodId].value_022 /
		   ((OBJECT_PROTOTYPE*) lpObjektePROT)[goodId].value_036;
}

/* ADDRESS: GOLDDETL 0x004f6910 */
/* ADDRESS: GOLDDE 0x00508740 */
float gm_GetTypeWageBase(unsigned char* p, int k, int a, int b)
{
	float r;
	unsigned char* t;

	r = 0.0f;
	t = (unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[k];
	if (a != -1) {
		r = (t[0x229 + a] * 896);
	}
	else if (b != -1) {
		r = (t[0x233 + b] * 896);
	}
	if (p[2] == 6 || p[2] == 7) {
		r = (r * (1.0 - (2 - gm_DifficultyLevel) * 0.25));
	}
	return r;
}

#pragma optimize("l", off)
/* ADDRESS: GOLDTL 0x0050b980 */
/* ADDRESS: GOLDDETL 0x004f69c0 */
/* ADDRESS: GOLD 0x00508820 */
/* ADDRESS: GOLDDE 0x005087f0 */
float eval_ObjektPreis2Credits(int id, unsigned char percent)
{
	OBJECT_PROTOTYPE* r;
	char buf[256];
	float acc;
	float price;
	float q;
	int divisor;
	int buildingType;
	int i;
	unsigned short child;
	char* childp;
	BUILDING_PROTOTYPE* building;

	r = &((OBJECT_PROTOTYPE*) lpObjektePROT)[id];
	if (r->price_cache != 0) {
		price = (float) (r->price_cache << 5) * percent * 0.01f;
		if (r->subtype == 3) {
			return price * 1.5f;
		}
		return price;
	}

	divisor = (int) r->value_036 + (r->value_036 == 0);
	q = (float) r->value_022 / divisor;
	buildingType = ((int*) ((int) spiel_DiplomacyDeltaStore.gm_RelationDeltaMatrix + 0x90000))[id];
	building = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[buildingType];
	if (buildingType) {
		acc = 0.0f;
		for (i = 0; i < 2; i++) {
			acc += building->price_weight[i] * 896.0f * 0.0013888888888888887;
		}
	}
	else {
		acc = 4.0f;
	}
	price = q * (acc * 0.5);

	if ((*(char*) &r->kind) == 0x17) {
		return price * 2.2f;
	}

	for (i = 0, childp = (char*) r + 0x2e; i < 4; i++, childp += 2) {
		child = *(unsigned short*) childp;
		if (child == 0) {
			break;
		}
		if (child != 0xffff) {
			price = eval_ObjektPreis2Credits(child, percent) * *(unsigned short*) (childp - 8) / r->value_036 + price;
		}
		else {
			sprintf(
				buf,
				"eval_ObjektPreis2Credits:Unterobjekt f\xfcr"
				" '%s' nicht vorhanden!!!",
				(int) txt_TextTable.txt_TextEntries[TXT_OBJEKT_NAMES + id * 2]
			);
		}
	}
	r->price_cache = (price * 0.06875f);
	price = (float) percent * price;
	price *= 0.01f;
	return price * 2.2f;
}
#pragma optimize("", on)
#endif /* !REBREW_SERVER */
#if defined(REBREW_SERVER)
#pragma optimize("a", on)
/* ADDRESS: SERVERDE 0x10017d80 */
double eval_ObjektPreis2Credits(int entity_index, int price_percentage)
{
	char* entity;
	char* record;
	float value;
	double quot;
	float mod_value;
	float quot_f;
	int i;
	int min_val;
	int divisor;
	int weight;
	int* divisor_ptr;
	unsigned short comp;
	unsigned short* ingredient_cursor;
	double* sub;
	int slot;
	int* slot_p;
	volatile int* slot_v;
	int* percentage_home;
	double percentage_as_double;
	double acc;

	entity = (char*) lpObjektePROT + entity_index * 0x41;
	if (*(int*) (entity + 0x38) != 0) {
		double cached;
		volatile int* percentage_alias;
		char kind;

		/* The volatile alias keeps price_percentage memory-resident past the multiply, so msvc6
		 * fuses it into `fimul <mem>` instead of a separate fild + fmulp, and schedules the mask
		 * after the fild. See docs/msvc6-c-shapes.md. */
		entity_index = *(int*) (entity + 0x38) << 5;
		cached = entity_index;
		percentage_alias = (volatile int*) &price_percentage;
		*percentage_alias = price_percentage & 0xff;
		kind = *(volatile char*) (entity + 0x21);
		cached = cached * (int) *percentage_alias;
		cached = cached * gm_ItemPricePercentToRatio;
		if (kind == 3) {
			cached = cached * gm_ItemPriceKind3CachedMultiplier;
		}
		return cached;
	}

	/* Reading the numerator through a volatile lvalue pins its load ahead of the divisor
	 * computation, and assigning the divisor through a volatile alias keeps it memory-resident, so
	 * msvc6 emits `fild qword` on the homed numerator, then `fidiv <mem>`, not fild + fdivrp. See
	 * docs/msvc6-c-shapes.md. */
	quot = (double) (unsigned int) *(volatile int*) (entity + 0x22);
	divisor = (*(unsigned short*) (entity + 0x36) == 0) + *(unsigned short*) (entity + 0x36);
	divisor_ptr = &divisor;
	quot = quot / *divisor_ptr;
	quot_f = (float) quot;
	min_val = *(int*) (entity_index * 4 + (int) spiel_DiplomacyDeltaStore.gm_ObjektNr2MinimalHersteller);
	record = ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + min_val * 0x24d;
	if (min_val != 0) {
		mod_value = g_const_0_0;
		for (i = 0; i < 2; i++) {
			weight = *(unsigned char*) (record + i + 0x233);
			mod_value = (float) ((double) weight * gm_ItemMakerWeightBase * gm_ItemMakerWeightReciprocal + mod_value);
		}
	}
	else {
		mod_value = 4.0f;
	}
	/* The quotient is scaled in place as a float register variable that
	   is its own destination, as the composite loop does with `mod_value`:
	   msvc6 fetches the old value (`fxch st(1)`, c2 opcode 95, paired with
	   the qword `fmul`) straight into the `fmulp`, with no copy node after
	   the fetch.  The scheduler's hold after a fetch (c2 0x10727d01) delays
	   integer work only while an x87 node is ready within one cycle; here
	   none is until the `fmul` latency ends, so the 0x17 byte load and
	   compare issue between the `fxch` and the `fmulp`, as at 0x10019804.
	   A double copy (`acc = quot`) adds a copy node the hold waits on and
	   puts the compare after the `fstp`; scaling `mod_value` instead leaves
	   the fetch behind the compare.  The float rounding emits no code. */
	quot_f = (float) (quot_f * ((double) mod_value * g_const_half));
	value = quot_f;
	if (*(char*) entity == 0x17) {
		mod_value = value;
		return (float) ((double) mod_value * gm_ItemPriceResultMultiplier);
	}
	ingredient_cursor = (unsigned short*) (entity + 0x2e);
	/* A `while` with the counter incremented ahead of the pointer gives the
	   target's `inc ebx` / `add edi,2` order; a `for` header emits them the
	   other way round. */
	i = 0;
	while (i < 4) {
		comp = *ingredient_cursor;
		if (comp == 0) {
			break;
		}
		if (comp != 0xffff) {
			/* One reused stack slot feeds both `fimul` and `fidiv`: the
			   numerator store goes through a plain alias, the divisor store
			   through a volatile one. Accumulating through `sub` keeps the
			   quotient the destination, giving `fadd <mem>` + `fstp <mem>`
			   with no leftover stack entry. `quot` is dead once `value` is
			   computed, so it doubles as the sub-result home rather than
			   costing another slot. */
			slot_p = &slot;
			slot_v = (volatile int*) &slot;
			sub = &quot;
			*sub = eval_ObjektPreis2Credits(comp, price_percentage);
			*slot_p = (int) ingredient_cursor[-4];
			*sub = *sub * *slot_p;
			*slot_v = (int) *(unsigned short*) (entity + 0x36);
			*sub = *sub / *slot_v;
			*sub = *sub + value;
			value = (float) *sub;
		}
		i++;
		ingredient_cursor++;
	}
	/* Homing the masked price_percentage through a PLAIN int alias and widening it in a separate
	 * statement makes it the FPU stack top, so the epilogue is `fild <slot>` / `fmul <value>` as in
	 * the target, not `fld value` / `fimul price_percentage`. A volatile alias here is ordered
	 * against the +0x38 store and schedules the `and` before the ftol call, unlike the target. The
	 * store must precede the mask for the same reason. `mod_value` is dead by this point and is
	 * reused as the float temp so the frame does not grow. */
	percentage_home = &price_percentage;
	mod_value = value;
	*(int*) (entity + 0x38) = (int) (mod_value * gm_ItemPriceCacheWriteScale);
	*percentage_home = price_percentage & 0xff;
	percentage_as_double = *percentage_home;
	acc = percentage_as_double;
	acc = acc * value;
	acc = acc * gm_ItemPricePercentToRatio;
	return acc * gm_ItemPriceResultMultiplier;
}
#pragma optimize("", on)
#include "season_slots.h"
#endif
/* The price of item id in the market table of town a, else its production value. */
/* ADDRESS: GOLDDETL 0x004f6b90 */
/* ADDRESS: GOLDDE 0x005089c0 */
float gm_GetSeasonPrice(int id, unsigned char a)
{
	int i;

	for (i = 0; i < 0x55; i++) {
		if (((MARKET_STOCK_SLOT*) (((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) + a * 0x2a90))[i].objekt_id ==
			id) {
			return ((MARKET_STOCK_SLOT*) (((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) + a * 0x2a90))[i].price;
		}
	}
	return eval_ObjektPreis2Credits(id, 100);
}
#if defined(REBREW_SERVER)
#endif

/* Client-only mood, store and building-level helpers (discarded). */

#if defined(REBREW_SERVER)
float gm_GetHappinessFactor(int slot)
{
	unsigned char* e;
	float v;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 5835, "gm_GetHappinessFactor(): enter", 1);
	e = spiel_ActorSlots.gm_EntitySlotTable + slot * 0x21c;
	if (e == 0) {
		return 1.0f;
	}
	v = e[0x80];
	if (v <= g_const_42_0) {
		return 1.0f;
	}
	return (float) (v * (1.0 / 1008.0) + 1.0);
}
#else
/* ADDRESS: GOLDTL 0x0050bbb0 */
/* ADDRESS: GOLDDETL 0x004f6bf0 */
/* ADDRESS: GOLDDE 0x00508a20 */
float gm_CalcLevelProductionBonus(int idx)
{
	char* p;
	float v;

	p = ((char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx]);
	if (p == 0) {
		return 1.0f;
	}
	v = *&((ENTITY_RECORD_VIEW*) p)->levels[0];
	if (v <= 42.0f) {
		return 1.0f;
	}
	return (v * (1.0 / 1008.0) + 1.0);
}
#endif

#if defined(REBREW_SERVER)
/* Client-only (TL 0x50bc10, discarded): formats amount of item type in trade units as
 * "[-]1.234.567<0x11>", grouping thousands with dots. */
void gm_FormatPrice(int amount, unsigned char type, char* out)
{
	char digits[0x40];
	char text[0x80];
	int units;
	int len;
	int k;
	int i;
	char* p;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 5861, "gm_FormatPrice(): enter", 1);
	units = gm_AmountToUnits(abs(amount), type);
	if (amount < 0) {
		if (units != 0) {
			if (units >= 1000) {
				itoa(units, digits, 10);
				k = -1;
				len = (int) ((strlen(digits) - 1) * (1.0f / 3) + strlen(digits));
				i = strlen(digits);
				if (i >= 0) {
					p = text + len;
					do {
						*p-- = digits[i];
						if (i != 0 && k > 0 && (k + 1) % 3 == 0) {
							*p-- = '.';
						}
						k++;
					} while (--i >= 0);
				}
				text[len] = 0;
				sprintf(out, "-%s%c", text, 0x11);
				return;
			}
			sprintf(out, "-%i%c", units, 0x11);
			return;
		}
	}
	else {
		if (units >= 1000) {
			itoa(units, digits, 10);
			k = -1;
			len = (int) ((strlen(digits) - 1) * (1.0f / 3) + strlen(digits));
			i = strlen(digits);
			if (i >= 0) {
				p = text + len;
				do {
					*p-- = digits[i];
					if (i != 0 && k > 0 && (k + 1) % 3 == 0) {
						*p-- = '.';
					}
					k++;
				} while (--i >= 0);
			}
			text[len] = 0;
			sprintf(out, "%s%c", text, 0x11);
			return;
		}
		if (units != 0) {
			sprintf(out, "%i%c", units, 0x11);
			return;
		}
	}
	sprintf(out, "0%c", 0x11);
}
#else
/* ADDRESS: GOLDTL 0x0050bc10 */
/* ADDRESS: GOLD 0x00508ab0 */
/* ADDRESS: GOLDDETL 0x004f6c50 */
/* ADDRESS: GOLDDE 0x00508a80 */
void d2_FormatCurrencyString(int value, unsigned char mode, char* dst)
{
	int _cond_934;
	register int _dummy_reg_87 = 0;
	register int _dummy_reg_90 = 0;
	char digits[0x40];
	char text[0x80];
	int scaled;
	int n;
	int p;
	int i;
	int written;

	scaled = gm_AmountToUnits(abs(value), mode);
	if (value < 0) {
		if (scaled != 0) {
			_cond_934 = (scaled >= 1000);
			if (_cond_934) {

				itoa(scaled, digits, 10);
				written = -1;
				n = strlen(digits);
				p = strlen(digits) + (0.33333334f * (strlen(digits) - 1));

				i = strlen(digits);
				if (i >= 0) {
					char* c;
					c = text + p;
					do {
						*c = digits[i];
						c--;
						if (i != 0 && written > 0 && (written + 1) % 3 == 0) {
							*c = '.';
							c--;
						}
						written++;
					} while (--i >= 0);
				}
				text[p] = 0;
				sprintf(dst, "-%s%c", text, 0x11);
				return;
			}
			sprintf(dst, "-%i%c", scaled, 0x11);
			return;
		}
	}
	else if (scaled >= 1000) {

		itoa(scaled, digits, 10);
		written = -1;
		n = strlen(digits);
		p = strlen(digits) + ((strlen(digits) - 1) * 0.33333334f);

		i = strlen(digits);
		if (i >= 0) {
			char* c;
			c = text + p;
			do {
				*c = digits[i];
				c--;
				if (i != 0 && written > 0 && (1 + written) % 3 == 0) {
					*c = '.';
					c--;
				}
				written++;
			} while (--i >= 0);
		}
		text[p] = 0;
		sprintf(dst, "%s%c", text, 0x11);
		return;
	}
	else if (scaled != 0) {
		sprintf(dst, "%i%c", scaled, 0x11);
		return;
	}
	sprintf(dst, "0%c", 0x11);
}
#endif

#if defined(REBREW_SERVER)
int gm_ListBuildingStores(unsigned char* building, void** out)
{
	unsigned short* slot;
	void* store;
	int n;
	int i;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 5923, "gm_ListBuildingStores(): enter", 1);
	n = 0;
	slot =
		(unsigned short*) ((unsigned char*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + building[0] * 0x24d + 0x23);
	for (i = 0; i < 0x40 && *slot != 0; i++, slot++) {
		store = gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, *slot & 0x7fff);
		if (store != 0) {
			out[n++] = store;
		}
	}
	return n;
}
#else
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0050be50 */
int gm_CollectBuildingComponents(unsigned char* building, void** out)
{
	int slot_offset = 0x23;
	int mask;
	unsigned short* slot;
	unsigned char* base;
	void* store;
	int n;
	int i;

	n = 0;
	base = (unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[building[0]];

	for (i = 0; i < 0x40; i++) {
		slot = (unsigned short*) (base + slot_offset) + i;
		if (*slot == 0) {
			break;
		}
		mask = *slot & 0x7fff;
		store = (void*) gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, mask);
		if (store != 0) {
			out[n++] = store;
		}
	}
	return n;
}
#endif
#endif

#if defined(REBREW_SERVER)
int gm_ListProducts(unsigned char* building, int* out)
{
	unsigned char* type;
	int n;
	int i;
	int item;

	n = 0;
	type = (unsigned char*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + *building * 0x24d;
	for (i = 0; i < 0x40; i++) {
		if (*(unsigned short*) (type + 0x23 + i * 2) == 0) {
			break;
		}
		item = *(unsigned short*) (type + 0x23 + i * 2) & 0x7fff;
		if (lpObjektePROT[item * 0x41] != 0x21) {
			n++;
		}
		if (out != 0) {
			out[n] = item;
		}
	}
	return n;
}
#else
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0050bec0 */
int gm_CollectBuildingSlotObjects(unsigned char* s, int* out)
{
	BUILDING_PROTOTYPE* k;
	int n;
	int i;
	int w;

	n = 0;
	k = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*s];
	for (i = 0; i < 0x40; i++) {
		if (k->components[i] == 0) {
			break;
		}
		w = k->components[i] & 0x7fff;
		if (*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[w].kind != 0x21) {
			n++;
		}
		if (out != 0) {
			out[n] = w;
		}
	}
	return n;
}
#endif
#endif

#if defined(REBREW_SERVER)
int gm_ListProductsAfter(unsigned char* building, unsigned short* key, int* out)
{
	unsigned char* type;
	char kind;
	int n;
	int i;
	int item;

	n = 0;
	type = (unsigned char*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + *building * 0x24d;
	for (i = 0; i < type[0x22]; i++) {
		if ((unsigned short) (*(unsigned short*) (type + 0x23 + i * 2) & 0x7fff) == *key) {
			break;
		}
	}
	if (i >= type[0x22]) {
		return 0;
	}
	for (i++; i < 0x40; i++) {
		if (*(unsigned short*) (type + 0x23 + i * 2) == 0) {
			break;
		}
		item = *(unsigned short*) (type + 0x23 + i * 2) & 0x7fff;
		kind = lpObjektePROT[item * 0x41];
		if (kind == 2 || kind == 6) {
			break;
		}
		if (kind != 0x21) {
			n++;
		}
		if (out != 0) {
			out[n] = item;
		}
	}
	return n;
}
#else
/* ADDRESS: GOLD 0x00508cf0 */
/* ADDRESS: GOLDTL 0x0050bf30 */
/* ADDRESS: GOLDDETL 0x004f6e90 */
/* ADDRESS: GOLDDE 0x00508cc0 */
int gm_CollectBuildingSubObjects(unsigned char* s, unsigned short* key, int* out)
{
	BUILDING_PROTOTYPE* k;
	OBJECT_PROTOTYPE* o;
	int n;
	int i;
	int w;

	n = 0;
	k = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*s];
	for (i = 0; i < k->component_count; i++) {
		if ((unsigned short) (k->components[i] & 0x7fff) == *key) {
			break;
		}
	}
	if (i >= k->component_count) {
		return 0;
	}
	for (i++; i < 0x40; i++) {
		if (k->components[i] == 0) {
			break;
		}
		w = k->components[i] & 0x7fff;
		o = &((OBJECT_PROTOTYPE*) lpObjektePROT)[w];
		if (*(char*) &o->kind == 2 || *(char*) &o->kind == 6) {
			break;
		}
		if (*(char*) &o->kind != 0x21) {
			n++;
		}
		if (out != 0) {
			out[n] = w;
		}
	}
	return n;
}
#endif

/* ADDRESS: GOLDTL 0x0050bfe0 */
/* ADDRESS: GOLDDETL 0x004f6f40 */
/* ADDRESS: GOLDDE 0x00508d70 */
int gm_GetEntityMood(char* entity)
{
	return (signed char) entity[0x5c];
}

#if !defined(REBREW_SERVER)
#if !defined(REBREW_GOLD)
/* Scores an entity's slot chain: matching slot types 2 and 6, plus links of the
 * queried chain that repeat with the same type, as a percentage. */
/* ADDRESS: GOLDTL 0x0050bff0 */
int gm_ScoreBuildingSlotChain(unsigned char* building)
{
	unsigned char* base;
	unsigned short* slot;
	unsigned short* s;
	OBJECT_INSTANCE* p;
	int chain_count;
	int match_count;
	int seen;
	int i;
	int repeats;
	int k;
	int want;
	int handle;
	unsigned int id;
	unsigned int id2;
	unsigned char* def;
	unsigned char* def2;
	float ratio, numerator;
	chain_count = 0;
	match_count = 0;
	seen = 0;
	i = 0;
	base = (unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*building];
	slot = ((BUILDING_PROTOTYPE*) base)->components;
	while (i < 0x40) {
		if (*slot == 0) {
			break;
		}
		id = *slot & 0x7fff;
		def = (unsigned char*) lpObjektePROT + id * 0x41;
		if (seen != 0) {
			chain_count += 1;
		}
		if (*def == 2 || *def == 6) {
			seen = 1;
			handle = (int) gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, id);
			if (handle != 0) {
				match_count += 1;
				p = (OBJECT_INSTANCE*) gm_QueryEntities(((OBJECT_INSTANCE*) handle)->children, 1, 5);
				while (p != 0) {
					want = gm_MatchCraftedItemKind((unsigned short*) p);
					repeats = 1;
					for (k = i + 1; k < 0x40; k++) {
						s = &((BUILDING_PROTOTYPE*) base)->components[k];
						if (*s == 0) {
							break;
						}
						id2 = *s & 0x7fff;
						def2 = (unsigned char*) lpObjektePROT + id2 * 0x41;
						if (*def2 == 2 || *def2 == 6) {
							break;
						}
						if (id2 == p->type.u16) {
							match_count += repeats;
							break;
						}
						if (want != 0 && *def2 == want) {
							repeats += 1;
						}
					}
					p = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
				}
			}
		}
		i += 1;
		slot += 1;
	}
	ratio = chain_count;
	numerator = match_count;
	ratio = numerator / ratio;
	return (ratio * 100.0f);
}
#endif

typedef struct {
	char pad0[0xc];
	int f0c;
	int armor[2];
	int weapon[6];
	int f30;
	int f34;
	int f38;
	int f3c;
	int f40;
	int f44;
	int f48;
	int f4c;
	int f50;
} BUILDING_BALANCE_INFO;

/* ADDRESS: GOLD 0x00508db0 */
/* ADDRESS: GOLDTL 0x0050c1b0 */
/* ADDRESS: GOLDDETL 0x004f6f50 */
/* ADDRESS: GOLDDE 0x00508d80 */
int gm_CalcBuildingRoundBalance(BUILDING_RECORD* bld, int ownerIdx, char* out)
{
	unsigned char* row;
	int slot;
	int k;
	ENTITY_RECORD* ent;
	OBJECT_INSTANCE* entry;
	int var;
	int total;
	int sum;
	int found;
	int i;
	int val;

	total = 0;
	var = 0;
	sum = 0;
	memset(out, 0, 0x54);
	row = (unsigned char*) ((char*) &(
		(BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT
	)[(unsigned int) bld->type.u8]);
	if (ownerIdx != bld->slot_index.u16) {
		goto tail;
	}
	slot = (int) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[ownerIdx];
	if (*row == 0x1e) {
		if (ahm_GetWorkshopOwner((unsigned char*) bld) != 0) {
			val = ahm_CalcWorkshopOutputScore((char*) bld);
			*(int*) (out + 0x18) = val;
			total = val;
		}
		goto finalize;
	}
	for (k = 0; k < 0x300; k++) {
		ent = &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[k];
		if (ent->home_building_ptr != (char*) bld) {
			continue;
		}
		found = 0;
		for (i = 0; i < 6; i++) {
			if (row[i + 0x223] != 0 && row[i + 0x223] == ent->stat_category && ent->entity_state != 0x14) {
				val =
					(gm_GetTypeWageBase((unsigned char*) slot, bld->type.u8, i, -1) *
					 ((double) bld->wage_percent * 0.01));
				*(int*) (out + 0x18 + i * 4) += val;
				total += val;
				found = 1;
			}
		}
		for (i = 0; i < 2; i++) {
			if (row[i + 0x22f] != 0 && row[i + 0x22f] == ent->role_flags[0] && ent->entity_state != 0x14) {
				val =
					(gm_GetTypeWageBase((unsigned char*) slot, bld->type.u8, -1, i) *
					 ((double) bld->wage_percent * 0.01));
				*(int*) (out + 0x10 + i * 4) += val;
				total += val;
				found = 1;
			}
		}
		if (found == 0 && ent->entity_state != 0x14) {
			val =
				(gm_GetTypeWageBase((unsigned char*) slot, bld->type.u8, -1, 0) * ((double) bld->wage_percent * 0.01));
			*(int*) (out + 0x10) += val;
			total += val;
		}
	}
finalize:
	*(int*) (out + 0xc) = total;
	*(int*) (out + 0x48) = bld->round_activity_value;
	sum += total;
	if (*row == 5) {
		*(int*) (out + 0x28) = bld->loan_interest_income;
		var = bld->loan_interest_income;
	}
	if (*row == 7) {
		entry = (OBJECT_INSTANCE*) gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0xe8);
		if (entry != 0) {
			val = gm_SumQueryEntryValues(entry->children, gm_ActiveTownIndex);
			*(int*) (out + 0x30) += val;
			var += *(int*) (out + 0x30);
		}
		entry = (OBJECT_INSTANCE*) gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0xf0);
		if (entry != 0) {
			val = gm_SumQueryEntryValues(entry->children, gm_ActiveTownIndex);
			*(int*) (out + 0x3c) += val;
			var += *(int*) (out + 0x3c);
		}
		*(int*) (out + 0x34) += bld->f_65.s32;
		*(int*) (out + 0x38) += bld->f_69.s32;
		var += *(int*) (out + 0x34) + *(int*) (out + 0x38);
	}
	else if (*row == 0x16) {
		val = bld->exchange_fee_percent;
		*(int*) (out + 0x4c) = val;
		var += val;
	}
tail:
	*(int*) (out + 0x40) = sum;
	*(int*) (out + 0x44) = var;
	*(int*) (out + 0x50) = var - sum;
	if (sum == 0 && var == 0) {
		return 0;
	}
	return 1;
}
#endif /* !REBREW_SERVER */

#if defined(REBREW_SERVER)
int gm_ListGuildHouses(char* player, void** out)
{
	char* house;
	int n;

	n = 0;
	house = (char*) gm_QueryEntities(n, 2, 7, 4, 0x1d);
	while (house != 0 && n < 3) {
		if (*(int*) (house + 0x1c) == *(int*) (player + 1)) {
			if (out != 0) {
				out[n] = house;
			}
			n++;
		}
		house = (char*) gm_NextEntityQueryMatch();
	}
	return n;
}
#else
/* ADDRESS: GOLDDETL 0x004f7230 */
/* ADDRESS: GOLDDE 0x00509060 */
int gm_CollectEntityCarts(char* a, void** out)
{
	int n;
	OBJECT_INSTANCE* r;

	n = 0;
	r = (OBJECT_INSTANCE*) gm_QueryEntities(n, 2, 7, 4, 0x1d);
	while (r != 0 && n < 3) {
		if (r->f_1c.s32 == *(int*) (a + 1)) {
			if (out != 0) {
				out[n] = r;
			}
			n++;
		}
		r = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
	}
	return n;
}
#endif

#if defined(REBREW_SERVERDE)
#endif
#if defined(REBREW_SERVERDE) || !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x0050c4e0 */
/* ADDRESS: GOLDDETL 0x004f7280 */
/* ADDRESS: GOLDDE 0x005090b0 */
int gm_GetBuildingProtLevel(unsigned char* arg)
{
	BUILDING_PROTOTYPE* p;

	p = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*arg];
	switch (p->category) {
	/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
	case 2:
		return p->level;
	case 4:
	case 11:
	case 12:
	case 13:
	case 16:
	case 19:
		return p->level;
	case 5:
	case 7:
		return p->level;
	}
	return p->level;
}

/* ADDRESS: GOLDDETL 0x004f72f0 */
/* ADDRESS: GOLDDE 0x00509120 */
int gm_HasLevelFor(unsigned char* e, unsigned char* x)
{
	BUILDING_PROTOTYPE* t;
	int n;
	int lvl;

	t = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[e[0]];
	lvl = 0;
	n = gm_GetBuildingProtLevel(x);
	if (t->level == 1) {
		lvl = 1;
	}
	else if (t->level == 2) {
		lvl = 2;
	}
	else if (t->level == 3) {
		lvl = 7;
	}
	return lvl >= n;
}
#endif
#if defined(REBREW_SERVERDE)
#elif defined(REBREW_LEGACY_SERVER_LAYOUT)
#if defined(REBREW_SERVER) /* the clients link their own twin of this function */
int gm_GetBuildingLevel(unsigned char* building)
{
	unsigned char* type;

	type = (unsigned char*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + building[0] * 0x24d;
	switch (type[0]) {
	case 2:
	case 5:
	case 7:
		return type[0x247];
	case 4:
	case 11:
	case 12:
	case 13:
	case 16:
		break;
	}
	return type[0x247];
}
#endif

int gm_HasLevelFor(unsigned char* building, unsigned char* other)
{
	unsigned char* type;
	int need;
	int level;

	type = (unsigned char*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + building[0] * 0x24d;
	level = 0;
	need = gm_GetBuildingLevel(other);
	if (type[0x247] == 1) {
		level = 1;
	}
	else if (type[0x247] == 2) {
		level = 2;
	}
	else if (type[0x247] == 3) {
		level = 7;
	}
	return level >= need;
}
#endif

#if defined(REBREW_SERVER)
/* Client-only (TL 0x50c5d0, discarded): out[0] is a building's chain value (gm_WalkEntityChain of its
 * +0x27 link, capped at 2048000) times 0.07 for type kind 2 or 0.03 otherwise, at least 0; out[1] sums
 * the production value of each item in its market store (0x2a) times 0.3 of its count, at least 1. */
int gm_GetBuildingWorth(unsigned char* building, int* out)
{
	unsigned char* type;
	float v;
	float sum;
	char* store;
	unsigned short* e;
	int c;

	type = (unsigned char*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + building[0] * 0x24d;
	v = g_const_0_0;
	if (*(unsigned short*) (building + 0x27) != 0xffff) {
		v = (float) gm_CalcPersonWealth(*(unsigned short*) (building + 0x27));
		if (2048000.0f < v) {
			v = 2048000.0f;
		}
	}
	if (*type == 2) {
		v *= 0.07f;
	}
	else {
		v *= 0.03f;
	}
	if (g_const_0_0 > v) {
		v = g_const_0_0;
	}
	out[0] = (int) v;
	sum = 0;
	store = (char*) gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x2a);
	if (store != 0) {
		for (e = gm_QueryEntities(*(int*) (store + 0x14), 1, 5); e != 0;
			 e = (unsigned short*) gm_NextEntityQueryMatch()) {
			c = (int) (gm_GetMsgField(store, (char*) e) * 0.3);
			if (c < 1) {
				c = 1;
			}
			sum += (float) eval_ObjektPreis2Credits(*e, 100) * c;
		}
	}
	out[1] = (int) sum;
	return 0;
}
#else
/* ADDRESS: GOLDDETL 0x004f7370 */
/* ADDRESS: GOLDDE 0x005091a0 */
int gm_EvalEntityInventoryValue(BUILDING_RECORD* o, int* out)
{
	BUILDING_PROTOTYPE* rec;
	float v;
	float sum;
	char* q;
	char* e;
	int c;

	rec = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[o->type.u8];
	v = 0.0f;
	if (o->slot_index.u16 != 0xffff) {
		v = gm_CalcPersonWealth(o->slot_index.u16);
		if (2048000.0f < v) {
			v = 2048000.0f;
		}
	}
	if (rec->category == 2) {
		v *= 0.07f;
	}
	else {
		v *= 0.03f;
	}
	if (0.0f > v) {
		v = 0.0f;
	}
	out[0] = v;
	sum = 0;
	q = (char*) gm_QueryEntities(o->object_list_head.s32, 2, 6, 0, 0x2a);
	if (q != 0) {
		for (e = (char*) gm_QueryEntities(((OBJECT_INSTANCE*) q)->children, 1, 5); e != 0;
			 e = gm_NextEntityQueryMatch()) {
			c = (gm_GetMsgField(q, e) * 0.3);
			if (c < 1) {
				c = 1;
			}
			sum += eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) e)->type.u16, 100) * c;
		}
	}
	out[1] = sum;
	return 0;
}
#endif

#if defined(REBREW_SERVER)
int gm_SumProductPoints(unsigned char* building, int kind, int scaled)
{
	unsigned char* type;
	int sum;
	int i;
	int item;

	sum = 0;
	type = (unsigned char*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + building[0] * 0x24d;
	for (i = 0; i < 0x40; i++) {
		item = *(unsigned short*) (type + 0x23 + i * 2) & 0x7fff;
		if (item != 0 && type[0x1a3 + i] == kind && gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, item) != 0) {
			sum += type[0x1e3 + i];
		}
	}
	if (scaled) {
		return (int) (sum * (gm_GetEntityMood((char*) building) * 0.01) + 0.5);
	}
	return sum;
}
#else
/* ADDRESS: GOLDDETL 0x004f74b0 */
/* ADDRESS: GOLDDE 0x005092e0 */
int gm_GetBuildingTechEffect(unsigned char* e, int kind, int flag)
{
	BUILDING_PROTOTYPE* t;
	int sum;
	int i;
	int w;

	sum = 0;
	t = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[e[0]];
	for (i = 0; i < 0x40; i++) {
		w = t->components[i] & 0x7fff;
		if (w != 0 && t->component_kind[i] == kind && gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 0, w)) {
			sum += t->component_value[i];
		}
	}
	if (flag) {
		return (sum * (gm_GetEntityMood((char*) e) * 0.01) + 0.5);
	}
	return sum;
}
#endif

#if defined(REBREW_SERVER)
int gm_SumTypePoints(int type_index, int kind)
{
	unsigned char* type;
	int sum;
	int i;

	sum = 0;
	type = (unsigned char*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + type_index * 0x24d;
	for (i = 0; i < 0x40; i++) {
		if ((*(unsigned short*) (type + 0x23 + i * 2) & 0x7fff) != 0 && type[0x1a3 + i] == kind) {
			sum += type[0x1e3 + i];
		}
	}
	return sum;
}
#else
/* ADDRESS: GOLDTL 0x0050c7d0 */
/* ADDRESS: GOLDDETL 0x004f7570 */
/* ADDRESS: GOLDDE 0x005093a0 */
int gm_SumBuildingComponentValues(int idx, int type)
{
	BUILDING_PROTOTYPE* e;
	int sum;
	int i;

	sum = 0;
	e = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[idx];
	for (i = 0; i < 0x40; i++) {
		if ((e->components[i] & 0x7fff) != 0 && e->component_kind[i] == type) {
			sum += e->component_value[i];
		}
	}
	return sum;
}

#define MAXF(a, b) ((a) > (b) ? (a) : (b))
#define MINF(a, b) ((a) < (b) ? (a) : (b))
#define CLAMPF(v, lo, hi) MINF(MAXF((lo), (v)), (hi))
/* Interpolates the sync time between two dated times: scales the start record's minute-of-day,
 * distributes the remainder over the days between the records, and scales the end record's
 * minute-of-day too. */
/* ADDRESS: GOLDTL 0x0050c830 */
/* ADDRESS: GOLD 0x00509430 */
/* ADDRESS: GOLDDETL 0x004f75d0 */
/* ADDRESS: GOLDDE 0x00509400 */
int gm_CalcElapsedWorkMinutes(GAME_TIMESTAMP* start, GAME_TIMESTAMP* end, char* building)
{
	float building_open_hour;
	float building_close_hour;
	double d;
	GAME_TIMESTAMP t;
	int idx;
	int cursor_day;
	int end_day;
	int full_days_remaining;
	int elapsed_work_minutes;

	idx = gm_GetSeason((int*) start);
	building_open_hour = gm_BuildingOpenHours[idx];
	building_close_hour = gm_BuildingCloseHours[idx];
	if ((gm_ClientModeFlags & 0x80) != 0) {
		return gm_GetElapsedMinutes(start, end);
	}
	if (building != 0) {
		if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) building].category == 0x1d) {
			return gm_GetElapsedMinutes(start, end);
		}
	}
	if (gm_CompareGameTime(start, end) > 0) {
		return 0;
	}
	t = *start;
	cursor_day = t.unit_0;
	end_day = end->unit_0;
	if (cursor_day < end_day) {
		elapsed_work_minutes =
			(building_close_hour * 60.0f -
			 (float) (int)
				 CLAMPF((float) (t.minute + t.hour * 60), building_open_hour * 60.0f, building_close_hour * 60.0f));
		++t.unit_0;
		sim_SetSyncParams((int) &t, (int) building_open_hour, 0, 0);
		cursor_day = t.unit_0;
	}
	else {
		elapsed_work_minutes = 0;
	}
	if (cursor_day < end_day) {
		d = building_close_hour * 60.0f - building_open_hour * 60.0f;
		full_days_remaining = end_day - cursor_day;
		do {
			elapsed_work_minutes = ((double) elapsed_work_minutes + d);
		} while (--full_days_remaining != 0);
	}
	{
		int endMin;
		endMin = end->hour * 60 + end->minute;
		idx = (int) CLAMPF((float) endMin, building_open_hour * 60.0f, building_close_hour * 60.0f);
	}
	return elapsed_work_minutes -
		   (int) CLAMPF((float) (t.minute + t.hour * 60), building_open_hour * 60.0f, building_close_hour * 60.0f) +
		   idx;
}
#undef MAXF
#undef MINF
#undef CLAMPF
#endif /* !REBREW_SERVER */

#if defined(REBREW_SERVER)
int gm_DaytimeMinutesBetween(char* from, char* to)
{
	int gm_CompareGameTime(char* a, char* b);
#ifndef __clang__
	void sim_SetSyncParams(void* target, unsigned char hour, unsigned int minute, unsigned int second);
#endif
	char cur[14];
	float m;
	int total;
	int days;

	if (gm_CompareGameTime(from, to) > 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
			6163,
			"gm_DaytimeMinutesBetween(): from is later than to",
			1
		);
		return 0;
	}
	*(int*) cur = *(int*) from;
	*(int*) (cur + 4) = *(int*) (from + 4);
	*(int*) (cur + 8) = *(int*) (from + 8);
	*(short*) (cur + 0xc) = *(short*) (from + 0xc);
	if (*(int*) cur < *(int*) to) {
		m = (float) (*(unsigned short*) (cur + 4) * 60 + *(int*) (cur + 6));
		m = min(max(360.0f, m), 1380.0f);
		total = (int) (1380.0f - (int) m);
		(*(int*) cur)++;
#ifdef __clang__
		sim_SetSyncParams((int) cur, 6, 0, 0);
#else
		sim_SetSyncParams(cur, 6, 0, 0);
#endif
	}
	else {
		total = 0;
	}
	for (days = *(int*) to - *(int*) cur; days > 0; days--) {
		total = (int) (total + 1020.0f);
	}
	m = (float) (*(unsigned short*) (to + 4) * 60 + *(int*) (to + 6));
	m = min(max(360.0f, m), 1380.0f);
	total += (int) m;
	m = (float) (*(unsigned short*) (cur + 4) * 60 + *(int*) (cur + 6));
	m = min(max(360.0f, m), 1380.0f);
	return total - (int) m;
}
#else
/* Work runs from 6:00 to 23:00. */
/* ADDRESS: GOLDTL 0x0050cad0 */
/* ADDRESS: GOLDDETL 0x004f7870 */
/* ADDRESS: GOLDDE 0x005096a0 */
int gm_CalcWorkMinutesBetween(int* startTime, int* endTime)
{
	pos14_7f4c00 cur;
	int cursor_day;
	int minutes;
	int minute;
	int cursor_minute;
	int days;

	if (gm_CompareGameTime((GAME_TIMESTAMP*) startTime, (GAME_TIMESTAMP*) endTime) > 0) {
		return 0;
	}
	cur = *(pos14_7f4c00*) startTime;
	cursor_day = cur.a;
	days = endTime[0];
	if (cursor_day < days) {
		minute = *(unsigned short*) ((char*) &cur + 4) * 60 + *(int*) ((char*) &cur + 6);
		minute = (__min(__max(360.0f, (minute)), 1380.0f));
		minutes = 1380.0f - minute;
		cur.a = cursor_day + 1;
		sim_SetSyncParams((int) &cur, 6, 0, 0);
		cursor_day = cur.a;
	}
	else {
		minutes = 0;
	}
	if (cursor_day < days) {
		days -= cursor_day;
		do {
			minutes += 1020.0f;
		} while (--days);
	}
	minute = *(unsigned short*) ((char*) endTime + 4) * 60 + *(int*) ((char*) endTime + 6);
	minute = (__min(__max(360.0f, (minute)), 1380.0f));
	cursor_minute = *(unsigned short*) ((char*) &cur + 4) * 60 + *(int*) ((char*) &cur + 6);
	cursor_minute = (__min(__max(360.0f, (cursor_minute)), 1380.0f));
	return (minutes - cursor_minute) + minute;
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0050ccd0 */
int gm_GetDefaultStockResult(void)
{
	return 12;
}
#endif
#endif

/* Client-only: a building's stock (its market or tavern store, the items it
 * holds, their counts and capacities) for producers or consumers
 * (discarded). */

#if defined(REBREW_SERVER)
int gm_GetBuildingStock(char* building, void* stock, int producers)
{
	typedef struct {
		int max;
		int n;
		int caps[16];
		unsigned short ids[16];
		int vals[16];
		char pada8[0xb4 - 0xa8];
		char* store;
	} STOCK;
	STOCK* out;
	char* store;
	unsigned short* e;
	char* def;

	out = (STOCK*) stock;
	memset(out, 0, sizeof(STOCK));
	if (gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, 0xfd) == 0) {
		return 0;
	}
	store = (char*) gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x2a);
	if (store == 0) {
		store = (char*) gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x116);
		if (store == 0) {
			/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
			LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 6221, "gm_GetBuildingStock(): no store", 1);
			return 0;
		}
	}
	if (producers) {
		if (*(unsigned short*) store == 0x116) {
			return 0;
		}
		out->max = (unsigned char) store[0x1c];
	}
	else {
		out->max = (unsigned char) store[0x1d];
		if (*(unsigned short*) store == 0x116 && (unsigned char) store[0x1c] > out->max) {
			out->max = (unsigned char) store[0x1c];
		}
	}
	for (e = gm_QueryEntities(*(int*) (store + 0x14), 1, 5); e != 0; e = (unsigned short*) gm_NextEntityQueryMatch()) {
		def = lpObjektePROT + *e * 0x41;
		if (((*def == 0x17 || *def == 0x25) && producers) || (*def != 0x17 && *def != 0x25 && !producers) ||
			*(unsigned short*) store == 0x116) {
			out->vals[out->n] = gm_GetMsgField(store, (char*) e);
			out->caps[out->n] = gm_GetStorageSlotCapacity(store, *e);
			out->ids[out->n] = *e;
			out->n++;
		}
	}
	out->store = store;
	return 1;
}
#else
typedef struct {
	int max;
	int n;
	int caps[16];
	unsigned short ids[16];
	int vals[16];
	char pada8[0xb4 - 0xa8];
	char* store;
} BUILDING_STOCK; /* 0xb8 bytes */

/* ADDRESS: GOLDDETL 0x004f7a70 */
/* ADDRESS: GOLDDE 0x005098a0 */
int gm_CollectBuildingStock(BUILDING_RECORD* o, BUILDING_STOCK* out, int producers)
{
	OBJECT_INSTANCE* b;
	unsigned short* e;
	char* rec;

	memset(out, 0, sizeof(BUILDING_STOCK));
	if (gm_QueryEntities(o->object_list_head.s32, 1, 0, 0xfd) == 0) {
		return 0;
	}
	b = (OBJECT_INSTANCE*) gm_QueryEntities(o->object_list_head.s32, 2, 6, 0, 0x2a);
	if (b == 0) {
		b = (OBJECT_INSTANCE*) gm_QueryEntities(o->object_list_head.s32, 2, 6, 0, 0x116);
		if (b == 0) {
			return 0;
		}
	}
	if (producers) {
		if (b->type.u16 == 0x116) {
			return 0;
		}
		out->max = (unsigned char) b->f_1c.c[0];
	}
	else {
		out->max = (unsigned char) b->f_1c.c[1];
		if (b->type.u16 == 0x116) {
			out->max = out->max > (unsigned char) b->f_1c.c[0] ? out->max : (unsigned char) b->f_1c.c[0];
		}
	}
	for (e = gm_QueryEntities(b->children, 1, 5); e != 0; e = gm_NextEntityQueryMatch()) {
		rec = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*e]);
		if (((*rec == 0x17 || *rec == 0x25) && producers) || (*rec != 0x17 && *rec != 0x25 && !producers) ||
			b->type.u16 == 0x116) {
			out->vals[out->n] = gm_GetMsgField((char*) b, (char*) e);
			out->caps[out->n] = gm_GetStorageSlotCapacity((char*) b, *e);
			out->ids[out->n] = *e;
			out->n++;
		}
	}
	out->store = (char*) b;
	return 1;
}
#endif

#if defined(REBREW_SERVER)
int gm_GetBuildingFoodStock(char* building, void* stock, int producers)
{
	typedef struct {
		int max;
		int n;
		int caps[16];
		unsigned short ids[16];
		int vals[16];
		char pada8[0xb4 - 0xa8];
		char* store;
	} STOCK;
	STOCK* out;
	char* store;
	unsigned short* e;
	char* def;

	out = (STOCK*) stock;
	memset(out, 0, sizeof(STOCK));
	if (gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, 0xfd) == 0) {
		return 0;
	}
	store = (char*) gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x2a);
	if (store == 0) {
		store = (char*) gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x116);
		if (store == 0) {
			/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
				6277,
				"gm_GetBuildingFoodStock(): no store",
				1
			);
			return 0;
		}
	}
	if (producers) {
		if (*(unsigned short*) store == 0x116) {
			return 0;
		}
		out->max = (unsigned char) store[0x1c];
	}
	else {
		out->max = (unsigned char) store[0x1d];
		if (*(unsigned short*) store == 0x116 && (unsigned char) store[0x1c] > out->max) {
			out->max = (unsigned char) store[0x1c];
		}
	}
	for (e = gm_QueryEntities(*(int*) (store + 0x14), 1, 5); e != 0; e = (unsigned short*) gm_NextEntityQueryMatch()) {
		def = lpObjektePROT + *e * 0x41;
		if ((*def == 0x17 && producers) || (*def != 0x17 && !producers)) {
			out->vals[out->n] = gm_GetMsgField(store, (char*) e);
			out->caps[out->n] = gm_GetStorageSlotCapacity(store, *e);
			out->ids[out->n] = *e;
			out->n++;
		}
	}
	out->store = store;
	return 1;
}
#else
/* ADDRESS: GOLDDETL 0x004f7bb0 */
/* ADDRESS: GOLDDE 0x005099e0 */
int gm_CollectStockEntries(char* o, BUILDING_STOCK* out, int producers)
{
	char* b;
	unsigned short* e;
	char* rec;

	memset(out, 0, sizeof(BUILDING_STOCK));
	if (gm_QueryEntities(*(int*) (o + 0x5d), 1, 0, 0xfd) == 0) {
		return 0;
	}
	b = (char*) gm_QueryEntities(*(int*) (o + 0x5d), 2, 6, 0, 0x2a);
	if (b == 0) {
		b = (char*) gm_QueryEntities(*(int*) (o + 0x5d), 2, 6, 0, 0x116);
		if (b == 0) {
			return 0;
		}
	}
	if (producers) {
		if (((OBJECT_INSTANCE*) b)->type.u16 == 0x116) {
			return 0;
		}
		out->max = (unsigned char) b[0x1c];
	}
	else {
		out->max = (unsigned char) b[0x1d];
		if (((OBJECT_INSTANCE*) b)->type.u16 == 0x116) {
			out->max = out->max > (unsigned char) b[0x1c] ? out->max : (unsigned char) b[0x1c];
		}
	}
	for (e = gm_QueryEntities(((OBJECT_INSTANCE*) b)->children, 1, 5); e != 0; e = gm_NextEntityQueryMatch()) {
		rec = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*e]);
		if ((*rec == 0x17 && producers) || (*rec != 0x17 && !producers)) {
			out->vals[out->n] = gm_GetMsgField(b, (char*) e);
			out->caps[out->n] = gm_GetStorageSlotCapacity(b, *e);
			out->ids[out->n] = *e;
			out->n++;
		}
	}
	out->store = b;
	return 1;
}
#endif

/* Sums daily/weekly production values across all buildings of a type for economic reporting. */

/* RELOC 355/355. Four fixes took it from 218: indexing the item table inline */
/* rather than through a `char*` local emits the original's folded */
/* `mov al,[eax+edx]`; the second query result must go to its own local */
/* instead of overwriting `query_result`, because the original keeps the outer query in */
/* esi across the branch; the epilogue multiply order is */
/* `(param2 * gm_ItemPricePercentToRatio) * total`, which emits fild/fmul/fimul, where the */
/* `(double)` casts emitted fld/fimul/fimul; and the inner call's `query_result+0x14` */
/* load stays inside the argument list, which is what emits the original's */
/* `push eax` / `mov eax,[esi+0x14]` / ... / `push eax` schedule. Hoisting */
/* that load into a local (`qbase`) materialises it into ecx before the */
/* pushes and costs 5 bytes. */
/* The last fix was the whole-function esi/edi role swap that made the hoist */
/* look necessary. It is decided by the OUTER call's first argument: reading */
/* `*query_result` into an `int` local and passing that, instead of passing `*query_result` */
/* directly, puts the query in esi and the cursor in edi as the original has */
/* them, and it also reproduces the original's */
/* `mov dl,[esi+0x12]` / `xor eax,eax` / `mov ax,[esi]` order. The local's */
/* width matters: `unsigned short` emits an `and eax,0xffff` widen and */
/* reorders the two field reads (SIZE_MISMATCH, 167); `int` is exact. */
/* Dead ends measured on the hoisted shape (all 350, register swap right but */
/* schedule wrong): dead-hoist beside the inline load, `register int`, */
/* comma/assignment folded into the argument, address-only and `int*`/`char*` */
/* alias hoists, `((int*) query_result)[5]`, `*(int*)(query_result + 0xa)` in short units, hoisting */
/* the masked id instead, and hoisting the outer call's `obj+0x5d`. */
/* Dead ends on the inline shape (all 343, schedule right but registers */
/* swapped): declaration order (all 10 positions for comp_ptr), `register` */
/* qualifiers on either pointer, swapping the init order of `query_result` and */
/* `comp_ptr` (336), a `volatile int*` inline load (337), `query_result`/`sub`/ */
/* `have_query` retyped, a `!=` loop bound, an end-pointer loop bound, and */
/* hoisting `next_comp` above the branch. A redundant `if (query_result != 0)` guard */
/* around the inner call flips the registers but reverts the schedule, and */
/* `query_result == comp_ptr` style dead compares flip them at the cost of a */
/* `sub esp,8` frame and a `have_query` spill. */
/* ADDRESS: SERVERDE 0x10017f10 */
/* ADDRESS: GOLD 0x00509b40 */
/* ADDRESS: GOLDDE 0x00509b10 */
/* ADDRESS: GOLDDETL 0x004f7ce0 */
/* ADDRESS: GOLDTL 0x0050cf50 */
int gm_CalculateGebaeudeValue(char* obj, int production_scale)
{
	char* record;
	unsigned short* query_result;
	int total;
	char have_query;
	unsigned short* comp_ptr;
	unsigned short* sub;
	int i;
	unsigned short comp;
	unsigned short next_comp;
	int q_slot;
	char* comp_record;

	record = (char*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + (unsigned char) obj[0] * 0x24d;
	total = *(int*) (record + 0x249) * 0xf00;
	query_result = NULL;
	have_query = 0;
	i = 0;
	comp_ptr = (unsigned short*) (record + 0x25);
	while (i < 0x40) {
		comp = comp_ptr[-1];
		if (comp == 0) {
			break;
		}
		comp_record = (char*) lpObjektePROT + (comp & 0x7fff) * 0x41;
		if (have_query == 0) {
			if (*comp_record == 2 || *comp_record == 6) {
				query_result = gm_QueryEntities(*(int*) (obj + 0x5d), 1, 0, comp & 0x7fff);
				if (query_result != NULL) {
					q_slot = *query_result;
					total = (int) (eval_ObjektPreis2Credits(q_slot, *(unsigned char*) ((char*) query_result + 0x12)) +
								   (double) total);
					if (i < 0x3f) {
						next_comp = *comp_ptr;
						if (((char*) lpObjektePROT)[(next_comp & 0x7fff) * 0x41] != 2 &&
							((char*) lpObjektePROT)[(next_comp & 0x7fff) * 0x41] != 6) {
							have_query = 1;
						}
					}
				}
			}
		}
		else if (query_result != NULL) {
			sub = gm_QueryEntities(*(int*) ((char*) query_result + 0x14), 1, 0, comp & 0x7fff);
			if (sub != NULL) {
				total = (int) (eval_ObjektPreis2Credits(*sub, *(unsigned char*) ((char*) sub + 0x12)) + (double) total);
			}
			if (i < 0x3f) {
				next_comp = *comp_ptr;
				if (((char*) lpObjektePROT)[(next_comp & 0x7fff) * 0x41] == 2 ||
					((char*) lpObjektePROT)[(next_comp & 0x7fff) * 0x41] == 6) {
					have_query = 0;
				}
			}
		}
		i++;
		comp_ptr++;
	}
	return (int) ((production_scale * gm_ItemPricePercentToRatio) * total);
}

#if defined(REBREW_SERVER)
#include "object_instance.h"
#endif
/* ADDRESS: GOLD 0x00509cb0 */
/* ADDRESS: GOLDTL 0x0050d0c0 */
/* ADDRESS: GOLDDETL 0x004f7e50 */
/* ADDRESS: GOLDDE 0x00509c80 */
int gm_CalcOwnerAndStockValue(char* bld, int flag)
{
	OBJECT_INSTANCE* slot;
	unsigned int i;
	int val;

	val = 0;
	if (*(unsigned short*) (bld + 0x27) != 0xffff) {
		i = *(unsigned short*) (bld + 0x27);
		if ((unsigned char) ((char (*)[0x21c])((char*) spiel_ActorSlots.gm_EntitySlotTable))[i][2] < 0xa) {
			val = gm_AccumulateTyped2(((char (*)[0x21c])((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]);
		}
	}
	if (flag != 0) {
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (bld + 0x5d), 2, 6, 0, 0x2a);
		if (slot != 0) {
			slot = (OBJECT_INSTANCE*) gm_QueryEntities(slot->children, 1, 5);
			if (slot != 0) {
				do {
					val = (gm_GetSeasonPrice(slot->type.u16, gm_ActiveTownIndex) + (float) val);
					slot = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
				} while (slot != 0);
			}
		}
	}
	return val;
}
#if defined(REBREW_SERVER)
#undef gm_QueryEntities
#endif

#if defined(REBREW_SERVER)
/* Client-only (TL 0x50d170, discarded): a building type's +0x249 count times 0xf00 plus the production
 * value of each of its products flagged 0x8000. */
int gm_GetTypeProductValue(int type_index)
{
	unsigned char* type;
	int total;
	int i;
	unsigned short w;
	char* item;

	type = (unsigned char*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + type_index * 0x24d;
	total = *(int*) (type + 0x249) * 0xf00;
	for (i = 0; i < 0x40; i++) {
		w = ((unsigned short*) (type + 0x23))[i];
		if (w == 0) {
			break;
		}
		item = lpObjektePROT + (w & 0x7fff) * 0x40 + (w & 0x7fff);
		if (w & 0x8000) {
			total = (int) (eval_ObjektPreis2Credits(*(unsigned char*) item, 100) + total);
		}
	}
	return total;
}
#else
/* ADDRESS: GOLDDETL 0x004f7f00 */
/* ADDRESS: GOLDDE 0x00509d30 */
int gm_GetTypeProductValue(int k)
{
	unsigned char* t;
	int total;
	int i;
	unsigned short w;
	int rec;

	t = (unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[k];
	total = *(int*) (t + 0x249) * 0xf00;
	for (i = 0; i < 0x40; i++) {
		w = ((unsigned short*) (t + 0x23))[i];
		if (w == 0) {
			break;
		}
		rec = (int) &((OBJECT_PROTOTYPE*) (*(int*) &lpObjektePROT))[w & 0x7fff];
		if (w & 0x8000) {
			total = (eval_ObjektPreis2Credits(*(unsigned char*) rec, 100) + total);
		}
	}
	return total;
}

/* ADDRESS: GOLDDETL 0x004f7f90 */
/* ADDRESS: GOLDDE 0x00509dc0 */
int gm_CalcBuildingCost(unsigned char* p, int k)
{
	GM_LAW_ENTRY info;
	int total;
	float m;

	total = gm_GetTypeProductValue(k);
	m = 0.85f;
	if (p[0x166] != 0xe) {
		m = 1.0f;
	}
	gm_GetLawEntry(6, &info);
	return (((4 - info.value) * 0.1f + 0.8f) * total * m);
}

#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLDDE)
/* ADDRESS: GOLDDETL 0x004f8000 */
/* ADDRESS: GOLDDE 0x00509e30 */
int gm_SumQueryEntryValues(int list, unsigned char town)
{
	OBJECT_INSTANCE* entry;
	int total;

	total = 0;
	entry = (OBJECT_INSTANCE*) gm_QueryEntities(list, 1, 4, 9);
	while (entry != 0) {
		total = total + entry->quantity;
		entry = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
	}
	return total;
}
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDE)
/* ADDRESS: GOLDTL 0x0050d270 */
int gm_SumContainerCredits(int containerId)
{
	int total;
	OBJECT_INSTANCE* entry;

	total = 0;
	entry = (OBJECT_INSTANCE*) gm_QueryEntities(containerId, 1, 4, 9);
	if (entry != 0) {
		do {
			total += entry->quantity;
			entry = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
		} while (entry != 0);
	}
	return total;
}
#endif
#endif /* !REBREW_SERVER */

/* ADDRESS: GOLDDETL 0x004f8030 */
/* ADDRESS: SERVERDE 0x10018080 */
/* ADDRESS: GOLDDE 0x00509e60 */
int gm_AccumulateTyped2(char* entity)
{
	int sum;
	int result;
	unsigned int idx;
	sum = 0;
	idx = (unsigned int) (unsigned char) gm_ActiveTownIndex * 189;
	result = (int) gm_QueryEntities(
		*(int*) (entity + 0x178),
		1,
		0,
		(int) (unsigned short) ((unsigned int*) ((char*) gm_TownBaseBlock.gm_TownTable + 0x54))[idx]
	);
	if (result) {
		do {
			sum += *(int*) (result + 0xe);
			result = (int) gm_NextEntityQueryMatch();
		} while (result);
	}
	return sum;
}

/* Client-only treasury sums (discarded). */

/* ADDRESS: GOLDDETL 0x004f8080 */
/* ADDRESS: GOLDDE 0x00509eb0 */
int gm_SumTreasury(char* entity)
{
	char* r;
	int sum;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
#if defined(REBREW_SERVER)
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 6468, "gm_SumTreasury(): enter", 1);
#endif
	sum = 0;
	r = (char*) gm_QueryEntities(*(int*) (entity + 0x178), 1, 4, 9);
	if (r) {
		do {
			sum += *(int*) (r + 0xe);
			r = (char*) gm_NextEntityQueryMatch();
		} while (r);
	}
	return sum;
}

#if defined(REBREW_SERVER)
int gm_GetSeasonTreasury(char* entity, char season)
{
	char* r;
	int result;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 6488, "gm_GetSeasonTreasury(): enter", 1);
	result = 0;
	r = (char*) gm_QueryEntities(
		*(int*) (entity + 0x178),
		1,
		result,
		(int) (unsigned short) ((unsigned int*) ((char*) gm_TownBaseBlock.gm_TownTable + 0x54))[season * 189]
	);
	if (r) {
		result = *(int*) (r + 0xe);
	}
	return result;
}
#else
/* ADDRESS: GOLDDETL 0x004f80b0 */
/* ADDRESS: GOLDDE 0x00509ee0 */
int gm_GetSeasonTreasury(char* entity, char season)
{
	int result;
	OBJECT_INSTANCE* r;

	result = 0;
	r = (OBJECT_INSTANCE*) gm_QueryEntities(
		*(int*) (entity + 0x178),
		1,
		result,
		(int) (unsigned short) ((int*) ((char*) gm_TownBaseBlock.gm_TownTable + 0x54))[season * 189]
	);
	if (r) {
		result = r->quantity;
	}
	return result;
}
#endif

/* ADDRESS: GOLDDETL 0x004f80f0 */
/* ADDRESS: GOLDDE 0x00509f20 */
int gm_SumSlotTreasury(int slot)
{
	char* owner;
	char* r;
	int sum;

	owner = (char*) gm_LookupEntityRecordById(*(int*) (spiel_ActorSlots.gm_EntitySlotTable + 4 + slot * 0x21c));
	if (owner == 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
#if defined(REBREW_SERVER)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
			6509,
			"gm_SumSlotTreasury(): owner not found",
			1
		);
#endif
		return -1;
	}
	sum = 0;
	r = (char*) gm_QueryEntities(*(int*) (owner + 0x178), 1, 4, 9);
	if (r) {
		do {
			sum += *(int*) (r + 0xe);
			r = (char*) gm_NextEntityQueryMatch();
		} while (r);
	}
	return sum;
}

/* ADDRESS: GOLDDETL 0x004f8150 */
/* ADDRESS: SERVERDE 0x100180d0 */
/* ADDRESS: GOLDDE 0x00509f80 */
int gm_EntityQuerySum(int entity)
{
	int sum;
	void* head;
	unsigned short* query_result;

	sum = 0;
	head = gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, sum, 0x2a);
	if (head != NULL) {
		query_result = gm_QueryEntities(*(int*) ((char*) head + 0x14), 1, 5);
		if (query_result != NULL) {
			do {
				sum = (int) (eval_ObjektPreis2Credits(
								 *(unsigned short*) query_result,
								 *(unsigned char*) ((char*) query_result + 0x12)
							 ) +
							 (double) sum);
				query_result = gm_NextEntityQueryMatch();
			} while (query_result != NULL);
		}
	}
	return sum;
}

#if defined(REBREW_SERVER)
/* Client-only: the simulation record behind an entity reference (discarded). */
short* gm_ResolveEntityRecord(short* entity)
{
	void* dynamic_ent;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 6552, "gm_ResolveEntityRecord(): enter", 1);
	gm_ResolveEntityById(&dynamic_ent, (void**) 0, (void**) &entity, *(int*) (entity + 5));
	if (entity == (short*) 0) {
		if (dynamic_ent != (void*) 0 && *(unsigned short*) ((char*) dynamic_ent + 0x25) != 0xffff) {
			return (short*) (spiel_ActorSlots.gm_EntitySlotTable +
							 *(unsigned short*) ((char*) dynamic_ent + 0x25) * 0x21c);
		}
		entity = (short*) 0;
	}
	return entity;
}
#else
/* ADDRESS: GOLDDETL 0x004f81c0 */
/* ADDRESS: GOLDDE 0x00509ff0 */
short* gm_ResolveEntityOwnerBuilding(short* entity)
{
	BUILDING_RECORD* dynamic_ent;

	gm_ResolveEntityById((void**) (&dynamic_ent), (void**) 0, (void**) &entity, *(int*) (entity + 5));
	if (entity == (short*) 0) {
		if (dynamic_ent != 0 && dynamic_ent->owner_slot_index.u16 != 0xffff) {
			return (short*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) +
							 (unsigned int) dynamic_ent->owner_slot_index.u16 * 0x21c);
		}
		entity = (short*) 0;
	}
	return entity;
}
#endif

/* Resolves the id at input+0x0a to a static record or its dynamic link.
 * A missing record or link index 0xffff returns null. */

/* ADDRESS: GOLDDETL 0x004f8220 */
/* ADDRESS: SERVERDE 0x10018140 */
/* ADDRESS: GOLDDE 0x0050a050 */
short* gm_ResolveParentEntity(short* entity)
{
	void* dynamic_ent;

	gm_ResolveEntityById(&dynamic_ent, (void**) 0, (void**) &entity, *(int*) (entity + 5));
	if (entity == (short*) 0) {
		if (dynamic_ent != (void*) 0 && *(unsigned short*) ((int) dynamic_ent + 0x27) != 0xffff) {
			return (short*) ((char*) spiel_ActorSlots.gm_EntitySlotTable +
							 (unsigned int) *(unsigned short*) ((int) dynamic_ent + 0x27) * 0x21c);
		}
		entity = (short*) 0;
	}
	return entity;
}

/* Client-only: the slot index behind an entity reference (discarded). */
unsigned short gm_ResolveEntitySlot(short* entity)
{
	void* dynamic_ent;

	gm_ResolveEntityById(&dynamic_ent, (void**) 0, (void**) &entity, *(int*) (entity + 5));
	if (entity != (short*) 0) {
		return *entity;
	}
	if (dynamic_ent != (void*) 0) {
		return *(unsigned short*) ((char*) dynamic_ent + 0x25);
	}
#ifdef REBREW_SERVER
	LogMessageInternal(
		"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
		6597,
		"gm_ResolveEntitySlot(): entity not found",
		1
	);
#endif
	return 0xffff;
}
/* Returns the resolved static record's first word or dynamic+0x27.
 * Returns 0xffff when both resolver outputs are null. */

/* ADDRESS: GOLDDETL 0x004f8280 */
/* ADDRESS: SERVERDE 0x100181a0 */
/* ADDRESS: GOLDDE 0x0050a0b0 */
unsigned short gm_GetEntityType(short* entity)
{
	void* dynamic_ent;

	gm_ResolveEntityById(&dynamic_ent, (void**) 0, (void**) &entity, *(int*) (entity + 5));
	if (entity != (short*) 0) {
		return *entity;
	}
	if (dynamic_ent != (void*) 0) {
		return *(unsigned short*) ((int) dynamic_ent + 0x27);
	}
	return (short) 0xffff;
}

/* Walks a linked entity chain, calling a callback for each node. */

/* ADDRESS: GOLDDETL 0x004f82c0 */
/* ADDRESS: SERVERDE 0x100181e0 */
/* ADDRESS: GOLDDE 0x0050a0f0 */
int gm_EntityAccumulate(void* entity)
{
	int result;
	int entity_id;
	void* existing_ent;
	void* static_ent;

	entity_id = *(int*) ((int) entity + 6);
	while (entity_id != -1) {
		result = gm_ResolveEntityById((void**) &entity, &static_ent, &existing_ent, entity_id);
		if (result == 0) {
			return 0;
		}
		if (entity != (void*) 0) {
			return (int) entity;
		}
		if (existing_ent != (void*) 0) {
			return 0;
		}
		if (static_ent != (void*) 0) {
			entity_id = *(int*) ((int) static_ent + 6);
		}
	}
	return 0;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x0050a150 */
/* ADDRESS: GOLDTL 0x0050d5d0 */
/* ADDRESS: GOLDDETL 0x004f8320 */
/* ADDRESS: GOLDDE 0x0050a150 */
int he_GetActiveKrediteByBorrower(int id, char* owner, char** out)
{
	char* action;
	int count;

	count = 0;
	action = (char*) he_StartHandlungSearch(1, count, 0x23);
	while (action != 0) {
		if (count >= 9) {
			break;
		}
		if (((HE_ACTION_RECORD*) action)->f_b0 ==
				*(int*) (((char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id] + 4)) &&
			(owner == 0 || ((HE_ACTION_RECORD*) action)->f_ac.s32 == *(int*) (owner + 1))) {
			out[count++] = action;
		}
		action = (char*) he_fn_Handlung();
	}
	return count;
}

/* ADDRESS: GOLD 0x0050a1c0 */
/* ADDRESS: GOLDTL 0x0050d640 */
/* ADDRESS: GOLDDETL 0x004f8390 */
/* ADDRESS: GOLDDE 0x0050a1c0 */
int he_GetActiveKrediteByLender(int key, char* obj, unsigned int id, char** out)
{
	char* action;
	char* lender;
	int count;

	count = 0;
	action = (char*) he_StartHandlungSearch(1, count, 0x23);
	while (action != 0) {
		if (count >= 9) {
			break;
		}
		lender = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (lender != 0 && ((BUILDING_RECORD*) lender)->slot_index.u16 == key && (obj == 0 || obj == lender) &&
			(id == 0xffff ||
			 *(int*) (((char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id] + 4)) ==
				 ((HE_ACTION_RECORD*) action)->f_b0)) {
			out[count++] = action;
		}
		action = (char*) he_fn_Handlung();
	}
	return count;
}

typedef struct {
	int principal_amount;
	int term_days;
	int interest_rate_percent;
} LOAN_OFFER;

/* ADDRESS: GOLDTL 0x0050d6d0 */
/* ADDRESS: GOLDDETL 0x004f8420 */
/* ADDRESS: GOLDDE 0x0050a250 */
unsigned int gm_GenerateLoanOffers(
	BUILDING_RECORD* bank,
	unsigned short* borrower,
	unsigned int maxOffers,
	int* outOffers
)
{
	char active_loan_actions[36];
	unsigned int privilege_context[136];
	int cached_principal;
	int bank_slot;
	int term_days;
	unsigned int credit_transfer_amount;
	int* output_offer_cursor;
	unsigned int offer_index;
	int* cached_offers;
	int available_bank_credits;
	int borrower_wealth;
	int principal;
	int found_cached_offers;
	int cache_index;
	int interest_rate_percent;
	int offers_to_copy;
	char lender_entity_kind;
	double interest_floor;
	double balance_limit;
	float credit_top_up;
	float wealth_limit;
	float bank_balance;
	float principal_limit_float;
	int discount_percent_delta;
	double discount;
	int principal_limit;
	float favor;

	found_cached_offers = 0;
	if (borrower && bank && bank->slot_index.u16 != 0xffff && maxOffers) {
		available_bank_credits = gm_QueryEntitySum(bank->object_list_head.s32, gm_ActiveTownIndex);
		if ((char) borrower[1] == 6) {
			if (gm_ClockTimestampNow.a < 6) {
				bank_slot = bank->slot_index.u16;
				lender_entity_kind =
					*((unsigned int) bank_slot * 0x21c +
					  (char*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)));
				if (lender_entity_kind != 6 && lender_entity_kind != 7) {
					credit_top_up = gm_CalcPersonWealth(*borrower) * 0.2;
					bank_balance = available_bank_credits;
					if (bank_balance < credit_top_up) {
						if (!(credit_top_up < 64000.0f)) {
							credit_top_up = 64000.0f;
						}
						available_bank_credits = (bank_balance + credit_top_up);
						credit_transfer_amount = (int) credit_top_up;
						cm_RequestMoveCredits(
							bank->entity_id.s32,
							0xffffffff,
							gm_ActiveTownIndex,
							credit_transfer_amount
						);
					}
				}
			}
			cached_offers = (int*) (((int) bank) + 0x71);
			output_offer_cursor = outOffers;
			for (cache_index = 0; cache_index < 3; cache_index++, output_offer_cursor += 3) {
				cached_principal = *(cached_offers + 3 * cache_index);
				if (cached_principal > 0) {
					if (cached_principal < available_bank_credits) {
						*(LOAN_OFFER*) output_offer_cursor = *(LOAN_OFFER*) (cached_offers + 3 * cache_index);
						found_cached_offers = -1;
					}
					else {
						found_cached_offers = -1;
						*output_offer_cursor = -1;
					}
				}
				else if (cached_principal == -1) {
					found_cached_offers = -1;
					*output_offer_cursor = -1;
				}
				else {
					*output_offer_cursor = -1;
				}
			}
			if (found_cached_offers == -1) {
				return 3;
			}
		}
		if (he_GetActiveKrediteByLender(bank->slot_index.u16, 0, 0xffff, (char**) active_loan_actions) < 9) {
			memset(outOffers, 0, maxOffers * 12);
			borrower_wealth = gm_CalcPersonWealth(*borrower);
			memset(privilege_context, 0, 0x220);
			wealth_limit = 0.3f;
			privilege_context[0] = 1;
			if (gm_CheckPrivilege(0xf, borrower, privilege_context) & 2) {
				wealth_limit = 0.6f;
			}
			else if (gm_CheckPrivilege(0xb, borrower, privilege_context) & 2) {
				/* Preserve the native 0x3ee66667 coefficient. */
				wealth_limit = 0.45000002f;
			}
			wealth_limit = (float) borrower_wealth * wealth_limit;
			balance_limit = (double) available_bank_credits * 0.5;
			principal_limit = (wealth_limit < balance_limit ? wealth_limit : balance_limit);

			for (offer_index = 0; offer_index < maxOffers; offer_index++) {
				principal_limit_float = (float) principal_limit;
				discount_percent_delta = -gm_RandomMod(0x1e);
				discount = discount_percent_delta * 0.01;
				principal = ((discount + 1.0) * principal_limit_float);
				if (offer_index == 0) {
					principal = ((double) principal * 0.25);
				}
				else if (offer_index == 1) {
					principal = ((double) principal * 0.5);
				}
				term_days = gm_RandomMod(6) + 2;
				interest_floor = bank->f_65.s32 * 0.7;
				interest_rate_percent =
					(interest_floor + (bank->f_65.s32 * 1.5 - interest_floor) * ((float) term_days * 0.16666667f));
				lender_entity_kind =
					*((unsigned int) bank->slot_index.u16 * 0x21c +
					  (char*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)));
				if (lender_entity_kind != 6 && lender_entity_kind != 7 &&
					((char) borrower[1] == 6 || (char) borrower[1] == 7)) {
					favor = (gm_CalcEntityFavor(*borrower, bank->slot_index.u16, 1) - 50.0f) * 0.01;
					interest_rate_percent = interest_rate_percent - favor * 5.0f;
				}
				((LOAN_OFFER*) outOffers)[offer_index].interest_rate_percent = interest_rate_percent;
				((LOAN_OFFER*) outOffers)[offer_index].principal_amount = principal;
				((LOAN_OFFER*) outOffers)[offer_index].term_days = term_days;
			}
			if ((char) borrower[1] == 6) {
				LOAN_OFFER* src;
				LOAN_OFFER* dst;
				offers_to_copy = 3;
				src = (LOAN_OFFER*) outOffers;
				dst = (LOAN_OFFER*) (((int) bank) + 0x71);
				do {
					*dst++ = *src++;
				} while (--offers_to_copy);
			}
			return 3;
		}
	}
	return 0;
}
#endif /* !REBREW_SERVER */

/* Runs an entity query and sums a field across all results.
 * Combines query iteration with field accumulation. */

/* ADDRESS: GOLDDETL 0x004f8810 */
/* ADDRESS: SERVERDE 0x10018240 */
/* ADDRESS: GOLDDE 0x0050a640 */
int gm_CalcPersonWealth(unsigned short raw_idx)
{
	unsigned short idx;
	int slot;
	int ent;
	int total;
	idx = (unsigned short) raw_idx;
	if (idx >= 0x300) {
		return -1;
	}
	slot = (unsigned int) idx * 0x21c + (unsigned int) spiel_ActorSlots.gm_EntitySlotTable;
	if (*(unsigned short*) slot == 0xFFFF) {
		return -1;
	}
	total = gm_AccumulateTyped2((char*) slot);
	ent = (int) gm_StartFilteredEntitySearch(1, 3, (int) idx);
	if (ent) {
		do {
			total += gm_CalculateGebaeudeValue((char*) ent, (int) *(signed char*) (ent + 0x5c));
			total += gm_EntityQuerySum(ent);
			ent = (int) gm_FindNextFilteredEntity();
		} while (ent);
	}
	return total;
}

#if !defined(REBREW_SERVER)
typedef struct {
	short slot;
	unsigned char type;
	char pad3;
	int id;
} DEBT_ENTITY;

/* ADDRESS: GOLDDETL 0x004f8890 */
/* ADDRESS: GOLDDE 0x0050a6c0 */
int gm_CheckAndCollectEntityDebt(DEBT_ENTITY* e, int extra)
{
	char msg[0x800];
	float v;
	float d;
	int amount;
	int got;

	v = (gm_AccumulateTyped2((char*) e) + extra);
	if (v > 0.0f) {
		return 0;
	}
	d = -v;
	d += gm_CalcPersonWealth(e->slot);
	if (e->type != 6 && e->type != 7) {
		if (abs(v) / d > 0.2) {
			return 1;
		}
		return 0;
	}
	amount = (0.07f * d);
	if (!(abs(v) / d > 0.07)) {
		return 0;
	}
	io_FormatTextBuffer(msg, 0x42c3);
	got = gm_CollectPaymentOrLiquidate(e->id, (char*) e, amount, msg);
	he_PostEntityMessage(e->id, e->id, (int) msg, 1, 0x5ff, "_NACHRICHTEN_HS_69");
	return got <= amount / 2;
}
#endif /* !REBREW_SERVER */

/* Walks an entity chain and sums a specified field. */

#if defined(REBREW_SERVER)
/* The walk is a pointer sweep bounded by the end address, with the index carried only to build the
 * result; an indexed loop recomputes the address inside the body. The result local zeroed before
 * the arg1 test lets both no-match exits share one `xor eax,eax` and puts arg1 in edi / the index
 * in esi. */
/* ADDRESS: SERVERDE 0x100182c0 */
char* gm_FindEntityByOwner(int arg1)
{
	int i;
	int record_cursor;
	char* record;

	record = NULL;
	if (arg1 == 0) {
		return record;
	}
	i = 0;
	record_cursor = (int) spiel_ActorSlots.gm_EntitySlotTable + 2;
	while (record_cursor < (int) spiel_ActorSlots.gm_EntitySlotTable + 0x65402) {
		if (*(char*) (record_cursor + 0x162) != 0 && *(int*) (record_cursor + 0x16a) == arg1) {
			if (*(char*) record_cursor == 6 || *(char*) record_cursor == 7 || *(char*) record_cursor == 1 ||
				*(char*) record_cursor == 2) {
				record = (char*) ((int) spiel_ActorSlots.gm_EntitySlotTable + i * 0x21c);
				break;
			}
		}
		record_cursor += 0x21c;
		i++;
	}
	return record;
}
#else
/* ADDRESS: GOLDDETL 0x004f89e0 */
/* ADDRESS: GOLD 0x0050a810 */
/* ADDRESS: GOLDTL 0x0050dc90 */
/* ADDRESS: GOLDDE 0x0050a810 */
char* gm_FindBuildingOwner(int building)
{
	int i;
	int cursor;
	char* record;

	record = 0;
	if (building == 0) {
		return record;
	}
	i = 0;
	cursor = (int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 2);
	while (cursor < (int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 2 + 768 * (int) sizeof(ENTITY_RECORD))) {
		if (*(char*) (cursor + 0x162) != 0 && *(int*) (cursor + 0x16a) == building) {
			if (*(char*) cursor == 6 || *(char*) cursor == 7 || *(char*) cursor == 1 || *(char*) cursor == 2) {
				record = (char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];
				break;
			}
		}
		cursor += (int) sizeof(ENTITY_RECORD);
		i++;
	}
	return record;
}

/* ADDRESS: GOLDDETL 0x004f8a50 */
/* ADDRESS: GOLDDE 0x0050a880 */
void gm_SortEntitiesByName(int n, int* arr, int flag)
{
	char b[0x80];
	char a[0x80];
	int i;
	int j;
	int t;

	if (flag) {
		return;
	}
	for (i = 0; i < n - 1; i++) {
		for (j = i + 1; j < n; j++) {
			gm_FormatEntityTitleAndName(arr[i], 1, 1, a);
			gm_FormatEntityTitleAndName(arr[j], 1, 1, b);
			/* NOLINTNEXTLINE(bugprone-suspicious-string-compare): native compares with 1 */
			if (strcmp(a, b) == 1) {
				t = arr[i];
				arr[i] = arr[j];
				arr[j] = t;
			}
		}
	}
}
#endif /* !REBREW_SERVER */

#if defined(REBREW_SERVER)
/* Client-only: the tax on a fortune at rate 1-3 (discarded). */
int gm_CalcFortuneTax(int fortune, int rate)
{
	int tax;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 6727, "gm_CalcFortuneTax(): enter", 1);
	tax = 0;
	if (fortune > g_const_0_0) {
		if (fortune < 32000) {
			fortune = 32000;
		}
		else if (fortune > 256000) {
			fortune = 256000;
		}
	}
	if (rate == 1) {
		tax = (int) (fortune * 0.05f);
	}
	else if (rate == 2) {
		tax = (int) (fortune * 0.1f);
	}
	else if (rate == 3) {
		tax = (int) (fortune * 0.15f);
	}
	return (int) (tax + 0.5);
}
#else
/* ADDRESS: GOLDDETL 0x004f8b40 */
/* ADDRESS: GOLDDE 0x0050a970 */
int gm_CalcEscortCost(int v, int mode)
{
	int r;

	r = 0;
	if (v > 0.0f) {
		if (v < 32000) {
			v = 32000;
		}
		else if (v > 256000) {
			v = 256000;
		}
	}
	if (mode == 1) {
		r = (v * 0.05f);
	}
	else if (mode == 2) {
		r = (v * 0.1f);
	}
	else if (mode == 3) {
		r = (v * 0.15f);
	}
	return (r + 0.5);
}
#endif

#if defined(REBREW_SERVER)
/* Client-only (TL 0x50de80, discarded): a building's workshop store (0x1dd): its +0x1c capacity and per
 * item the count, the stored amount, the id and the summed production value. */
int gm_GetWorkshopStock(char* building, void* stock)
{
	typedef struct {
		int max;
		int n;
		int caps[16];
		unsigned short ids[16];
		int vals[16];
		int cap_sum;
		int val_sum;
		int value;
		char* store;
	} STOCK;
	STOCK* out;
	char* store;
	unsigned short* e;

	out = (STOCK*) stock;
	memset(out, 0, sizeof(STOCK));
	store = (char*) gm_QueryEntities(*(int*) (building + 0x14), 1, 0, 0x1dd);
	if (store == 0) {
		return 0;
	}
	e = gm_QueryEntities(*(int*) (store + 0x14), 1, 5);
	out->max = (unsigned char) store[0x1c];
	while (e != 0) {
		out->vals[out->n] = *(int*) ((char*) e + 0xe);
		out->caps[out->n] = gm_GetStorageSlotCapacity(store, *e);
		out->cap_sum += out->caps[out->n];
		out->val_sum += *(int*) ((char*) e + 0xe);
		out->ids[out->n] = *e;
		out->n++;
		out->value = (int) (eval_ObjektPreis2Credits(*e, 100) * *(int*) ((char*) e + 0xe) + out->value);
		e = (unsigned short*) gm_NextEntityQueryMatch();
	}
	out->store = store;
	return 1;
}
#else
typedef struct {
	int slot_limit;
	int item_count;
	int capacities[16];
	unsigned short goods_ids[16];
	int quantities[16];
	int total_capacity;
	int total_quantity;
	int total_value;
	char* inventory;
} WORKSHOP_STOCK; /* 0xb8 bytes */

/* ADDRESS: GOLDDETL 0x004f8bd0 */
/* ADDRESS: GOLDDE 0x0050aa00 */
int gm_CalcEntityInventoryStats(char* e, WORKSHOP_STOCK* s)
{
	char* q;
	OBJECT_INSTANCE* r;

	memset(s, 0, sizeof(WORKSHOP_STOCK));
	q = (char*) gm_QueryEntities(*(int*) (e + 0x14), 1, 0, 0x1dd);
	if (q == 0) {
		return 0;
	}
	r = (OBJECT_INSTANCE*) gm_QueryEntities(((OBJECT_INSTANCE*) q)->children, 1, 5);
	s->slot_limit = ((OBJECT_INSTANCE*) q)->f_1c.u8[0];
	while (r != 0) {
		s->quantities[s->item_count] = r->quantity;
		s->capacities[s->item_count] = gm_GetStorageSlotCapacity(q, r->type.u16);
		s->total_capacity += s->capacities[s->item_count];
		s->total_quantity += r->quantity;
		s->goods_ids[s->item_count] = r->type.u16;
		s->item_count++;
		s->total_value = (eval_ObjektPreis2Credits(r->type.u16, 100) * r->quantity + s->total_value);
		r = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
	}
	s->inventory = q;
	return 1;
}
#endif

/* Finds an entity whose owner field matches the given ID. */

/* ADDRESS: GOLDDETL 0x004f8cc0 */
/* ADDRESS: SERVERDE 0x10018330 */
/* ADDRESS: GOLDDE 0x0050aaf0 */
int gm_GetMsgField(char* msg, char* pkt)
{
	unsigned short type;

	type = *(unsigned short*) msg;
	if (type == 0x2a || type == 0x116 || type == 0x1db || type == 0x1dc) {
		return *(int*) (pkt + 0xe) - 1;
	}
	return *(int*) (pkt + 0xe);
}

#if defined(REBREW_SERVER)
/* Client-only: a store's field for one item (discarded). */
int gm_GetStoreItemField(char* store, int item)
{
	char* entry;

	entry = (char*) gm_QueryEntities(*(int*) (store + 0x14), 1, 0, item);
	if (entry == 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
			6814,
			"gm_GetStoreItemField(): entry not found",
			1
		);
		return 0;
	}
	return gm_GetMsgField(store, entry);
}
#else
/* ADDRESS: GOLDDETL 0x004f8cf0 */
/* ADDRESS: GOLDDE 0x0050ab20 */
int gm_GetMsgObjektField(void* msg, int obj_id)
{
	int r;

	r = (int) gm_QueryEntities(*(int*) ((char*) msg + 0x14), 1, 0, obj_id);
	if (r == 0) {
		return 0;
	}
	return gm_GetMsgField((char*) msg, (char*) r);
}
#endif

/* Reads a specific message field from a command packet's payload section. */

/* ADDRESS: SERVERDE 0x10018360 */
/* ADDRESS: GOLD 0x0050ab50 */
/* ADDRESS: GOLDDE 0x0050ab50 */
/* ADDRESS: GOLDDETL 0x004f8d20 */
/* ADDRESS: GOLDTL 0x0050dfd0 */
int gm_GetStorageSlotCapacity(char* pkt, int unused)
{
	if (*(short*) pkt == 0x1dd) {
		return (*(int*) (pkt + 0xe) + 2) * 5;
	}
	if (*(int*) (pkt + 0xe) == 3) {
		return 0x50;
	}
	return *(int*) (pkt + 0xe) * 0x14;
}
#if defined(REBREW_SERVER)
int gm_eval_SlotVoll(char* obj, int item_id, int requested)
{
	char* pkt;
	char* ent;
	char* record;
	int is_cat2;
	int is_producer;
	int size;
	int count;
	int msg_field;
	void* query_result;
	int q_id;

	pkt = obj;
	ent = (char*) gm_EntityAccumulate((void*) pkt);
	if (ent == NULL) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
			0x31de,
			"gm_eval_SlotVoll(): Lager ist in keinem Geb\344ude",
			1
		);
		return 0;
	}
	is_cat2 = (gm_GetBuildingTypeCategory((unsigned char) *ent) == 2);
	size = gm_GetStorageSlotCapacity(pkt, item_id);
	query_result = gm_QueryEntities(*(int*) (pkt + 0x14), 1, 0, item_id);
	if (query_result != NULL) {
		msg_field = gm_GetMsgField(pkt, (char*) query_result);
		if (size - msg_field > requested) {
			return requested;
		}
		return size - msg_field;
	}
	record = (char*) lpObjektePROT + item_id * 0x41;
	if (is_cat2) {
		is_producer = (*record == 0x17);
	}
	else {
		if (*record == 0x17 || *record == 0x25) {
			is_producer = 1;
		}
		else {
			is_producer = 0;
		}
	}
	if (*(unsigned short*) pkt == 0x2a) {
		count = 0;
		query_result = gm_QueryEntities(*(int*) (pkt + 0x14), 1, 5);
		if (query_result != NULL) {
			do {
				q_id = *(unsigned short*) query_result;
				record = (char*) lpObjektePROT + q_id * 0x41;
				if (is_cat2) {
					if (is_producer) {
						if (*record == 0x17) {
							count++;
						}
					}
					else {
						if (*record != 0x17) {
							count++;
						}
					}
				}
				else {
					if (is_producer) {
						if (*record == 0x17 || *record == 0x25) {
							count++;
						}
					}
					else {
						if (*record != 0x17 && *record != 0x25) {
							count++;
						}
					}
				}
				query_result = gm_NextEntityQueryMatch();
			} while (query_result != NULL);
		}
		if (is_producer) {
			if (count >= *(unsigned char*) (pkt + 0x1c)) {
				return 0;
			}
			goto limited;
		}
		if (count >= *(unsigned char*) (pkt + 0x1d)) {
			return 0;
		}
		goto limited;
	}
	count = 0;
	query_result = gm_QueryEntities(*(int*) (pkt + 0x14), 1, 5);
	if (query_result != NULL) {
		do {
			count++;
			query_result = gm_NextEntityQueryMatch();
		} while (query_result != NULL);
	}
	if (count >= *(unsigned char*) (pkt + 0x1c)) {
		return 0;
	}
limited:
	return size < requested ? size : requested;
}
#else
/* Preserve the native compiler declaration order. */
/* clang-format off */
#include "spiel.h"
#include "object_prototype.h"
/* clang-format on */

int gm_GetStorageSlotCapacity(char* pkt, int item_id);

/* The T&L/Gold build of gm_eval_SlotVoll (SERVER 0x10019d30): a missing entity
 * returns 0 without the LogMessageInternal call. */
/* ADDRESS: GOLDTL 0x0050e000 */
/* ADDRESS: GOLD 0x0050ab80 */
/* ADDRESS: GOLDDETL 0x004f8d50 */
/* ADDRESS: GOLDDE 0x0050ab80 */
int gm_eval_SlotVoll(char* obj, int item_id, int requested)
{
	char* pkt;
	char* ent;
	char* record;
	int is_cat2;
	int is_producer;
	int size;
	int count;
	int msg_field;
	void* query_result;
	int q_id;

	pkt = obj;
	ent = (char*) gm_EntityAccumulate((void*) pkt);
	if (ent == NULL) {
		return 0;
	}
	is_cat2 = (gm_GetBuildingTypeCategory((unsigned char) *ent) == 2);
	size = gm_GetStorageSlotCapacity(pkt, item_id);
	query_result = gm_QueryEntities(*(int*) (pkt + 0x14), 1, 0, item_id);
	if (query_result != NULL) {
		msg_field = gm_GetMsgField(pkt, (char*) query_result);
		if (size - msg_field > requested) {
			return requested;
		}
		return size - msg_field;
	}
	record = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[item_id]);
	if (is_cat2) {
		is_producer = (*record == 0x17);
	}
	else {
		if (*record == 0x17 || *record == 0x25) {
			is_producer = 1;
		}
		else {
			is_producer = 0;
		}
	}
	if (*(unsigned short*) pkt == 0x2a) {
		count = 0;
		query_result = gm_QueryEntities(*(int*) (pkt + 0x14), 1, 5);
		if (query_result != NULL) {
			do {
				q_id = *(unsigned short*) query_result;
				record = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[q_id]);
				if (is_cat2) {
					if (is_producer) {
						if (*record == 0x17) {
							count++;
						}
					}
					else {
						if (*record != 0x17) {
							count++;
						}
					}
				}
				else {
					if (is_producer) {
						if (*record == 0x17 || *record == 0x25) {
							count++;
						}
					}
					else {
						if (*record != 0x17 && *record != 0x25) {
							count++;
						}
					}
				}
				query_result = gm_NextEntityQueryMatch();
			} while (query_result != NULL);
		}
		if (is_producer) {
			if (count >= *(unsigned char*) (pkt + 0x1c)) {
				return 0;
			}
			goto limited;
		}
		if (count >= *(unsigned char*) (pkt + 0x1d)) {
			return 0;
		}
		goto limited;
	}
	count = 0;
	query_result = gm_QueryEntities(*(int*) (pkt + 0x14), 1, 5);
	if (query_result != NULL) {
		do {
			count++;
			query_result = gm_NextEntityQueryMatch();
		} while (query_result != NULL);
	}
	if (count >= *(unsigned char*) (pkt + 0x1c)) {
		return 0;
	}
limited:
	return size < requested ? size : requested;
}

#include "object_instance.h"

typedef struct STORAGE_SLOT STORAGE_SLOT;
struct STORAGE_SLOT {
	unsigned char pad_000[0x14];
	int id;
	unsigned char pad_018[4];
	unsigned char f1c;
};

/* ADDRESS: GOLDTL 0x0050e170 */
/* ADDRESS: GOLD 0x0050acf0 */
/* ADDRESS: GOLDDETL 0x004f8ec0 */
/* ADDRESS: GOLDDE 0x0050acf0 */
int gm_GetFreeStorageSlotCapacity(STORAGE_SLOT* slot, int itemId, int maxAmount)
{
	int total;
	OBJECT_INSTANCE* found;
	int i;

	total = gm_GetStorageSlotCapacity((char*) slot, itemId);
	found = (OBJECT_INSTANCE*) gm_QueryEntities(slot->id, 1, 0, itemId);
	if (found != 0) {
		if (total - found->quantity > maxAmount) {
			return maxAmount;
		}
		return total - found->quantity;
	}
	i = 0;
	if (gm_QueryEntities(slot->id, 1, 5) != 0) {
		/* Redundant reset: the extra definition raises i's allocation weight so
		 * c2 ranks it above total (i in edi, total in ebx, as native). */
		i = 0;
		do {
			i++;
		} while (gm_NextEntityQueryMatch() != 0);
	}
	if (i >= (int) slot->f1c) {
		return 0;
	}
	if (total >= maxAmount) {
		return maxAmount;
	}
	return total;
}
#endif

#if defined(REBREW_SERVER) /* the clients link their own twin of this function */
/* Client-only: room left in a store for `item`, capped at `limit`
 * (discarded). */
int gm_GetStoreRoom(char* store, int item, int limit)
{
	char* entry;
	int cap;
	int free_room;
	int n;

	cap = gm_GetStorageSlotCapacity(store, item);
	entry = (char*) gm_QueryEntities(*(int*) (store + 0x14), 1, 0, item);
	if (entry != 0) {
		free_room = cap - *(int*) (entry + 0xe);
		return free_room > limit ? limit : free_room;
	}
	n = 0;
	for (entry = (char*) gm_QueryEntities(*(int*) (store + 0x14), 1, 5); entry != 0;
		 entry = (char*) gm_NextEntityQueryMatch()) {
		n++;
	}
	if (n >= (unsigned char) store[0x1c]) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
			7060,
			"gm_GetStoreRoom(): index out of range",
			1
		);
		return 0;
	}
	return cap < limit ? cap : limit;
}
#endif

/* Byte-exact. The scan is a plain index loop over the zero-terminated list: msvc6 folds the first
 * `list[i] != 0` test (list[0] is the constant 8), keeps 8 in eax as the loop-carried element and
 * walks a pointer from &list[0], which is the reference's `mov eax,8` / `lea ecx,[esp+0x10]` head.
 * The entity byte is read twice through one `entity` pointer (the 9 test and the scan compare);
 * msvc6 CSEs both into one `mov al,[eax]` kept in eax across the list stores. Naming the byte in a
 * local spills it to [esp+0x38] (97 linked bytes).
 *
 * Two paths were read out of the binary, not inferred: `count >= 6` returns 0 (the `jge` at
 * 0x1001a02d skips `mov ebp,3`), and the query, used+requested and count paths share one clamp
 * epilogue at 0x1001a03f, so they all fall into `return ((cap < 0) - 1) & cap;`. */
/* ADDRESS: GOLDDETL 0x004f8f40 */
/* ADDRESS: SERVERDE 0x10018500 */
/* ADDRESS: GOLDDE 0x0050ad70 */
int gm_CheckInventoryCapacity(char* obj, int entity_index, int requested)
{
	int list[8];
	char* entity;
	int i;
	int in_list;
	int used;
	void* query_result;
	int count;
	int cap;

	in_list = 0;
	cap = 0;
	list[0] = 8;
	list[1] = 0xc;
	list[2] = 0x12;
	list[3] = 0x19;
	list[4] = 0x22;
	list[5] = 0x20;
	list[6] = 0x27;
	list[7] = 0;
	entity = (char*) lpObjektePROT + entity_index * 0x41;
	if (*entity == 9) {
		return requested;
	}
	for (i = 0; list[i] != 0; i++) {
		if (list[i] == (unsigned char) *entity) {
			in_list = 1;
			break;
		}
	}
	if (obj[2] == 6 || obj[2] == 7) {
		if (gm_LookupWeaponSpec(entity_index) != 0) {
			return 0;
		}
	}
	if (entity_index == 0x179 || entity_index == 0x17a) {
		return 0;
	}
	if (in_list == 0) {
		return 0;
	}
	query_result = gm_QueryEntities(*(int*) (obj + 0x178), 1, 0, entity_index);
	if (query_result != NULL) {
		gm_LookupWeaponSpec(entity_index);
		used = *(int*) ((char*) query_result + 0xe);
		if (used + requested > 3) {
			cap = 3 - used;
		}
		else {
			cap = requested;
		}
	}
	else {
		count = 0;
		query_result = gm_QueryEntities(*(int*) (obj + 0x178), 1, 5);
		if (query_result != NULL) {
			do {
				if (*(char*) ((char*) lpObjektePROT + *(unsigned short*) query_result * 0x41) != 9) {
					count++;
				}
				query_result = gm_NextEntityQueryMatch();
			} while (query_result != NULL);
		}
		if (count < 6) {
			if (requested > 3) {
				cap = 3;
			}
			else {
				cap = requested;
			}
		}
	}
	return ((cap < 0) - 1) & cap;
}

#if !defined(REBREW_SERVER)
#pragma pack(1)
typedef struct {
	int id;
	EVENT_DEAL* deal;
	char* tail;
	int amount;
	Pos14 pos;
} DEAL_SUMMARY_ENTRY; /* 0x1e bytes */

typedef struct {
	int width;
	char pad4[0x31 - 4];
	int height;
	DEAL_SUMMARY_ENTRY entries[16];
	int total;
	int count;
} DEAL_SUMMARY; /* 0x21d bytes */
#pragma pack()

/* ADDRESS: GOLDDETL 0x004f90d0 */
/* ADDRESS: GOLDDE 0x0050af00 */
int gm_BuildDealSummary(int owner, DEAL_SUMMARY* out)
{
	BUILDING_SLOTS slots;
	int k;
	EVENT_DEAL* d;
	char* p;
	int i;

	memset(out, 0, sizeof(DEAL_SUMMARY));
	p = (char*) gm_StartFilteredEntitySearch(1, 4, owner);
	while (p != 0) {
		gm_CollectBuildingObjectSlots((unsigned char*) p, &slots);
		if (slots.special != 0xffff && slots.special == owner) {
			out->width += 0xe;
			out->height += 0xe;
			break;
		}
		p = (char*) gm_FindNextFilteredEntity();
	}
	k = 0;
	for (i = 0; i < 256; i++) {
		d = &he_State.he_EventDeals[i];
		if (d->id != 0 && d->owner == owner) {
			out->entries[k].id = d->id;
			if (d->has_amount != 0) {
				out->entries[k].amount = d->amount;
			}
			out->entries[k].pos = d->pos;
			out->entries[k].tail = d->name;
			if (d->has_amount != 0) {
				out->total -= d->amount;
			}
			out->entries[k].deal = d;
			out->count++;
			k++;
		}
	}
	return 0;
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0050e490 */
int gm_GetDefaultBuildingLookupResult(void)
{
	return 0;
}
#endif
#endif /* !REBREW_SERVER */

/* The server link discards its guild and wealth functions. */

#if defined(REBREW_SERVER)
char* gm_GetGuildHall(int guild)
{
	char* hall;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 7162, "gm_GetGuildHall(): enter", 1);
	hall = 0;
	switch (guild) {
	case 1:
		hall = (char*) gm_StartFilteredEntitySearch(1, 5, 0xf);
		break;
	case 6:
	case 7:
		hall = 0;
		break;
	case 2:
		hall = (char*) gm_StartFilteredEntitySearch(1, 5, 0x17);
		break;
	case 3:
		hall = (char*) gm_StartFilteredEntitySearch(1, 5, 0x18);
		break;
	case 4:
		hall = (char*) gm_StartFilteredEntitySearch(1, 5, 0x19);
		break;
	case 5:
		hall = (char*) gm_StartFilteredEntitySearch(1, 5, 0x1a);
		break;
	}
	return hall;
}
#else
/* ADDRESS: GOLDDETL 0x004f91e0 */
/* ADDRESS: GOLDDE 0x0050b010 */
char* gm_GetGuildHall(int building_slot)
{
	char* building;

	building = 0;
	switch (building_slot) {
	case 1:
		building = (char*) gm_StartFilteredEntitySearch(1, 5, 0xf);
		break;
	case 6:
	case 7:
		building = 0;
		break;
	case 2:
		building = (char*) gm_StartFilteredEntitySearch(1, 5, 0x17);
		break;
	case 3:
		building = (char*) gm_StartFilteredEntitySearch(1, 5, 0x18);
		break;
	case 4:
		building = (char*) gm_StartFilteredEntitySearch(1, 5, 0x19);
		break;
	case 5:
		building = (char*) gm_StartFilteredEntitySearch(1, 5, 0x1a);
		break;
	}
	return building;
}
#endif

#if defined(REBREW_SERVER)
int gm_GetTypeGuild(int type_index, int* guild)
{
	int found;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 7194, "gm_GetTypeGuild(): enter", 1);
	found = 1;
	switch ((unsigned char) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT)[type_index * 0x24d]) {
	case 15:
		*guild = 1;
		break;
	case 23:
		*guild = 2;
		break;
	case 24:
		*guild = 3;
		break;
	case 25:
		*guild = 4;
		break;
	case 26:
		*guild = 5;
		break;
	case 7:
		*guild = 6;
		found = 0;
		break;
	case 4:
		*guild = 7;
		found = 0;
		break;
	case 16:
		*guild = 7;
	default:
		found = 0;
		break;
	}
	return found;
}
#else
/* ADDRESS: GOLDDETL 0x004f9260 */
/* ADDRESS: GOLDDE 0x0050b090 */
int gm_GetBuildingCategorySlot(int buildingType, int* out)
{
	int r;

	r = 1;
	switch (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[buildingType].category) {
	case 15:
		*out = 1;
		break;
	case 23:
		*out = 2;
		break;
	case 24:
		*out = 3;
		break;
	case 25:
		*out = 4;
		break;
	case 26:
		*out = 5;
		break;
	case 7:
		*out = 6;
		r = 0;
		break;
	case 4:
		*out = 7;
		r = 0;
		break;
	case 16:
		*out = 7;
	default:
		r = 0;
		break;
	}
	return r;
}
#endif

#if defined(REBREW_SERVER)
#include "entity_record.h"
#endif
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
int gm_GetWealthRank(int slot, int extra)
{
	unsigned char* e;
	int rank;
	int wealth;
	int j;

	rank = 1;
	if (slot < 0 || slot >= 0x300) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\spiel.c",
			7240,
			"gm_GetWealthRank(): slot out of range",
			1
		);
		return 0;
	}
	wealth = *(int*) (spiel_ActorSlots.gm_EntitySlotTable + 0x1ac + slot * 0x21c) + extra;
	for (j = 0, e = spiel_ActorSlots.gm_EntitySlotTable; j < 0x300; j++, e += 0x21c) {
		if (wealth <= *(int*) (e + 0x1ac) && *(unsigned short*) e != 0xffff && e[2] < 10 && j != slot) {
			rank++;
		}
	}
	return rank;
}
#else
/* ADDRESS: GOLDDETL 0x004f9340 */
/* ADDRESS: GOLDDE 0x0050b170 */
int gm_GetKircheRank(int entityIdx, int add)
{
	int rank;
	int value;
	int j;

	rank = 1;
	if (entityIdx < 0 || entityIdx >= 0x300) {
		return 0;
	}
	value = ((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[entityIdx].wealth + add;
	for (j = 0; j < 768; j++) {
		if (value <= ((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].wealth &&
			((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].entity_index != 0xffff &&
			((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].entity_type < 10 &&
			j != entityIdx) {
			rank++;
		}
	}
	return rank;
}
#endif

/* ADDRESS: GOLDDETL 0x004f93b0 */
/* ADDRESS: GOLDDE 0x0050b1e0 */
void gm_GetKircheTop5(int* ids, int* vals)
{
	int i;
	int j;

	for (i = 0; i < 5; i++) {
		ids[i] = 0xffff;
		vals[i] = 0;
	}
	for (i = 0; i < 768; i++) {
		if ((((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_id) != -1 &&
			(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_type) < 10 &&
			(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].wealth) > vals[4]) {
			vals[4] = (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].wealth);
			ids[4] = (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_index);
			for (j = 3; j > -1; j--) {
				if ((((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].wealth) <= vals[j] ||
					(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_type) >= 10) {
					break;
				}
				vals[j + 1] = vals[j];
				ids[j + 1] = ids[j];
				vals[j] = (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].wealth);
				ids[j] = (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_index);
			}
		}
	}
}
#if defined(REBREW_SERVER)
#else

/* ADDRESS: GOLDTL 0x0050e720 */
/* ADDRESS: GOLDDETL 0x004f9460 */
/* ADDRESS: GOLDDE 0x0050b290 */
int gm_RollFavorRatioCheck(int entity1, int entity2, int numerator, int denominator)
{
	double scaledFavor;

	scaledFavor = gm_CalcEntityFavor(entity1, entity2, 1) * 0.01f;
	return scaledFavor * numerator / denominator > gm_RandomFloat01() + 0.15;
}

int d2_DependencyDiagramStartTick;
#if defined(REBREW_GOLD)
typedef struct D2_CONTROL_TL {
	char pad00[0x4c];
	int value_05c;
	int value_060;
	int value_064;
	char pad58[0x1e4 - 0x58];
	int value_1f4;
	char pad1e8[0x2ec - 0x1e8];
} D2_CONTROL_TL;
typedef struct {
	char pad0[8];
	short width;
	short height;
	char padc[0x3c4 - 0xc];
} DIAGRAM_WINDOW;
int d2_CreateChildWindow(short, short, short, short, int, int);
int d2_AddElementToWindow(short, short, int, int);
#define DIAGRAM_FORM_STRIDE 0x2ac
#define INIT_DEP_WIN(wid)                                                                                              \
	*(short*) ((char*) (&d2_FramePool.d2_Windows) + (wid) * 0x3c4 + 0x27c) = 0x54;                                     \
	*(short*) ((char*) (&d2_FramePool.d2_Windows) + (wid) * 0x3c4 + 0x14) = 1;                                         \
	*(short*) ((char*) (&d2_FramePool.d2_Windows) + (wid) * 0x3c4 + 0x16) = 1
#else
typedef struct {
	char pad0[0xc];
	int width;
	int height;
	char pad14[0x3cc - 0x14];
} DIAGRAM_WINDOW;
int d2_CreateChildWindow(int, int, int, int, int, int);
int d2_AddElementToWindow(int, int, int, int);
#define DIAGRAM_FORM_STRIDE 0x2bc
#define INIT_DEP_WIN(wid)                                                                                              \
	*(int*) ((char*) (&d2_FramePool.d2_Windows) + (wid) * 0x3cc + 0x28c) = 0x54;                                       \
	*(int*) ((char*) (&d2_FramePool.d2_Windows) + (wid) * 0x3cc + 0x20) = 1;                                           \
	*(int*) ((char*) (&d2_FramePool.d2_Windows) + (wid) * 0x3cc + 0x24) = 1
#endif
int d2_CloseWindow(int);
void d2_DrawLine(int, int, int, int, int, int, int);
int d2_LoadForm(int a, int b, int c);
void d2_SetForm(int h, int mode);
int io_AppendText(char*, ...);

/* ADDRESS: GOLDDETL 0x004f94c0 */
/* ADDRESS: GOLDDE 0x0050b2f0 */
int d2_CalculateDependencyDepth(int i)
{
	int a;
	int b;
	int k;
	int n;
	int p;

	a = 0;
	b = 0;
	if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].depth != 0xffff) {
		return ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].depth;
	}
	if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a == 0) {
		return 0;
	}
	n = d2_DepTreeCount;
	for (k = 0; k < n; k++) {
		if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a ==
			((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[k].item_id) {
			a = d2_CalculateDependencyDepth(k) + 1;
			break;
		}
	}
	p = ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b;
	if (p == 0) {
		return a;
	}
	for (k = 0; k < n; k++) {
		if (p == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[k].item_id) {
			b = d2_CalculateDependencyDepth(k) + 1;
			break;
		}
	}
	return a > b ? a : b;
}

/* ADDRESS: GOLD 0x0050b3a0 */
/* ADDRESS: GOLDTL 0x0050e830 */
/* ADDRESS: GOLDDETL 0x004f9570 */
/* ADDRESS: GOLDDE 0x0050b3a0 */
int d2_BuildDependencyDiagram(unsigned char* building, unsigned short* target_item, int width, int height)
{
	char* rec;
	char* pItem;
	char* pParent;
	char* pDef;
	int cnt;
	int count;
	int idx;
	int i;
	DEPENDENCY_DIAGRAM_NODE tmp;

	int j;
	int k;
	unsigned short n;
	int sum;
	int max;
	int min;
	int v;
	int rootCount;
	int span;
	int h;
	int len;
	int acc;
	int d;
	int base;
	int flag;
	float scale;

	rec = ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + *building * 0x24d;
	idx = 0;
	while (idx < *(unsigned char*) (rec + 0x22) &&
		   (*(unsigned short*) (rec + 0x23 + idx * 2) & 0x7fff) != *target_item) {
		idx++;
	}
	if (idx >= *(unsigned char*) (rec + 0x22)) {
		return 1;
	}
	d2_DepTreeCount = 0;

	for (idx++; idx < *(unsigned char*) (rec + 0x22); idx++) {
		pDef = lpObjektePROT + (*(unsigned short*) (rec + 0x23 + idx * 2) & 0x7fff) * 0x41;
		if (*pDef == 2 || *pDef == 6) {
			break;
		}
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DepTreeCount].item_id =
			*(unsigned short*) (rec + 0x23 + idx * 2) & 0x7fff;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DepTreeCount].parent_a =
			*(unsigned short*) (rec + 0xa3 + idx * 4);
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DepTreeCount].parent_b =
			*(unsigned short*) (rec + 0xa5 + idx * 4);
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DepTreeCount].depth = 0xffff;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DepTreeCount].x = 0;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DepTreeCount].y = 0;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DepTreeCount].window_id = -1;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DepTreeCount].icon_ctrl_id = -1;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DepTreeCount].icon_id = -1;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DepTreeCount].extra_icon_id = -1;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DepTreeCount].label_window_id = -1;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DepTreeCount].state = 0xff;
		d2_DepTreeCount++;
	}
	count = d2_DepTreeCount;
	if (count == 0) {
		return 1;
	}
	max = 0;
	for (i = 0; i < count; i++) {
		v = d2_CalculateDependencyDepth(i);
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].depth = v;
		if (max <= (v & 0xffff)) {
			max = v & 0xffff;
		}
	}
	max++;
	spiel_BuildingStateData.d2_DepDiagramMaxDepth = max;
	do {
		v = 0;
		for (i = 0; i < count; i++) {
			for (j = i + 1; j < count; j++) {
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j].depth <
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].depth) {
					tmp = ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i];
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i] =
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j];
					v = 1;
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j] = tmp;
				}
			}
		}
	} while (v);
	d2_DependencyTierOffsets[0] = 0;
	for (i = 0, v = 0; i < count; i++) {
		if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].depth > v) {
			v++;
			d2_DependencyTierOffsets[v] = i;
		}
	}
	d2_DependencyTierOffsets[spiel_BuildingStateData.d2_DepDiagramMaxDepth] = count;
	rootCount = d2_DependencyTierOffsets[1];
	span = width / (rootCount * 2);
	for (i = 0; i < rootCount; i++) {
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x = (i * 2 + 1) * span - 0x18;
	}
	for (k = 1; k < spiel_BuildingStateData.d2_DepDiagramMaxDepth; k++) {
		for (i = d2_DependencyTierOffsets[k]; i < d2_DependencyTierOffsets[k + 1]; i++) {
			sum = 0;
			count = 0;
			for (h = 0; h < d2_DependencyTierOffsets[k]; h++) {
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h].item_id ==
					/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a) {
					sum += ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h].x;
					count++;
				}
				else if (
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h].item_id ==
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b
				) {
					sum += ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h].x;
					count++;
				}
			}
			if (count != 0) {
				sum /= count;
			}
			((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x = sum;
		}
		do {
			v = 0;
			for (i = d2_DependencyTierOffsets[k]; i < d2_DependencyTierOffsets[k + 1]; i++) {
				for (h = i + 1; h < d2_DependencyTierOffsets[k + 1]; h++) {
					if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h].x <
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x) {
						tmp = ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i];
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i] =
							((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h];
						v = 1;
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h] = tmp;
					}
				}
			}
		} while (v);
		for (i = d2_DependencyTierOffsets[k]; i < d2_DependencyTierOffsets[k + 1]; i++) {
			j = i;
			while (j < d2_DependencyTierOffsets[k + 1] &&
				   ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x ==
					   ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j].x) {
				j++;
			}
			if (j > i + 1) {
				j -= i;
				base = (width / rootCount >> (k - 1)) - (j * 3 + 3) * 8;
				for (h = 0; h < j; h++) {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i + h].x += h * base / (j - 1) - (base >> 1);
				}
			}
		}
		for (i = d2_DependencyTierOffsets[k]; i < d2_DependencyTierOffsets[k + 1]; i++) {
			for (h = i + 1; h < d2_DependencyTierOffsets[k + 1]; h++) {
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h].x -
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x <
					0x50) {
					d = (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x -
						 ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h].x + 0x50) >>
						1;
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x -= d;
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h].x += d;
				}
			}
		}
	}
	max = -1;
	min = width + 1;
	for (k = 0; k < spiel_BuildingStateData.d2_DepDiagramMaxDepth; k++) {
		for (i = d2_DependencyTierOffsets[k]; i < d2_DependencyTierOffsets[k + 1]; i++) {
			if (min >= ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x) {
				min = ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x;
			}
			if (max <= ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x) {
				max = ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x;
			}
		}
	}
	if ((min - 0x18) < 0 || max + 0x60 >= width) {
		scale = (float) width / ((max - min) + 0x78);
		base = -((float) (min - 0x18) * scale);
		for (k = 0; k < spiel_BuildingStateData.d2_DepDiagramMaxDepth; k++) {
			for (i = d2_DependencyTierOffsets[k]; i < d2_DependencyTierOffsets[k + 1]; i++) {
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x =
					(int) ((float) ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x * scale) + base;
			}
		}
	}
	v = spiel_BuildingStateData.d2_DepDiagramMaxDepth * 0x60;
	h = height - 0x10;
	if (v >= h) {
		v = h;
	}
	for (i = 0; i < d2_DepTreeCount; i++) {
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y =
			((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].depth * v /
				spiel_BuildingStateData.d2_DepDiagramMaxDepth +
			0x10;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0050ee80 */
/* ADDRESS: GOLD 0x0050b9f0 */
/* ADDRESS: GOLDDETL 0x004f9bc0 */
/* ADDRESS: GOLDDE 0x0050b9f0 */
void d2_UpdateDependencyDiagram(unsigned char* a, OBJECT_INSTANCE* b)
{
	DEPENDENCY_DIAGRAM_NODE* p;
	HE_ACTION_RECORD* q;
	int i;
	int st;
	int n;
	int parent_window;
	int windowId;
	int h;
	int k;
	int ia;

	i = 0;
	parent_window = *(int*) ((int) d2_TemplatePool.d2_Forms + 0x10 + d2_DepGraphPanel * DIAGRAM_FORM_STRIDE);
	for (; i < d2_DepTreeCount; i++) {
		st = 0;
		if (((OBJECT_PROTOTYPE*) lpObjektePROT)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id]
				.kind == 6) {
			if (gm_QueryEntities(
					*(int*) (a + 0x5d),
					1,
					0,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id
				) != 0) {
				st = 1;
				for (q = he_StartHandlungSearch(2, 0, 0xc, 3, *(int*) (a + 1)); q != 0; q = he_fn_Handlung()) {
					if (q->f_b4.s32 == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id) {
						goto set_st3;
					}
				}
			}
			else {
				n = 0;
				if (i > 0) {
					p = (DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes;
					for (k = i; k != 0; p++, k--) {
						if (p->item_id == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a &&
							(gm_QueryEntities(*(int*) (a + 0x5d), 1, 0, p->item_id) != 0 ||
							 gm_QueryEntities(b->children, 1, 0, p->item_id) != 0) &&
							/* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
							*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[p->icon_id].value_060)) == 0) {
							n++;
						}
						else if (
							p->item_id == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b &&
							(gm_QueryEntities(*(int*) (a + 0x5d), 1, 0, p->item_id) != 0 ||
							 gm_QueryEntities(b->children, 1, 0, p->item_id) != 0) &&
							*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[p->icon_id].value_060)) == 0
						) {
							n++;
						}
					}
				}
				/* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
				if (n == 0 && ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a == 0) {
					st = 2;
				}
				else if (n == 1 && ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b == 0) {
					st = 2;
				}
				else if (n == 2) {
					st = 2;
				}
			}
		}
		else {
			if (gm_QueryEntities(
					b->children,
					1,
					0,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id
					/* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
				) != 0) {
				st = 1;
			}
			else if (
				b->type.u16 == 0xfd && gm_QueryEntities(
										   *(int*) (a + 0x5d),
										   1,
										   0,
										   ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id
									   ) != 0
			) {
				st = 1;
			}
			else {
				n = 0;
				if (i > 0) {
					p = (DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes;
					for (k = i; k != 0; p++, k--) {
						if (p->item_id == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a &&
							(gm_QueryEntities(*(int*) (a + 0x5d), 1, 0, p->item_id) != 0 ||
							 /* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
							 gm_QueryEntities(b->children, 1, 0, p->item_id) != 0)) {
							n++;
						}
						else if (
							p->item_id == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b &&
							(gm_QueryEntities(*(int*) (a + 0x5d), 1, 0, p->item_id) != 0 ||
							 gm_QueryEntities(b->children, 1, 0, p->item_id) != 0)
						) {
							n++;
						}
					}
				}
				/* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
				if (n == 0 && ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a == 0) {
					st = 2;
				}
				else if (n == 1 && ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b == 0) {
					st = 2;
				}
				else if (n == 2) {
					st = 2;
				}
				if (st == 2) {
					for (q = he_StartHandlungSearch(2, 0, 2, 3, *(int*) (a + 1)); q != 0; q = he_fn_Handlung()) {
						if (q->f_b0 == b->entity_id.s32 &&
							q->f_ac.u16 == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id) {
							goto set_st3;
						}
					}
				}
			}
		}
		goto skip_st3;
	set_st3:
		st = 3;
	skip_st3:
		if (st != ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].state) {
			if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id != -1) {
				d2_CloseWindow(((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id = -1;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_ctrl_id = -1;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = -1;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].extra_icon_id = -1;
			}
			if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].label_window_id != -1) {
				d2_CloseWindow(((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].label_window_id);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].label_window_id = -1;
			}
			h = d2_CurrentWindowId;
			if (st == 0) {
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 4,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y - 4,
					0x36,
					0x36,
					0x400,
					parent_window
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id = windowId;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_ctrl_id =
					d2_AddElementToWindow(0, 0, 0x52b, windowId);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
					3,
					3,
					0x4fb,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
				);
			}
			else if (st == 1) {
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 4,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y - 4,
					0x36,
					0x36,
					0x400,
					parent_window
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id = windowId;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_ctrl_id =
					d2_AddElementToWindow(0, 0, 0x529, windowId);
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id < 0x2dc) {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
						3,
						3,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id + 0xdf,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
					);
				}
				else {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
						3,
						3,
						0xdf,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
					);
				}
				*(&(
					   (D2_CONTROL_TL*) d2_GuiElementTable
				)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id]
					   .value_064) = 1;
				*(&(
					   (D2_CONTROL_TL*) d2_GuiElementTable
				)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id]
					   .value_05c) = 1;
				d2_CurrentWindowId = h;
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 0x18,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y + 0x32,
					0x60,
					0x11,
					0x4510,
					parent_window
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].label_window_id = windowId;
				INIT_DEP_WIN(windowId);
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id < 0x2dc) {
					io_AppendText((char*) (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id * 2 +
										   0x9a8));
				}
			}
			else if (st == 2) {
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 4,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y - 4,
					0x36,
					0x36,
					0x400,
					parent_window
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id = windowId;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_ctrl_id =
					d2_AddElementToWindow(0, 0, 0x52a, windowId);
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id < 0x2dc) {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
						3,
						3,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id + 0xdf,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
					);
				}
				else {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
						3,
						3,
						0xdf,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
					);
				}
				*(&(
					   (D2_CONTROL_TL*) d2_GuiElementTable
				)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id]
					   .value_05c) = 1;
				d2_CurrentWindowId = h;
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 0x18,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y + 0x32,
					0x60,
					0x11,
					0x4510,
					parent_window
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].label_window_id = windowId;
				INIT_DEP_WIN(windowId);
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id < 0x2dc) {
					io_AppendText((char*) (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id * 2 +
										   0x9a8));
				}
			}
			else {
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 4,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y - 4,
					0x36,
					0x36,
					0x400,
					parent_window
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id = windowId;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_ctrl_id =
					d2_AddElementToWindow(0, 0, 0x529, windowId);
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id < 0x2dc) {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
						3,
						3,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id + 0xdf,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
					);
				}
				else {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
						3,
						3,
						0xdf,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
					);
				}
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].extra_icon_id = d2_AddElementToWindow(
					3,
					3,
					0x4fc,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
				);
				d2_CurrentWindowId = h;
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 0x18,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y + 0x32,
					0x60,
					0x11,
					0x4510,
					parent_window
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].label_window_id = windowId;
				INIT_DEP_WIN(windowId);
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id < 0x2dc) {
					io_AppendText((char*) (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id * 2 +
										   0x9a8));
				}
				*(&(
					   (D2_CONTROL_TL*) d2_GuiElementTable
				)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id]
					   .value_064) = 1;
			}
			d2_CurrentWindowId = h;
			((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].state = st;
		}
		if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].state == 3) {
			ia = 0;
			if (((OBJECT_PROTOTYPE*) lpObjektePROT)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id]
					.kind == 6) {
				if (gm_QueryEntities(
						*(int*) (a + 0x5d),
						1,
						0,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id
					) != 0) {
					for (q = he_StartHandlungSearch(2, 0, 0xc, 3, *(int*) (a + 1)); q != 0; q = he_fn_Handlung()) {
						if (q->f_b4.s32 == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id) {
							ia = 1;
							break;
						}
					}
				}
			}
			else {
				for (q = he_StartHandlungSearch(2, 0, 2, 3, *(int*) (a + 1)); q != 0; q = he_fn_Handlung()) {
					if (q->f_b0 == b->entity_id.s32 &&
						q->f_ac.u16 == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id) {
						ia = 1;
						break;
					}
				}
			}
			if (ia == 1) {
				int elapsed;
				float duration;
				elapsed = gm_GetElapsedMinutes(
					(GAME_TIMESTAMP*) (((char*) q) + 0x44),
					(GAME_TIMESTAMP*) &gm_ClockTimestampNow
				);
				duration = gm_GetElapsedMinutes(
					(GAME_TIMESTAMP*) (((char*) q) + 0x44),
					(GAME_TIMESTAMP*) (((char*) q) + 0x52)
				);
				*(float*) (&(
								(D2_CONTROL_TL*) d2_GuiElementTable
				)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id]
								.value_1f4) = (float) elapsed / duration;
			}
			else {
				*(int*) (&(
							  (D2_CONTROL_TL*) d2_GuiElementTable
				)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id]
							  .value_1f4) = 0;
			}
		}
	}
}

/* ADDRESS: GOLDTL 0x0050f750 */
/* ADDRESS: GOLDDETL 0x004fa490 */
/* ADDRESS: GOLDDE 0x0050c310 */
void d2_DrawDependencyLine(int x0, int y0, int x1, int y1)
{
	d2_DrawLine(x0, y0, x1, y1, 0x58, 0x1f, 0x14);
}

/* ADDRESS: GOLDDETL 0x004fa4c0 */
/* ADDRESS: GOLDDE 0x0050c340 */
int d2_OpenDependencyDiagram(int arg, unsigned char* a, unsigned short* b)
{
	DIAGRAM_WINDOW* s;
	int i;
	int j;

	d2_DepGraphPanel = d2_LoadForm(0, 0, arg);
	d2_CenterDialogWindows(d2_DepGraphPanel);
	d2_DependencyDiagramStartTick = gm_GameTicks;
	s = &(
		(DIAGRAM_WINDOW*) ((Win_1015f40*) d2_FramePool.d2_Windows)
	)[*(int*) ((int) d2_TemplatePool.d2_Forms + 0x10 + d2_DepGraphPanel * DIAGRAM_FORM_STRIDE)];
	d2_SetForm(0, 1);
	if (*b == 0xfd) {
		io_AppendText("$[%s$]", 0x19, *a * 14 + 0x48e);
	}
	else {
		io_AppendText("$[%s$]", 0x19, *b * 2 + 0x9a8);
	}
	d2_SetForm(0, 3);
	if (d2_BuildDependencyDiagram(a, b, s->width, s->height)) {
		d2_DestroyForm(d2_DepGraphPanel);
		return -1;
	}
	d2_UpdateDependencyDiagram(a, (OBJECT_INSTANCE*) b);
	for (i = 0; i < d2_DepTreeCount; i++) {
		for (j = 0; j < i; j++) {
			if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j].item_id ==
				/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a) {
				d2_DrawDependencyLine(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j].x + 0x18,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j].y + 0x30,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x + 0x18,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y + 0x18
				);
			}
			else if (
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j].item_id ==
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b
			) {
				d2_DrawDependencyLine(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j].x + 0x18,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j].y + 0x30,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x + 0x18,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y + 0x18
				);
			}
		}
	}
	return d2_DepGraphPanel;
}

/* ADDRESS: GOLDDETL 0x004fa640 */
/* ADDRESS: GOLDDE 0x0050c4d0 */
void d2_CloseDependencyDiagram(void)
{
	d2_DestroyForm(d2_DepGraphPanel);
}
#undef DIAGRAM_FORM_STRIDE
#undef INIT_DEP_WIN

/* ADDRESS: GOLDDETL 0x004fa650 */
/* ADDRESS: GOLDDE 0x0050c4e0 */
void gm_DebitCityTreasury(int amount)
{
	char* e;
	OBJECT_INSTANCE* r;

	e = gm_GetGuildHall(1);
	r = (OBJECT_INSTANCE*) gm_QueryEntities(((BUILDING_RECORD*) e)->object_list_head.s32, 2, 6, 0, 0x115);
	cm_RequestTransferCurrencyNoKill(-1, r->entity_id.s32, ((char) gm_ActiveTownIndex), amount);
}
#endif /* !REBREW_SERVER */

#if defined(REBREW_SERVER)
int gm_GetRelationship(int a, int b)
{
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 7266, "gm_GetRelationship(): enter", 1);
	if (a == b) {
		return 0x7f;
	}
	return (signed char) ((char*) (&spiel_DiplomacyRecords.gm_EntityRelationMatrix))[a * 0x300 + b];
}
#else
/* ADDRESS: GOLD 0x0050c520 */
/* ADDRESS: GOLDTL 0x0050f950 */
/* ADDRESS: GOLDDETL 0x004fa690 */
/* ADDRESS: GOLDDE 0x0050c520 */
int gm_GetEntityRelation(int row, int column)
{
	if (row == column) {
		return 0x7f;
	}
	return (signed char) *(((char*) spiel_DiplomacyRecords.gm_EntityRelationMatrix) + row * 768 + column);
}

/* Favor of an entity towards a target: relation, building techs, office and
 * special objects, clamped to 0..100. */
/* ADDRESS: GOLDTL 0x0050f980 */
/* ADDRESS: GOLDDETL 0x004fa6c0 */
/* ADDRESS: GOLDDE 0x0050c550 */
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags)
{
	unsigned int owned_building_quality;
	unsigned char* entity;
	int secondOffset;
	unsigned int entityIndex;
	float normalized_relation;
	float score;
	int office_template_group;
	unsigned char target_role_level;
	int building_or_actor_address;
	unsigned int packed_penalty;
	unsigned int building_type;
	char* building_prototype;
	unsigned int qual;
	char q[0x18];
	int firstOffset;

	score = 0.0f;
	if (entityId == targetId) {
		return 1e+02f;
	}
	if (entityId == 0xffff || targetId == 0xffff) {
		return 5e+01f;
	}
	firstOffset = entityId * 0x21c;
	building_or_actor_address =
		*(int*) (firstOffset + ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x170));
	if (building_or_actor_address) {
		score = gm_GetBuildingTechEffect((void*) building_or_actor_address, 4, 1);
	}
	if (*(char*) (firstOffset + ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x166))) {
		amt_GetRoleTemplate(
			*(unsigned char*) (firstOffset + ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x166)),
			(Rec18_68da68*) q
		);
		office_template_group = *(int*) (q + 4);
		if (office_template_group == 4) {
			building_or_actor_address = (int) gm_GetGuildHall(1);
			if (building_or_actor_address) {
				score = (float) gm_GetBuildingTechEffect((void*) building_or_actor_address, 4, 1) + score;
			}
		}
	}
	if (*(unsigned char*) (firstOffset + ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x169)) >=
			0x1e &&
		*(unsigned char*) (firstOffset + ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x169)) <=
			0x21) {
		building_type = 0;
		switch (
			*(unsigned char*) (firstOffset + ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x169))) {
		case 0x1f:
			building_type = 0x18;
			break;
		case 0x20:
			building_type = 0x19;
			break;
		case 0x21:
			building_type = 0x1a;
			break;
		case 0x1e:
			building_type = 0x17;
			break;
		}
		building_or_actor_address = (int) gm_StartFilteredEntitySearch(1, 5, building_type);
		if (building_or_actor_address && !(*(unsigned char*) (building_or_actor_address + 0x5a) & 1)) {
			score = (float) gm_GetBuildingTechEffect((void*) building_or_actor_address, 4, 1) + score;
		}
	}
	normalized_relation =
		(float) (*(char*) (entityId * 0x300 + (int) spiel_DiplomacyRecords.gm_EntityRelationMatrix + targetId) + 0x7f) *
		0.003921569f;
	score = normalized_relation * 1e+02f + score;
	entityIndex = 0;
	qual = 0;
	entity = (unsigned char*) (unsigned int) spiel_BuildingStateData.lpGebaeudeINST;
	do {
		if (*entity && *(short*) (entity + 0x27) ==
						   *(short*) (firstOffset + (int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)))) {
			building_prototype =
				(char*) ((unsigned int) *entity * 0x24d + (unsigned int) gm_QueryBaseRegistry.lpGebaeudePROT);
			if (*building_prototype == '!') {
				owned_building_quality = (unsigned char) building_prototype[0x247];
				if (owned_building_quality > qual) {
					qual = owned_building_quality;
				}
			}
			if (3 <= qual) {
				break;
			}
		}
		entityIndex += 1;
		entity = entity + 0xa9;
	} while (entityIndex < 0x100);
	building_or_actor_address = firstOffset + (int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable));
	secondOffset = targetId * 0x21c;
	score = amt_CalcOfficeFavor(
				(void*) building_or_actor_address,
				(void*) (secondOffset + (int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable))),
				qual,
				flags
			) +
			score;
	if (*(char*) (secondOffset + ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x166))) {
		amt_GetRoleTemplate(
			*(unsigned char*) (secondOffset + ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x166)),
			(Rec18_68da68*) q
		);
		target_role_level = *(unsigned char*) (q + 8);
		if (target_role_level > 0 && target_role_level < 4) {
			targetId = gm_HasActiveSpecialObject((char*) building_or_actor_address, 0x155);
			score = (float) (int) targetId * 1e+01f + score;
			targetId = gm_HasActiveSpecialObject((char*) building_or_actor_address, 0x15d);
			score = (float) (int) targetId * 1e+01f + score;
		}
		else if (target_role_level > 3 && target_role_level < 8) {
			targetId = gm_HasActiveSpecialObject((char*) building_or_actor_address, 0x157);
			score = (float) (int) targetId * 1e+01f + score;
			targetId = gm_HasActiveSpecialObject((char*) building_or_actor_address, 0x15f);
			score = (float) (int) targetId * 8.0f + score;
		}
		else if (target_role_level > 7 && target_role_level < 10) {
			targetId = gm_HasActiveSpecialObject((char*) building_or_actor_address, 0x159);
			score = (float) (int) targetId * 7.0f + score;
			targetId = gm_HasActiveSpecialObject((char*) building_or_actor_address, 0x165);
			score = (float) (int) targetId * 7.0f + score;
			targetId = gm_HasActiveSpecialObject((char*) building_or_actor_address, 0x166);
			score = (float) (int) targetId * 15.0f + score;
		}
	}
	if (gm_HasActiveSpecialObject((char*) building_or_actor_address, 0x2b6)) {
		if (*(char*) (secondOffset + ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x166))) {
			score = score + 5.0f;
		}
		if (*(unsigned int*) (secondOffset + ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x1cc)) &
			0x3e00) {
			score = score + 5.0f;
		}
	}
	if (*(int*) (secondOffset + ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x16c)) &&
		*(unsigned short*) (*(int*) (secondOffset +
									 ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x16c)) +
							0x27) == entityId) {
		score = (float) gm_HasActiveSpecialObject((char*) building_or_actor_address, 0x16b) * 7.0f + score;
	}
	packed_penalty =
		*(unsigned int*) (firstOffset + ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x2c)) >> 0xe & 7;
	if (packed_penalty &&
		*(char*) (firstOffset + ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x9)) !=
			*(char*) (secondOffset + ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x9))) {
		score = score - (float) (packed_penalty * 3);
	}
	packed_penalty =
		*(unsigned int*) (firstOffset + ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x2c)) >> 0x17 &
		3;
	if (packed_penalty) {
		score = score - (float) (packed_penalty * 3);
	}
	if (score < 1e+02f) {
		if (score > 0.0f) {
			return score;
		}
		return 0.0f;
	}
	return 1e+02f;
}

/* ADDRESS: GOLDDETL 0x004faaf0 */
/* ADDRESS: GOLDDE 0x0050c980 */
float gm_CalcAvgEntityFavor(int entityIdx, int count, int* ids)
{
	float sum;
	int cnt;
	int i;
	unsigned short* e;

	cnt = 0;
	sum = 0;
	for (i = 0; i < count; i++) {
		if (ids[i] != -1) {
			e = (unsigned short*) gm_LookupEntityRecordById(ids[i]);
			if (e != 0) {
				sum = gm_CalcEntityFavor(entityIdx, *e, 0) + sum;
				cnt++;
			}
		}
	}
	if (cnt != 0) {
		return (sum * 0.01 / cnt);
	}
	return 0.5f;
}

/* ADDRESS: GOLDDETL 0x004fab80 */
/* ADDRESS: GOLDDE 0x0050ca10 */
void gm_AdjustOfficeHoldersFavor(unsigned short entityId, int delta)
{
	int i;

	for (i = 0; i < 768; i++) {
		if (((unsigned char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i])[0x166] != 0) {
			cm_RequestCopyEntityData(entityId, i, delta, 1);
		}
	}
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0050fe80 */
int gm_FindLowestRelationSlot(char* base)
{
	float best;
	int best_index;
	int i;
	int value;

	best = 1.0e10f;
	best_index = -1;
	for (i = 0; i < 768; i++) {
		if (*(unsigned short*) (((char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i])) !=
			0xffff) {
			value = (signed char) base[(int) spiel_DiplomacyRecords.gm_EntityRelationMatrix + i * 0x300];
			if (value < best) {
				best = value;
				best_index = i;
			}
		}
	}
	return best_index;
}
#endif

/* ADDRESS: GOLDDETL 0x004fabc0 */
/* ADDRESS: GOLDDE 0x0050ca50 */
void gm_ChangeObjektZustand(int id, int delta)
{
	char buf[0x80];
	char v;
	unsigned char* r;

	v = delta;
	r = (unsigned char*) gm_QueryEntities(0, 2, 7, 1, id);
	if (r == 0) {
		sprintf(buf, "gm_ChangeObjektZustand():Could not find Object-ID: %i", id);
		return;
	}
	if (r[0x12] + delta < 0) {
		v = 0;
	}
	cm_BeginPacketFieldDelta((char*) r, id);
	cm_AppendPacketFieldValue(1, 1, 0x12, &v);
	cm_RequestChangeAttribute();
}

/* ADDRESS: GOLDDETL 0x004fac40 */
/* ADDRESS: GOLDDE 0x0050cad0 */
void gm_AdjustGebaeudeCondition(char* o, int delta)
{
	char d;
	char other[0x400];
	char same[0x400];
	unsigned char* rec;
	char* p;

	d = delta;
	if (delta + o[0x5c] < 0) {
		d = -o[0x5c];
	}
	if (delta + o[0x5c] > 100) {
		d = 100 - o[0x5c];
	}
	cm_BeginPacketFieldDelta(o, *(int*) (o + 1));
	cm_AppendPacketFieldValue(1, 1, 0x5c, &d);
	cm_RequestChangeAttribute();
	if (*o != 0 && d + o[0x5c] <= 0) {
		rec = (unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[(unsigned char) *o];
		if (*rec != 0xf && *rec != 0x1c && *rec != 0x1b && *rec != 0xa && *rec != 6 && *rec < 0x17 && *rec != 0x10) {
			for (p = ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4);
				 (int) p < (int) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + 0x65400);
				 p += sizeof(ENTITY_RECORD)) {
				if (*(unsigned char*) (p - 2) == 6 || *(unsigned char*) (p - 2) == 7) {
					if (*(unsigned short*) (p - 4) != *(unsigned short*) (o + 0x27)) {
						io_FormatTextBuffer(other, 0x1c52, *(unsigned short*) (o + 0x27), o);
						he_PostEntityMessage(*(int*) p, -1, (int) other, 0, 0x5fe, "_NACHRICHTEN_HS_67");
					}
					else {
						io_FormatTextBuffer(same, 0x1c53, o);
						he_PostEntityMessage(*(int*) p, -1, (int) same, 0, 0x5fe, "_NACHRICHTEN_HS_66");
					}
				}
			}
			cm_RequestDestroyBuilding(*(int*) (o + 1));
		}
	}
}

/* ADDRESS: GOLDTL 0x005100f0 */
/* ADDRESS: GOLDDETL 0x004fadc0 */
/* ADDRESS: GOLDDE 0x0050cc50 */
void gm_ModifyHealth(int id, int amount)
{
	cm_RequestModifyHealth(id, amount);
}
#endif /* !REBREW_SERVER */

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x10018690 */
void gm_EntitySetField(void)
{
	int entity;
	int sub;
	entity = (int) gm_StartFilteredEntitySearch(1, 0, 0x1e);
	if (!entity) {
		return;
	}
	do {
		sub = (int) gm_QueryEntities(*(int*) (entity + 0x5d), 1, 0, 0xff);
		if (sub) {
			sub = (int) gm_QueryEntities(*(int*) (sub + 0x14), 1, 5);
			if (sub) {
				do {
					if (*(int*) (sub + 0xe) != 2) {
						*(int*) (sub + 0xe) = 2;
					}
				} while ((sub = (int) gm_NextEntityQueryMatch()) != 0);
			}
		}
		entity = (int) gm_FindNextFilteredEntity();
	} while (entity);
}
#else
/* ADDRESS: GOLDTL 0x00510100 */
/* ADDRESS: GOLDDETL 0x004fadd0 */
/* ADDRESS: GOLDDE 0x0050cc60 */
void gm_ResetWarehouseStock(void)
{
	char* entity;
	int state;

	entity = (char*) gm_StartFilteredEntitySearch(1, 0, 0x1e);
	while (entity != 0) {
		state = 2;
		entity = (char*) gm_QueryEntities(*(int*) (entity + 0x5d), 1, 0, 0xff);
		if (entity != 0) {
			entity = (char*) gm_QueryEntities(*(int*) (entity + 0x14), 1, 5);
			while (entity != 0) {
				if (*(int*) (entity + 0xe) != state) {
					*(int*) (entity + 0xe) = state;
				}
				entity = gm_NextEntityQueryMatch();
			}
		}
		entity = gm_FindNextFilteredEntity();
	}
}
#endif

#if defined(REBREW_SERVER)
int gm_HasNoGuildHouse(char* entity)
{
	unsigned char* e;
	int i;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 7279, "gm_HasNoGuildHouse(): enter", 1);
	if (entity[0x1b1] == 0) {
		return 0;
	}
	e = spiel_BuildingStateData.lpGebaeudeINST;
	for (i = 0; i < 0x100; i++, e += 0xa9) {
		if (*e != 0 && ((char*) gm_QueryBaseRegistry.lpGebaeudePROT)[*e * 0x24d] == 4 &&
			*(int*) (e + 0x65) == *(int*) (entity + 4)) {
			return 0;
		}
	}
	return 1;
}
#else
/* ADDRESS: GOLD 0x0050ccd0 */
/* ADDRESS: GOLDTL 0x00510170 */
/* ADDRESS: GOLDDETL 0x004fae40 */
/* ADDRESS: GOLDDE 0x0050ccd0 */
int gm_IsActiveWithoutThievesGuild(char* a)
{
	char* p;
	int i;

	if (a[0x1b1] == 0) {
		return 0;
	}
	p = ((char*) spiel_BuildingStateData.lpGebaeudeINST);
	for (i = 0; i < 0x100; i++) {
		if (*p != 0 &&
			((char) ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[(unsigned char) *p].category) == 4 &&
			*(int*) (p + 0x65) == *(int*) (a + 4)) {
			return 0;
		}
		p += 0xa9;
	}
	return 1;
}

/* ADDRESS: GOLD 0x0050cd40 */
/* ADDRESS: GOLDTL 0x005101e0 */
/* ADDRESS: GOLDDETL 0x004faeb0 */
/* ADDRESS: GOLDDE 0x0050cd40 */
float gm_GetHireWage(unsigned char* p, int k, int a, int b)
{
	int c;

	c = gm_MapBuildingCatToGuildSlot(((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[k].category);
	if (c != 10 && c != 11 && c != 12) {
		return gm_GetTypeWageBase(p, k, a, b) * 3.0f;
	}
	return gm_GetTypeWageBase(p, k, a, b) * 9.0f;
}

/* ADDRESS: GOLDTL 0x00510260 */
/* ADDRESS: GOLDDETL 0x004faf30 */
/* ADDRESS: GOLD 0x0050cdc0 */
/* ADDRESS: GOLDDE 0x0050cdc0 */
float gm_CalcBuildingProductivity(unsigned char* buildingData, int countArg, int idsAddress)
{
	float a;
	float avg;
	float f;
	float sum;
	float bonus;
	int count;
	int i;
	char* typePrototype;
	char* e;
	char* ent;

	avg = 0.0f;
	i = 0;
	count = 0;
	sum = 0.0f;
	bonus = 0.0f;
	typePrototype = (char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[(int) *buildingData];
	a = gm_GetBuildingTechEffect(buildingData, 1, 1) * 0.01 + 1.0;
	e = gm_FindBuildingOwner((int) buildingData);
	if (e == 0) {
		e = (char*) &(
			(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
		)[(int) *(unsigned short*) (buildingData + 0x27)];
	}
	a += (((ENTITY_SLOT*) e)->entity_state.u8 == 6 || ((ENTITY_SLOT*) e)->entity_state.u8 == 7)
			 ? (float) (((ENTITY_SLOT*) e)->slot_name.u8[1] * 0.000992063492063492)
			 : 0.0f;
	if (countArg > 0) {
		do {
			if (((int*) idsAddress)[i] != -1) {
				ent = (char*) gm_LookupEntityRecordById(((int*) idsAddress)[i]);
				if (ent != 0) {
					sum = (gm_GetEntityHealthRatio(ent) + sum);
					if (typePrototype[0x22f] == ent[0x165]) {
						bonus = (bonus + 0.3);
					}
					count++;
				}
			}
			i++;
		} while (i < countArg);
	}
	if (count != 0) {
		avg = sum * (1.0f / count);
		bonus = (1.0f / count) * bonus;
	}
	f = (gm_CalcAvgEntityFavor(*(unsigned short*) (buildingData + 0x27), countArg, (int*) idsAddress) - 0.5);
	f = (f * 0.25);
	if (*(unsigned short*) (buildingData + 0x5a) & 0x1000) {
		a = a + 0.1f;
	}
	f = (f + a + (*(int*) (buildingData + 0x41) - 2) * 0.1);
	return (bonus + avg) * f;
}
#endif /* !REBREW_SERVER */

/* The server link discards its building upgrade counts. */

#if defined(REBREW_SERVER)
int gm_CountHouseUpgradesA(char* house)
{
	int n;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 7324, "gm_CountHouseUpgradesA(): enter", 1);
	n = 1;
	if (gm_QueryEntities(*(int*) (house + 0x5d), 2, 6, 0, 0x27a) != 0) {
		n = 2;
	}
	if (gm_QueryEntities(*(int*) (house + 0x5d), 2, 6, 0, 0x27b) != 0) {
		n++;
	}
	if (gm_QueryEntities(*(int*) (house + 0x5d), 2, 6, 0, 0x292) != 0) {
		n++;
	}
	return n;
}
#else
/* ADDRESS: GOLDDETL 0x004fb0d0 */
/* ADDRESS: GOLDDE 0x0050cf60 */
int gm_CountBuildingExtensions(char* p)
{
	int r;

	r = 1;
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x27a) != 0) {
		r = 2;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x27b) != 0) {
		r++;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x292) != 0) {
		r++;
	}
	return r;
}
#endif

#if defined(REBREW_SERVER)
int gm_CountHouseUpgradesB(char* house)
{
	int n;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 7343, "gm_CountHouseUpgradesB(): enter", 1);
	n = 2;
	if (gm_QueryEntities(*(int*) (house + 0x5d), 2, 6, 0, 0x274) != 0) {
		n = 3;
	}
	if (gm_QueryEntities(*(int*) (house + 0x5d), 2, 6, 0, 0x27e) != 0) {
		n++;
	}
	if (gm_QueryEntities(*(int*) (house + 0x5d), 2, 6, 0, 0x28e) != 0) {
		n++;
	}
	if (gm_QueryEntities(*(int*) (house + 0x5d), 2, 6, 0, 0x291) != 0) {
		n++;
	}
	return n;
}
#else
/* ADDRESS: GOLDDETL 0x004fb140 */
/* ADDRESS: GOLDDE 0x0050cfd0 */
int gm_GetBuildingSlotCapacity(char* p)
{
	int r;

	r = 2;
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x274) != 0) {
		r = 3;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x27e) != 0) {
		r++;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x28e) != 0) {
		r++;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x291) != 0) {
		r++;
	}
	return r;
}
#endif

#if defined(REBREW_SERVER)
int gm_CountHouseUpgradesC(char* house)
{
	int n;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 7365, "gm_CountHouseUpgradesC(): enter", 1);
	n = 1;
	if (gm_QueryEntities(*(int*) (house + 0x5d), 2, 6, 0, 0x285)) {
		n = 2;
	}
	if (gm_QueryEntities(*(int*) (house + 0x5d), 2, 6, 0, 0x288)) {
		n++;
	}
	return n;
}
#else
/* ADDRESS: GOLDDETL 0x004fb1d0 */
/* ADDRESS: GOLDDE 0x0050d060 */
int gm_GetBuildingBonusTier(BUILDING_RECORD* building)
{
	int n;

	n = 1;
	if (gm_QueryEntities(building->object_list_head.s32, 2, 6, 0, 0x285)) {
		n = 2;
	}
	if (gm_QueryEntities(building->object_list_head.s32, 2, 6, 0, 0x288)) {
		n++;
	}
	return n;
}
#endif

#if defined(REBREW_SERVER)
int gm_CountHouseUpgradesD(char* house)
{
	int n;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\spiel.c", 7381, "gm_CountHouseUpgradesD(): enter", 1);
	n = 4;
	if (gm_QueryEntities(*(int*) (house + 0x5d), 2, 6, 0, 0x284)) {
		n = 7;
	}
	if (gm_QueryEntities(*(int*) (house + 0x5d), 2, 6, 0, 0x289)) {
		n += 3;
	}
	return n;
}
#else
/* ADDRESS: GOLDDETL 0x004fb220 */
/* ADDRESS: GOLDDE 0x0050d0b0 */
int gm_GetBuildingOptionCount(char* building)
{
	int n;

	n = 4;
	if (gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x284)) {
		n = 7;
	}
	if (gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x289)) {
		n += 3;
	}
	return n;
}
#endif

#if !defined(REBREW_SERVER)
/* Client initialised .data tables in exact native spiel.c order
 * (GOLDTL 0x00696540..0x006996f0, 0x31b0 bytes, identical across all four clients).
 * Placed after gm_InitGameData so declaration counts above it stay unchanged. */

/* ADDRESS: GOLDTL 0x00696540 */
/* ADDRESS: GOLD 0x00617810 */
/* ADDRESS: GOLDDETL 0x00640ac0 */
float gm_BuildingOpenHours[4] = {
	8.0f,
	7.0f,
	8.0f,
	9.0f,
};

/* ADDRESS: GOLDTL 0x00696550 */
/* ADDRESS: GOLD 0x00617820 */
/* ADDRESS: GOLDDETL 0x00640ad0 */
float gm_BuildingCloseHours[4] = {
	20.0f,
	21.0f,
	20.0f,
	19.0f,
};

/* ADDRESS: GOLDTL 0x00696560 */
/* ADDRESS: GOLD 0x00617830 */
/* ADDRESS: GOLDDETL 0x00640ae0 */
SeasonKindRecord gm_SeasonKindRecords[10] = {
	{0, 0.0f, 0x1},
	{1, 40.0f, 0x10},
	{2, 15.0f, 0x10},
	{3, 20.0f, 0x10},
	{4, 10.0f, 0x4},
	{5, 0.0f, 0x8},
	{6, 8.0f, 0x8},
	{7, 5.0f, 0x8},
	{8, 3.0f, 0x4},
	{9, 12.0f, 0x10},
};

/* 0x80-byte producer records (0x2a80 bytes). */
#define RATE_1 0x3f800000
#define RATE_1_2 0x3f99999a
#define RATE_1_5 0x3fc00000
#define RATE_2 0x40000000
#define RATE_3 0x40400000
#define RATE_4 0x40800000
#define RATE_5 0x40a00000
#define RATE_6 0x40c00000
#define RATE_7 0x40e00000
#define RATE_8 0x41000000
#define RATE_10 0x41200000
#define RATE_12 0x41400000
#define RATE_13 0x41500000
#define RATE_15 0x41700000
#define RATE_18 0x41900000
#define RATE_20 0x41a00000
#define RATE_25 0x41c80000
#define RATE_26 0x41d00000
#define RATE_28 0x41e00000
#define RATE_30 0x41f00000
#define RATE_38 0x42180000
#define RATE_40 0x42200000
#define RATE_46 0x42380000
#define RATE_50 0x42480000
#define RATE_60 0x42700000

#define ENTRY(kind, rate) kind, rate
#define NO_ENTRY 0, 0
#define PRODUCER(id, rate, field_0c, supply_stock, target, first, second, third, fourth)                               \
	id, 0, rate, field_0c, 0, 0, 0, 0, 0, 0, 0, 0, supply_stock, 0, 0, target, first, second, third, fourth, 0, 0, 0,  \
		0, 0, 0, 0, 0
unsigned int gm_ProducerInitDataTable[2720] = {
	PRODUCER(0x1d4, RATE_5, 0, 15, 0x092, ENTRY(18, RATE_12), ENTRY(21, RATE_12), ENTRY(7, RATE_6), NO_ENTRY),
	PRODUCER(0x155, RATE_6, 0, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x156, RATE_3, 0, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x157, RATE_2, 40, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x158, RATE_1_5, 40, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x159, RATE_1_2, 80, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x15a, RATE_1, 80, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1d5, RATE_20, 0, 15, 0x092, ENTRY(21, 0), ENTRY(14, RATE_6), ENTRY(8, RATE_12), ENTRY(22, RATE_6)),
	PRODUCER(0x15b, RATE_6, 0, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x15c, RATE_3, 0, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x15d, RATE_2, 40, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x15e, RATE_1_5, 40, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x15f, RATE_1_2, 80, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x160, RATE_1, 80, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1d6, RATE_10, 0, 15, 0x093, ENTRY(18, RATE_6), ENTRY(21, RATE_6), ENTRY(20, RATE_6), ENTRY(7, RATE_6)),
	PRODUCER(0x161, RATE_6, 0, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x162, RATE_3, 0, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x163, RATE_2, 40, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x164, RATE_1_5, 40, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x165, RATE_1_2, 80, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x166, RATE_1, 80, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1d7, RATE_20, 0, 15, 0x094, ENTRY(18, RATE_6), ENTRY(21, RATE_6), ENTRY(20, RATE_6), ENTRY(7, RATE_6)),
	PRODUCER(0x16d, RATE_6, 0, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x16e, RATE_3, 0, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x16f, RATE_2, 40, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x170, RATE_1_5, 40, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x171, RATE_1_2, 80, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x172, RATE_1, 80, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1d8, RATE_10, 0, 15, 0x094, ENTRY(18, RATE_7), ENTRY(20, RATE_6), ENTRY(7, RATE_5), ENTRY(14, RATE_6)),
	PRODUCER(0x173, RATE_6, 0, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x174, RATE_3, 0, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x175, RATE_2, 40, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x176, RATE_1_5, 40, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x177, RATE_1_2, 80, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x178, RATE_1, 80, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1d9, RATE_10, 0, 15, 0x093, ENTRY(14, RATE_7), ENTRY(8, RATE_7), ENTRY(22, RATE_7), NO_ENTRY),
	PRODUCER(0x179, RATE_12, 0, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x17a, RATE_6, 0, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x17b, RATE_2, 40, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x17c, RATE_1_5, 40, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x17d, RATE_1_2, 80, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x17e, RATE_1, 80, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1d0, RATE_50, -1, 15, 0x095, ENTRY(18, RATE_26), ENTRY(21, RATE_8), ENTRY(14, RATE_4), ENTRY(8, RATE_6)),
	PRODUCER(0x1d1, RATE_30, 0, 10, 0x095, ENTRY(18, RATE_10), ENTRY(21, RATE_10), NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1d2, RATE_20, 0, 10, 0x095, ENTRY(18, RATE_2), ENTRY(21, RATE_2), ENTRY(20, RATE_8), ENTRY(7, RATE_4)),
	PRODUCER(0x1d3, RATE_20, 0, 10, 0x095, ENTRY(18, RATE_2), ENTRY(20, RATE_2), NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1ca, RATE_20, 0, 20, 0x095, ENTRY(21, RATE_26), ENTRY(7, RATE_38), NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1cb, RATE_15, 0, 20, 0x095, ENTRY(21, RATE_28), ENTRY(7, RATE_26), NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1cc, RATE_20, 0, 20, 0x095, ENTRY(18, RATE_8), ENTRY(21, RATE_20), ENTRY(20, RATE_4), NO_ENTRY),
	PRODUCER(0x1cd, RATE_50, 0, 20, 0x095, ENTRY(20, RATE_18), NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1ce, RATE_40, 0, 20, 0x095, ENTRY(20, RATE_28), ENTRY(8, RATE_2), NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1cf, RATE_25, 0, 20, 0x095, ENTRY(20, RATE_8), NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1da, RATE_50, 0, 15, 0x097, ENTRY(7, RATE_12), NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x167, RATE_6, 0, 0, 0x097, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x168, RATE_3, 0, 0, 0x097, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x169, RATE_2, 40, 0, 0x097, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x16a, RATE_1_5, 40, 0, 0x097, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x16b, RATE_1_2, 80, 0, 0x097, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x16c, RATE_1, 80, 0, 0x097, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1c7, RATE_50, 0, 40, 0x096, ENTRY(14, RATE_13), ENTRY(8, RATE_13), NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1c8, RATE_10, 0, 30, 0x096, ENTRY(22, RATE_46), NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1c9, RATE_10, 0, 30, 0x096, ENTRY(22, RATE_50), NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x2ae, RATE_10, 0, 30, 0x096, ENTRY(32, RATE_60), NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x000, RATE_25, 0, 20, 0x000, ENTRY(0, RATE_8), NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x228, RATE_50, 0, 15, 0x2db, ENTRY(29, RATE_12), NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x229, RATE_6, 0, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x22a, RATE_3, 0, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x22b, RATE_2, 40, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x22c, RATE_1_5, 40, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x22d, RATE_1_2, 80, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x22e, RATE_1, 80, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x2b1, RATE_50, 0, 15, 0x096, ENTRY(32, RATE_12), NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x2b2, RATE_6, 0, 0, 0x096, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x2b3, RATE_3, 0, 0, 0x096, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x2b4, RATE_2, 40, 0, 0x096, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x2b5, RATE_1_5, 40, 0, 0x096, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x2b6, RATE_1_2, 80, 0, 0x096, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x2b7, RATE_1, 80, 0, 0x096, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x296, RATE_50, 0, 15, 0x2db, ENTRY(32, RATE_12), ENTRY(31, RATE_12), NO_ENTRY, NO_ENTRY),
	PRODUCER(0x297, RATE_6, 0, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x298, RATE_3, 0, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x299, RATE_2, 40, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x29a, RATE_1_5, 40, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x29b, RATE_1_2, 80, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x29c, RATE_1, 80, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
};
#undef PRODUCER
#undef NO_ENTRY
#undef ENTRY
#undef RATE_1
#undef RATE_10
#undef RATE_12
#undef RATE_13
#undef RATE_15
#undef RATE_18
#undef RATE_1_2
#undef RATE_1_5
#undef RATE_2
#undef RATE_20
#undef RATE_25
#undef RATE_26
#undef RATE_28
#undef RATE_3
#undef RATE_30
#undef RATE_38
#undef RATE_4
#undef RATE_40
#undef RATE_46
#undef RATE_5
#undef RATE_50
#undef RATE_6
#undef RATE_60
#undef RATE_7
#undef RATE_8

GM_RECIPE_ENTRY gm_RecipeTable[37] = {
	{0x29, {0, 0, 0x1d4, 0x155, 0x156, 0, 0, 0, 0, 0}},
	{0x2a, {0, 0, 0x1d4, 0x155, 0x156, 0x158, 0x157, 0, 0, 0}},
	{0x2b, {0, 0, 0x1d4, 0, 0x155, 0x156, 0x158, 0x157, 0x159, 0x15a}},
	{0x32, {0x1d5, 0, 0, 0x15b, 0x15c, 0, 0, 0, 0, 0}},
	{0x33, {0x1d5, 0, 0x15b, 0x15c, 0x15d, 0x15e, 0, 0, 0, 0}},
	{0x34, {0x1d5, 0, 0x15b, 0x15c, 0x15d, 0x15e, 0x160, 0x15f, 0, 0}},
	{0x21, {0x1d7, 0, 0, 0, 0x16d, 0x16e, 0, 0, 0, 0}},
	{0x22, {0x1d7, 0, 0, 0, 0x16d, 0x16e, 0x16f, 0x170, 0, 0}},
	{0x23, {0x1d7, 0, 0, 0, 0x16d, 0x16e, 0x16f, 0x170, 0x171, 0x172}},
	{0x17, {0x1d8, 0, 0, 0x173, 0x174, 0, 0, 0, 0, 0}},
	{0x18, {0x1d8, 0, 0, 0x173, 0x174, 0x175, 0x177, 0, 0, 0}},
	{0x19, {0x1d8, 0, 0, 0x173, 0x174, 0x175, 0x177, 0x178, 0x176, 0}},
	{0x2f, {0x1d6, 0, 0, 0x161, 0x162, 0, 0, 0, 0, 0}},
	{0x30, {0x1d6, 0, 0, 0x161, 0x162, 0x163, 0x164, 0, 0, 0}},
	{0x31, {0x1d6, 0, 0, 0x161, 0x162, 0x163, 0x164, 0x165, 0x166, 0}},
	{0x35, {0, 0, 0, 0, 0x1d9, 0x179, 0x17a, 0, 0, 0}},
	{0x36, {0, 0, 0, 0x1d9, 0x179, 0x17a, 0x17b, 0x17c, 0, 0}},
	{0x37, {0, 0, 0, 0x1d9, 0x179, 0x17a, 0x17b, 0x17c, 0x17d, 0x17e}},
	{0x14, {0x1da, 0, 0, 0, 0x167, 0x168, 0, 0, 0, 0}},
	{0x15, {0x1da, 0, 0, 0, 0x167, 0x168, 0x169, 0x16a, 0, 0}},
	{0x16, {0x1da, 0, 0, 0, 0x167, 0x168, 0x169, 0x16a, 0x16b, 0x16c}},
	{0x48, {0x228, 0, 0, 0, 0x229, 0x22a, 0, 0, 0, 0}},
	{0x49, {0x228, 0, 0, 0, 0x229, 0x22a, 0x22b, 0x22c, 0, 0}},
	{0x4a, {0x228, 0, 0, 0, 0x229, 0x22a, 0x22b, 0x22c, 0x22d, 0x22e}},
	{0x1f, {0x1cf, 0x1cd, 0x1ce, 0, 0, 0, 0, 0, 0, 0}},
	{0x4b, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
	{0x4c, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
	{0x4d, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
	{0x51, {0x2b1, 0, 0, 0, 0x2b2, 0x2b3, 0, 0, 0, 0}},
	{0x52, {0x2b1, 0, 0, 0, 0x2b2, 0x2b3, 0x2b4, 0x2b5, 0, 0}},
	{0x53, {0x2b1, 0, 0, 0, 0x2b2, 0x2b3, 0x2b4, 0x2b5, 0x2b6, 0x2b7}},
	{0x4e, {0x296, 0x297, 0x298, 0, 0, 0, 0, 0, 0, 0}},
	{0x4f, {0x296, 0x297, 0x298, 0x299, 0x29a, 0, 0, 0, 0, 0}},
	{0x50, {0x296, 0x297, 0x298, 0x299, 0x29a, 0x29b, 0x29c, 0, 0, 0}},
	{0x20, {0x1d0, 0x1d1, 0x1d2, 0x1d3, 0, 0, 0, 0, 0, 0}},
	{0x1e, {0x1ca, 0x1cb, 0x1cc, 0, 0, 0, 0, 0, 0, 0}},
	{0x00, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
};

int gm_NextEntityId = 1;

int cut_NextCutsceneId = 1;

/* Unreferenced 16-byte table shared with the server spiel.c block (GOLDTL 0x0069936c). */
unsigned char g_spiel_byte_table[16] = {
	0x00,
	0x00,
	0x00,
	0x01,
	0x01,
	0x01,
	0x01,
	0x01,
	0x02,
	0x02,
	0x03,
	0x04,
	0x05,
	0x00,
	0x00,
	0x00,
};

unsigned char gm_FilterBuildingType = 0xff;

int gm_FilterBuildingId = -1;

short gm_FilterOwnerSlot = 0x7fff;

short gm_FilterBuildingSlot = 0x7fff;

unsigned char gm_FilterBuildingCategory = 0xff;

int gm_ObjectQueryIdFilter = 0x7fff;

int gm_ObjectQueryOwnerFilter = -1;

unsigned short gm_ObjectQueryTypeFilter = 0xffff;

unsigned char gm_QueryFilterState = 0xff;

/* Keep the byte modifiers readable while initializing the three-word ABI view. */
/* Columns: stat0..stat4 in steps of 21 (0..11 -> 0..231), tier (0..4). */
#define STAT_STEP(n) ((n) * 21)
#define STAT_RECORD(a, b, c, d, e, f)                                                                                  \
	{                                                                                                                  \
		{                                                                                                              \
			(short) (STAT_STEP(a) | (STAT_STEP(b) << 8)), (short) (STAT_STEP(c) | (STAT_STEP(d) << 8)),                \
				(short) (STAT_STEP(e) | ((f) << 8))                                                                    \
		}                                                                                                              \
	}

/* ADDRESS: GOLDTL 0x00699398 */
/* ADDRESS: GOLD 0x0061a668 */
/* ADDRESS: GOLDDETL 0x00643918 */
CharacterStatRecord gm_CharacterStatRecords[95] = {
	STAT_RECORD(0, 0, 0, 0, 0, 0), STAT_RECORD(5, 5, 11, 11, 5, 4), STAT_RECORD(3, 3, 9, 9, 3, 3),
	STAT_RECORD(3, 3, 6, 6, 2, 2), STAT_RECORD(3, 2, 4, 4, 1, 2),   STAT_RECORD(3, 1, 4, 4, 1, 1),
	STAT_RECORD(2, 1, 4, 4, 1, 1), STAT_RECORD(7, 5, 7, 5, 9, 4),   STAT_RECORD(5, 3, 5, 3, 7, 3),
	STAT_RECORD(5, 2, 4, 3, 5, 2), STAT_RECORD(5, 1, 3, 2, 3, 2),   STAT_RECORD(5, 1, 3, 1, 3, 1),
	STAT_RECORD(4, 1, 3, 1, 3, 1), STAT_RECORD(5, 6, 7, 5, 10, 4),  STAT_RECORD(3, 4, 5, 3, 8, 3),
	STAT_RECORD(3, 3, 4, 3, 6, 2), STAT_RECORD(3, 3, 3, 1, 4, 2),   STAT_RECORD(2, 3, 3, 1, 4, 1),
	STAT_RECORD(1, 3, 3, 1, 4, 1), STAT_RECORD(10, 8, 5, 5, 5, 4),  STAT_RECORD(8, 6, 3, 3, 3, 3),
	STAT_RECORD(6, 5, 3, 2, 3, 2), STAT_RECORD(4, 4, 3, 1, 2, 2),   STAT_RECORD(4, 4, 3, 1, 1, 1),
	STAT_RECORD(4, 4, 2, 1, 1, 1), STAT_RECORD(11, 5, 5, 5, 7, 4),  STAT_RECORD(9, 3, 3, 3, 5, 3),
	STAT_RECORD(7, 3, 3, 2, 4, 2), STAT_RECORD(6, 1, 2, 2, 3, 2),   STAT_RECORD(6, 1, 2, 2, 2, 1),
	STAT_RECORD(5, 1, 2, 2, 2, 1), STAT_RECORD(4, 5, 3, 4, 2, 2),   STAT_RECORD(4, 5, 3, 4, 2, 2),
	STAT_RECORD(4, 5, 3, 4, 2, 2), STAT_RECORD(8, 9, 5, 5, 6, 4),   STAT_RECORD(6, 7, 3, 3, 4, 3),
	STAT_RECORD(5, 5, 3, 3, 3, 2), STAT_RECORD(4, 5, 2, 1, 2, 2),   STAT_RECORD(4, 5, 1, 1, 2, 1),
	STAT_RECORD(4, 4, 1, 1, 2, 1), STAT_RECORD(5, 5, 8, 10, 5, 4),  STAT_RECORD(3, 3, 6, 8, 3, 3),
	STAT_RECORD(3, 3, 5, 6, 2, 2), STAT_RECORD(2, 1, 4, 6, 1, 2),   STAT_RECORD(2, 1, 4, 5, 1, 1),
	STAT_RECORD(2, 1, 4, 4, 1, 1), STAT_RECORD(8, 10, 5, 5, 5, 4),  STAT_RECORD(6, 8, 3, 3, 3, 3),
	STAT_RECORD(5, 6, 3, 3, 2, 2), STAT_RECORD(4, 6, 2, 1, 1, 2),   STAT_RECORD(4, 6, 1, 1, 1, 1),
	STAT_RECORD(4, 5, 1, 1, 1, 1), STAT_RECORD(5, 5, 8, 10, 5, 4),  STAT_RECORD(3, 3, 6, 8, 3, 3),
	STAT_RECORD(3, 3, 5, 6, 2, 2), STAT_RECORD(3, 1, 5, 4, 1, 2),   STAT_RECORD(2, 1, 5, 4, 1, 1),
	STAT_RECORD(2, 1, 4, 4, 1, 1), STAT_RECORD(8, 10, 5, 5, 5, 4),  STAT_RECORD(6, 8, 3, 3, 3, 3),
	STAT_RECORD(5, 6, 3, 3, 2, 2), STAT_RECORD(4, 6, 2, 1, 1, 2),   STAT_RECORD(4, 6, 1, 1, 1, 1),
	STAT_RECORD(4, 5, 1, 1, 1, 1), STAT_RECORD(8, 10, 5, 5, 5, 4),  STAT_RECORD(6, 8, 3, 3, 3, 3),
	STAT_RECORD(5, 6, 3, 3, 2, 2), STAT_RECORD(4, 6, 2, 1, 1, 2),   STAT_RECORD(4, 6, 1, 1, 1, 1),
	STAT_RECORD(4, 5, 1, 1, 1, 1), STAT_RECORD(9, 8, 5, 5, 6, 4),   STAT_RECORD(7, 6, 3, 3, 4, 3),
	STAT_RECORD(5, 5, 3, 2, 4, 2), STAT_RECORD(4, 5, 2, 1, 2, 2),   STAT_RECORD(4, 4, 2, 1, 2, 1),
	STAT_RECORD(4, 4, 1, 1, 2, 1), STAT_RECORD(7, 7, 9, 5, 5, 4),   STAT_RECORD(5, 5, 7, 3, 3, 3),
	STAT_RECORD(4, 4, 5, 2, 3, 2), STAT_RECORD(3, 4, 4, 1, 1, 2),   STAT_RECORD(3, 3, 4, 1, 1, 1),
	STAT_RECORD(3, 3, 4, 1, 1, 1), STAT_RECORD(0, 0, 0, 0, 0, 1),   STAT_RECORD(9, 7, 7, 5, 5, 4),
	STAT_RECORD(7, 5, 5, 3, 3, 3), STAT_RECORD(5, 4, 4, 2, 3, 2),   STAT_RECORD(4, 3, 3, 1, 1, 2),
	STAT_RECORD(4, 3, 3, 1, 1, 1), STAT_RECORD(4, 3, 3, 1, 1, 1),   STAT_RECORD(8, 9, 5, 5, 6, 4),
	STAT_RECORD(6, 7, 3, 3, 4, 3), STAT_RECORD(5, 5, 3, 2, 4, 2),   STAT_RECORD(5, 4, 2, 1, 2, 2),
	STAT_RECORD(4, 4, 2, 1, 2, 1), STAT_RECORD(4, 4, 1, 1, 2, 1),
};

/* ADDRESS: GOLDTL 0x006995d8 */
/* ADDRESS: GOLD 0x0061a8a8 */
/* ADDRESS: GOLDDETL 0x00643b58 */
CharacterStatRecord gm_CategoryStatTemplates[35] = {
	STAT_RECORD(0, 0, 0, 0, 0, 0), STAT_RECORD(2, 0, 6, 6, 1, 0), STAT_RECORD(1, 0, 4, 4, 0, 0),
	STAT_RECORD(4, 4, 0, 0, 4, 0), STAT_RECORD(1, 2, 0, 0, 2, 0), STAT_RECORD(4, 4, 1, 1, 2, 0),
	STAT_RECORD(2, 2, 0, 0, 1, 0), STAT_RECORD(4, 4, 1, 1, 2, 0), STAT_RECORD(2, 2, 0, 0, 1, 0),
	STAT_RECORD(4, 4, 1, 1, 2, 0), STAT_RECORD(2, 2, 0, 0, 1, 0), STAT_RECORD(2, 2, 0, 0, 1, 0),
	STAT_RECORD(2, 2, 0, 0, 1, 0), STAT_RECORD(4, 4, 1, 1, 2, 0), STAT_RECORD(2, 2, 0, 0, 1, 0),
	STAT_RECORD(2, 0, 6, 6, 1, 0), STAT_RECORD(1, 0, 4, 4, 0, 0), STAT_RECORD(4, 4, 1, 1, 2, 0),
	STAT_RECORD(2, 2, 0, 0, 1, 0), STAT_RECORD(2, 0, 6, 6, 1, 0), STAT_RECORD(1, 0, 4, 4, 0, 0),
	STAT_RECORD(4, 4, 1, 1, 2, 0), STAT_RECORD(2, 2, 0, 0, 1, 0), STAT_RECORD(4, 4, 1, 1, 2, 0),
	STAT_RECORD(2, 2, 0, 0, 1, 0), STAT_RECORD(4, 4, 1, 1, 2, 0), STAT_RECORD(2, 2, 0, 0, 1, 0),
	STAT_RECORD(4, 4, 1, 1, 2, 0), STAT_RECORD(4, 4, 1, 1, 2, 0), STAT_RECORD(2, 2, 0, 0, 1, 0),
	STAT_RECORD(4, 4, 1, 1, 2, 0), STAT_RECORD(2, 2, 0, 0, 1, 0), STAT_RECORD(4, 4, 1, 1, 2, 0),
	STAT_RECORD(0, 0, 0, 0, 0, 0), STAT_RECORD(0, 0, 0, 0, 0, 0),
};

#undef STAT_RECORD
#undef STAT_STEP

/* Groschen per unit of the currency objects, object type 61 first. */
/* ADDRESS: GOLDTL 0x006996b0 */
/* ADDRESS: GOLD 0x0061a980 */
/* ADDRESS: GOLDDETL 0x00643c30 */
int gm_CurrencyUnitValues[16] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32};
#endif /* !REBREW_SERVER */

#if !defined(REBREW_SERVER)
pos14_7f4c00 gm_ClockTimestampNow;
int d2_DepGraphPanel;
unsigned short d2_DependencyTierOffsets[64];
SPIEL_ACTORSLOTS spiel_ActorSlots;
int d2_DepTreeCount;
SPIEL_MARKETCOREAREA spiel_MarketCoreArea;
GM_QUERYBASEREGISTRY gm_QueryBaseRegistry;
int gm_SellerTotal;
GM_TOWNBASEBLOCK gm_TownBaseBlock;
GM_TRADECOREDATA gm_TradeCoreData;
SPIEL_DIPLOMACYRECORDS spiel_DiplomacyRecords;
SPIEL_BUILDINGSTATEDATA spiel_BuildingStateData;
SPIEL_DIPLOMACYDELTASTORE spiel_DiplomacyDeltaStore;
#endif
