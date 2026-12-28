/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Units/units_storage.h"
#include "Units/d3/d3_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/windows/windows_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include <math.h>
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include <stdio.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d3/d3_scene_visit.h"
#include "Develop/DieGildeAddOn/game/hourly_weather.h"
#include "Develop/Units/d3/client_scene_transform.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/event_deal.h"
#include "Develop/DieGildeAddOn/game/gm_slot_table_kind.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/plant_record.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h" /* NOLINT(readability-duplicate-include): declares OBJECT_PROTOTYPE for the native build. */
#include "Develop/DieGildeAddOn/game/plant_info.h"
#include "Develop/DieGildeAddOn/game/season_slots.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/Units/vfs/txt_text_entries.h"
#include "Develop/DieGildeAddOn/game/cutscene_record.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/DieGildeAddOn/game/client_game_tables.h"
#include <windows.h>
#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/route_point.h"
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */

char he_RumorMessageOrder[104];

/* Hoisted file-local externs (header declarations for GOLDTL/GOLDDETL omit the REBREW_GOLD globals). */
extern char d2_UiActionModalActive;
#if defined(REBREW_GOLD)
extern int gm_AllEntitiesControllable;
extern char gm_InWorldHud;
#endif

void* he_TradeCartSearchList = 0;

/* Unified declarations for consolidated he_*.c sections */
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void* cut_FindCutsceneById(int);
int d2_CreateActionPopupSlot(void*, int, int, void*, int);
int d2_SetForm(int, int);
int d3snd_QueueSound(int, int, void*, int, int);
int evt_CallScriptFunction(void*, int, ...);
void* evt_FindScriptById(int);
int evt_RequestScriptExit(void*);
extern int tp_d2_ActiveHudSlot;
void* ch_CreateAction(void*, int, ...);
int ch_IsEntityNearBuildingDoor(void*, void*);
int ch_StartMovement(int, int, int, void*, int, void*);
int cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);
int cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, void*);
int cm_AppendPacketFieldValue(unsigned char, unsigned char, short, void*);
int cm_EnqueueStagedPacket(void*);
void* cm_GetCommandResult(int);
int cm_GetCommandStatus(int);
void cm_RequestChangeBits(int, int, int, int, int);
void cm_RequestCopyEntityData(int, int, int, int);
void cm_RequestKillSpieler(int, int);
void cm_RequestMoveCredits(int, int, char, int);
int cm_RequestMoveObjekt(int, int, int);
void cm_RequestSysMessage(int, void*);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void gm_AddTime(void*, int, int, int);
int gm_CalculateGebaeudeValue(void*, int);
int gm_CheckEntityType(void*);
int gm_CompareGameTime(void*, void*);
int gm_ConvertUnitsToAmount(int, unsigned char);
int gm_EvalEntityInventoryValue(void*, int*);
void* gm_FindBuildingOwner(int);
void* gm_FindBuildingPrimarySlot(void*);
void* gm_FindNextFilteredEntity(void);
void* gm_FindRecordById(int);
void gm_GenerateShuffledIndices(unsigned char, void*);
int gm_GetBuildingTechEffect(void*, int, int);
void* gm_GetChainNodeAtIndex(int, int);
int gm_GetElapsedMinutes(void*, void*);
int gm_GetEntityRelation(int, int);
float gm_GetHireWage(void*, int, int, int);
int gm_GetMsgField(void*, void*);
int gm_GetSeason(void*);
float gm_GetSeasonPrice(int, unsigned char);
int gm_GetSeasonTreasury(void*, char);
int gm_HasActiveSpecialObject(void*, int);
int gm_IsEntityAtBuilding(void*, void*);
int gm_IsWarehouse(void*);
void* gm_LookupEntityRecordById(int);
void gm_ModifyHealth(int, int);
void* gm_NextEntityQueryMatch(void);
void* gm_QueryEntities(int, int, ...);
float gm_RandomFloat01(void);
unsigned short gm_RandomMod(unsigned short);
int gm_ResolveEntityById(void**, void**, void**, int);
void* gm_SearchTable67(int);
void* gm_SetupEntityQuery(void*);
void* gm_StartFilteredEntitySearch(int, ...);
int gm_TryRecordCrime(int, int, int, int, int);
void he_FreeAction(void*);
int he_MessageBoxQuickjump(int, int, void*, int, int, int, int, void*, void*);
int he_PostEntityMessage(int, int, void*, unsigned char, int, void*);
void* he_StartHandlungSearch(int, ...);
void* he_fn_Handlung(void);
int init_AllocateGebaeudeSceneSlot(void*);
int io_AppendText(void*, ...);
void io_FormatTextBuffer(void*, int, ...);
int d3_SelectSceneContext(int, int);
void* plt_FindRecordById(void*, int);
void sb_PlayVoice(int, char*, int, int, int, int, int);
void* sb_PrepareVoice(int, void*);

/* --- he_EventShutdownPostFreeNoop.c --- */
#if !defined(REBREW_GOLD) || defined(REBREW_GOLDDE)
/* ADDRESS: GOLDTL 0x0055bc30 */
int he_EventShutdownPostFreeNoop(void)
{
	return 0;
}
#endif

/* --- he_ClearEntityActions.c --- */
/* SIZE 0x1 */
struct bits {
	unsigned char a : 1;
	unsigned char b : 1;
	unsigned char rest : 6;
};

/* ADDRESS: GOLDDETL 0x00541ee0 */
/* ADDRESS: GOLDDE 0x005538b0 */
void he_ClearEntityActions(char* h)
{
	char* e;

	if (h == 0 || *(unsigned short*) h == 0xffff) {
		return;
	}
	for (e = he_StartHandlungSearch(1, 0, 0x41); e != 0; e = he_fn_Handlung()) {
		if ((((struct bits*) (e + 0x78))->a || ((struct bits*) (e + 0x78))->b)) {
			if (((HE_ACTION_RECORD*) e)->f_ac.s32 == *(int*) (h + 4)) {
				gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0);
				he_AbortActionIfFlag2(e);
			}
			else if (((HE_ACTION_RECORD*) e)->f_b0 == *(int*) (h + 4)) {
				gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
				he_AbortActionIfFlag2(e);
			}
		}
	}
	for (e = he_StartHandlungSearch(1, 0, 0x6f); e != 0; e = he_fn_Handlung()) {
		if ((((struct bits*) (e + 0x78))->a || ((struct bits*) (e + 0x78))->b)) {
			if (((HE_ACTION_RECORD*) e)->f_ac.s32 == *(int*) (h + 4)) {
				gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0);
				he_AbortActionIfFlag2(e);
			}
			else if (((HE_ACTION_RECORD*) e)->f_b0 == *(int*) (h + 4)) {
				gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
				he_AbortActionIfFlag2(e);
			}
		}
	}
	for (e = he_StartHandlungSearch(1, 0, 0x45); e != 0; e = he_fn_Handlung()) {
		if ((((struct bits*) (e + 0x78))->a || ((struct bits*) (e + 0x78))->b)) {
			if (((HE_ACTION_RECORD*) e)->f_ac.s32 == *(int*) (h + 4)) {
				gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0);
				he_AbortActionIfFlag2(e);
			}
			else if (((HE_ACTION_RECORD*) e)->f_b0 == *(int*) (h + 4)) {
				gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
				he_AbortActionIfFlag2(e);
			}
		}
	}
	for (e = he_StartHandlungSearch(1, 0, 0x2c); e != 0; e = he_fn_Handlung()) {
		if ((((struct bits*) (e + 0x78))->a || ((struct bits*) (e + 0x78))->b)) {
			if (((HE_ACTION_RECORD*) e)->f_ac.s32 == *(int*) (h + 4) ||
				((HE_ACTION_RECORD*) e)->f_b4.s32 == *(int*) (h + 4) ||
				((HE_ACTION_RECORD*) e)->f_c0 == *(int*) (h + 4)) {
				cm_RequestUpdateStraftatState(
					((HE_ACTION_RECORD*) e)->f_ac.s32,
					((HE_ACTION_RECORD*) e)->f_b0,
					((HE_ACTION_RECORD*) e)->serial,
					0
				);
				he_AbortActionIfFlag2(e);
			}
			else if (((HE_ACTION_RECORD*) e)->f_b0 == *(int*) (h + 4)) {
				he_AbortActionIfFlag2(e);
			}
		}
	}
	for (e = he_StartHandlungSearch(1, 0, 0x47); e != 0; e = he_fn_Handlung()) {
		if ((((struct bits*) (e + 0x78))->a || ((struct bits*) (e + 0x78))->b) &&
			(((HE_ACTION_RECORD*) e)->f_ac.s32 == *(int*) (h + 4) ||
			 ((HE_ACTION_RECORD*) e)->f_b0 == *(int*) (h + 4))) {
			he_AbortActionIfFlag2(e);
		}
	}
	for (e = he_StartHandlungSearch(1, 0, 0x5e); e != 0; e = he_fn_Handlung()) {
		if ((((struct bits*) (e + 0x78))->a || ((struct bits*) (e + 0x78))->b) &&
			((HE_ACTION_RECORD*) e)->f_ac.s32 == *(int*) (h + 4)) {
			he_AbortActionIfFlag2(e);
		}
	}
	for (e = he_StartHandlungSearch(1, 0, 0x5f); e != 0; e = he_fn_Handlung()) {
		if ((((struct bits*) (e + 0x78))->a || ((struct bits*) (e + 0x78))->b) &&
			((HE_ACTION_RECORD*) e)->f_ac.s32 == *(int*) (h + 4)) {
			he_AbortActionIfFlag2(e);
		}
	}
}

/* --- he_DetectNearbyPatrolAction.c --- */

/* SIZE 0x10 */
struct search {
	char* who;
	float range;
	char* house;
	char* found;
};

void cm_SendCancelCharacterActions(int);

/* ADDRESS: GOLDDETL 0x00542110 */
/* ADDRESS: GOLDDE 0x00553ae0 */
int he_DetectNearbyPatrolAction(struct search* query)
{
	char* found;
	ENTITY_SLOT* guard;
	char* patrol;
	char* who_pos;
	char* guard_pos;
	float dx;
	float dy;
	float dz;
	int j;

	found = 0;
	guard = 0;
	if (query->who == 0 || *(char**) (query->who + 0x61) == 0) {
		return 0;
	}
	for (patrol = he_StartHandlungSearch(1, 0, 0x43); patrol != 0; patrol = he_fn_Handlung()) {
		if (found != 0) {
			break;
		}
		if (((HE_ACTION_RECORD*) patrol)->f_d4 != -1 ||
			((HE_ACTION_RECORD*) patrol)->owner == *(int*) (query->house + 0xc)) {
			continue;
		}
		for (j = 0; j < 4; j++) {
			if (((int*) (patrol + 0xc4))[j] != -1 &&
				(guard = (ENTITY_SLOT*) gm_LookupEntityRecordById(((int*) (patrol + 0xc4))[j])) != 0) {
				who_pos = *(char**) (query->who + 0x61);
				guard_pos = *(char**) (guard->character_instance.p + 0x34);
				dx = *(float*) (who_pos + 0x4c) - *(float*) (guard_pos + 0x4c);
				dy = *(float*) (who_pos + 0x50) - *(float*) (guard_pos + 0x50);
				dz = *(float*) (who_pos + 0x54) - *(float*) (guard_pos + 0x54);
				if ((float) sqrt(dz * dz + dy * dy + dx * dx) < query->range) {
					found = patrol;
					break;
				}
			}
		}
	}
	if (found == 0) {
		return 0;
	}
	query->found = found;
	for (j = 0; j < 4; j++) {
		if (((int*) (found + 0xc4))[j] != -1 && gm_LookupEntityRecordById(((int*) (found + 0xc4))[j]) != 0) {
			cm_SendCancelCharacterActions(((int*) (found + 0xc4))[j]);
			if (guard->entity_id.s32 == ((int*) (found + 0xc4))[j]) {
				cm_RequestPlayAnimation(((int*) (found + 0xc4))[j], (int) "gestik/herranwinken", 2);
			}
			ch_StartMovement(((int*) (found + 0xc4))[j], *(int*) (query->who + 1), -1, 0, 1, "Detected");
			((void (*)(int, int, int))
				 cm_RequestPlayAnimation)(((int*) (found + 0xc4))[j], (int) "gestik/abfaellig", gm_RandomMod(2) + 1);
		}
	}
	((HE_ACTION_RECORD*) found)->f_d4 = *(int*) (query->house + 4);
	*(pos14_7f4c00*) (found + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (found + 0x52), 0, 8, 0);
	((int (*)(int, unsigned char*)) cm_SendSetHE)(0x400, found);
	return 1;
}

/* --- he_HasNoActiveAction0x62.c --- */

/* ADDRESS: GOLDDETL 0x005422f0 */
/* ADDRESS: GOLDDE 0x00553cc0 */
int he_HasNoActiveAction0x62(char* a)
{
	HE_ACTION_RECORD* r;

	if (a != 0) {
		for (r = he_StartHandlungSearch(1, 0, 0x62); r != 0; r = he_fn_Handlung()) {
			if (r->f_b0 == *(int*) (a + 1) && r->f_b8 == 1) {
				return 0;
			}
		}
	}
	return 1;
}

/* --- he_HasNoActiveAction0x2e.c --- */

/* ADDRESS: GOLDDETL 0x00542340 */
/* ADDRESS: GOLDDE 0x00553d10 */
int he_HasNoActiveAction0x2e(char* a, char* b)
{
	HE_ACTION_RECORD* r;

	for (r = he_StartHandlungSearch(1, 0, 0x2e); r != 0; r = he_fn_Handlung()) {
		if (*(int*) (b + 4) == r->f_ac.s32 && r->f_b0 == *(int*) (a + 4)) {
			return 0;
		}
	}
	return 1;
}

/* --- he_HasNoActiveEvent04b.c --- */

/* ADDRESS: GOLDDETL 0x00542390 */
/* ADDRESS: GOLDDE 0x00553d60 */
int he_HasNoActiveEvent04b(char* a, char* b)
{
	HE_ACTION_RECORD* r;

	for (r = he_StartHandlungSearch(1, 0, 0x4b); r != 0; r = he_fn_Handlung()) {
		if (*(int*) (b + 4) == r->f_b0 && *(int*) (a + 4) == r->f_ac.s32) {
			return 0;
		}
	}
	return 1;
}

/* --- he_CountEntityActions.c --- */

/* ADDRESS: GOLDDETL 0x005423e0 */
/* ADDRESS: GOLDDE 0x00553db0 */
int he_CountEntityActions(unsigned short* e, char* b, int* out)
{
	int n;
	HE_ACTION_RECORD* r;

	n = 0;
	r = he_StartHandlungSearch(2, 2, *e, n, 0x35);
	while (r != 0) {
		if (*(int*) (b + 4) == r->f_bc) {
			return 0;
		}
		r = he_fn_Handlung();
		n++;
	}
	if (out != 0) {
		*out = n;
	}
	return 1;
}

/* --- he_HasNoActiveBuildingAction0x18.c --- */

int he_HasNoActiveBuildingAction0x18(unsigned short* e, char* b)
{
	HE_ACTION_RECORD* r;

	for (r = he_StartHandlungSearch(2, 2, *e, 0, 0x18); r != 0; r = he_fn_Handlung()) {
		if (*(int*) (b + 4) == r->f_c4.s32) {
			return 0;
		}
	}
	return 1;
}

/* --- he_StartUpgradeDummy.c --- */

/* ADDRESS: GOLDDETL 0x00542440 */
/* ADDRESS: GOLDDE 0x00553e10 */
void he_StartUpgradeDummy(char* o)
{
	char* t;

	t = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) (o + 0xac)]);
	*(pos14_7f4c00*) (o + 0x52) = gm_ClockTimestampNow;
	if (gm_AllEntitiesControllable != 0) {
		gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 0, 1);
	}
	else {
		gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, *(int*) &((OBJECT_PROTOTYPE*) t)->value_022, 0);
	}
}

/* --- he_RunUpgradeDummy.c --- */

typedef struct StateProto {
	unsigned char kind;
	unsigned char rest[0x24c];
} StateProto;
typedef struct Msg55c270 {
	char pad0[4];
	unsigned char kind;
	char pad05[3];
	int x8;
	int xc;
	char pad10[0x36 - 0x10];
	unsigned char b36;
	char pad37[0x58 - 0x37];
	int x58;
	char pad5c[0xf8 - 0x5c];
} Msg55c270;

typedef struct Req55c270 {
	int id;
	int x4;
	char pad8[0x74];
} Req55c270;

extern void cm_SendCopyEntityData(char*);

/* Handles the follow-up action state of an entity: it looks the action record
 * up, reports it to the action handler and advances the entity's queue. */
#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x0055c270 */
/* ADDRESS: GOLDDETL 0x005424c0 */
/* ADDRESS: GOLDDE 0x00553e90 */
void he_RunUpgradeDummy(char* o)
{
	unsigned char* rec;
	BUILDING_RECORD* e;
	unsigned char* src;
	unsigned char* p;
	unsigned char* h;
	int kind;
	void* fill_dst;
	int fill_count;
	char buf[0x400];

	switch (((HE_ACTION_RECORD*) o)->action_state) {
	case 0:
		((HE_ACTION_RECORD*) o)->action_state = 1;
		break;
	case 1:
		if (gm_CompareGameTime(o + 0x52, (char*) ((int) &gm_ClockTimestampNow)) < 0) {
			e = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) o)->f_10);
			if (e == 0) {
				he_FreeAction(o);
				return;
			}
			h = gm_QueryEntities(e->object_list_head.s32, 1, 1, ((HE_ACTION_RECORD*) o)->f_b0);
			((HE_ACTION_RECORD*) o)->f_b4.s32 = cm_SendSellObjekt(
				((HE_ACTION_RECORD*) o)->f_b0,
				-1,
				((HE_ACTION_RECORD*) o)->f_ac.u16,
				1,
				*(char*) &gm_ActiveTownIndex,
				0
			);
			(((HE_ACTION_RECORD*) o)->action_state)++;
		}
		break;
	case 2:
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) o)->f_b4.s32) == 0) {
			break;
		}
		rec = (unsigned char*) cm_GetCommandResult(((HE_ACTION_RECORD*) o)->f_b4.s32);
		e = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) o)->f_10);
		if (e == 0 || rec == 0) {
			he_FreeAction(o);
			return;
		}
		if (*(unsigned short*) rec == 0x1f9) {
			gv_RequestActivateSection(
				(char*) &((ENTITY_RECORD*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)))[e->slot_index.u16],
				(char*) e,
				1
			);
		}
		else if (*(unsigned short*) rec == 0x1fd) {
			gv_RequestActivateSection(
				(char*) &((ENTITY_RECORD*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)))[e->slot_index.u16],
				(char*) e,
				2
			);
		}
		else if (*(unsigned short*) rec == 0x201) {
			gv_RequestActivateSection(
				(char*) &((ENTITY_RECORD*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)))[e->slot_index.u16],
				(char*) e,
				3
			);
		}
		else if (*(unsigned short*) rec == 0x12d) {
			Msg55c270 msg;
			fill_dst = &msg;
			fill_count = sizeof(msg);
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (fill_dst);
				int fill_len_ = (int) (fill_count);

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
			__asm {
                mov edi, fill_dst     ; edi = destination
                mov ebx, fill_count   ; ebx = byte count
                xor eax, eax          ; fill value 0
                lea ecx, [edi+edi*2]  ; ecx = 3 * destination
                and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
                sub ebx, ecx          ; bytes left after the head
                jle short L_fill_tail ; too short for the aligned path: do it all bytewise
                rep stosb             ; fill one byte at a time
                mov ecx, ebx          ; ecx = bytes after the head
                and ebx, 3            ; ebx = tail bytes
                shr ecx, 2            ; ecx = whole dwords
                rep stosd             ; fill four bytes at a time
            L_fill_tail:
                add ecx, ebx          ; ecx = remaining bytes
                rep stosb             ; fill one byte at a time
			}
#endif
			msg.kind = 0x2a;
			msg.x8 = *(int*) (gm_CityEntity + 4);
			msg.xc = e->entity_id.s32;
			msg.b36 = 2;
			msg.x58 = e->entity_id.s32;
			cm_SendCopyEntityData((char*) &msg);
		}
		if (*(char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[e->slot_index.u16]
				 .entity_type == 6) {
			char tmp[0x80];
			char name[0x80];

			h = gm_QueryEntities(e->object_list_head.s32, 1, 1, ((HE_ACTION_RECORD*) o)->f_b0);
			src = (unsigned char*) (lpObjektePROT + ((HE_ACTION_RECORD*) o)->f_ac.u16 * 0x41);
			if (h != 0 && ((OBJECT_INSTANCE*) h)->type.u16 != 0xfd) {
				kind = 0x606;
				if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[e->type.u8].category != 6) {
					p = (unsigned char*) gm_FindBuildingOwner((int) e);
					if (p != 0 && p[2] == 1 && (p[0x1b4] & 1) != 0 && ((HE_ACTION_RECORD*) o)->f_b8 != 0) {
						kind = 0x60b;
					}
				}
				strcpy(tmp, (char*) src + 1);
				strupr(tmp);
				sprintf(name, "ob_%s", tmp);
				io_FormatTextBuffer(buf, 0x1c2b, e, ((HE_ACTION_RECORD*) o)->f_ac.u16 * 2 + TXT_OBJEKT_NAMES);
				he_MessageBoxQuickjump(
					*&((ENTITY_RECORD*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)))[e->slot_index.u16]
						  .entity_id,
					((HE_ACTION_RECORD*) o)->f_10,
					buf,
					0,
					kind,
					e->entity_id.s32,
					((HE_ACTION_RECORD*) o)->f_b0,
					name,
					"_NACHRICHTEN_HS_53"
				);
			}
			else {
				kind = 0x606;
				if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[e->type.u8].category != 6) {
					p = (unsigned char*) gm_FindBuildingOwner((int) e);
					if (p != 0 && p[2] == 1 && (p[0x1b4] & 1) != 0 && ((HE_ACTION_RECORD*) o)->f_b8 != 0) {
						kind = 0x60b;
					}
				}
				io_FormatTextBuffer(buf, 0x1c2d, e, ((HE_ACTION_RECORD*) o)->f_ac.u16 * 2 + TXT_OBJEKT_NAMES);
				he_MessageBoxQuickjump(
					*&((ENTITY_RECORD*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)))[e->slot_index.u16]
						  .entity_id,
					((HE_ACTION_RECORD*) o)->f_10,
					buf,
					0,
					kind,
					e->entity_id.s32,
					-1,
					0,
					"_NACHRICHTEN_HS_54"
				);
			}
			rec[0x13] |= 0xa0;
		}
		{
			Req55c270 m;

			h = gm_QueryEntities(e->object_list_head.s32, 1, 1, ((HE_ACTION_RECORD*) o)->f_b0);
			*(pos14_7f4c00*) &m = gm_ClockTimestampNow;
			gm_AddTime((pos14_7f4c00*) &m, 0, 0, 1);
			m.id = e->entity_id.s32;
			m.x4 = ((OBJECT_INSTANCE*) h)->entity_id.s32;
			cm_RequestSysMessage(4, &m);
		}
		he_FreeAction(o);
		return;
	}
}
#pragma optimize("", on)

/* --- he_StartHireWorkerJob.c --- */

/* ADDRESS: GOLDTL 0x0055c700 */
void he_StartHireWorkerJob(char* object)
{
	*(pos14_7f4c00*) (object + 0x52) = *(pos14_7f4c00*) (object + 0x44);
	gm_AddTime(object + 0x52, 0, 0xf, 0);
}

/* --- he_RunHireWorkerJob.c --- */
#if defined(REBREW_GOLDDETL)
typedef struct {
	short w[7];
} HE_12_Rec14;
/* SIZE 0xe */

/* ADDRESS: GOLDDETL 0x00542950 */
void he_InitAction0x07Kugel(char* e)
{
	*(HE_12_Rec14*) (e + 0x52) = *(HE_12_Rec14*) (e + 0x44);
	gm_AddTime(e + 0x52, 0, 0xf, 0);
}
#endif

/* Resident-capacity message job.  A four-state machine: wait for the clock,
   book the move-in, wait for the booking to be accepted, then take one
   resident out of the house counters and report the result. */

int gm_AccumulateTyped2(char*);
int cm_RequestAssignWorker(int player, char assignment_flag, int role_id, int worker_kind);

/* ADDRESS: GOLD 0x00554570 */
/* ADDRESS: GOLDTL 0x0055c740 */
/* ADDRESS: GOLDDETL 0x00542990 */
/* ADDRESS: GOLDDE 0x00554320 */
void he_RunHireWorkerJob(char* ctx)
{
	char text[0x400];
	BUILDING_RECORD* rec;
	char* ent;
	char* h;
	ENTITY_SLOT* obj;
	unsigned short bank;
	unsigned char kind;
	int state;
	int ver;
	int i;
	int tmp;
	pos14_7f4c00* tp;

	state = ((HE_ACTION_RECORD*) ctx)->action_state;
	switch (state) {
	case 0:
		((HE_ACTION_RECORD*) ctx)->action_state = state + 1;
		return;
	case 1:
		if (gm_CompareGameTime(ctx + 0x52, &gm_ClockTimestampNow) >= 0) {
			return;
		}
		rec = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ctx)->f_10);
		if (rec == 0) {
			break;
		}
		state = rec->slot_index.u16;
		ent = (char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[state];
		ver = gm_GetHireWage((unsigned char*) ent, rec->type.u8, -1, 1);
		if (ver > gm_AccumulateTyped2(
					  (char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[rec->slot_index.u16]
				  )) {
			io_FormatTextBuffer(text, 0x1a40, rec);
			he_MessageBoxQuickjump(
				((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[rec->slot_index.u16].entity_id,
				((HE_ACTION_RECORD*) ctx)->f_10,
				text,
				0,
				0x5f2,
				rec->entity_id.s32,
				((HE_ACTION_RECORD*) ctx)->f_e0,
				0,
				0
			);
			he_FreeAction(ctx);
			return;
		}
		for (ver = 0; ver < 0xc; ver++) {
			if (*(int*) (ctx + 0xb0 + ver * 4) > 0) {
				((HE_ACTION_RECORD*) ctx)->f_e4 =
					cm_RequestAssignWorker((int) rec, 0, ((HE_ACTION_RECORD*) ctx)->f_ac.u8[0], 0);
				break;
			}
		}
		if (ver >= 0xc) {
			break;
		}
		*(pos14_7f4c00*) (ctx + 0x52) = gm_ClockTimestampNow;

		gm_AddTime(ctx + 0x52, 0, 0, 1);
		((HE_ACTION_RECORD*) ctx)->action_state = ((HE_ACTION_RECORD*) ctx)->action_state + 1;
		return;
	case 2:
		ver = ((HE_ACTION_RECORD*) ctx)->f_e4;
		if (ver == -1) {
			return;
		}
		if (!cm_GetCommandStatus(ver)) {
			return;
		}
		ent = cm_GetCommandResult(((HE_ACTION_RECORD*) ctx)->f_e4);
		if (ent == 0) {
			he_PostEntityMessage(
				((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) ctx)->house]
					.entity_id,
				-1,
				"$2AEinwohnerlimit erreicht!",
				0,
				0x5f2,
				0
			);
			he_FreeAction(ctx);
			return;
		}
		((HE_ACTION_RECORD*) ctx)->f_e8 = *(int*) (ent + 4);
		rec = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ctx)->f_10);
		if (rec == 0) {
			break;
		}
		if (((HE_ACTION_RECORD*) ctx)->f_e0 == -1) {
			h = gm_FindBuildingPrimarySlot((char*) rec);
			if (h != 0) {
				((HE_ACTION_RECORD*) ctx)->f_e0 = *(int*) (h + 2);
			}
		}
		cm_RequestChrMoveToUniverse(
			((HE_ACTION_RECORD*) ctx)->f_e8,
			((HE_ACTION_RECORD*) ctx)->f_10,
			((HE_ACTION_RECORD*) ctx)->f_e0,
			"dummy_EINGANG"
		);
		((HE_ACTION_RECORD*) ctx)->action_state = 3;
		*(pos14_7f4c00*) (ctx + 0x52) = gm_ClockTimestampNow;

		gm_AddTime(ctx + 0x52, 0, 0, 1);
		return;
	case 3:
		rec = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ctx)->f_10);
		if (rec == 0) {
			break;
		}
		obj = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) ctx)->f_e8);
		for (i = 0; i < 0xc; i++) {
			if (obj == 0 || *(int*) (ctx + 0xb0 + i * 4) <= 0) {
				continue;
			}
			state = rec->slot_index.u16;
			ent = (char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[state];
			ver = gm_GetHireWage((unsigned char*) ent, rec->type.u8, -1, 1);
			*(int*) (ctx + 0xb0 + i * 4) = *(int*) (ctx + 0xb0 + i * 4) - 1;
			bank = ((HE_ACTION_RECORD*) ctx)->house;
			kind = ((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[bank].entity_state;
			if (kind == 6 || kind == 7) {
				h = gm_FindBuildingOwner((int) rec);
				tmp = obj->entity_index.u16;
				io_FormatTextBuffer(text, 0x1bab, ver, tmp, rec);
				if (h != 0 && (*(unsigned char*) (h + 0x1b4) & 1)) {
					he_MessageBoxQuickjump(
						(
							(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[((HE_ACTION_RECORD*) ctx)->house]
							.entity_id,
						rec->entity_id.s32,
						text,
						0,
						0x60c,
						rec->entity_id.s32,
						((HE_ACTION_RECORD*) ctx)->f_e0,
						0,
						"_NACHRICHTEN_HS_00"
					);
				}
				else {
					he_MessageBoxQuickjump(
						(
							(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[((HE_ACTION_RECORD*) ctx)->house]
							.entity_id,
						rec->entity_id.s32,
						text,
						0,
						0x5f2,
						rec->entity_id.s32,
						((HE_ACTION_RECORD*) ctx)->f_e0,
						0,
						"_NACHRICHTEN_HS_00"
					);
				}
			}
			state = obj->entity_id.s32;
			cm_RequestTransferCurrencyNoKill(
				state,
				((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) ctx)->house]
					.entity_id,
				gm_ActiveTownIndex,
				ver
			);
			h = (char*) gm_GetEntityTableEntry(((char*) &(
				(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
			)[((HE_ACTION_RECORD*) ctx)->house]));
			if (h != 0) {
				*(int*) (h + 0x4c) = *(int*) (h + 0x4c) + ver;
			}
			break;
		}
		for (i = 0; i < 0xc; i++) {
			if (*(int*) (ctx + 0xb0 + i * 4) > 0) {
				break;
			}
		}
		if (i >= 0xc) {
			he_FreeAction(ctx);
			return;
		}
		tp = (pos14_7f4c00*) (ctx + 0x52);
		*tp = gm_ClockTimestampNow;
		gm_AddTime(tp, 0, (gm_RandomMod(10) & 0xffff) + 0x1e, 0);
		((HE_ACTION_RECORD*) ctx)->action_state = 1;
		return;
	case -2:
	case -1:
		break;
	default:
		return;
	}
	he_FreeAction(ctx);
}

/* --- he_InitAction0x07Kugel.c --- */
#if !defined(REBREW_GOLDDETL)
typedef struct {
	short w[7];
} HE_12_Rec14;
/* SIZE 0xe */

/* ADDRESS: GOLDTL 0x0055cc40 */
/* ADDRESS: GOLD 0x00554a70 */
/* ADDRESS: GOLDDE 0x00554820 */
void he_InitAction0x07Kugel(char* e)
{
	*(HE_12_Rec14*) (e + 0x52) = *(HE_12_Rec14*) (e + 0x44);
	gm_AddTime(e + 0x52, 0, 0xf, 0);
}
#endif

/* --- he_RunHireMasterJob.c --- */
/* Kugel packet state machine (self+0x70): <0 unlinks, 0 arms 1, 1 sends request + builds
 * local packet (+0 src idx, +1 handle, +0x27 slot, +0x29 id), 2 awaits reply, moves, restarts timer. */
#pragma pack(push, 1)
typedef struct S55cc80Packet {
	unsigned char idx0;
	int handle;
	char pad05[0x22];
	unsigned short slot;
	unsigned short id;
	char pad2b[0x32];
	int kind;
} S55cc80Packet;
#pragma pack(pop)
extern int d2_BuildingUiRefreshNeeded;
typedef struct S55cc80Proto {
	unsigned char bytes[0x24d];
} S55cc80Proto;
/* ADDRESS: GOLDTL 0x0055cc80 */
/* ADDRESS: GOLDDETL 0x00542e90 */
/* ADDRESS: GOLDDE 0x00554860 */
void he_RunHireMasterJob(char* self)
{
	char buf[0x400];
	S55cc80Packet* packet;
	unsigned short* answer;
	char* q;
	char* row;
	int state, started, count;
	int t;
	int src;
	BUILDING_PROTOTYPE* proto;
	unsigned char job;
	state = ((HE_ACTION_RECORD*) self)->action_state;
	switch (state) {
	case 1:
		if (gm_CompareGameTime(self + 0x52, (char*) &gm_ClockTimestampNow) >= 0) {
			return;
		}
		packet = (S55cc80Packet*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) self)->f_10);
		if (packet == 0) {
			he_FreeAction(self);
			return;
		}
		row = (char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[packet->slot];
		t = gm_GetHireWage(row, packet->idx0, ((HE_ACTION_RECORD*) self)->f_ac.u8[0], -1);
		proto = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[packet->idx0];
		src = gm_AccumulateTyped2(
			(char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[packet->slot]
		);
		if (t > src) {
			io_FormatTextBuffer(buf, 0x1a41, (char*) packet);
			he_MessageBoxQuickjump(
				*(int*) ((unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) +
						 packet->slot * 0x21c),
				((HE_ACTION_RECORD*) self)->f_10,
				buf,
				0,
				0x5f2,
				packet->handle,
				((HE_ACTION_RECORD*) self)->f_b4.s32,
				0,
				0
			);
			he_FreeAction(self);
			return;
		}
		started = 0;
		{
			int* p;
			p = (int*) (self + 0xb0);
			for (; started < 1; started++, p++) {
				if (*p > 0) {
					q = (char*) cm_RequestAssignWorker(
						(int) packet,
						1,
						0,
						((unsigned char*) proto)[0x223 + ((HE_ACTION_RECORD*) self)->f_ac.u8[0]]
					);
					((HE_ACTION_RECORD*) self)->f_b8 = (int) q;
					break;
				}
			}
		}
		if (started >= 1) {
			he_FreeAction(self);
			return;
		}
		state = ((HE_ACTION_RECORD*) self)->action_state;
	case 0:
		state++;
		((HE_ACTION_RECORD*) self)->action_state = state;
		return;
	case 2:
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) self)->f_b8) == 0) {
			return;
		}
		answer = (unsigned short*) cm_GetCommandResult(((HE_ACTION_RECORD*) self)->f_b8);
		if (answer == 0) {
			he_PostEntityMessage(
				*(int*) ((unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) +
						 (((HE_ACTION_RECORD*) self)->house) * 0x21c),
				-1,
				"Einwohnerlimit erreicht!",
				0,
				0x5f8,
				0
			);
			he_FreeAction(self);
			return;
		}
		d2_BuildingUiRefreshNeeded = 1;
		((HE_ACTION_RECORD*) self)->f_bc = *(int*) (answer + 2);
		packet = (S55cc80Packet*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) self)->f_10);
		if (packet == 0) {
			he_FreeAction(self);
			return;
		}
		proto = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[packet->idx0];
		q = cm_GetCommandResult(((HE_ACTION_RECORD*) self)->f_b8);
		job = ((unsigned char*) proto)[0x223 + ((HE_ACTION_RECORD*) self)->f_ac.u8[0]];
		*(unsigned char*) (q + 0x164) = job;
		*(unsigned char*) (q + 0x165) = 0;
		for (count = 0; count < 1; count++) {
			if (((int*) (self + 0xb0))[count] <= 0) {
				continue;
			}
			row = (char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[packet->slot];
			t = gm_GetHireWage(row, packet->idx0, ((HE_ACTION_RECORD*) self)->f_ac.u8[0], -1);
			((int*) (self + 0xb0))[count] = ((int*) (self + 0xb0))[count] - 1;
			if (*(unsigned char*) ((unsigned long) ((GM_SLOT_TABLE_KIND(*)[768])(
									   (char*) &spiel_ActorSlots.gm_EntitySlotTable + 0x2
								   )) +
								   (((HE_ACTION_RECORD*) self)->house) * 0x21c) == 6 ||
				*(unsigned char*) ((unsigned long) ((GM_SLOT_TABLE_KIND(*)[768])(
									   (char*) &spiel_ActorSlots.gm_EntitySlotTable + 0x2
								   )) +
								   (((HE_ACTION_RECORD*) self)->house) * 0x21c) == 7) {
				io_FormatTextBuffer(buf, 0x1bb1, t, (unsigned int) answer[0], (char*) packet);
				he_MessageBoxQuickjump(
					*(int*) ((unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) +
							 (((HE_ACTION_RECORD*) self)->house) * 0x21c),
					packet->handle,
					buf,
					0,
					0x5f2,
					packet->handle,
					((HE_ACTION_RECORD*) self)->f_b4.s32,
					0,
					"_NACHRICHTEN_HS_03"
				);
			}
			cm_RequestTransferCurrencyNoKill(
				*(int*) (answer + 2),
				*(int*) ((unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) +
						 (((HE_ACTION_RECORD*) self)->house) * 0x21c),
				*&gm_ActiveTownIndex,
				t
			);
			break;
		}
		t = ((HE_ACTION_RECORD*) self)->f_b4.s32;
		if (t != 0) {
			if (t != -1) {
				goto send;
			}
			packet = (S55cc80Packet*) gm_QueryEntities(packet->kind, 1, 0, 0xfd);
		}
		else {
			packet = (S55cc80Packet*) gm_QueryEntities(packet->kind, 1, 0, packet->id);
		}
		if (packet != 0) {
			t = *(int*) ((char*) packet + 2);
		}
		else {
			t = -1;
		}
	send:
		cm_RequestChrMoveToUniverse(
			((HE_ACTION_RECORD*) self)->f_bc,
			((HE_ACTION_RECORD*) self)->f_10,
			t,
			"dummy_EINGANG"
		);
		for (count = 0; count < 1; count++) {
			if (((int*) (self + 0xb0))[count] > 0) {
				break;
			}
		}
		if (count >= 1) {
			he_FreeAction(self);
			return;
		}
		gm_AddTime(self + 0x52, 0, (gm_RandomMod(10) & 0xffff) + 10, 0);
		((HE_ACTION_RECORD*) self)->action_state = 1;
		return;
	case -2:
	case -1:
		he_FreeAction(self);
		return;
	}
}

/* --- he_AllocTransport.c --- */

#if defined(REBREW_GOLD)
#define TRANSPORT_ENTITY_ID_BASE (((char*) (&spiel_ActorSlots.gm_EntitySlotTable)) + 4)
#else
#define TRANSPORT_ENTITY_ID_BASE ((char*) ((char*) &spiel_ActorSlots.gm_EntitySlotTable + 0x4))
#endif

typedef struct TransportBuildingRow {
	unsigned char kind;
	char fields[0x24c];
} TransportBuildingRow;

typedef struct TransportStats {
	char fields[0xb0];
	int total;
	char* list;
} TransportStats;

void d3_TransformPoint(char*, float*, float*);
int gm_CalcEntityInventoryStats(char*, void*);

typedef struct Span14 {
	unsigned short x[2];
	unsigned short y[2];
	unsigned short z[2];
	unsigned short w;
} Span14;

/* ADDRESS: GOLD 0x00554f00 */
/* ADDRESS: GOLDDETL 0x005432e0 */
/* ADDRESS: GOLDTL 0x0055d0d0 */
/* ADDRESS: GOLDDE 0x00554cb0 */
void he_AllocTransport(char* action)
{
	OBJECT_INSTANCE* query;
	struct {
		BUILDING_RECORD* first;
		int found_second;
	} search;
	BUILDING_RECORD* second;
	BUILDING_RECORD* best;
	BUILDING_RECORD* p;
	char* rec;
	char* node;
	TransportStats stats;
	char nbuf[256];
	float f;
	float fbest;
	float distance;
	double dx, dy, dz;
	struct {
		float pnew[4];
		float pold[4];
	} points;
	int found_first;
	int i;
	int type;
	int v;
	int idx;

	found_first = 0;
	search.found_second = 0;
	((HE_ACTION_RECORD*) action)->f_e8 = -1;
	((HE_ACTION_RECORD*) action)->f_d4 = 0;
	*(Span14*) (action + 0x52) = *(Span14*) (action + 0x44);
	action[0xd0] = 0;
	*(Span14*) (action + 0x60) = *(Span14*) (action + 0x44);

	search.first = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b0);
	if (search.first == 0) {
		he_FreeAction((void*) action);
		return;
	}
	gm_ResolveEntityById(0, (void**) &query, 0, ((HE_ACTION_RECORD*) action)->f_ac.s32);
	if (query == 0) {
		he_FreeAction((void*) action);
		return;
	}
	second = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b4.s32);
	if (second == 0) {
		he_FreeAction((void*) action);
		return;
	}

	idx = second->type.u8;
	if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[idx].category == 10 && query != 0 &&
		(query->f_20.u8 & 1) != 0) {
		best = second;
		fbest = 1e8f;
		d3_TransformPoint(
			(char*) search.first->scene_object.s32,
			(float*) (search.first->scene_object.s32 + 0x4c),
			points.pold
		);
		p = gm_StartFilteredEntitySearch(1, 5, 10);
		if (p != 0) {
			do {
				d3_TransformPoint((char*) p->scene_object.s32, (float*) (p->scene_object.s32 + 0x4c), points.pnew);
				dx = (double) points.pnew[0] - points.pold[0];
				dy = (double) points.pnew[1] - points.pold[1];
				dz = (double) points.pnew[2] - points.pold[2];
				distance = sqrt(dz * dz + dy * dy + dx * dx);
				if (distance < fbest) {
					best = p;
					fbest = distance;
				}
				p = gm_FindNextFilteredEntity();
			} while (p != 0);
			if (best != second) {
				type = ((HE_ACTION_RECORD*) action)->f_f4;
				if (type != 0 && type != -1) {
					rec = he_StartHandlungSearch(1, 1, type);
					if (rec != 0) {
						for (i = 0; i < 3; i++) {
							node = rec + 0xb8 + i * 4;
							if (*(int*) (node + 0xc) == second->entity_id.s32) {
								*(int*) (node + 0xc) = best->entity_id.s32;
							}
							if (*(int*) node == second->entity_id.s32) {
								*(int*) node = best->entity_id.s32;
							}
						}
						if (*(int*) (rec + 0xb0) == second->entity_id.s32) {
							*(int*) (rec + 0xb0) = best->entity_id.s32;
						}
					}
				}
				((HE_ACTION_RECORD*) action)->f_b4.s32 = best->entity_id.s32;
				second = best;
			}
		}
	}

	if (gm_CheckEntityType((unsigned char*) search.first) != 0) {
		found_first = 1;
	}
	if (gm_CheckEntityType((unsigned char*) second) != 0) {
		search.found_second = 1;
	}

	if (found_first && !search.found_second) {
		((HE_ACTION_RECORD*) action)->f_c8.s32 = 2;
	}
	else if (!found_first) {
		if (search.found_second) {
			((HE_ACTION_RECORD*) action)->f_c8.s32 = 1;
		}
		else {
			((HE_ACTION_RECORD*) action)->f_c8.s32 = 3;
		}
	}
	else {
		((HE_ACTION_RECORD*) action)->f_c8.s32 = 4;
		if (search.first == second) {
			ReportMessage("he_AllocTransport(): Start and goal are the same!");
			he_FreeAction((void*) action);
			return;
		}
	}

	((HE_ACTION_RECORD*) action)->f_b8 = second->f_30 + search.first->f_30;
	((HE_ACTION_RECORD*) action)->f_c4.s32 = search.first->entity_id.s32;
	action[0xd0] = 0;
	gm_AddTime((int*) (action + 0x52), 0, 0, 1);

	if (query != 0) {
		rec = gm_SearchTable67(query->f_1c.s32);
		idx = query->condition_percent.u8;
		node = query->scene_object;
		f = ((float) idx * 0.01f * 0.5 + 0.9);
		*(float*) (node + 0x1a0) = f;
		if (query->type.s16 == 0x136) {
			*(float*) (node + 0x1a0) = (f - 0.4);
		}
		else if (query->type.s16 == 0x135) {
			*(float*) (node + 0x1a0) = (f + 0.3);
		}
		if (rec != 0) {
			v = gm_GetBuildingTechEffect((unsigned char*) rec, 0x11, 1);
			f = (float) ((double) v * 0.01 + 1.0) * *(float*) (node + 0x1a0);
			*(float*) (node + 0x1a0) = f;
			*(float*) (action + 0xc0) = f;
		}
		query->f_13.u8 = query->f_13.u8 | 0x40;
		if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) != 0) {
			cm_RequestChangeBits(query->entity_id.s32, 0x13, 1, 0x40, 0);
		}
		*(int*) (((char*) query) + 0x24) = (int) action;
		((HE_ACTION_RECORD*) action)->f_10 = query->entity_id.s32;

		if ((query->f_20.u8 & 1) != 0) {
			gm_CalcEntityInventoryStats((char*) query, &stats);
			if (stats.total > 0) {
				((HE_ACTION_RECORD*) action)->f_cc.s32 = stats.total / 16000 + gm_RandomMod(2);
			}
			else {
				((HE_ACTION_RECORD*) action)->f_cc.s32 = 0;
			}
			((HE_ACTION_RECORD*) action)->f_cc.s32 =
				((HE_ACTION_RECORD*) action)->f_cc.s32 > 2 ? 2 : ((HE_ACTION_RECORD*) action)->f_cc.s32;
			if (((HE_ACTION_RECORD*) action)->f_cc.s32 != 0) {
				sprintf(
					nbuf,
					"he_AllocTransport(): master choose eskorte type %i",
					((HE_ACTION_RECORD*) action)->f_cc.s32
				);
				query->f_25.c[3] = action[0xcc];
				v = gm_CalcEscortCost(stats.total, query->f_25.c[3]);
				if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) != 0) {
					cm_RequestTransferCurrencyNoKill(
						-1,
						*(int*) (TRANSPORT_ENTITY_ID_BASE + ((HE_ACTION_RECORD*) action)->house * 0x21c),
						gm_ActiveTownIndex,
						v
					);
				}
			}
			else {
				query->f_25.c[3] = 0;
			}
		}

		((HE_ACTION_RECORD*) action)->pending_command_id = -1;
		((HE_ACTION_RECORD*) action)->f_ec = -1;
		return;
	}
	he_FreeAction(action);
}

/* --- he_CollectTransporterDummies.c --- */
/* ADDRESS: GOLDTL 0x0055d5e0 */
/* ADDRESS: GOLDDETL 0x005437f0 */
/* ADDRESS: GOLD 0x00555410 */
/* ADDRESS: GOLDDE 0x005551c0 */
char he_CollectTransporterDummies(char* name, int* list)
{
	if (strstr(name, "dummy_TRANSPORTER")) {
		list[list[0x20]] = (int) name;
		list[0x20]++;
	}
	return list[0x20] < 0x20;
}

/* --- he_PickRandomTransporterDummy.c --- */

/* SIZE 0x84 */
struct list_55d630 {
	char* a[32];
	int n;
};

#ifdef REBREW_GOLD
#define TRANSP_FLAGS_OFF 0x210
#define TRANSP_FILTER_OFF 0x1f0
#else
void d3_EnumObjectsUniverse(int scene, char* node, int flags, void* callback, struct list_55d630* context);
#define TRANSP_FLAGS_OFF 0x214
#define TRANSP_FILTER_OFF 0x1f4
#endif

/* ADDRESS: GOLDDETL 0x00543840 */
/* ADDRESS: GOLDDE 0x00555210 */
char* he_PickRandomTransporterDummy(char* o)
{
	struct list_55d630 l;
	int saved;

	memset(&l, 0, sizeof(l));
	l.n = 0;
	if (o != 0 && (o[TRANSP_FLAGS_OFF] & 1) == 0) {
		saved = *(int*) (o + TRANSP_FILTER_OFF);
		*(int*) (o + TRANSP_FILTER_OFF) = 0;
		d3_EnumObjectsUniverse(d3_ActiveScene, o, 0x100, (void*) he_CollectTransporterDummies, &l);
		*(int*) (o + TRANSP_FILTER_OFF) = saved;
	}
	else {
		d3_EnumObjectsUniverse(d3_ActiveScene, o, 0x100, (void*) he_CollectTransporterDummies, &l);
	}
	if (l.n == 0) {
		return 0;
	}
	return l.a[gm_RandomMod(l.n)];
}

/* --- he_ApplyTransportSpeedModifiers.c --- */

/* ADDRESS: GOLD 0x00555510 */
/* ADDRESS: GOLDTL 0x0055d6e0 */
/* ADDRESS: GOLDDETL 0x005438f0 */
/* ADDRESS: GOLDDE 0x005552c0 */
void he_ApplyTransportSpeedModifiers(char* a, char* b)
{
	char* d;

	d = *(char**) (b + 0x3b);
	if (((int*) (*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).snow_effect) != 0 &&
		*((int*) (*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).snow_effect) > 0x64) {
		*(float*) (d + 0x1a0) = (*(float*) (a + 0xc0) * 0.7);
	}
	else if (
		((int*) (*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).rain_effect) != 0 &&
		*((int*) (*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).rain_effect) > 0xc8
	) {
		*(float*) (d + 0x1a0) = (*(float*) (a + 0xc0) * 0.8);
	}
	else {
		*(float*) (d + 0x1a0) = *(float*) (a + 0xc0);
	}
	if (a[0xf1] == 2) {
		*(float*) (d + 0x1a0) = (*(float*) (d + 0x1a0) * 0.8);
	}
}

/* --- he_StepTransportCart.c --- */

/* Transport event step: on the first call starts the transport (flag */
/* +0xd0); afterwards, once the carrier arrived (within 100 units of +0xd8) */
/* or +0xd4 ran past 6, files the arrival message and schedules the next */
/* step (+0x84). */

typedef struct HE_18_Level {
	unsigned char kind;
	char pad1[0x24c];
} HE_18_Level;
/* SIZE 0x24d */

typedef struct HE_18_Slot21c {
	char pad0[2];
	unsigned char kind;
	char pad3;
	int id;
	char pad8[0x214];
} HE_18_Slot21c;
/* SIZE 0x21c */

typedef struct HE_18_Handler {
	void (*fn)(void*, int);
	int arg;
} HE_18_Handler;
/* SIZE 8 */

void cm_SendCreateAction0x38(int, int);

/* ADDRESS: GOLDDETL 0x00543980 */
/* ADDRESS: GOLD 0x005555a0 */
/* ADDRESS: GOLDDE 0x00555350 */
void he_StepTransportCart(char* action)
{
	BUILDING_RECORD* transit_building;
	HE_18_Level* origin_building_prototype;
	int saved_context_index;
	char arrival_message[0x400];
	BUILDING_RECORD* origin_building;
	char* destination_building;
	OBJECT_INSTANCE* transport;
	char* transport_scene_object;
	char* destination_primary_slot;
	unsigned char house_kind;
	unsigned short selected_building_word;

	transit_building = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x44);
	gm_StartFilteredEntitySearch(1, 0, 0x45);
	origin_building = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b0);
	origin_building_prototype =
		(HE_18_Level*) (gm_QueryBaseRegistry.lpGebaeudePROT + origin_building->type.u8 * sizeof(HE_18_Level));
	destination_building = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b4.s32);
	saved_context_index = d3_CurrentContextIndex;
	transport = (OBJECT_INSTANCE*) gm_FindRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	if (transport == 0) {
		return;
	}
	he_ApplyTransportSpeedModifiers(action, (char*) transport);
	if (action[0xd0] == 0) {
		cm_SendCancelCharacterActions(transport->entity_id.s32);
		ch_StartMovement(
			transport->entity_id.s32,
			((BUILDING_RECORD*) destination_building)->entity_id.s32,
			-1,
			0,
			1,
			"Trans"
		);
		((HE_ACTION_RECORD*) action)->f_ec = cm_RequestMoveObjekt(
			transit_building->entity_id.s32,
			origin_building->entity_id.s32,
			transport->entity_id.s32
		);
		action[0xd0] = 1;
	}
	else {
		transport_scene_object = transport->scene_object;
		if (transport_scene_object != 0 && *(int*) (transport_scene_object + 0x128) == 0 &&
			((*(int*) (transport_scene_object + 0x88) == (int) &d3_SceneCtxData.d3_Universes &&
			  CompareVector3WithinTolerance(
				  (float*) (*(char**) (transport_scene_object + 0x34) + 0x4c),
				  (float*) (action + 0xd8),
				  100.0f
			  )) ||
			 ((HE_ACTION_RECORD*) action)->f_d4 > 6)) {
			if (!gm_IsWarehouse(destination_building)) {
				((HE_ACTION_RECORD*) action)->f_ec = cm_RequestMoveObjekt(
					((BUILDING_RECORD*) destination_building)->entity_id.s32,
					transit_building->entity_id.s32,
					transport->entity_id.s32
				);
				cm_SendCreateAction0x38(transport->entity_id.s32, 0);
			}
			cm_RequestChangeBits(transport->entity_id.s32, 0x13, 1, 0, 0x40);
			if (gm_IsWarehouse(
					destination_building
				)) { /* NOLINT(bugprone-branch-clone): Preserve the two warehouse checks. */
				io_FormatTextBuffer(arrival_message, 0x1c43);
			}
			else if (origin_building_prototype->kind != 0x1d && origin_building_prototype->kind != 0x1f) {
				io_FormatTextBuffer(
					arrival_message,
					0x1c41,
					1,
					0x1c39,
					origin_building,
					((BUILDING_RECORD*) destination_building)->slot_index.u16,
					destination_building
				);
			}
			else if (gm_IsWarehouse(destination_building)) {
				io_FormatTextBuffer(arrival_message, 0x1c43);
			}
			else {
				io_FormatTextBuffer(arrival_message, 0x1c44, destination_building);
			}
			house_kind =
				((HE_18_Slot21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) action)->house]
					.kind;
			if (house_kind == 6 || house_kind == 7) {
				if (((HE_18_Handler*) hud_State.main_FrameHandlerStack)[main_FrameLoopDepth].fn ==
					d2_RunTradeInventoryPanel) {
					if (d2_VisitedBuilding == destination_building) {
						goto done;
					}
					if (gm_IsWarehouse(destination_building) && sv_SelectedBuilding != 0) {
						selected_building_word = *(unsigned short*) sv_SelectedBuilding;
						if ((selected_building_word >= 0x92 && selected_building_word <= 0x97) ||
							selected_building_word == 0x2db) {
							goto done;
						}
					}
				}
				if (!(transport->f_20.c & 1) && action[0xf2] == 0) {
					destination_primary_slot = gm_FindBuildingPrimarySlot(destination_building);
					if (destination_primary_slot != 0) {
						he_MessageBoxQuickjump(
							(
								(HE_18_Slot21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							)[((HE_ACTION_RECORD*) action)->house]
								.id,
							transport->entity_id.s32,
							arrival_message,
							0,
							0x608,
							((BUILDING_RECORD*) destination_building)->entity_id.s32,
							((OBJECT_INSTANCE*) destination_primary_slot)->entity_id.s32,
							0,
							0
						);
					}
					else {
						he_MessageBoxQuickjump(
							(
								(HE_18_Slot21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							)[((HE_ACTION_RECORD*) action)->house]
								.id,
							transport->entity_id.s32,
							arrival_message,
							0,
							0x608,
							((BUILDING_RECORD*) destination_building)->entity_id.s32,
							-1,
							0,
							0
						);
					}
				}
			}
		done:
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(3, action);
		}
	}
	d3_SelectSceneContext(saved_context_index, 1);
}

/* --- he_StepTransportCarrier.c --- */

typedef struct HE_19_Level {
	unsigned char kind;
	char pad1[0x24c];
} HE_19_Level;
/* SIZE 0x24d */

typedef struct HE_19_Slot21c {
	char pad0[2];
	unsigned char kind;
	char pad3;
	int id;
	char pad8[0x214];
} HE_19_Slot21c;
/* SIZE 0x21c */

typedef struct HE_19_Handler {
	void (*fn)(void*, int);
	int arg;
} HE_19_Handler;
/* SIZE 8 */

/* ADDRESS: GOLD 0x005558e0 */
/* ADDRESS: GOLDTL 0x0055dab0 */
/* ADDRESS: GOLDDETL 0x00543cc0 */
/* ADDRESS: GOLDDE 0x00555690 */
void he_StepTransportCarrier(char* e)
{
	BUILDING_RECORD* s44;
	char* b;
	BUILDING_RECORD* c;
	OBJECT_INSTANCE* r;
	BUILDING_PROTOTYPE* lv;
	int saved;
	int code;
	char text[0x104];
	char msg[0x400];

	s44 = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x44);
	gm_StartFilteredEntitySearch(1, 0, 0x45);
	b = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
	c = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b4.s32);
	saved = d3_CurrentContextIndex;
	r = (OBJECT_INSTANCE*) gm_FindRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
	if (r == 0) {
		return;
	}
	he_ApplyTransportSpeedModifiers(e, (char*) r);
	if (e[0xd0] == 0) {
		cm_SendCancelCharacterActions(r->entity_id.s32);
		if (!gm_IsWarehouse(b)) {
			cm_SendCreateAction0x38(r->entity_id.s32, 1);
		}
		ch_StartMovement(r->entity_id.s32, c->entity_id.s32, -1, 0, 0, "Trans");
		if (!gm_IsWarehouse(b)) {
			((HE_ACTION_RECORD*) e)->f_ec =
				cm_RequestMoveObjekt(s44->entity_id.s32, ((BUILDING_RECORD*) b)->entity_id.s32, r->entity_id.s32);
		}
		e[0xd0] = 1;
	}
	else if (ch_IsEntityNearBuildingDoor((char*) r, (char*) c)) {
		((HE_ACTION_RECORD*) e)->f_ec = cm_RequestMoveObjekt(c->entity_id.s32, s44->entity_id.s32, r->entity_id.s32);
		if (c->type.u8 == 0x47) {
			io_FormatTextBuffer(msg, 0x1c3b, 1, 0x1c39, gm_TownBaseBlock.gm_TownTable + c->f_65.s32 * 0x2f4);
			if ((((int (*)[2]) hud_State.main_FrameHandlerStack)[main_FrameLoopDepth][0] !=
					 (int) d2_RunTradeInventoryPanel ||
				 d2_InteriorBuilding != ((char*) c)) &&
				!(r->f_20.c & 1) && e[0xf2] == 0) {
				he_MessageBoxQuickjump(
					((HE_19_Slot21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) e)->house].id,
					r->entity_id.s32,
					msg,
					0,
					0x609,
					c->entity_id.s32,
					-1,
					0,
					"_NACHRICHTEN_HS_59"
				);
			}
		}
		else if (((BUILDING_RECORD*) b)->type.u8 == 0x47) {
			io_FormatTextBuffer(
				msg,
				0x1c3d,
				1,
				0x1c39,
				gm_TownBaseBlock.gm_TownTable + ((BUILDING_RECORD*) b)->f_65.s32 * 0x2f4,
				c->slot_index.u16,
				c
			);
			if ((((int (*)[2]) hud_State.main_FrameHandlerStack)[main_FrameLoopDepth][0] !=
					 (int) d2_RunTradeInventoryPanel ||
				 d2_InteriorBuilding != ((char*) c)) &&
				!(r->f_20.c & 1) && e[0xf2] == 0) {
				he_MessageBoxQuickjump(
					((HE_19_Slot21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) e)->house].id,
					r->entity_id.s32,
					msg,
					0,
					0x609,
					c->entity_id.s32,
					-1,
					0,
					"_NACHRICHTEN_HS_60"
				);
			}
		}
		else {
			lv = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[c->type.u8];
			code = 0x609;
			if (c->type.u8 == 0x1e) {
				memcpy(text, "_NACHRICHTEN_HS_58", 0x13);
			}
			else if (c->type.u8 == 0x1f) {
				memcpy(text, "_NACHRICHTEN_HS_57", 0x13);
			}
			else if (c->type.u8 == 0x20) {
				memcpy(text, "_NACHRICHTEN_HS_56", 0x13);
			}
			else {
				text[0] = 0;
			}
			if (lv->category != 0x1d && lv->category != 0x1f) {
				io_FormatTextBuffer(msg, 0x1c3f, 1, 0x1c39, c->slot_index.u16, c);
			}
			else {
				code = 0x608;
				if (gm_IsWarehouse((char*) c)) {
					io_FormatTextBuffer(msg, 0x1c43);
				}
				else {
					io_FormatTextBuffer(msg, 0x1c44, c);
				}
			}
			if ((((int (*)[2]) hud_State.main_FrameHandlerStack)[main_FrameLoopDepth][0] !=
					 (int) d2_RunTradeInventoryPanel ||
				 d2_InteriorBuilding != ((char*) c)) &&
				!(r->f_20.c & 1) && e[0xf2] == 0) {
				if (text[0] != 0) {
					he_MessageBoxQuickjump(
						((HE_19_Slot21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) e)->house]
							.id,
						r->entity_id.s32,
						msg,
						0,
						code,
						c->entity_id.s32,
						-1,
						0,
						text
					);
				}
				else {
					he_MessageBoxQuickjump(
						((HE_19_Slot21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) e)->house]
							.id,
						r->entity_id.s32,
						msg,
						0,
						code,
						c->entity_id.s32,
						-1,
						0,
						0
					);
				}
			}
		}
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(3, e);
	}
	d3_SelectSceneContext(saved, 1);
}

/* --- he_TransportStadtStadt.c --- */

extern char* d3sm_GetObjectSuperMap(char*);
extern void cm_RequestWalkOnPath(int, int, int, int);

/* ADDRESS: GOLDTL 0x0055df80 */
/* ADDRESS: GOLD 0x00555db0 */
/* ADDRESS: GOLDDETL 0x00544190 */
/* ADDRESS: GOLDDE 0x00555b60 */
void he_TransportStadtStadt(char* transportEvent)
{
	BUILDING_RECORD* transit_building;
	char* source_building;
	BUILDING_RECORD* destination_building;
	char* transporter;
	char* scene_object;
	char* dummy;
	int saved_context_index;
	int arrival_position;
	int path_cell_x;
	int path_cell_y;
	struct {
		int scene_object;
		float destination[4];
		float height;
		float secondary[4];
	} loc;
	char arrival_message[1024];
	char diagnostic_message[1024];
	unsigned short selected_building_type;

	transit_building = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x44);
	gm_StartFilteredEntitySearch(1, 0, 0x45);
	source_building = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) transportEvent)->f_b0);
	destination_building =
		(BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) transportEvent)->f_b4.s32);
	if (((HE_ACTION_RECORD*) transportEvent)->f_c4.s32 == *(int*) (source_building + 1) && !transportEvent[0xd0]) {
		saved_context_index = d3_CurrentContextIndex;
		d3_SelectSceneContext(0, 1);
		dummy = he_PickRandomTransporterDummy(destination_building->scene_object.p);
		if (dummy) {
			d3_TransformPoint(dummy, (float*) (dummy + 0x4c), loc.destination);
		}
		else {
			d3_TransformPoint(
				destination_building->scene_object.p,
				(float*) (destination_building->scene_object.p + 0x4c),
				loc.destination
			);
		}
		if (gm_IsWarehouse((unsigned char*) source_building)) {
			transporter = gm_QueryEntities(
				transit_building->object_list_head.s32,
				1,
				1,
				((HE_ACTION_RECORD*) transportEvent)->f_ac.s32
			);
		}
		else {
			transporter = gm_QueryEntities(
				*(int*) (source_building + 0x5d),
				1,
				1,
				((HE_ACTION_RECORD*) transportEvent)->f_ac.s32
			);
		}
		if (!transporter) {
			transporter = gm_FindRecordById(((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
		}
		if (transporter) {
			loc.scene_object = *(int*) (transporter + 0x3b);
			he_ApplyTransportSpeedModifiers(transportEvent, transporter);
			scene_object = d3sm_GetObjectSuperMap((char*) loc.scene_object);
			transportEvent[0xd0] = 1;
			d3sm_3D2SuperMap((float*) scene_object, loc.destination, &path_cell_x, &path_cell_y, &loc.height);
			((HE_ACTION_RECORD*) transportEvent)->f_d8 = *(int*) &loc.destination[0];
			((HE_ACTION_RECORD*) transportEvent)->f_dc.s32 = *(int*) &loc.destination[1];
			((HE_ACTION_RECORD*) transportEvent)->f_e0 = *(int*) &loc.destination[2];
			if (!gm_IsWarehouse((unsigned char*) source_building)) {
				if (*(int*) (source_building + 0x61)) {
					dummy = he_PickRandomTransporterDummy(*(char**) (source_building + 0x61));
					if (dummy) {
						d3_TransformPoint(dummy, (float*) (dummy + 0x4c), loc.secondary);
					}
					else {
						dummy = destination_building->scene_object.p;
						*(int*) &loc.secondary[0] = *(int*) (dummy + 0x4c);
						*(int*) &loc.secondary[1] = *(int*) (dummy + 0x50);
						*(int*) &loc.secondary[2] = *(int*) (dummy + 0x54);
					}
				}
				cm_SendCreateAction0x38(*(int*) (transporter + 2), 1);
			}
			cm_RequestWalkOnPath(*(int*) (transporter + 2), path_cell_x, path_cell_y, 0);
			if (!gm_IsWarehouse((unsigned char*) source_building)) {
				((HE_ACTION_RECORD*) transportEvent)->f_ec = cm_RequestMoveObjekt(
					transit_building->entity_id.s32,
					((HE_ACTION_RECORD*) transportEvent)->f_b0,
					((HE_ACTION_RECORD*) transportEvent)->f_ac.s32
				);
			}
		}
		else {
			gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
		}
		d3_SelectSceneContext(saved_context_index, 1);
		((HE_ACTION_RECORD*) transportEvent)->f_c4.s32 = transit_building->entity_id.s32;
		return;
	}
	if (((HE_ACTION_RECORD*) transportEvent)->f_c4.s32 != transit_building->entity_id.s32) {
		return;
	}
	transporter =
		gm_QueryEntities(transit_building->object_list_head.s32, 1, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
	if (!transporter) {
		transporter = gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
	}
	if (transporter) {
		scene_object = *(char**) (transporter + 0x3b);
		he_ApplyTransportSpeedModifiers(transportEvent, transporter);
		dummy = *(char**) (scene_object + 0x128);
		if (dummy && dummy[9] == '-') {
			((HE_ACTION_RECORD*) transportEvent)->f_d8 = *(int*) (dummy + 0x134);
			((HE_ACTION_RECORD*) transportEvent)->f_dc.s32 = *(int*) (dummy + 0x138);
			((HE_ACTION_RECORD*) transportEvent)->f_e0 = *(int*) (dummy + 0x13c);
		}
		if (*(int*) (scene_object + 0x128)) {
			return;
		}
		arrival_position = (int) (transportEvent + 0xd8);
		if (!CompareVector3WithinTolerance(
				(float*) (*(int*) (scene_object + 0x34) + 0x4c),
				(float*) arrival_position,
				300.0f
			) &&
			((HE_ACTION_RECORD*) transportEvent)->f_d4 <= 6) {
			return;
		}
		cm_RequestChangeBits(*(int*) (transporter + 2), 0x13, 1, 0, 0x40);
		if (!gm_IsWarehouse((unsigned char*) destination_building)) {
			cm_SendCreateAction0x38(*(int*) (transporter + 2), 0);
			((HE_ACTION_RECORD*) transportEvent)->f_ec = cm_RequestMoveObjekt(
				destination_building->entity_id.s32,
				transit_building->entity_id.s32,
				((HE_ACTION_RECORD*) transportEvent)->f_ac.s32
			);
		}
		if (gm_IsWarehouse((unsigned char*) destination_building)) {
			io_FormatTextBuffer(arrival_message, 0x1c43);
		}
		else {
			io_FormatTextBuffer(arrival_message, 0x1c44, destination_building);
		}
		if ((hud_State.main_FrameHandlerStack[main_FrameLoopDepth * 2] != ((int) d2_RunTradeInventoryPanel) ||
			 (*(int*) ((int) &d2_VisitedBuilding) != (int) destination_building &&
			  (!gm_IsWarehouse((unsigned char*) destination_building) || !*(int*) ((int) &sv_SelectedBuilding) ||
			   (*(int*) ((int) &d2_VisitedBuilding) != (int) destination_building &&
				(!gm_IsWarehouse((unsigned char*) destination_building) ||
				 ((selected_building_type = *(unsigned short*) *(int*) ((int) &sv_SelectedBuilding),
				   (selected_building_type < 0x92 || selected_building_type > 0x97) &&
					   selected_building_type != 0x2db))))))) &&
			!(*(unsigned char*) (transporter + 0x20) & 1) && !transportEvent[0xf2]) {
			dummy = gm_FindBuildingPrimarySlot((unsigned char*) destination_building);
			if (dummy) {
				he_MessageBoxQuickjump(
					(
						(int*) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))
					)[((HE_ACTION_RECORD*) transportEvent)->house * 0x87],
					*(int*) (transporter + 2),
					arrival_message,
					0,
					0x608,
					destination_building->entity_id.s32,
					*(int*) (dummy + 2),
					0,
					0
				);
			}
			else {
				he_MessageBoxQuickjump(
					(
						(int*) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))
					)[((HE_ACTION_RECORD*) transportEvent)->house * 0x87],
					*(int*) (transporter + 2),
					arrival_message,
					0,
					0x608,
					destination_building->entity_id.s32,
					-1,
					0,
					0
				);
			}
		}
		((HE_ACTION_RECORD*) transportEvent)->f_c4.s32 = ((HE_ACTION_RECORD*) transportEvent)->f_b4.s32;
		((HE_ACTION_RECORD*) transportEvent)->pending_command_id = cm_SendSetHE(3, transportEvent);
		if (!*(int*) (scene_object + 0x128) && ((HE_ACTION_RECORD*) transportEvent)->f_d4 > 6 &&
			!CompareVector3WithinTolerance(
				(float*) (*(int*) (scene_object + 0x34) + 0x4c),
				(float*) arrival_position,
				100.0f
			)) {
			sprintf(
				diagnostic_message,
				"he_TransportStadtStadt(): character-action not attached but target should be reached : %s",
				txt_TextTable.txt_TextEntries[TXT_BUILDING_NAMES + destination_building->type.u8 * 14]
			);
		}
	}
	else {
#ifdef NOASM
		{
			__declspec(dllimport) void __stdcall DebugBreak(void);

			DebugBreak();
		}
#else
		/* Debugger breakpoint when no transporter is found; no registers used. Asm
		 * because MSVC 6 has no breakpoint intrinsic. */
		__asm {
			int 3 ; breakpoint trap
		}
#endif
		gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
	}
}

/* --- he_StepTransportEntry.c --- */
#if defined(REBREW_GOLD)
#define TRANSPORT_PATH_STRIDE 248
#else
#define TRANSPORT_PATH_STRIDE 247
#endif

/* building prototype row (0x24d bytes); only the leading type byte is read here. */
typedef struct {
	unsigned char type;
	char pad1[0x24c];
} GebProt_55e4a0;
void cm_RequestWalkOnPath(int who, int x, int y, int id);
void cm_RequestChrMoveToUniverse(int a, int b, int c, char* name);

/* ADDRESS: GOLD 0x005562d0 */
/* ADDRESS: GOLDTL 0x0055e4a0 */
/* ADDRESS: GOLDDETL 0x005446b0 */
/* ADDRESS: GOLDDE 0x00556080 */
void he_StepTransportEntry(char* ev)
{
	char buf[1024];
	char key[260];
	float position[4];
	char map_out[4];
	int n7;
	unsigned int cellY;
	unsigned int cellX;
	BUILDING_RECORD* world_entry;
	BUILDING_RECORD* src_building;
	BUILDING_RECORD* dst_building;
	OBJECT_INSTANCE* e;
	char* p;
	unsigned int saved_ctx;
	BUILDING_PROTOTYPE* prot;
	char* idx;

	world_entry = gm_StartFilteredEntitySearch(1, 0, 0x44);
	gm_StartFilteredEntitySearch(1, 0, 0x45);
	src_building = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (ev + 0xb0));
	dst_building = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ev)->f_b4.u32);
	saved_ctx = d3_CurrentContextIndex;
	e = gm_FindRecordById(((HE_ACTION_RECORD*) ev)->f_ac.s32);
	if (!e) {
		return;
	}
	he_ApplyTransportSpeedModifiers(ev, (char*) e);
	if (!ev[0xd0]) {
		cm_SendCancelCharacterActions(e->entity_id.u32);
		ch_StartMovement(e->entity_id.u32, dst_building->entity_id.u32, 0xffffffff, 0, 1, "Trans");
		*(unsigned int*) (ev + 0xec) =
			cm_RequestMoveObjekt(world_entry->entity_id.s32, src_building->entity_id.s32, e->entity_id.s32);
		ev[0xd0] = 1;
	}
	else if (ch_IsEntityNearBuildingDoor((char*) e, (unsigned char*) dst_building)) {
		*(unsigned int*) (ev + 0xec) =
			cm_RequestMoveObjekt(dst_building->entity_id.s32, world_entry->entity_id.s32, e->entity_id.s32);
		cm_RequestChrMoveToUniverse(
			e->entity_id.s32,
			dst_building->entity_id.s32,
			0xffffffff,
			"dummy_TRANSPORTER_ENTRY"
		);
		n7 = init_AllocateGebaeudeSceneSlot((unsigned char*) dst_building);
		d3_SelectSceneContext(n7, 1);
		if (he_PickRandomTransporterDummy(0)) {
			idx = ((char**) ((char*) d3_SceneCtxData.d3_Universes + 0xb0))[n7 * TRANSPORT_PATH_STRIDE];
			if (idx != 0 && d3sm_3D2SuperMap((float*) idx, position, (int*) &cellX, (int*) &cellY, (float*) map_out)) {
				cm_RequestWalkOnPath(e->entity_id.s32, cellX, cellY, n7);
			}
		}
		cm_RequestChangeBits(e->entity_id.s32, 0x13, 1, 0, 0x40);
		if (dst_building->type.c == 0x47) {
			io_FormatTextBuffer(
				buf,
				0x1c3b,
				1,
				0x1c39,
				dst_building->f_65.s32 * 0x2f4 + (int) gm_TownBaseBlock.gm_TownTable
			);
			if ((*(int*) ((char*) hud_State.main_FrameHandlerStack + main_FrameLoopDepth * 8) !=
					 (int) d2_RunTradeInventoryPanel ||
				 d2_InteriorBuilding != ((unsigned char*) dst_building)) &&
				!(e->f_20.u8 & 1) && !ev[0xf2]) {
				he_MessageBoxQuickjump(
					*(int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 4 + ((HE_ACTION_RECORD*) ev)->house * 0x21c),
					e->entity_id.s32,
					buf,
					0,
					0x609,
					dst_building->entity_id.s32,
					-1,
					0,
					"_NACHRICHTEN_HS_59"
				);
			}
		}
		else if (src_building->type.c == 0x47) {
			io_FormatTextBuffer(
				buf,
				0x1c3d,
				1,
				0x1c39,
				src_building->f_65.s32 * 0x2f4 + (int) gm_TownBaseBlock.gm_TownTable,
				dst_building->slot_index.u16,
				dst_building
			);
			if ((*(int*) ((char*) hud_State.main_FrameHandlerStack + main_FrameLoopDepth * 8) !=
					 (int) d2_RunTradeInventoryPanel ||
				 d2_InteriorBuilding != ((unsigned char*) dst_building)) &&
				!(e->f_20.u8 & 1) && !ev[0xf2]) {
				he_MessageBoxQuickjump(
					*(int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 4 + ((HE_ACTION_RECORD*) ev)->house * 0x21c),
					e->entity_id.s32,
					buf,
					0,
					0x609,
					dst_building->entity_id.s32,
					-1,
					0,
					"_NACHRICHTEN_HS_60"
				);
			}
		}
		else {
			prot = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[dst_building->type.u8];
			if (dst_building->type.c == 0x1e) {
				strcpy(key, "_NACHRICHTEN_HS_58");
			}
			else if (dst_building->type.c == 0x1f) {
				strcpy(key, "_NACHRICHTEN_HS_57");
			}
			else if (dst_building->type.c == 0x20) {
				strcpy(key, "_NACHRICHTEN_HS_56");
			}
			else {
				key[0] = 0;
			}
			if (prot->category != 0x1d && prot->category != 0x1f) {
				io_FormatTextBuffer(buf, 0x1c3f, 1, 0x1c39, dst_building->slot_index.u16, dst_building);
			}
			else if (gm_IsWarehouse((unsigned char*) dst_building)) {
				io_FormatTextBuffer(buf, 0x1c43);
			}
			else {
				io_FormatTextBuffer(buf, 0x1c44, dst_building);
			}
			if ((*(int*) ((char*) hud_State.main_FrameHandlerStack + main_FrameLoopDepth * 8) !=
					 (int) d2_RunTradeInventoryPanel ||
				 d2_InteriorBuilding != ((unsigned char*) dst_building)) &&
				!(e->f_20.u8 & 1) && !ev[0xf2]) {
				if (key[0]) {
					he_MessageBoxQuickjump(
						*(int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 4 +
								 ((HE_ACTION_RECORD*) ev)->house * 0x21c),
						e->entity_id.s32,
						buf,
						0,
						0x609,
						dst_building->entity_id.s32,
						-1,
						0,
						key
					);
				}
				else {
					he_MessageBoxQuickjump(
						*(int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 4 +
								 ((HE_ACTION_RECORD*) ev)->house * 0x21c),
						e->entity_id.s32,
						buf,
						0,
						0x609,
						dst_building->entity_id.s32,
						-1,
						0,
						0
					);
				}
			}
		}
		*(unsigned int*) (ev + 0x84) = cm_SendSetHE(3, ev);
	}
	else if (
		ev[0xd0] && ((HE_ACTION_RECORD*) ev)->f_d4 > 0x10 && (p = e->scene_object) != 0 && *(int*) (p + 0x128) == 0
	) {
		ch_StartMovement(e->entity_id.u32, dst_building->entity_id.u32, 0xffffffff, 0, 1, "Trans");
		((HE_ACTION_RECORD*) ev)->f_d4 = 0;
	}
	d3_SelectSceneContext(saved_ctx, 1);
}

/* --- he_RunTransport.c --- */

typedef struct HE_22_Slot21c {
	char pad0[2];
	unsigned char kind;
	char pad3;
	int id;
	char pad8[0x214];
} HE_22_Slot21c;
/* SIZE 0x21c */

int he_UnloadTransportCargoAtStop(void*, char);
int he_BuyTransportCargoAtStop(void*, char);
void cm_SendKillTransporter(int);
void he_SetActionSubject(char*, int);
void he_StepTransportCart(char*);
void he_StepTransportCarrier(char*);
void he_StepTransportEntry(char*);
void he_TransportStadtStadt(char*);
void d2_CloseWindow(int);

/* ADDRESS: GOLDTL 0x0055ea30 */
/* ADDRESS: GOLDDETL 0x00544c40 */
/* ADDRESS: GOLD 0x00556850 */
/* ADDRESS: GOLDDE 0x00556600 */
void he_RunTransport(char* action)
{
	BUILDING_RECORD* transit_building;
	char* required_type45_building;
	OBJECT_INSTANCE* transport;
	BUILDING_RECORD* destination_building;
	/* Cases 4 and 5 keep the town index in q's low byte: the reference
	   stores it at q's frame slot, and a separate char local gets its own
	   slot and reorders the frame. */
	char* q;
	float condition_chance_percent;
	float condition_chance_fraction;
	char* r;
	int n;
	char kind;
	char message_buffer[1128];
	/* One 0x14-byte frame object (esp+0xc in the reference) holds the
	   adjusted game time and later the destination building id. */
	union {
		pos14_7f4c00 time;
		int building_id;
		char raw[0x14];
	} scratch;

	if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) && (n = ((HE_ACTION_RECORD*) action)->pending_command_id) != -1) {
		if (!cm_GetCommandStatus(n)) {
			return;
		}
		((HE_ACTION_RECORD*) action)->pending_command_id = -1;
	}
	transit_building = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x44);
	required_type45_building = gm_StartFilteredEntitySearch(1, 0, 0x45);
	q = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b0);
	destination_building =
		(BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b4.s32);
	if (transit_building == 0 || q == 0 || destination_building == 0 || required_type45_building == 0) {
		((HE_ACTION_RECORD*) action)->action_state = -1;
	}
	transport = gm_FindRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	if (transport == 0) {
		goto ret190;
	}
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) == 0) {
			break;
		}
		((HE_ACTION_RECORD*) action)->f_e8 = -1;
		gm_AddTime(action + 0x52, 0, 0, 1);
		((HE_ACTION_RECORD*) action)->pending_command_id =
			((int (*)(int, unsigned char*)) cm_SendSetHE)(((HE_ACTION_RECORD*) action)->action_state + 1, action);
		return;
	case 1:
		if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) == 0) {
			break;
		}
		r = action + 0x52;
		if (gm_CompareGameTime(r, &(gm_ClockTimestampNow)) >= 0) {
			break;
		}
		n = ((HE_ACTION_RECORD*) action)->f_ec;
		if (n != -1 && !cm_GetCommandStatus(n)) {
			break;
		}
		n = ((HE_ACTION_RECORD*) action)->f_ec;
		if (n != -1 && cm_GetCommandStatus(n) == 2) {
			goto ret_minus1;
		}
		n = ((HE_ACTION_RECORD*) action)->f_c8.s32;
		((HE_ACTION_RECORD*) action)->f_ec = -1;
		if (n == 2) {
			he_StepTransportCart(action);
		}
		else if (n == 1) {
			he_StepTransportCarrier(action);
		}
		else if (n == 3) {
			he_TransportStadtStadt(action);
		}
		else if (n == 4) {
			he_StepTransportEntry(action);
		}
		else {
			ReportMessage("he_RunTransport: invalid type!");
		}
		((HE_ACTION_RECORD*) action)->f_d4 = ((HE_ACTION_RECORD*) action)->f_d4 + 1;
		*(pos14_7f4c00*) (action + 0x60) = (gm_ClockTimestampNow);
		r = action + 0x52;
		*(pos14_7f4c00*) r = (gm_ClockTimestampNow);
		gm_AddTime(r, 0, 5, 0);
		if (((HE_ACTION_RECORD*) action)->f_d4 == 5) {
			gm_ResolveEntityById(0, (void**) &q, 0, ((HE_ACTION_RECORD*) action)->f_ac.s32);
			if (gm_RandomMod(0x1e) > *(unsigned char*) (q + 0x12)) {
				io_FormatTextBuffer(message_buffer + 0x68, 0x1c46, *(unsigned short*) q * 2 + TXT_OBJEKT_NAMES);
				he_PostEntityMessage(
					(
						(HE_22_Slot21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					)[((HE_ACTION_RECORD*) action)->house]
						.id,
					-1,
					message_buffer + 0x68,
					0,
					0x5ec,
					0
				);
				cm_SendKillTransporter(*(int*) (q + 2));
				((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
				return;
			}
		}
		if (action[0xf1]) {
			return;
		}
		if (((HE_ACTION_RECORD*) action)->f_d4 < 5) {
			return;
		}
		condition_chance_percent = 0.0f;
		gm_ResolveEntityById(0, (void**) &q, 0, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		r = gm_SearchTable67(*(int*) (q + 0x1c));
		if (r != 0) {
			condition_chance_percent = (float) gm_GetBuildingTechEffect(r, 2, 1) + (100.0f);
		}
		if (((int*) (*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).snow_effect) != 0 &&
			*((int*) (*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).snow_effect) >
				0x64) {
			condition_chance_percent = (condition_chance_percent - (15.0f));
		}
		else {
			if (((int*) (*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).rain_effect) !=
					0 &&
				*((int*) (*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).rain_effect) >
					200) {
				condition_chance_percent = (condition_chance_percent - (10.0f));
			}
		}
		n = gm_RandomMod(0x69);
		condition_chance_fraction = (float) (condition_chance_percent * 0.01);
		if (n > condition_chance_fraction * *(unsigned char*) (q + 0x12)) {
			if ((((HE_22_Slot21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) action)->house]
						 .kind == 6 ||
				 ((HE_22_Slot21c*) ((char*) (&spiel_ActorSlots
												  .gm_EntitySlotTable)))[((HE_ACTION_RECORD*) action)->house]
						 .kind == 7) &&
				(*(unsigned char*) (q + 0x20) & 1) == 0) {
				io_FormatTextBuffer(message_buffer + 0x68, 0x1c45);
				he_PostEntityMessage(
					(
						(HE_22_Slot21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					)[((HE_ACTION_RECORD*) action)->house]
						.id,
					-1,
					message_buffer + 0x68,
					0,
					0x608,
					0
				);
			}
			gm_ChangeObjektZustand(*(int*) (q + 2), -0xa);
			action[0xf1] = 2;
			return;
		}
		action[0xf1] = 1;
		return;
	case 2:
		if ((((HE_ACTION_RECORD*) action)->flags.u8 == 0) & 2) {
			break;
		}
		n = ((HE_ACTION_RECORD*) action)->f_ec;
		if (n == -1 || cm_GetCommandStatus(n)) {
			((HE_ACTION_RECORD*) action)->f_ec = -1;
			gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b4.s32);
			scratch.time = (gm_ClockTimestampNow);
			gm_AddTime((char*) &scratch.time, 0, 0, 1);
			r = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b4.s32);
			scratch.building_id = *(int*) (r + 1);
			cm_RequestSysMessage(4, &scratch.building_id);
			if ((d2_VisitedBuilding) == r || (d2_InteriorBuilding) == r) {
				sb_PlayVoice((d3snd_CartSampleBank), "Karrenrumpeln_r", 1, 0x3f, 0x7f, 0, 0);
			}
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(3, action);
			return;
		}
		break;
	case 3:
		if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) == 0) {
			break;
		}
		if (action[0xf2] != 0) {
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(4, action);
			return;
		}
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
		return;
	case 4:
		if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) == 0) {
			break;
		}
		(*(char*) &q) = (gm_ActiveTownIndex);
		r = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b4.s32);
		if (*r == 'G') {
			(*(char*) &q) = *(unsigned char*) (r + 0x65);
		}
		he_UnloadTransportCargoAtStop(transport, (*(char*) &q));
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(5, action);
		return;
	case 5:
		if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) == 0) {
			break;
		}
		r = gm_GetChainNodeAtIndex(transport->route_points.s32, transport->transport_route_index.s32);
		if (r == 0) {
			goto ret_minus1;
		}
		r = gm_SearchTable67(*(int*) (r + 4));
		if (r == 0) {
			goto ret_minus1;
		}
		if (gm_IsGebaeudeOpen(r, 0, 0) != 0) {
			kind = *r;
			(*(char*) &q) = (gm_ActiveTownIndex);
			if (kind == 'G') {
				(*(char*) &q) = *(unsigned char*) (r + 0x65);
			}
			he_BuyTransportCargoAtStop(transport, (*(char*) &q));
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
			return;
		}
		r = action + 0x52;
		*(pos14_7f4c00*) r = (gm_ClockTimestampNow);
		gm_AddTime(r, 0, 0xf, 0);
		return;
	case -2:
		he_SetActionSubject(action, *((unsigned short*) gm_CityEntity));
		if (((HE_ACTION_RECORD*) action)->f_c4.s32 == transit_building->entity_id.s32) {
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(1, action);
			return;
		}
		if (((HE_ACTION_RECORD*) action)->f_c4.s32 == destination_building->entity_id.s32) {
		ret_minus1:
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
			return;
		}
		if (((HE_ACTION_RECORD*) action)->f_c4.s32 == *(int*) (q + 1)) {
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(1, action);
		}
		break;
	case -1:
		r = (char*) gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) != 0) {
			if (r == 0) {
				goto ret190;
			}
			if (gm_RandomMod(100) > 0x4b) {
				gm_ChangeObjektZustand(*(int*) (r + 2), -2);
			}
			if (((HE_ACTION_RECORD*) action)->f_e8 != -1) {
				d2_CloseWindow(((HE_ACTION_RECORD*) action)->f_e8);
			}
		}
		if (r != 0) {
			*(int*) (r + 0x24) = 0;
			*(unsigned char*) (r + 0x13) = *(unsigned char*) (r + 0x13) & 0xbf;
		}
		goto ret190;
	default:
		break;
	}
	return;
ret190:
	he_FreeAction(action);
}

/* --- he_StartReparatur.c --- */

/* ADDRESS: GOLDDETL 0x00545400 */
/* ADDRESS: GOLDDE 0x00556dc0 */
void he_StartReparatur(char* action)
{
	OBJECT_INSTANCE* subentity;

	subentity = 0;
	*(pos14_7f4c00*) (action + 0xc0) = *(pos14_7f4c00*) (action + 0x44);
	gm_AddTime(
		(pos14_7f4c00*) (action + 0xc0),
		0,
		((HE_ACTION_RECORD*) action)->f_b8 * ((HE_ACTION_RECORD*) action)->f_b0,
		0
	);
	*(pos14_7f4c00*) (action + 0x52) = *(pos14_7f4c00*) (action + 0x44);
	gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 0, 1);
	gm_ResolveEntityById(0, (void**) (&subentity), 0, ((HE_ACTION_RECORD*) action)->f_ac.s32);
	if (subentity != 0) {
		if ((subentity->f_13.u8 & 0x20) != 0) {
			he_FreeAction((void*) action);
			return;
		}
		cm_RequestChangeBits(subentity->entity_id.s32, 0x13, 1, 0x20, 0);
	}
	*(pos14_7f4c00*) (action + 0x60) = gm_ClockTimestampNow;
	((HE_ACTION_RECORD*) action)->f_b4.s32 = subentity->condition_percent.u8 + ((HE_ACTION_RECORD*) action)->f_b0 < 100
												 ? subentity->condition_percent.u8 + ((HE_ACTION_RECORD*) action)->f_b0
												 : 100;
}

/* --- he_RunObjektReparatur.c --- */
void cm_RequestChangeAttribute(void);

/* One stage of the message-box tick; state lives at +0x70 of the caller's record. */
/* ADDRESS: GOLDTL 0x0055f300 */
/* ADDRESS: GOLDDE 0x00556ed0 */
/* ADDRESS: GOLD 0x00557120 */
/* ADDRESS: GOLDDETL 0x00545510 */
void he_RunObjektReparatur(char* e)
{
	void* item;
	char ch;
	char buf[128];
	int* msg;
	int* p;
	int i;

	item = 0;
	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		msg = (int*) (e + 0x60);
		i = gm_GetElapsedMinutes(msg, &gm_ClockTimestampNow);
		item = gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (item == 0) {
			item = gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
			he_FreeAction(e);
			return;
		}
		if ((int) *((unsigned char*) item + 0x12) < ((HE_ACTION_RECORD*) e)->f_b4.s32) {
			gm_ChangeObjektZustand(((HE_ACTION_RECORD*) e)->f_ac.s32, i / ((HE_ACTION_RECORD*) e)->f_b8);
			*(pos14_7f4c00*) (e + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((e + 0x52), 0, ((HE_ACTION_RECORD*) e)->f_b8 * 2, 0);
		}
		else {
			((HE_ACTION_RECORD*) e)->action_state = ((HE_ACTION_RECORD*) e)->action_state + 1;
		}
		msg[0] = ((int*) &gm_ClockTimestampNow)[0];
		msg[1] = ((int*) &gm_ClockTimestampNow)[1];
		msg[2] = ((int*) &gm_ClockTimestampNow)[2];
		*(unsigned short*) (msg + 3) = *(unsigned short*) ((char*) &gm_ClockTimestampNow + 0xc);
		return;
	case 1:
		gm_ResolveEntityById(0, &item, 0, ((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (((HE_ACTION_RECORD*) e)->f_d8 != 0) {
			io_FormatTextBuffer(buf, 0x1c49, (((OBJECT_INSTANCE*) item)->type.u16) * 2 + TXT_OBJEKT_NAMES);
			p = (int*) gm_FindBuildingPrimarySlot((unsigned char*) gm_SearchTable67(((HE_ACTION_RECORD*) e)->f_10));
			if (p != 0) {
				he_MessageBoxQuickjump(
					*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + (((HE_ACTION_RECORD*) e)->house) * 0x21c +
							 4),
					-1,
					buf,
					0,
					0x5ec,
					((HE_ACTION_RECORD*) e)->f_10,
					((OBJECT_INSTANCE*) p)->entity_id.s32,
					0,
					"_NACHRICHTEN_HS_55"
				);
			}
			else {
				he_MessageBoxQuickjump(
					*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + (((HE_ACTION_RECORD*) e)->house) * 0x21c +
							 4),
					-1,
					buf,
					0,
					0x5ec,
					((HE_ACTION_RECORD*) e)->f_10,
					-1,
					0,
					"_NACHRICHTEN_HS_55"
				);
			}
		}
		cm_RequestChangeBits(((OBJECT_INSTANCE*) item)->entity_id.s32, 0x13, 1, 0, 0x20);
		ch = e[0xb4];
		cm_BeginPacketFieldDelta(item, ((OBJECT_INSTANCE*) item)->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0x12, &ch);
		cm_RequestChangeAttribute();
		he_FreeAction(e);
		return;
	case -2:
	case -1:
		gm_ResolveEntityById(0, &item, 0, ((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (item != 0) {
			cm_RequestChangeBits(((OBJECT_INSTANCE*) item)->entity_id.s32, 0x13, 1, 0, 0x20);
		}
		he_FreeAction(e);
		return;
	default:
		return;
	}
}

/* --- he_event_messagebox.c --- */

void d2_CenterDialogWindows(int);
void d2_HighlightSelectedControl(int);
void sb_StopVoice(void*, int);
int cut_RemoveParticipant(int, int);
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);
void io_ClearInputState(void);

/* ADDRESS: GOLDTL 0x0055f590 */
/* ADDRESS: GOLDDETL 0x005457a0 */
/* ADDRESS: GOLD 0x005573b0 */
/* ADDRESS: GOLDDE 0x00557160 */
void he_StartEventMessagebox(char* e)
{
	((HE_ACTION_RECORD*) e)->action_state = 0;
	((HE_ACTION_RECORD*) e)->f_ec = 0;
	if (((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2))[((HE_ACTION_RECORD*) e)->house]
			.kind == 6) {
		return;
	}
	he_FreeAction(e);
}

/* One stage of the event message-box tick; state lives at +0x70. */
/* ADDRESS: GOLDTL 0x0055f5c0 */
/* ADDRESS: GOLDDETL 0x005457d0 */
/* ADDRESS: GOLD 0x005573e0 */
/* ADDRESS: GOLDDE 0x00557190 */
void he_RunEventMessagebox(char* e)
{
	char text[0x80];
	char* win;
	char* rec;
	char* str;

	if (gm_LocalPlayerSlot != ((HE_ACTION_RECORD*) e)->house) {
		return;
	}
	if (!gm_InWorldHud) {
		return;
	}

	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 2) {
			win = 0;
			if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 1) {
				d2_CreateActionPopupSlot(e, 0, 0, "misc\\EventMessagebox_QJ_BIG", ((HE_ACTION_RECORD*) e)->f_ac.s32);
			}
			else {
				d2_CreateActionPopupSlot(e, 0, 0, "misc\\EventMessagebox_QJ", ((HE_ACTION_RECORD*) e)->f_ac.s32);
			}
			if (*(int*) (e + 0x74) == 0) {
				he_FreeAction(e);
				return;
			}
			if (d2_VisitedBuilding != 0) {
				win = d2_VisitedBuilding;
			}
			else if (d2_InteriorBuilding != 0) {
				win = d2_InteriorBuilding;
			}
			d2_SetForm(*(int*) (*(int*) (e + 0x74) + 8), 1);
			if (win != 0 && *(int*) (win + 1) == ((HE_ACTION_RECORD*) e)->f_b0 && *(unsigned char*) (e + 0xbc) == 0 &&
				((sv_SelectedBuilding != 0 && *(int*) (sv_SelectedBuilding + 2) == ((HE_ACTION_RECORD*) e)->f_b4.s32) ||
				 ((HE_ACTION_RECORD*) e)->f_b4.s32 == -1)) {
				io_AppendText((void*) 0x1ba2);
			}
			else {
				io_AppendText((void*) 0x1ba1);
			}
		}
		else if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 1) {
			d2_CreateActionPopupSlot(e, 0, 0, "misc\\EventMessagebox_BIG", ((HE_ACTION_RECORD*) e)->f_ac.s32);
			if (*(int*) (e + 0x74) == 0) {
				goto done;
			}
			d2_SetForm(*(int*) (*(int*) (e + 0x74) + 8), 1);
			io_AppendText((void*) 0x1ba3);
		}
		else if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 0x20) {
			d2_CreateActionPopupSlot(e, 0, 0, "misc\\EventMsgbox_History", ((HE_ACTION_RECORD*) e)->f_ac.s32);
			if (*(int*) (e + 0x74) == 0) {
				goto done;
			}
			d2_SetForm(*(int*) (*(int*) (e + 0x74) + 8), 1);
			io_AppendText((void*) 0x1ba3);
		}
		else if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 4) {
			d2_CreateActionPopupSlot(e, 0, 0, "misc\\EventMessagebox_Cutscenes", ((HE_ACTION_RECORD*) e)->f_ac.s32);
		}
		else if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 0x40) {
			d2_CreateActionPopupSlot(e, 0, 0, "misc\\EventMessagebox_Help", ((HE_ACTION_RECORD*) e)->f_ac.s32);
		}
		else {
			d2_CreateActionPopupSlot(e, 0, 0, "misc\\EventMessagebox", ((HE_ACTION_RECORD*) e)->f_ac.s32);
			if (*(int*) (e + 0x74) == 0) {
				goto done;
			}
			d2_SetForm(*(int*) (*(int*) (e + 0x74) + 8), 1);
			io_AppendText((void*) 0x7d);
		}
	done:
		if (*(int*) (e + 0x74) == 0) {
			he_FreeAction(e);
			return;
		}
		d2_CenterDialogWindows(*(int*) (*(int*) (e + 0x74) + 8));
		d2_SetForm(*(int*) (*(int*) (e + 0x74) + 8), 0);
		io_AppendText(str_fmt_s, *(int*) (e + 0x7c));
		if (gm_InWorldHud != 2) {
			sb_PlayVoice((int) d3snd_SystemSampleBank, "NeueMessage_s_01", 1, 0x3f, 0x7f, 0, 0);
		}
		if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 8) {
			d2_HighlightSelectedControl(*(int*) (e + 0x74));
		}
		if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 0x10) {
			str = *(char**) (e + 0x7c) + strlen(*(char**) (e + 0x7c)) + 1;
			memcpy(text, str, strlen(str) + 1);
			((HE_ACTION_RECORD*) e)->f_ec = d3snd_QueueSound(-7, 0, text, 0, 0x7d0);
		}
		*(pos14_7f4c00*) (e + 0x44) = gm_ClockTimestampNow;
		*(pos14_7f4c00*) (e + 0x52) = gm_ClockTimestampNow;

		if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 4) {
			gm_AddTime(e + 0x52, 0x18, 0, 0);
		}
		else {
			gm_AddTime(e + 0x52, 8, 0, 0);
			if (((HE_ACTION_RECORD*) e)->due_hour.u16 < 6) {
				gm_AddTime(e + 0x52, 8, 0, 0);
			}
		}
		((HE_ACTION_RECORD*) e)->action_state = ((HE_ACTION_RECORD*) e)->action_state + 1;
		return;
	case 1:
		if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 4) {
			rec = cut_FindCutsceneById(((HE_ACTION_RECORD*) e)->f_b8);
			if (rec == 0) {
				((HE_ACTION_RECORD*) e)->action_state = -1;
				goto tail;
			}
			if (gm_CompareGameTime(&gm_ClockTimestampNow, rec + 0x18) <= 0) {
				goto tail;
			}
			if (*(unsigned char*) (rec + 0x26) & 0x80) {
				if (!((((HE_ACTION_RECORD*) e)->f_f0.u8 & 2) && ((HE_ACTION_RECORD*) e)->f_b0 != -1 &&
					  (*(unsigned char*) (rec + 0x26) & 0x10))) {
					*(int*) (rec + 4) = 1;
				}
				goto exit_b;
			}
			if (gm_ClientModeFlags & 8) {
				cut_RemoveParticipant(
					((HE_ACTION_RECORD*) e)->f_b8,
					*(int*) (gm_LocalPlayerSlot * 0x21c +
							 (unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)))
				);
			}
			else if (gm_ClientModeFlags & 4) {
				cm_RequestRemoveCutsceneParticipant(
					((HE_ACTION_RECORD*) e)->f_b8,
					*(int*) (gm_LocalPlayerSlot * 0x21c +
							 (unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)))
				);
			}
			((HE_ACTION_RECORD*) e)->action_state = -1;
			goto tail;
		}
		else if (gm_CompareGameTime(&gm_ClockTimestampNow, e + 0x52) > 0) {
			if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 0x40) {
				if (!(gm_ClientModeFlags & 4)) {
					*(int*) &tb_TimerPaused = 0;
				}
			}
			d2_CloseActionPopup(e);
			he_FreeAction(e);
			return;
		}
	tail:
		if (*(int*) (e + 0x74) == 0) {
			return;
		}
		if (d2_mouse_TailRegistry.he_ActivePromptActorId != *(int*) (*(int*) (e + 0x74) + 8)) {
			if (!d2_UiActionModalActive) {
				return;
			}
			if (tp_d2_ActiveHudSlot != *(int*) (e + 0x74)) {
				return;
			}
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == -1) {
			if (!d2_UiActionModalActive) {
				return;
			}
			if (tp_d2_ActiveHudSlot != *(int*) (e + 0x74)) {
				return;
			}
			goto test_dl;
		}
#if defined(REBREW_GOLD)
		if (d2_MouseInputTables.d2_DialogButtonAction != 0) {
#else
		if (d2_MouseInputTables.d2_DialogButtonAction != 2) {
#endif
			if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				goto body1;
			}
		test_dl:
			if (!d2_UiActionModalActive) {
				goto exit_a;
			}
		body1:
			{
				if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 4) {
					rec = cut_FindCutsceneById(((HE_ACTION_RECORD*) e)->f_b8);
					if (rec != 0) {
						if (*(unsigned char*) (rec + 0x26) & 0x80) {
							if (!((((HE_ACTION_RECORD*) e)->f_f0.u8 & 2) && ((HE_ACTION_RECORD*) e)->f_b0 != -1 &&
								  (*(unsigned char*) (rec + 0x26) & 0x10))) {
								*(int*) (rec + 4) = 1;
							}
						}
						else if (gm_ClientModeFlags & 8) {
							cut_RemoveParticipant(
								((HE_ACTION_RECORD*) e)->f_b8,
								*(int*) (gm_LocalPlayerSlot * 0x21c +
										 (unsigned long) ((char (*)[])(
											 (char*) &spiel_ActorSlots.gm_EntitySlotTable + 0x4
										 )))
							);
						}
						else if (gm_ClientModeFlags & 4) {
							cm_RequestRemoveCutsceneParticipant(
								((HE_ACTION_RECORD*) e)->f_b8,
								*(int*) (gm_LocalPlayerSlot * 0x21c +
										 (unsigned long) ((char (*)[])(
											 (char*) &spiel_ActorSlots.gm_EntitySlotTable + 0x4
										 )))
							);
						}
					}
				}
				if ((((HE_ACTION_RECORD*) e)->f_f0.u8 & 0x10) && ((HE_ACTION_RECORD*) e)->f_ec != 0) {
					sb_StopVoice(*(void**) (e + 0xec), 0);
					((HE_ACTION_RECORD*) e)->f_ec = 0;
				}
				if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 0x40) {
					if (!(*&gm_ClientModeFlags & 4)) {
						*(int*) &tb_TimerPaused = 0;
					}
				}
			}
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) != 0) {
				io_MessageBoxClickPending = 1;
				io_ClearInputState();
			}
			d2_CloseActionPopup(e);
			he_FreeAction(e);
		exit_a:
			d2_UiActionModalActive = 0;
			return;
		}
		else {
			if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 4) {
				rec = cut_FindCutsceneById(((HE_ACTION_RECORD*) e)->f_b8);
				if (!((((HE_ACTION_RECORD*) e)->f_f0.u8 & 2) && ((HE_ACTION_RECORD*) e)->f_b0 != -1 &&
					  (*(unsigned char*) (rec + 0x26) & 0x10))) {
					*(int*) (rec + 4) = 1;
				}
			}
			if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 2) {
				rec = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
				if (rec == 0) {
					return;
				}
				d2_EnterBuildingObjekt(rec, ((HE_ACTION_RECORD*) e)->f_b4.s32, e + 0xbc);
			}
			if ((((HE_ACTION_RECORD*) e)->f_f0.u8 & 0x10) && ((HE_ACTION_RECORD*) e)->f_ec != 0) {
				sb_StopVoice(*(void**) (e + 0xec), 0);
				((HE_ACTION_RECORD*) e)->f_ec = 0;
			}
			if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 0x40) {
				if (!(*&gm_ClientModeFlags & 4)) {
					*(int*) &tb_TimerPaused = 0;
				}
			}
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) != 0) {
				io_MessageBoxClickPending = 1;
				io_ClearInputState();
			}
			goto exit_b;
		}
	exit_clear:
		if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 0x40) {
			if (!(*&gm_ClientModeFlags & 4)) {
				*(int*) &tb_TimerPaused = 0;
			}
		}
	exit_b:
		d2_CloseActionPopup(e);
		he_FreeAction(e);
		return;
	case -2:
	case -1:
		if ((((HE_ACTION_RECORD*) e)->f_f0.u8 & 0x10) && ((HE_ACTION_RECORD*) e)->f_ec != 0) {
			sb_StopVoice(*(void**) (e + 0xec), 0);
			((HE_ACTION_RECORD*) e)->f_ec = 0;
		}
		goto exit_clear;
	default:
		return;
	}
}

/* --- he_StartBuildingExpansion.c --- */
typedef struct {
	short w[7];
} HE_26_Rec14;
/* SIZE 0xe */

void he_StartBuildingExpansion(char* e)
{
	*(HE_26_Rec14*) (e + 0x52) = *(HE_26_Rec14*) (e + 0x44);
	gm_AddTime(e + 0x52, 2, 0, 0);
}

/* --- he_RunBuildingExpansion.c --- */
/* SIZE 0xe */
/* SIZE 0x21c */

void cm_RequestChangeAttribute(void);

/* ADDRESS: GOLDTL 0x0055fd10 */
/* ADDRESS: GOLDDETL 0x00545ee0 */
/* ADDRESS: GOLDDE 0x005578a0 */
void he_RunBuildingExpansion(char* u)
{
	OBJECT_INSTANCE* h;
	int v;
	char text[0x400];
	unsigned char* p;
	BUILDING_PROTOTYPE* t;
	char* r;
	char* w;
	int a;
	int b;
	int off;
	int msg;

	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		((HE_ACTION_RECORD*) u)->action_state += 1;
		return;
	case 1:
		if (gm_CompareGameTime((pos14_7f4c00*) (u + 0x52), &gm_ClockTimestampNow) >= 0) {
			return;
		}
		gm_ResolveEntityById(0, (void**) (&h), 0, ((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (h == 0) {
			goto kill;
		}
		v = 1;
		p = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) u)->f_10);
		if (p == 0) {
			goto kill;
		}
		t = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*p];
		if (h->type.s16 != 0x116) {
			a = t->dimension_240;
			b = t->dimension_241;
		}
		else {
			a = b = t->dimension_242;
		}
		if (((HE_ACTION_RECORD*) u)->f_b0 > 0) {
			((HE_ACTION_RECORD*) u)->f_b0 -= 1;
			if (h->f_1c.u8[0] < a) {
				cm_BeginPacketFieldDelta((char*) h, h->entity_id.s32);
				off = ((char*) h) - cm_AttrDeltaBase + 0x1c;
				cm_AppendPacketFieldValue(1, 1, off, &v);
				cm_RequestChangeAttribute();
			}
		}
		else if (((HE_ACTION_RECORD*) u)->f_b4.s32 > 0) {
			((HE_ACTION_RECORD*) u)->f_b4.s32 -= 1;
			if (h->f_1c.u8[1] < b) {
				cm_BeginPacketFieldDelta((char*) h, h->entity_id.s32);
				off = ((char*) h) - cm_AttrDeltaBase + 0x1d;
				cm_AppendPacketFieldValue(1, 1, off, &v);
				cm_RequestChangeAttribute();
			}
		}
		if (((HE_ACTION_RECORD*) u)->f_b4.s32 != 0 || ((HE_ACTION_RECORD*) u)->f_b0 != 0) {
			*(pos14_7f4c00*) (u + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 0xf, 0);
			return;
		}
		msg = 0x5f6;
		p = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) u)->f_10);
		if (p == 0) {
			goto kill;
		}
		r = gm_FindBuildingOwner((int) p);
		if (r != 0 && (((ENTITY_SLOT*) r)->f_1b4.u8 & 1)) {
			msg = 0x60b;
		}
		w = gm_FindBuildingPrimarySlot(p);
		io_FormatTextBuffer(text, 0x1bba, p);
		if (w != 0) {
			he_MessageBoxQuickjump(
				((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) u)->house]
					.entity_id,
				-1,
				text,
				0,
				msg,
				((BUILDING_RECORD*) p)->entity_id.s32,
				((OBJECT_INSTANCE*) w)->entity_id.s32,
				0,
				0
			);
		}
		else {
			he_MessageBoxQuickjump(
				((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) u)->house]
					.entity_id,
				-1,
				text,
				0,
				msg,
				((BUILDING_RECORD*) p)->entity_id.s32,
				-1,
				0,
				0
			);
		}
		he_FreeAction(u);
		break;
	case -2:
	case -1:
	kill:
		he_FreeAction(u);
		break;
	}
}

/* --- he_StartLagerErweitern.c --- */
typedef struct {
	short w[7];
} HE_28_Rec14;
/* SIZE 0xe */

/* ADDRESS: GOLDTL 0x0055ffa0 */
/* ADDRESS: GOLDDETL 0x00546170 */
/* ADDRESS: GOLD 0x00557d80 */
/* ADDRESS: GOLDDE 0x00557b30 */
void he_StartLagerErweitern(char* e)
{
	*(HE_28_Rec14*) (e + 0x52) = *(HE_28_Rec14*) (e + 0x44);
	gm_AddTime(e + 0x52, 2, 0, 0);
}

/* --- he_RunLagerErweitern.c --- */

void cm_RequestChangeAttribute(void);
/* ADDRESS: GOLD 0x00557dc0 */
/* ADDRESS: GOLDTL 0x0055ffe0 */
/* ADDRESS: GOLDDETL 0x005461b0 */
/* ADDRESS: GOLDDE 0x00557b70 */
void he_RunLagerErweitern(char* action)
{
	char* next_update_time;
	char buf[1024];
	int warehouse_object_and_quantity[2];
	BUILDING_RECORD* warehouse_building;
	char* building_owner;
	int primary_slot_object;
	int message_id;
	int recipient_entity_id;
	int building_entity_id;
	int primary_slot_entity_id;

	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		((HE_ACTION_RECORD*) action)->action_state = ((HE_ACTION_RECORD*) action)->action_state + 1;
		return;
	case 1:
		next_update_time = action + 0x52;
		break;
	case 0xfffffffe:
	case 0xffffffff:
		he_FreeAction((void*) action);
		return;
	default:
		return;
	}
	if (gm_CompareGameTime(next_update_time, (char*) &gm_ClockTimestampNow) >= 0) {
		return;
	}
	warehouse_object_and_quantity[1] = 1;
	gm_ResolveEntityById(0, (void**) warehouse_object_and_quantity, 0, *(unsigned int*) (action + 0xac));
	if (warehouse_object_and_quantity[0]) {
		cm_BeginPacketFieldDelta(
			(char*) warehouse_object_and_quantity[0],
			*(int*) ((char*) warehouse_object_and_quantity[0] + 2)
		);
		cm_AppendPacketFieldValue(
			4,
			1,
			(warehouse_object_and_quantity[0] - (int) cm_AttrDeltaBase) + 0xe,
			&warehouse_object_and_quantity[1]
		);
		cm_RequestChangeAttribute();
		if (--((HE_ACTION_RECORD*) action)->f_b0 <= 0) {
			message_id = 0x606;
			warehouse_building = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
			if (warehouse_building) {
				building_owner = (char*) gm_FindBuildingOwner((int) warehouse_building);
				if (building_owner != 0 && (((ENTITY_SLOT*) building_owner)->f_1b4.u8 & 1)) {
					message_id = 0x60b;
				}
				primary_slot_object = (int) gm_FindBuildingPrimarySlot(warehouse_building);
				io_FormatTextBuffer(buf, 0x1bbb, warehouse_building);

				if (primary_slot_object) {
					primary_slot_entity_id = ((OBJECT_INSTANCE*) primary_slot_object)->entity_id.s32;
					building_entity_id = warehouse_building->entity_id.s32;
					recipient_entity_id = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
												   (((HE_ACTION_RECORD*) action)->house) * 0x21c);
					he_MessageBoxQuickjump(
						recipient_entity_id,
						-1,
						buf,
						0,
						message_id,
						building_entity_id,
						primary_slot_entity_id,
						0,
						0
					);
				}
				else {
					building_entity_id = warehouse_building->entity_id.s32;
					recipient_entity_id = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
												   (((HE_ACTION_RECORD*) action)->house) * 0x21c);
					he_MessageBoxQuickjump(recipient_entity_id, -1, buf, 0, message_id, building_entity_id, -1, 0, 0);
				}
				he_FreeAction((void*) action);
				return;
			}
		}
		else {
			*(pos14_7f4c00*) next_update_time = gm_ClockTimestampNow;
			gm_AddTime(next_update_time, 0, 0xf, 0);
			return;
		}
	}
	else {
		ReportMessage("he_RunLagerErweitern():Wrong LagerID...");
		he_FreeAction((void*) action);
		return;
	}
	he_FreeAction(action);
}

/* --- he_StartKraeuter.c --- */

/* ADDRESS: GOLDDETL 0x005463b0 */
/* ADDRESS: GOLDDE 0x00557d70 */
void he_StartKraeuter(char* o)
{
	int any;
	int i;
	unsigned short* e;

	any = 0;
	for (i = 0; i < ((HE_ACTION_RECORD*) o)->f_ac.u8[0]; i++) {
		e = gm_LookupEntityRecordById(((int*) (o + 0x8c))[i]);
		if (e != 0) {
			any |= 1;
			he_AssignActionSlot(0, 0, *e, o);
		}
	}
	if (any == 0) {
		he_FreeAction(o);
		return;
	}
	*(pos14_7f4c00*) (o + 0x52) = gm_ClockTimestampNow;
	((HE_ACTION_RECORD*) o)->action_state = 1;
	gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 5, 0);
}

/* --- he_RunKraeuter.c --- */

typedef struct {
	unsigned char kind;
	unsigned char unknown01[0x24c];
} Building560290;

int gm_eval_SlotVoll(char*, int, int);

/* One step of the building placement state machine: validate the current
 * cell, pick the nearest matching entity or neighbour, place the icon and
 * advance the state. */
/* ADDRESS: GOLDTL 0x00560290 */
/* ADDRESS: GOLDDETL 0x00546460 */
/* ADDRESS: GOLDDE 0x00557e20 */
void he_RunKraeuter(char* action)
{
	struct {
		char text[1024];
		char name[512];
	} HE_31_buf;
	int win;
	int value;
	BUILDING_RECORD* nearest;
	int rec;

	win = gm_GetSeason(&gm_ClockTimestampNow);
	value = *(int*) ((char*) &gm_ClockTimestampNow + 0x4) & 0xffff;
	nearest = 0;
	if ((!(gm_BuildingCloseHours[win] <= (float) value) && !((float) value < gm_BuildingOpenHours[win])) ||
		((HE_ACTION_RECORD*) action)->action_state == -1 || ((HE_ACTION_RECORD*) action)->action_state == -2) {
		if (((HE_ACTION_RECORD*) action)->house != 0xffff && ((HE_ACTION_RECORD*) action)->owner != -1) {
			switch (((HE_ACTION_RECORD*) action)->action_state) {
			case 1: {
				float here[4];
				float nextp[4];
				float best;
				float dx;
				float dy;
				float dz;
				float dist;
				BUILDING_RECORD* cur;
				int idx;

				cur = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
				if (!cur) {
					goto nearest_failed;
				}
				best = 1.0e8f;
				d3_TransformPoint((char*) cur->scene_object.s32, (float*) (cur->scene_object.s32 + 0x4c), here);
				cur = gm_StartFilteredEntitySearch(1, 5, 0xb);
				if (!cur) {
					goto nearest_failed;
				}
				do {
					d3_TransformPoint((char*) cur->scene_object.s32, (float*) (cur->scene_object.s32 + 0x4c), nextp);
					dx = nextp[0] - here[0];
					dy = nextp[1] - here[1];
					dz = nextp[2] - here[2];
					dist = sqrt(dz * dz + dy * dy + dx * dx);
					if (dist < best) {
						best = dist;
						nearest = cur;
					}
					cur = gm_FindNextFilteredEntity();
				} while (cur);
				if (!nearest) {
				nearest_failed:
					((HE_ACTION_RECORD*) action)->action_state = -1;
					return;
				}
				((HE_ACTION_RECORD*) action)->f_b4.s32 = nearest->entity_id.s32;
				for (idx = 0; idx < ((HE_ACTION_RECORD*) action)->f_ac.u8[0]; idx++) {
					if (gm_LookupEntityRecordById(((int*) (action + 0x8c))[idx])) {
						cm_SendCancelCharacterActions(((int*) (action + 0x8c))[idx]);
						ch_StartMovement(((int*) (action + 0x8c))[idx], nearest->entity_id.s32, -1, 0, 0, "Kr\xe4uter");
					}
				}
				((HE_ACTION_RECORD*) action)->action_state = ((HE_ACTION_RECORD*) action)->action_state + 1;
				return;
			}
			case 2: {
				unsigned char* target_building;
				int idx;

				target_building = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b4.u32);
				if (!target_building) {
					((HE_ACTION_RECORD*) action)->action_state = -1;
					return;
				}
				for (idx = 0; idx < ((HE_ACTION_RECORD*) action)->f_ac.u8[0]; idx++) {
					rec = (int) gm_LookupEntityRecordById(((int*) (action + 0x8c))[idx]);
					if (rec && !gm_IsEntityAtBuilding((void*) rec, target_building)) {
						((HE_ACTION_RECORD*) action)->action_state = 2;
						gm_AddTime(action + 0x52, 0, 5, 0);
						return;
					}
				}
				((HE_ACTION_RECORD*) action)->action_state = 3;
				gm_AddTime(action + 0x52, 0, 10, 0);
				return;
			}
			case 3: {
				BUILDING_RECORD* ent;
				int found;
				int idx;

				found = 0;
				ent = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
				if (!ent) {
					((HE_ACTION_RECORD*) action)->action_state = -1;
					return;
				}
				for (idx = 0; idx < ((HE_ACTION_RECORD*) action)->f_ac.u8[0]; idx++) {
					if (gm_LookupEntityRecordById(((int*) (action + 0x8c))[idx])) {
						found |= 1;
						cm_SendCancelCharacterActions(((int*) (action + 0x8c))[idx]);
						ch_StartMovement(
							((int*) (action + 0x8c))[idx],
							ent->entity_id.s32,
							((HE_ACTION_RECORD*) action)->f_b0,
							0,
							0,
							"Kr\xe4uter"
						);
					}
				}
				if (found) {
					((HE_ACTION_RECORD*) action)->action_state = 4;
					gm_AddTime(action + 0x52, 0, 5, 0);
					return;
				}
				break;
			}
			case 4: {
				char* q;
				unsigned char* target_building;
				unsigned short* id;
				int season;
				int idx;
				int amount;

				target_building = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
				if (!target_building) {
					break;
				}
				for (idx = 0; idx < ((HE_ACTION_RECORD*) action)->f_ac.u8[0]; idx++) {
					rec = (int) gm_LookupEntityRecordById(((int*) (action + 0x8c))[idx]);
					if (rec && !gm_IsEntityAtBuilding((void*) rec, target_building)) {
						((HE_ACTION_RECORD*) action)->action_state = 4;
						gm_AddTime(action + 0x52, 0, 5, 0);
						return;
					}
				}
				for (idx = 0; idx < ((HE_ACTION_RECORD*) action)->f_ac.u8[0]; idx++) {
					id = (unsigned short*) gm_LookupEntityRecordById(((int*) (action + 0x8c))[idx]);
					if (id) {
						he_AssignActionSlot(0, 0, *id, 0);
					}
				}
				q = (char*) gm_QueryEntities(((BUILDING_RECORD*) target_building)->object_list_head.s32, 2, 6, 0, 0x2a);
				if (!q) {
					break;
				}
				season = gm_GetSeason(&gm_ClockTimestampNow);
				if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*target_building].category == 0x20) {
					amount =
						((double) gm_GetBuildingTechEffect(target_building, 0x1e, 1) * 0.011111111111111112 + 1.0) *
						(double) (((gm_RandomMod(6) & 0xffff) + 9) * ((HE_ACTION_RECORD*) action)->f_ac.u8[0]);
				}
				else {
					amount = ((double) gm_GetBuildingTechEffect(target_building, 0xb, 1) * 0.011111111111111112 + 1.0) *
							 (double) (((gm_RandomMod(6) & 0xffff) + 9) * ((HE_ACTION_RECORD*) action)->f_ac.u8[0]);
				}
				if (season == 3 && !(*(target_building + 0x5b) & 0x20)) {
					amount = ((double) amount * 0.5);
				}
				rec = gm_eval_SlotVoll(q, *(unsigned short*) (action + 0xae), amount);
				if (!*(unsigned short*) (action + 0xae)) {
					break;
				}
				amount = (int) gm_FindBuildingOwner((int) target_building);
				if (rec) {
					cm_SendSellObjekt(
						((OBJECT_INSTANCE*) q)->entity_id.s32,
						-1,
						*(unsigned short*) (action + 0xae),
						rec,
						gm_ActiveTownIndex,
						0
					);
					io_FormatTextBuffer(HE_31_buf.text, 0x1802, 0x17fd, target_building);
					io_FormatTextBuffer(
						HE_31_buf.name,
						0x1803,
						rec,
						*(unsigned short*) (action + 0xae) * 2 + TXT_OBJEKT_NAMES
					);
					strcat(HE_31_buf.text, HE_31_buf.name);
					if (((
							 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						 )[((HE_ACTION_RECORD*) action)->house]
								 .entity_state == 6 ||
						 ((ENTITY_RECORD*) ((char*) (&spiel_ActorSlots
														  .gm_EntitySlotTable)))[((HE_ACTION_RECORD*) action)->house]
								 .entity_state == 7) &&
						(!amount || !(((ENTITY_SLOT*) amount)->f_1b4.u8 & 1))) {
						he_MessageBoxQuickjump(
							(
								(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							)[((HE_ACTION_RECORD*) action)->house]
								.entity_id,
							-1,
							HE_31_buf.text,
							0,
							0x5ec,
							((BUILDING_RECORD*) target_building)->entity_id.s32,
							((HE_ACTION_RECORD*) action)->f_b0,
							0,
							0
						);
					}
					break;
				}
				else {
					io_FormatTextBuffer(HE_31_buf.text, 0x1804, 0x17fd, target_building);
					if (((
							 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						 )[((HE_ACTION_RECORD*) action)->house]
								 .entity_state == 6 ||
						 ((ENTITY_RECORD*) ((char*) (&spiel_ActorSlots
														  .gm_EntitySlotTable)))[((HE_ACTION_RECORD*) action)->house]
								 .entity_state == 7) &&
						(!amount || !(((ENTITY_SLOT*) amount)->f_1b4.u8 & 1))) {
						he_MessageBoxQuickjump(
							(
								(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							)[((HE_ACTION_RECORD*) action)->house]
								.entity_id,
							-1,
							HE_31_buf.text,
							0,
							0x5ec,
							((BUILDING_RECORD*) target_building)->entity_id.s32,
							((HE_ACTION_RECORD*) action)->f_b0,
							0,
							0
						);
					}
					break;
				}
			}
			case -2:
			case -1: {
				BUILDING_RECORD* ent;
				int idx;

				ent = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
				if (!ent) {
					break;
				}
				for (idx = 0; idx < ((HE_ACTION_RECORD*) action)->f_ac.u8[0]; idx++) {
					if (gm_LookupEntityRecordById(((int*) (action + 0x8c))[idx])) {
						cm_SendCancelCharacterActions(((int*) (action + 0x8c))[idx]);
						ch_StartMovement(
							((int*) (action + 0x8c))[idx],
							ent->entity_id.s32,
							((HE_ACTION_RECORD*) action)->f_b0,
							0,
							0,
							"Kr\xe4uter"
						);
					}
				}
				break;
			}
			default:
				return;
			}
		}
		he_FreeAction((void*) action);
	}
	else {
		gm_AddTime(action + 0x52, 0, 5, 0);
	}
}

/* --- he_StartGetier.c --- */
#pragma pack(2)
/* SIZE 0xe */
struct pos14 {
	int a;
	int b;
	int c;
	short d;
};
#pragma pack()

/* ADDRESS: GOLDDETL 0x00546b10 */
/* ADDRESS: GOLDDE 0x005584d0 */
void he_StartGetier(char* e)
{
	ENTITY_SLOT* p;
	int i;

	for (i = 0; i < *(unsigned char*) (e + 0xac); i++) {
		p = gm_LookupEntityRecordById(((int*) (e + 0x8c))[i]);
		if (p != 0) {
			he_AssignActionSlot(0, 0, p->entity_index.u16, (unsigned char*) e);
		}
	}
	*(struct pos14*) (e + 0x52) = *(struct pos14*) (e + 0x44);
	gm_AddTime((struct pos14*) (e + 0x52), 0, 1, 0);
}

/* --- he_RunGetier.c --- */
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
char* strcat(char*, const char*);
unsigned int strlen(const char*);

/* ADDRESS: GOLDTL 0x005609c0 */
/* ADDRESS: GOLDDE 0x00558550 */
/* ADDRESS: GOLD 0x005587a0 */
/* ADDRESS: GOLDDETL 0x00546b90 */
void he_RunGetier(char* jobState)
{
	char text[256];
	char name[256];
	int i;
	int slot;
	double f;
	int rec;
	int ent;
	int tmp;
	int jump_target_object;
	int len;

	switch (((HE_ACTION_RECORD*) jobState)->action_state) {
	case 0:
		i = 0;
		if (((HE_ACTION_RECORD*) jobState)->f_ac.u8[0] != 0) {
			while (i < ((HE_ACTION_RECORD*) jobState)->f_ac.u8[0]) {
				ent = (int) gm_LookupEntityRecordById(*(int*) (jobState + 0x8c + i * 4));
				if (ent != 0 && *(int*) (ent + 0x16c) != 0) {
					cm_SendCancelCharacterActions(*(int*) (jobState + 0x8c + i * 4));
					ch_StartMovement(
						*(int*) (jobState + 0x8c + i * 4),
						*(int*) (*(int*) (ent + 0x16c) + 1),
						((HE_ACTION_RECORD*) jobState)->f_b4.s32,
						0,
						0,
						"Getier"
					);
				}
				i += 1;
			}
		}
		*(pos14_7f4c00*) (jobState + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((unsigned int*) (jobState + 0x52), 2, gm_RandomMod(0x1e), 0);
		((HE_ACTION_RECORD*) jobState)->action_state = ((HE_ACTION_RECORD*) jobState)->action_state + 1;
		return;
	case 1:
		break;
	case -2:
	case -1:
		i = 0;
		if (((HE_ACTION_RECORD*) jobState)->f_ac.u8[0] != 0) {
			while (i < ((HE_ACTION_RECORD*) jobState)->f_ac.u8[0]) {
				ent = (int) gm_LookupEntityRecordById(*(int*) (jobState + 0x8c + i * 4));
				if (ent != 0) {
					((void (*)(int, int, int, int))
						 he_AssignActionSlot)(*(int*) ((unsigned short*) ent + 0xb6), 0, *(unsigned short*) ent, 0);
				}
				i += 1;
			}
		}
		he_FreeAction(jobState);
		return;
	default:
		return;
	}
	/* state 1: wait for the delay, then spawn the object */
	if (gm_CompareGameTime(jobState + 0x52, &gm_ClockTimestampNow) >= 0) {
		return;
	}
	rec = (int) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) jobState)->f_10);
	if (rec == 0) {
		((HE_ACTION_RECORD*) jobState)->action_state = -1;
		return;
	}
	jump_target_object = (int) gm_QueryEntities(((BUILDING_RECORD*) rec)->object_list_head.s32, 1, 0, 0xdd);
	if (jump_target_object == 0) {
		jump_target_object = (int) gm_FindBuildingPrimarySlot((void*) rec);
	}
	ent = (int) gm_QueryEntities(((BUILDING_RECORD*) rec)->object_list_head.s32, 2, 6, 0, 0x2a);
	if (ent != 0) {
		tmp = (int) gm_FindBuildingOwner(rec);
		f = (double) gm_GetBuildingTechEffect((void*) rec, 0xb, 1) * 0.01 + 1.0;
		len = ((gm_RandomMod(5) + 5) * f);
		cm_SendSellObjekt(
			*(int*) (ent + 2),
			-1,
			*(unsigned short*) (jobState + 0xae),
			len,
			*(unsigned char*) &gm_ActiveTownIndex,
			0
		);
		io_FormatTextBuffer(text, 0x1809, 0x1805, rec);
		io_FormatTextBuffer(name, 0x180a, len, *(unsigned short*) (jobState + 0xae) * 2 + TXT_OBJEKT_NAMES);
		strcat(text, name);
		slot = ((HE_ACTION_RECORD*) jobState)->house * 0x21c;
		if ((*(unsigned char*) (slot + ((int) &gm_ClockTimestampNow + 0xa2)) == 6 ||
			 *(unsigned char*) (slot + ((int) &gm_ClockTimestampNow + 0xa2)) == 7) &&
			(tmp == 0 || (((ENTITY_SLOT*) tmp)->f_1b4.u8 & 1) == 0)) {
			if (jump_target_object != 0) {
				he_MessageBoxQuickjump(
					*(int*) (slot + ((int) &gm_ClockTimestampNow + 0xa4)),
					-1,
					text,
					0,
					0x5ec,
					((BUILDING_RECORD*) rec)->entity_id.s32,
					-1,
					0,
					0
				);
				((HE_ACTION_RECORD*) jobState)->action_state = -1;
				return;
			}
			/* native reads *(int*) (jump_target_object + 2) with jump_target_object == 0 here (0x560c80) */
			he_MessageBoxQuickjump(
				*(int*) (slot + ((int) &gm_ClockTimestampNow + 0xa4)),
				-1,
				text,
				0,
				0x5ec,
				((BUILDING_RECORD*) rec)->entity_id.s32,
				((OBJECT_INSTANCE*) jump_target_object)->entity_id.s32,
				0,
				0
			);
		}
	}
	((HE_ACTION_RECORD*) jobState)->action_state = -1;
}

/* --- he_InitTrainieren.c --- */

/* ADDRESS: GOLDDETL 0x00546f00 */
/* ADDRESS: GOLDDE 0x005588c0 */
void he_InitTrainieren(char* u)
{
	ENTITY_SLOT* h;
	char* e;
	char* q;

	q = 0;
	h = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_b0);
	if (h != 0 && (h->f_17c.p == 0 || *h->f_17c.p != 0x16)) {
		e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) u)->f_10);
		if (e != 0) {
			if (((HE_ACTION_RECORD*) u)->f_b4.s32 != -1) {
				q = (char*) gm_QueryEntities(
					((BUILDING_RECORD*) e)->object_list_head.s32,
					2,
					6,
					1,
					((HE_ACTION_RECORD*) u)->f_b4.s32
				);
			}
			*(pos14_7f4c00*) (u + 0x52) = gm_ClockTimestampNow;
			*(pos14_7f4c00*) (u + 0x44) = gm_ClockTimestampNow;
			if (q != 0) {
				he_AssignActionSlot((BUILDING_RECORD*) e, q, h->entity_index.u16, (unsigned char*) u);
			}
			else {
				he_AssignActionSlot((BUILDING_RECORD*) e, 0, h->entity_index.u16, (unsigned char*) u);
			}
			*(pos14_7f4c00*) (u + 0x60) = gm_ClockTimestampNow;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 0x1e, 0);
			*(pos14_7f4c00*) (u + 0xb8) = *(pos14_7f4c00*) (u + 0x52);
			gm_AddTime((pos14_7f4c00*) (u + 0xb8), 6, 0, 0);
			if (*(unsigned short*) (u + 0xbc) < 6) {
				*(unsigned short*) (u + 0xbc) =
					*(unsigned short*) (u + 0xbc) - ((HE_ACTION_RECORD*) u)->due_hour.u16 + 0x1d;
			}
			return;
		}
	}
	he_FreeAction(u);
}

/* --- he_RunTrainierenSkill.c --- */
/* SIZE 0x21c */
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	char pad8[0x164];
	char* owner;
	char pad170[0x14];
	int busy;
	char pad188[0x94];
};

/* SIZE 0x24d */
struct race {
	unsigned char kind;
	char pad1[0x24c];
};

typedef struct Time Time;
int gm_CalcElapsedWorkMinutes(Time* start, Time* end, char* building);
void cm_RequestChangeAttribute(void);

/* Query state machine: state 0 rolls a random increase of the entity record
 * selected at e+0xb0, state 1 sends the request to the selected entity. */
/* ADDRESS: GOLDTL 0x00560eb0 */
/* ADDRESS: GOLDDETL 0x00547080 */
/* ADDRESS: GOLDDE 0x00558a40 */
void he_RunTrainierenSkill(char* e)
{
	char* who;
	char* q;
	char* r;
	char* s;
	unsigned char* p;
	BUILDING_PROTOTYPE* row;
	unsigned char add;
	float skill;
	float n;
	double months;
	char buf[0x200];

	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		who = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0);
		if (who != 0 && (unsigned char) who[((unsigned char*) e)[0xac] + 0x80] < 252.0f) {
			q = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_10);
			if (q == 0) {
				break;
			}
			if (gm_CompareGameTime(&gm_ClockTimestampNow, (pos14_7f4c00*) (e + 0xb8)) < 0) {
				n = ((int (*)(pos14_7f4c00*, pos14_7f4c00*, char*))
						 gm_CalcElapsedWorkMinutes)((pos14_7f4c00*) (e + 0x60), &gm_ClockTimestampNow, q);
			}
			else {
				n = ((int (*)(pos14_7f4c00*, pos14_7f4c00*, char*))
						 gm_CalcElapsedWorkMinutes)((pos14_7f4c00*) (e + 0x60), (pos14_7f4c00*) (e + 0xb8), q);
				((HE_ACTION_RECORD*) e)->action_state = 1;
			}
			skill = gm_GetBuildingTechEffect(q, 0xc, 1);
			months = n * (1.0 / 30.0);
			add = ((months * 8.0) * (skill * 0.01 + 1.0));
			p = (unsigned char*) &who[((unsigned char*) e)[0xac] + 0x80];
			add = (add / (*p * (1.0f / 252.0f) + 1.0));
			if (add + *p > 252.0f) {
				add = (252.0f - *p);
			}
			cm_BeginPacketFieldDelta(who, ((ENTITY_SLOT*) who)->entity_id.s32);
			cm_AppendPacketFieldValue(1, 1, (who - cm_AttrDeltaBase + ((unsigned char*) e)[0xac] + 0x80), &add);
			cm_RequestChangeAttribute();
			*(pos14_7f4c00*) (e + 0x52) = gm_ClockTimestampNow;
			*(pos14_7f4c00*) (e + 0x60) = gm_ClockTimestampNow;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 0x1e, 0);
			return;
		}
		((HE_ACTION_RECORD*) e)->action_state = 1;
		return;
	case 1:
		who = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0);
		q = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_10);
		if (q == 0 || who == 0) {
			break;
		}
		r = gm_FindBuildingOwner((int) q);
		if (r != 0 && (r[0x1b4] & 1)) {
			goto tail;
		}
		row = (BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT + (unsigned char) *q;
		s = 0;
		if (row->category == 4) {
			s = gm_QueryEntities(((BUILDING_RECORD*) q)->object_list_head.s32, 1, 0, 0x60);
		}
		else if (row->category == 0x13) {
			s = gm_QueryEntities(((BUILDING_RECORD*) q)->object_list_head.s32, 1, 0, 0x145);
		}
		if (s == 0) {
			s = gm_SetupEntityQuery(q);
		}
		if (s != 0) {
			io_FormatTextBuffer(buf, 0x1bc8, ((ENTITY_SLOT*) who)->entity_index.u16, q);
			he_MessageBoxQuickjump(
				((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) e)->house].handle,
				((HE_ACTION_RECORD*) e)->f_10,
				buf,
				0,
				0x5f2,
				((BUILDING_RECORD*) q)->entity_id.s32,
				*(int*) (s + 2),
				"",
				"_NACHRICHTEN_HS_81"
			);
		}
	tail:
		((void (*)(char*, int, int, int)) he_AssignActionSlot)(q, 0, ((ENTITY_SLOT*) who)->entity_index.u16, 0);
		he_FreeAction(e);
		return;
	case -2:
	case -1:
		break;
	default:
		return;
	}
	he_FreeAction(e);
}

/* --- he_InitAction0x17.c --- */
#pragma pack(push, 1)
typedef struct {
	int f0;
	int f4;
	int f8;
	unsigned short fc;
} ACTION_TIME_REC;
#pragma pack(pop)
/* SIZE 0xe */

/* ADDRESS: GOLDDETL 0x00547420 */
/* ADDRESS: GOLDDE 0x00558de0 */
void he_InitAction0x17(char* object)
{
	*(ACTION_TIME_REC*) (object + 0x52) = *(ACTION_TIME_REC*) (object + 0xb4);
}

/* --- he_RunAction0x17.c --- */
/* SIZE 0xe */

/* ADDRESS: GOLDDETL 0x00547450 */
/* ADDRESS: GOLDDE 0x00558e10 */
void he_RunAction0x17(char* e)
{
	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 3:
		*(pos14_7f4c00*) (e + 0x52) = (*&gm_ClockTimestampNow);
		gm_AddTime(e + 0x52, 0, 1, 0);
		break;
	case 9:
		he_FreeAction(e);
		break;
	}
}

/* --- he_ScheduleSabotage.c --- */

int cm_SendAllocCharacter(int, int, int, int, int, int, char*);

/* ADDRESS: GOLDDETL 0x005474b0 */
/* ADDRESS: GOLDDE 0x00558e70 */
void he_ScheduleSabotage(char* e)
{
	BUILDING_RECORD* t;

	*(pos14_7f4c00*) (e + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 1, 0);
	if (*(int*) (e + 0x10) == -1) {
		t = gm_StartFilteredEntitySearch(1, 5, 0x16);
		if (t != 0 || (t = gm_StartFilteredEntitySearch(1, 5, 0xf)) != 0) {
			*(int*) (e + 0x10) = t->entity_id.s32;
		}
	}
	*(int*) (e + 0xc4) = -1;
	*(int*) (e + 0xc8) = cm_SendAllocCharacter(0, *(int*) (e + 0x10), -1, 0, 1, 0x174, "SABOTAGE");
}

/* --- he_RunSabotage.c --- */
/* Sabotage of a building: hire the saboteur, walk to the building, duel the owner, blow it up and leave. */

/* The time is copied as one record; it stands unaligned at +0x52 of the action. */
/* Number of explosions so far; the byte at +0xc2 of the action. */

/* Search block of he_DetectNearbyPatrolAction. */
typedef struct {
	BUILDING_RECORD* building; /* +0x00 */
	float range;               /* +0x04 */
	HE_ACTION_RECORD* action;  /* +0x08 */
	HE_ACTION_RECORD* found;   /* +0x0c */
} PATROL_SEARCH;

/* Copy command sent to the server. */
typedef struct {
	int f_0;             /* +0x00 */
	unsigned char type;  /* +0x04 */
	char pad_5[3];       /* +0x05 */
	int owner_entity_id; /* +0x08 */
	int f_c;             /* +0x0c */
	char pad_10[0x18];   /* +0x10 */
	pos14_7f4c00 time;   /* +0x28 */
	unsigned char f_36;  /* +0x36 */
	char pad_37[0x21];   /* +0x37 */
	int f_58;            /* +0x58 */
	int f_5c;            /* +0x5c */
	char pad_60[0x50];   /* +0x60 */
	unsigned char f_b0;  /* +0xb0 */
	char pad_b1[0x47];   /* +0xb1 */
} COPY_MESSAGE;          /* SIZE 0xf8 */

/* Colour of a particle effect, passed by value. */
typedef struct {
	unsigned char r; /* +0x00 */
	unsigned char g; /* +0x01 */
	unsigned char b; /* +0x02 */
	unsigned char a; /* +0x03 */
} EFFECT_COLOR;      /* SIZE 0x4 */

void d3snd_PlayObjectSound(int, char*, int, float);
void d3_CreateSmokeEmitter(
	int attached_scene_object,
	float* emitter_position,
	int particle_count,
	float base_particle_scale,
	float unused_particle_parameter,
	float vertical_peak_reference,
	float initial_vertical_direction,
	float intensity_scale,
	float direction_jitter_width,
	float* direction,
	int duration_ticks,
	int spawn_interval_ticks,
	EFFECT_COLOR color
);
void d3_SpawnRockDebrisEffect(
	int attached_scene_object,
	float* emitter_position,
	int particle_count,
	float base_particle_scale,
	float particle_scale_variation,
	float gravity,
	float opacity_fade_rate,
	float bounce_floor_height,
	float horizontal_launch_speed,
	float minimum_vertical_launch_speed,
	float vertical_launch_speed_spread,
	EFFECT_COLOR packed_particle_color
);
void d3_CreateExplosionEmitter(
	int attached_scene_object,
	float* emitter_position,
	int particle_count,
	float radial_extent,
	float vertical_extent,
	float third_shape_parameter,
	float base_particle_scale,
	int duration_ticks
);

/* ADDRESS: GOLDTL 0x00561380 */
/* ADDRESS: GOLDDETL 0x00547550 */
/* ADDRESS: GOLD 0x00559160 */
/* ADDRESS: GOLDDE 0x00558f10 */
void he_RunSabotage(HE_ACTION_RECORD* action)
{
	BUILDING_RECORD* building;
	ENTITY_SLOT* saboteur;
	ENTITY_SLOT* sender;
	ENTITY_SLOT* owner;
	HE_ACTION_RECORD* patrol;
	char text[0x400];
	int i;

	if (action->f_c8.s32 != -1 && !cm_GetCommandStatus(action->f_c8.s32)) {
		return;
	}
	switch (action->action_state) {
	case 0: {
		unsigned short* result;
		ENTITY_TABLE_ENTRY* entry;

		if (action->f_c8.s32 != -1 && !cm_GetCommandStatus(action->f_c8.s32)) {
			break;
		}
		result = cm_GetCommandResult(action->f_c8.s32);
		if (result != 0) {
			entry = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(
				(char*) &((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[action->house]
			);
			if (entry != 0) {
				entry->f_28 += action->f_d0.s32;
			}
			action->f_c4.s32 = *(int*) (result + 2);
			he_AssignActionSlot(0, 0, *result, (unsigned char*) action);
			cm_RequestTransferCurrencyNoKill(
				-1,
				((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[action->house].entity_id.s32,
				gm_ActiveTownIndex,
				action->f_d0.s32
			);
			action->f_c8.s32 = -1;
			action->action_state++;
			break;
		}
		action->f_c4.s32 = -1;
		action->action_state = -1;
		return; /* not break: the other failure exits are merged into this one */
	}
	case 1:
		building = gm_StartFilteredEntitySearch(1, 1, action->f_ac.s32);
		if (building == 0) {
			action->action_state = -1;
			break;
		}
		action->f_c8.s32 = ch_StartMovement(action->f_c4.s32, building->entity_id.s32, -1, 0, 1, "Sabotage");
		action->action_state++;
		break;
	case 2:
		action->f_c8.s32 = -1;
		saboteur = gm_LookupEntityRecordById(action->f_c4.s32);
		if (saboteur == 0) {
			action->action_state = -1;
			break;
		}
		if (*(int*) (saboteur->character_instance.p + 0x128) != 0) {
			*((pos14_7f4c00*) &(action)->due_year) = gm_ClockTimestampNow;
			gm_AddTime(((pos14_7f4c00*) &(action)->due_year), 0, 4, 0);
			action->action_state = 2;
			break;
		}
		action->action_state++;
		break;
	case 3: {
		PATROL_SEARCH search;

		building = gm_StartFilteredEntitySearch(1, 1, action->f_ac.s32);
		if (building == 0 || building->slot_index.u16 == 0xffff) {
			action->action_state = -1;
			break;
		}
		search.building = building;
		search.range = 4000.0f;
		search.action = action;
		search.found = 0;
		if (he_DetectNearbyPatrolAction((struct search*) &search)) {
			action->f_c8.s32 = gm_TryRecordCrime(
				0x18,
				1,
				((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[action->house].entity_id.s32,
				((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[building->slot_index.u16].entity_id.s32,
				action->f_ac.s32
			);
			action->f_cc.s32 = search.found->serial;
			action->action_state = 7;
			*((pos14_7f4c00*) &(action)->due_year) = gm_ClockTimestampNow;
			break;
		}
		cm_RequestPlayAnimation(action->f_c4.s32, (int) "spezial/einhaendig_vom_boden_nehmen", 1);
		ch_StartMovement(action->f_c4.s32, action->f_10, -1, 0, 1, "Sabotage");
		action->action_state++;
		break;
	}
	case 7: {
		int* result;

		if (action->f_c8.s32 != -1 && !cm_GetCommandStatus(action->f_c8.s32)) {
			break;
		}
		building = gm_StartFilteredEntitySearch(1, 1, action->f_ac.s32);
		patrol = he_StartHandlungSearch(1, 1, action->f_cc.s32);
		if (building == 0 || patrol == 0 || patrol->f_d4 != action->serial || action->f_c8.s32 == -1) {
			action->action_state = -1;
			break;
		}
		saboteur = gm_LookupEntityRecordById(action->f_cc.s32);
		result = (int*) cm_GetCommandResult(action->f_c8.s32);
		if (result != 0 && saboteur != 0) {
			cm_RequestLinkEvidence(*result, saboteur->entity_id.s32);
		}
		action->action_state = 8;
		gm_AddTime(((pos14_7f4c00*) &(action)->due_year), 0, 10, 0);
		break;
	}
	case 8:
		patrol = he_StartHandlungSearch(1, 1, action->f_cc.s32);
		if (patrol == 0) {
			action->action_state = -1;
			break;
		}
		if (patrol->f_d4 == action->serial) {
			gm_AddTime(((pos14_7f4c00*) &(action)->due_year), 0, 6, 0);
			break;
		}
		ch_StartMovement(action->f_c4.s32, action->f_10, -1, 0, 1, "Sabotage");
		*((pos14_7f4c00*) &(action)->due_year) = gm_ClockTimestampNow;
		gm_AddTime(((pos14_7f4c00*) &(action)->due_year), 0, 4, 0);
		action->action_state = 6;
		break;
	case 4: {
		pos14_7f4c00* time;
		float score;
		int worked;

		time = ((pos14_7f4c00*) &(action)->due_year);
		if (gm_CompareGameTime(time, &gm_ClockTimestampNow) >= 0) {
			break;
		}
		(((unsigned char*) &(action)->f_c0)[2]) = 0;
		building = gm_StartFilteredEntitySearch(1, 1, action->f_ac.s32);
		if (building == 0 || building->slot_index.u16 == 0xffff) {
			action->action_state = -1;
			break;
		}
		owner = &((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[building->slot_index.u16];
		sender = &((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[action->house];
		score = gm_CalcSkillDuelScore((char*) sender, (char*) owner, 2);
		worked = gm_RandomFloat01() + score >= 1.0f && !gm_HasActiveSpecialObject(owner, 0x2c0);
		if (worked) {
			io_FormatTextBuffer(text, 0x1735, owner->entity_index.u16, building);
			he_MessageBoxQuickjump(sender->entity_id.s32, -1, text, 0, 0x5f0, building->entity_id.s32, -1, 0, 0);
			if (building->slot_index.u16 != 0xffff) {
				if (owner->entity_state.u8 != 6 && owner->entity_state.u8 != 7) {
					cm_RequestCopyEntityData(sender->entity_id.s32, owner->entity_id.s32, -25, 1);
				}
				else {
					io_FormatTextBuffer(text, 0x1736, building);
					he_MessageBoxQuickjump(
						owner->entity_id.s32,
						-1,
						text,
						0,
						0x5f0,
						building->entity_id.s32,
						-1,
						0,
						"_NACHRICHTEN_HS_18"
					);
				}
				gm_TryRecordCrime(
					0x18,
					1,
					((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[action->house].entity_id.s32,
					((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[building->slot_index.u16]
						.entity_id.s32,
					building->entity_id.s32
				);
			}
			for (i = 0; i < 0x300; i++) {
				if ((((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_state.u8 == 6 ||
					 ((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_state.u8 == 7) &&
					((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_id.s32 !=
						owner->entity_id.s32 &&
					((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_id.s32 !=
						sender->entity_id.s32) {
					io_FormatTextBuffer(text, 0x1737, owner->entity_index.u16, building);
					he_MessageBoxQuickjump(
						((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_id.s32,
						-1,
						text,
						0,
						0x5f0,
						building->entity_id.s32,
						-1,
						0,
						0
					);
				}
			}
		}
		else {
			owner = &((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[building->slot_index.u16];
			sender = &((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[action->house];
			if (gm_HasActiveSpecialObject(owner, 0x2c0)) {
				gm_ModifyHealth(sender->entity_id.s32, -1);
				if (sender->entity_state.u8 == 6 || sender->entity_state.u8 == 7) {
					io_FormatTextBuffer(text, 0x1013, owner->entity_index.u16, building);
					he_PostEntityMessage(sender->entity_id.s32, -1, text, 0, 0x5fa, 0);
				}
				if (owner->entity_state.u8 == 6 || owner->entity_state.u8 == 7) {
					io_FormatTextBuffer(text, 0x1011, building);
					he_PostEntityMessage(owner->entity_id.s32, -1, text, 0, 0x5fb, "_NACHRICHTEN_HS_17");
				}
				action->action_state++;
			}
			else {
				io_FormatTextBuffer(text, 0x1738, building->slot_index.u16, building);
				he_MessageBoxQuickjump(sender->entity_id.s32, -1, text, 0, 0x5f0, building->entity_id.s32, -1, 0, 0);
				if (building->slot_index.u16 != 0xffff) {
					io_FormatTextBuffer(text, 0x1739, building);
					he_MessageBoxQuickjump(owner->entity_id.s32, -1, text, 0, 0x5f0, building->entity_id.s32, -1, 0, 0);
					gm_TryRecordCrime(
						0x18,
						1,
						((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[action->house].entity_id.s32,
						((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[building->slot_index.u16]
							.entity_id.s32,
						building->entity_id.s32
					);
					action->action_state = -1;
					break; /* native keeps this exit apart from the one below */
				}
				action->action_state = -1;
			}
		}
		if (worked) {
			action->action_state++;
			*time = gm_ClockTimestampNow;
			gm_AddTime(time, 0, 10, 0);
		}
		break;
	}
	case 5:
		if ((((unsigned char*) &(action)->f_c0)[2]) < 1) {
			float position[4] = {-243.0f, -90.0f, 190.0f};
			float direction[4] = {-50.0f, 0.0f, 38.0f};
			char names[3][64] = {"dummy_TUER", "dummy_FAHNE", "dummy_RAUCH_0"};
			int context;
			float scale;
			int voice;
			char* object;
			BUILDING_PROTOTYPE* prototype;
			EFFECT_COLOR color;

			scale = 1.0f;
			context = d3_CurrentContextIndex;
			building = gm_StartFilteredEntitySearch(1, 1, action->f_ac.s32);
			if (building == 0) {
				action->action_state = -1;
				break;
			}
			if ((((unsigned char*) &(action)->f_c0)[2]) == 0 && d3_CurrentContextIndex == 0) {
				voice = (int) sb_PrepareVoice(0, "Explosion");
				if (voice != 0) {
					d3snd_PlayObjectSound(voice, building->scene_object.p, 0x6b, 12200.0f);
				}
				scale = 3.0f;
			}
			d3_SelectSceneContext(0, 1);
			object = building->scene_object.p;
			if (object != 0) {
				if ((((unsigned char*) &(action)->f_c0)[2]) == 0) {
					COPY_MESSAGE message;

					prototype = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[building->type.u8];
					message.type = 0x4f;
					message.f_c = -1;
					message.f_36 = 2;
					message.f_b0 = 0;
					message.owner_entity_id =
						((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[action->house].entity_id.s32;
					message.time = gm_ClockTimestampNow;
					message.f_58 = building->entity_id.s32;
					message.f_5c = gm_RandomMod(16) - prototype->level * 3 + 20;
					cm_SendCopyEntityData((char*) &message);
				}
				else {
					object = d3_FindSceneObject(building->scene_object.p, 0x100, 0, names[gm_RandomMod(3)]);
					if (object != 0) {
						d3_TransformPoint(object, (float*) (object + 0x4c), position);
					}
					else {
						object = d3_FindSceneObject(building->scene_object.p, 0x100, 0, "dummy_TUER");
					}
				}
				if (object != 0 && context == 0) {
					d3_TransformPoint(object, (float*) (object + 0x4c), position);
					position[0] = gm_RandomMod(64) + position[0] - 32.0f;
					position[1] = gm_RandomMod(64) + position[1];
					position[2] = gm_RandomMod(64) + position[2] - 32.0f;
					color.a = 0x3f;
					color.b = 0xc0;
					color.g = 0xc0;
					color.r = 0xc0;
					d3_CreateSmokeEmitter(
						context,
						position,
						30,
						15.0f,
						50.0f,
						100.0f,
						150.0f,
						140.0f,
						35.0f,
						direction,
						400,
						6,
						color
					);
					d3_SpawnRockDebrisEffect(
						context,
						position,
						30,
						5.0f,
						2.5f,
						1.0f,
						3.0f,
						-3.0f,
						4.0f,
						7.0f,
						8.0f,
						color
					);
					d3_CreateExplosionEmitter(
						context,
						position,
						scale * 40.0f,
						scale * 140.0f,
						scale * 100.0f,
						20.0f,
						60.0f,
						80
					);
				}
			}
			*((pos14_7f4c00*) &(action)->due_year) = gm_ClockTimestampNow;
			gm_AddTime(((pos14_7f4c00*) &(action)->due_year), 0, gm_RandomMod(2), 0);
			(((unsigned char*) &(action)->f_c0)[2])++;
			d3_SelectSceneContext(context, 1);
			break;
		}
		action->action_state = 6;
		break;
	case 6:
		saboteur = gm_LookupEntityRecordById(action->f_c4.s32);
		if (saboteur == 0) {
			action->action_state = -1;
			break;
		}
		if (*(int*) (saboteur->character_instance.p + 0x128) != 0) {
			*((pos14_7f4c00*) &(action)->due_year) = gm_ClockTimestampNow;
			gm_AddTime(((pos14_7f4c00*) &(action)->due_year), 0, 4, 0);
			action->action_state = 6;
			break;
		}
		action->action_state = -1;
		break;
	case -2:
	case -1:
		if (action->f_c4.s32 != -1) {
			cm_RequestKillSpieler(action->f_c4.s32, 1);
		}
		he_FreeAction((void*) action);
		return;
	}
}

/* --- he_InitSpionage.c --- */

typedef struct House {
	char pad0[0x21c];
} House;
/* SIZE 0x21c */

typedef struct Query {
	int kind;
	char pad4[0x220 - 4];
} Query;
/* SIZE 0x220 */

int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
int gm_CheckPrivilege(int k, House* h, Query* q);
int cm_SendAllocCharacter(int, int, int, int, int, int, char*);

/* `close` is set in two if arms: one combined condition keeps it in a
 * register, three arms give it more slot weight than `o`. */
/* ADDRESS: GOLDDETL 0x00548360 */
/* ADDRESS: GOLD 0x00559f70 */
/* ADDRESS: GOLDDE 0x00559d20 */
void he_InitSpionage(char* u)
{
	Query q;
	BUILDING_RECORD* o;
	HE_ACTION_RECORD* e;
	unsigned char* p;
	House* h;
	int close;
	int count;
	int r;

	close = 0;
	count = 0;
	if (u[0x78] & 4) {
		return;
	}
	((HE_ACTION_RECORD*) u)->f_d8 = -1;
	p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_c4.s32);
	if (p == 0) {
		((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
		return;
	}
	((HE_ACTION_RECORD*) u)->f_bc = gm_RandomMod(0x100);
	((HE_ACTION_RECORD*) u)->f_c0 = ai_SmallCellSearchSteps[gm_RandomMod(0x10)];
	((HE_ACTION_RECORD*) u)->f_b8 = 0;
	((HE_ACTION_RECORD*) u)->f_b4.s32 = -1;
	*(pos14_7f4c00*) (u + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
	for (e = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x18); e != 0; e = (HE_ACTION_RECORD*) he_fn_Handlung()) {
		if (((HE_ACTION_RECORD*) u)->house == e->house && e->serial != ((HE_ACTION_RECORD*) u)->serial &&
			e->f_c4.s32 == ((HE_ACTION_RECORD*) u)->f_c4.s32) {
			((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
			return;
		}
		if (e->f_d8 != -1) {
			count++;
		}
	}
	gm_ResolveEntityById((void**) (&o), 0, 0, ((HE_ACTION_RECORD*) u)->f_ac.s32);
	if (o == 0) {
		((int (*)(House* h, int kind, __int64 f, int c, float r, int* out)) ai_FindEntityInFavorRange)(
			&((House*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) u)->house],
			6,
			gm_TargetPersonTypeMask,
			0,
			100.0f,
			(int*) (u + 0xac)
		);
		gm_ResolveEntityById((void**) (&o), 0, 0, ((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (o == 0) {
			((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
			return;
		}
	}
	memset(&q, 0, sizeof(q));
	q.kind = 1;
	h = &((House*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) u)->house];
	*(pos14_7f4c00*) (u + 0x52) = gm_ClockTimestampNow;
	*(pos14_7f4c00*) (u + 0xc8) = gm_ClockTimestampNow;
	if (gm_CheckPrivilege(0x26, h, &q) == 2) {
		gm_AddTime((pos14_7f4c00*) (u + 0xc8), (((HE_ACTION_RECORD*) u)->f_e8 + 4) * 24, 0, 0);
	}
	else {
		gm_AddTime((pos14_7f4c00*) (u + 0xc8), (((HE_ACTION_RECORD*) u)->f_e8 + 3) * 24, 0, 0);
	}
	if (((char*) h)[2] == 6) { /* NOLINT(bugprone-branch-clone): Combining these branches loses the byte match. */
		close = 1;
	}
	else if (p[2] == 6 || p[2] == 7 || count < 8) {
		close = 1;
	}
	cm_SendLogAction((int) "Spionage");
	if (close != 0) {
		((HE_ACTION_RECORD*) u)->f_d8 = cm_SendAllocCharacter(0x11, o->entity_id.s32, -1, 0, 0, 0, "SPIONAGE");
		r = cm_SendSetHE(0, u);
	}
	else {
		*(pos14_7f4c00*) (u + 0x52) = *(pos14_7f4c00*) (u + 0xc8);
		r = cm_SendSetHE(4, u);
	}
	((HE_ACTION_RECORD*) u)->pending_command_id = r;
	cm_SendTraceEnd((int) "Spionage");
}

/* --- he_RunSpionage.c --- */
/* Spionage job.  Picks a spy target in the watched house's neighbourhood,
   books the operation and walks it through the spy states until the report
   is delivered.  State 1 scans the residential descriptors for a matching
   house type, state 2 waits for the target, state 3 hands the record over. */
typedef struct SpyProto {
	unsigned char kind;
	unsigned char rest[0x24c];
} SpyProto;

/* ADDRESS: GOLD 0x0055a280 */
/* ADDRESS: GOLDTL 0x005624a0 */
/* ADDRESS: GOLDDETL 0x00548670 */
/* ADDRESS: GOLDDE 0x0055a030 */
void he_RunSpionage(char* ctx)
{
	char text[0x400];
	unsigned char* rec;
	unsigned char* ent;
	BUILDING_RECORD* hit;
	ENTITY_TABLE_ENTRY* house;

	hit = 0;
	if (((HE_ACTION_RECORD*) ctx)->action_state == -1 || ((HE_ACTION_RECORD*) ctx)->action_state == -2) {
		if ((((HE_ACTION_RECORD*) ctx)->flags.u8 & 2) && ((HE_ACTION_RECORD*) ctx)->f_d8 != -1) {
			ent = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) ctx)->f_d8);
			if (ent != 0) {
				cm_SendCancelCharacterActions(*(int*) (ent + 4));
				cm_RequestKillSpieler(*(int*) (ent + 4), 1);
			}
		}
		he_FreeAction(ctx);
		return;
	}
	if (((HE_ACTION_RECORD*) ctx)->flags.u8 & 4) {
		return;
	}
	if (((HE_ACTION_RECORD*) ctx)->pending_command_id != -1 &&
		!cm_GetCommandStatus(((HE_ACTION_RECORD*) ctx)->pending_command_id)) {
		return;
	}
	switch (((HE_ACTION_RECORD*) ctx)->action_state) {
	case 0:
		if (((HE_ACTION_RECORD*) ctx)->f_d8 != -1 && !cm_GetCommandStatus(((HE_ACTION_RECORD*) ctx)->f_d8)) {
			return;
		}
		ent = cm_GetCommandResult(((HE_ACTION_RECORD*) ctx)->f_d8);
		if (ent != 0) {
			house = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(
				((char*) spiel_ActorSlots.gm_EntitySlotTable) + ((HE_ACTION_RECORD*) ctx)->house * 0x21c
			);
			if (house != 0) {
				house->f_28 += ((HE_ACTION_RECORD*) ctx)->f_e4;
			}
			((HE_ACTION_RECORD*) ctx)->f_d8 = *(int*) (ent + 4);
			cm_RequestTransferCurrencyNoKill(
				-1,
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + ((HE_ACTION_RECORD*) ctx)->house * 0x21c + 4),
				gm_ActiveTownIndex,
				((HE_ACTION_RECORD*) ctx)->f_e4
			);
			he_AssignActionSlot(0, 0, *(unsigned short*) ent, (unsigned char*) ctx);
			*(pos14_7f4c00*) (ctx + 0x52) = gm_ClockTimestampNow;
			((HE_ACTION_RECORD*) ctx)->pending_command_id = cm_SendSetHE(1, ctx);
			return;
		}
		((HE_ACTION_RECORD*) ctx)->f_d8 = -1;
		*(pos14_7f4c00*) (ctx + 0x52) = *(pos14_7f4c00*) (ctx + 0xc8);
		((HE_ACTION_RECORD*) ctx)->pending_command_id = cm_SendSetHE(4, ctx);
		return;
	case 1: {
		int mask;
		int mask2;
		int tries;
		int idx;
		unsigned char* proto;

		idx = ((HE_ACTION_RECORD*) ctx)->f_bc;
		tries = 0x100;
		do {
			hit = (BUILDING_RECORD*) (spiel_BuildingStateData.lpGebaeudeINST + idx * 0xa9);
			proto = (unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[hit->type.u8];
			mask = 0;
			mask2 = 0;
			if ((((BUILDING_PROTOTYPE*) proto)->category) > 0x1f) {
				mask2 = 1 << ((((BUILDING_PROTOTYPE*) proto)->category) - 0x20);
			}
			else {
				mask = 1 << (((BUILDING_PROTOTYPE*) proto)->category);
			}
			if (((mask & 0xa7fcc3a6) || (mask2 & 1)) && hit->entity_id.s32 != ((HE_ACTION_RECORD*) ctx)->f_ac.s32) {
				break;
			}
			hit = 0;
			tries--;
			idx = (idx + ((HE_ACTION_RECORD*) ctx)->f_c0) % 256;
		} while (tries != 0);
		idx = (((HE_ACTION_RECORD*) ctx)->f_c0 + idx) % 256;
		((HE_ACTION_RECORD*) ctx)->f_bc = idx;
		if (hit == 0) {
			gm_AddTime(ctx + 0x52, 0, 1, 0);
			((HE_ACTION_RECORD*) ctx)->pending_command_id = cm_SendSetHE(-1, ctx);
			return;
		}
		io_FormatTextBuffer(text, (int) "Spionage: next target = %G", hit);
		ent = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) ctx)->f_d8);
		if (ent != 0) {
			cm_SendCancelCharacterActions(*(int*) (ent + 4));
			ch_StartMovement(*(int*) (ent + 4), hit->entity_id.s32, -1, 0, 1, "Spionage");
			gm_AddTime(ctx + 0x52, 0, 5, 0);
			((HE_ACTION_RECORD*) ctx)->f_b4.s32 = hit->entity_id.s32;
			((HE_ACTION_RECORD*) ctx)->pending_command_id = cm_SendSetHE(2, ctx);
			return;
		}
		gm_AddTime(ctx + 0x52, 0, 1, 0);
		((HE_ACTION_RECORD*) ctx)->pending_command_id = cm_SendSetHE(-1, ctx);
		return;
	}
	case 2:
		gm_ResolveEntityById((void**) &hit, 0, 0, ((HE_ACTION_RECORD*) ctx)->f_b4.s32);
		gm_AddTime(ctx + 0x52, 0, 5, 0);
		if (hit == 0) {
			((HE_ACTION_RECORD*) ctx)->pending_command_id = cm_SendSetHE(-1, ctx);
			return;
		}
		ent = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) ctx)->f_d8);
		if (ent == 0) {
			gm_AddTime(ctx + 0x52, 0, 1, 0);
			((HE_ACTION_RECORD*) ctx)->pending_command_id = cm_SendSetHE(-1, ctx);
			return;
		}
		if (gm_IsEntityAtBuilding(ent, hit) == 0) {
			((HE_ACTION_RECORD*) ctx)->action_state = 2;
			gm_AddTime(ctx + 0x52, 0, 5, 0);
			((HE_ACTION_RECORD*) ctx)->pending_command_id = cm_SendSetHE(2, ctx);
			return;
		}
		gm_ResolveEntityById((void**) &hit, 0, 0, ((HE_ACTION_RECORD*) ctx)->f_ac.s32);
		if (hit != 0 && hit->slot_index.u16 != 0xffff) {
			if (gm_CompareGameTime(ctx + 0xc8, &gm_ClockTimestampNow) == -1) {
				cm_SendCancelCharacterActions(*(int*) (ent + 4));
				ch_StartMovement(*(int*) (ent + 4), hit->entity_id.s32, -1, 0, 1, "Spionage");
				((HE_ACTION_RECORD*) ctx)->pending_command_id = cm_SendSetHE(3, ctx);
				return;
			}
			((HE_ACTION_RECORD*) ctx)->pending_command_id = cm_SendSetHE(1, ctx);
			return;
		}
		((HE_ACTION_RECORD*) ctx)->pending_command_id = cm_SendSetHE(-1, ctx);
		return;
	case 3:
		gm_AddTime(ctx + 0x52, 0, 5, 0);
		gm_ResolveEntityById((void**) &hit, 0, 0, ((HE_ACTION_RECORD*) ctx)->f_ac.s32);
		if (hit != 0 && hit->slot_index.u16 != 0xffff) {
			ent = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) ctx)->f_d8);
			if (ent != 0 && gm_IsEntityAtBuilding(ent, hit) == 0) {
				((HE_ACTION_RECORD*) ctx)->action_state = 3;
				gm_AddTime(ctx + 0x52, 0, 5, 0);
				((HE_ACTION_RECORD*) ctx)->pending_command_id = cm_SendSetHE(3, ctx);
				return;
			}
			rec = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) ctx)->f_c4.s32);
			if (rec != 0) {
				io_FormatTextBuffer(text, 0x1734, ((ENTITY_SLOT*) rec)->entity_index.u16);
				he_PostEntityMessage(
					*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + ((HE_ACTION_RECORD*) ctx)->house * 0x21c +
							 4),
					-1,
					text,
					0,
					0x5fa,
					0
				);
			}
		}
		((HE_ACTION_RECORD*) ctx)->pending_command_id = cm_SendSetHE(-1, ctx);
		return;
	case 4:
		gm_AddTime(ctx + 0x52, 0, 1, 0);
		((HE_ACTION_RECORD*) ctx)->pending_command_id = cm_SendSetHE(-1, ctx);
		return;
	default:
		return;
	}
}

/* --- he_AllocPruegelAction.c --- */
/* SIZE 0x21c */

/* SIZE 0x8 */
typedef struct F8 {
	int mask;
	int b;
} F8;

int cm_SendAllocCharacter(int, int, int, int, int, int, char*);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);

/* ADDRESS: GOLDDETL 0x00548c30 */
/* ADDRESS: GOLDDE 0x0055a5f0 */
void he_AllocPruegelAction(char* action)
{
	ENTITY_SLOT* actor;
	BUILDING_RECORD* target;
	int found;

	gm_LookupEntityRecordById(*(int*) (action + 0xb4));
	*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
	if (*(int*) (action + 0x10) == -1) {
		target = gm_StartFilteredEntitySearch(1, 5, 0x16);
		if (target != 0 || (target = gm_StartFilteredEntitySearch(1, 5, 0xf)) != 0) {
			*(int*) (action + 0x10) = target->entity_id.s32;
		}
	}
	*(int*) (action + 0xc8) = -1;
	*(int*) (action + 0xcc) = cm_SendAllocCharacter(0x11, *(int*) (action + 0x10), -1, 0, 2, 0x154, "PRUEGEL");
	actor = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (action + 0xb4));
	if (actor->current_building.p != 0) {
		target = (BUILDING_RECORD*) actor->current_building.p;
	}
	else {
		target = gm_StartFilteredEntitySearch(1, 4, actor->entity_index.u16);
	}
	if (target == 0) {
		if (((int (*)(ENTITY_RECORD* p, int kind, F8 f, int c, float r, int* out)) ai_FindEntityInFavorRange)(
				((ENTITY_RECORD*) &(
					(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
				)[*(unsigned short*) (action + 8)]),
				6,
				(*(F8*) &gm_TargetPersonTypeMask),
				0,
				100.0f,
				&found
			) != 0) {
			target = gm_StartFilteredEntitySearch(1, 1, found);
		}
	}
	*(int*) (action + 0xd0) = target->entity_id.s32;
}

/* --- he_RunPruegel.c --- */
int gm_EvalSkill3PrivilegeCheck(int a0, int a1, int a2);
/* ADDRESS: GOLDTL 0x00562ba0 */
/* ADDRESS: GOLDDETL 0x00548d70 */
/* ADDRESS: GOLD 0x0055a980 */
/* ADDRESS: GOLDDE 0x0055a730 */
void he_RunPruegel(int eventCursor)
{
	int eventBase;
	int pending_command_id;
	int command_result;
	int house_entity_entry;
	int destination_building;
	int hired_fighter;
	int target_entity;
	int target_building;
	int patrol_action;
	int patrol_entity;
	int privilege_result;
	int state;
	char targetType;
	char buf[1024];
	int patrolSearch[4];
	char privilegeLevel[4];
	char* actionTime;
	ENTITY_SLOT* actionHouseEntity;

	eventBase = eventCursor;
	state = *(int*) (eventCursor + 0x70);
	if (state > 0 && (*(int*) (eventCursor + 0xc8) == 0 || *(int*) (eventCursor + 0xc8) == -1)) {
		*(int*) (eventCursor + 0x70) = -2;
	}
	switch (*(int*) (eventCursor + 0x70)) {
	case 0:
		pending_command_id = *(int*) (eventBase + 0xcc);
		if (pending_command_id != -1 && cm_GetCommandStatus(pending_command_id) == 0) {
			return;
		}
		command_result = (int) cm_GetCommandResult(*(int*) (eventBase + 0xcc));
		if (command_result != 0) {
			house_entity_entry =
				(int) gm_GetEntityTableEntry((char*) (*(unsigned short*) (eventBase + 8) * 0x21c +
													  (int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable))));
			if (house_entity_entry != 0) {
				*(int*) (house_entity_entry + 0x28) = *(int*) (house_entity_entry + 0x28) + *(int*) (eventBase + 0xd8);
			}
			*(int*) (eventBase + 0xc8) = *(int*) (command_result + 4);
			cm_RequestTransferCurrencyNoKill(
				-1,
				*(int*) (*(unsigned short*) (eventBase + 8) * 0x21c +
						 (unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))),
				*&gm_ActiveTownIndex,
				*(int*) (eventBase + 0xd8)
			);
			he_AssignActionSlot(0, 0, *(unsigned short*) command_result, (unsigned char*) eventBase);
			*(int*) (eventBase + 0x70) = *(int*) (eventBase + 0x70) + 1;
			*(int*) (eventBase + 0xcc) = -1;
			return;
		}
		*(int*) (eventBase + 0x70) = -1;
		*(int*) (eventBase + 0xcc) = -1;
		return;
	case 1:
		destination_building = (int) gm_StartFilteredEntitySearch(1, 1, *(int*) (eventBase + 0xd0));
		if (destination_building != 0) {
			*(int*) (eventBase + 0xcc) =
				ch_StartMovement(*(int*) (eventBase + 0xc8), *(int*) (destination_building + 1), -1, 0, 1, "Pr\xfcgel");
			*(int*) (eventBase + 0x70) = *(int*) (eventBase + 0x70) + 1;
			return;
		}
		goto resolve_brawl;
	case 2:
		*(int*) (eventBase + 0xcc) = -1;
		hired_fighter = (int) gm_LookupEntityRecordById(*(int*) (eventBase + 0xc8));
		if (hired_fighter == 0) {
			*(int*) (eventBase + 0x70) = -1;
			return;
		}
		if (*(int*) (*(int*) (hired_fighter + 0x184) + 0x128) != 0) {
			actionTime = (char*) (eventBase + 0x52);
			*(pos14_7f4c00*) actionTime = *&gm_ClockTimestampNow;
			gm_AddTime((int*) actionTime, 0, 4, 0);
			*(int*) (eventBase + 0x70) = 2;
			return;
		}
		*(int*) (eventBase + 0x70) = 7;
		return;
	case 7:
		destination_building = (int) gm_StartFilteredEntitySearch(1, 1, *(int*) (eventBase + 0xd0));
		target_entity = (int) gm_LookupEntityRecordById(*(int*) (eventBase + 0xb4));
		if (destination_building != 0 && target_entity != 0) {
			patrolSearch[0] = destination_building;
			patrolSearch[1] = 0x457a0000;
			patrolSearch[2] = eventBase;
			patrolSearch[3] = 0;
			if (he_DetectNearbyPatrolAction((struct search*) patrolSearch) != 0) {
				*(int*) (eventBase + 0xcc) = gm_TryRecordCrime(
					0x15,
					1,
					*(int*) (*(unsigned short*) (eventBase + 8) * 0x21c +
							 (unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))),
					*(int*) (target_entity + 4),
					*(int*) (destination_building + 1)
				);
				*(int*) (eventCursor + 0xd4) = *(int*) (patrolSearch[3] + 4);
				*(int*) (eventCursor + 0x70) = 8;
				eventCursor += 0x52;
				*(pos14_7f4c00*) eventCursor = *&gm_ClockTimestampNow;
				return;
			}
		}
	resolve_brawl:
		*(int*) (eventBase + 0x70) = 4;
		return;
	case 8:
		pending_command_id = *(int*) (eventBase + 0xcc);
		if (pending_command_id != -1 && cm_GetCommandStatus(pending_command_id) == 0) {
			return;
		}
		target_building = (int) gm_StartFilteredEntitySearch(1, 1, *(int*) (eventBase + 0xac));
		patrol_action = (int) he_StartHandlungSearch(1, 1, *(int*) (eventBase + 0xd4));
		if (target_building != 0 && patrol_action != 0 && *(int*) (patrol_action + 0xd4) == *(int*) (eventBase + 4) &&
			*(int*) (eventBase + 0xcc) != -1) {
			patrol_entity = (int) gm_LookupEntityRecordById(*(int*) (eventBase + 0xd4));
			command_result = (int) cm_GetCommandResult(*(int*) (eventBase + 0xcc));
			if (command_result != 0 && patrol_entity != 0) {
				cm_RequestLinkEvidence(*(int*) command_result, *(int*) (patrol_entity + 4));
			}
			*(int*) (eventBase + 0x70) = 9;
			gm_AddTime((int*) (eventBase + 0x52), 0, 10, 0);
			return;
		}
		*(int*) (eventBase + 0x70) = -1;
		return;
	case 9:
		patrol_action = (int) he_StartHandlungSearch(1, 1, *(int*) (eventBase + 0xd4));
		if (patrol_action == 0) {
			*(int*) (eventBase + 0x70) = -1;
			return;
		}
		if (*(int*) (patrol_action + 0xd4) == *(int*) (eventBase + 4)) {
			gm_AddTime((int*) (eventBase + 0x52), 0, 6, 0);
			return;
		}
		ch_StartMovement(*(int*) (eventBase + 0xc8), *(int*) (eventBase + 0x10), -1, 0, 1, "Pr\xfcgel");
		*(pos14_7f4c00*) (eventBase + 0x52) = *&gm_ClockTimestampNow;
		gm_AddTime((int*) (eventBase + 0x52), 0, 4, 0);
		*(int*) (eventBase + 0x70) = 5;
		return;
	case 3:
		ch_StartMovement(*(int*) (eventBase + 0xc8), *(int*) (eventBase + 0x10), -1, 0, 1, "Pr\xfcgel");
		*(int*) (eventBase + 0x70) = *(int*) (eventBase + 0x70) + 1;
		return;
	case 4:
		if (0 <= gm_CompareGameTime((void*) (eventBase + 0x52), &gm_ClockTimestampNow)) {
			return;
		}
		actionHouseEntity = (ENTITY_SLOT*) (*(unsigned short*) (eventBase + 8) * 0x21c +
											(unsigned long) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)));
		target_entity = (int) gm_LookupEntityRecordById(*(int*) (eventBase + 0xb4));
		if (target_entity == 0) {
			*(int*) (eventBase + 0x70) = -1;
			return;
		}
		privilege_result = gm_EvalSkill3PrivilegeCheck((int) actionHouseEntity, target_entity, (int) privilegeLevel);
		if (gm_HasActiveSpecialObject((void*) target_entity, 0x2c0)) {
			gm_ModifyHealth(actionHouseEntity->entity_id.s32, -1);
			if (actionHouseEntity->entity_state.c == 6 || actionHouseEntity->entity_state.c == 7) {
				io_FormatTextBuffer(buf, 0x1012, *(unsigned short*) target_entity, 2);
				he_PostEntityMessage(actionHouseEntity->entity_id.s32, -1, buf, 0, 0x5fa, 0);
			}
			if (*(char*) (target_entity + 2) == 6 || *(char*) (target_entity + 2) == 7) {
				io_FormatTextBuffer(buf, 0x1010);
				he_PostEntityMessage(*(int*) (target_entity + 4), -1, buf, 0, 0x5fb, "_NACHRICHTEN_HS_17");
			}
			*(int*) (eventBase + 0x70) = *(int*) (eventBase + 0x70) + 1;
			return;
		}
		else if (gm_HasActiveSpecialObject((void*) target_entity, 0x17c) != 0) {
			if (actionHouseEntity->entity_state.c == 6 || actionHouseEntity->entity_state.c == 7) {
				io_FormatTextBuffer(buf, 0xff3);
				he_PostEntityMessage(actionHouseEntity->entity_id.s32, -1, buf, 0, 0x5fa, 0);
			}
			*(int*) (eventBase + 0x70) = *(int*) (eventBase + 0x70) + 1;
			return;
		}
		else {
			targetType = *(char*) (target_entity + 2);
			if (privilege_result != 0) {
				if (targetType == 6 || targetType == 7) {
					io_FormatTextBuffer(buf, 0x173b, 2);
					he_PostEntityMessage(*(int*) (target_entity + 4), -1, buf, 0, 0x5fb, "_NACHRICHTEN_HS_17");
				}
				if (actionHouseEntity->entity_state.c == 6 || actionHouseEntity->entity_state.c == 7) {
					io_FormatTextBuffer(buf, 0x173a, *(unsigned short*) target_entity);
					he_PostEntityMessage(actionHouseEntity->entity_id.s32, -1, buf, 0, 0x5fa, 0);
				}
				if (gm_HasActiveSpecialObject((void*) target_entity, 0x2b4)) {
					gm_ModifyHealth(*(int*) (eventBase + 0xb4), -1);
				}
				else {
					gm_ModifyHealth(*(int*) (eventBase + 0xb4), -2);
				}
			}
			else {
				if (targetType == 6 || targetType == 7) {
					io_FormatTextBuffer(buf, 0x173d);
					he_PostEntityMessage(*(int*) (target_entity + 4), -1, buf, 0, 0x5fb, 0);
				}
				if (actionHouseEntity->entity_state.c == 6 || actionHouseEntity->entity_state.c == 7) {
					io_FormatTextBuffer(buf, 0x173c, *(unsigned short*) target_entity);
					he_PostEntityMessage(actionHouseEntity->entity_id.s32, -1, buf, 0, 0x5fa, 0);
				}
			}
			gm_TryRecordCrime(
				0x15,
				1,
				*(int*) (*(unsigned short*) (eventBase + 8) * 0x21c +
						 (unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))),
				*(int*) (eventBase + 0xb4),
				*(int*) (eventBase + 0xac)
			);
			targetType = *(char*) (target_entity + 2);
			if (targetType != 6 && targetType != 7) {
				cm_RequestCopyEntityData(actionHouseEntity->entity_id.s32, *(int*) (target_entity + 4), -0x19, 1);
			}
		}
		*(int*) (eventBase + 0x70) = *(int*) (eventBase + 0x70) + 1;
		return;
	case 5: /* refresh */
		hired_fighter = (int) gm_LookupEntityRecordById(*(int*) (eventBase + 0xc8));
		if (hired_fighter == 0) {
			*(int*) (eventBase + 0x70) = -1;
			return;
		}
		if (*(int*) (*(int*) (hired_fighter + 0x184) + 0x128) != 0) {
			*(pos14_7f4c00*) (eventBase + 0x52) = *&gm_ClockTimestampNow;
			gm_AddTime((int*) (eventBase + 0x52), 0, 4, 0);
			return;
		}
		*(int*) (eventBase + 0x70) = -1;
		return;
	case -2:
	case -1:
		if (*(int*) (eventBase + 0xc8) != -1) {
			cm_RequestKillSpieler(*(int*) (eventBase + 0xc8), 1);
		}
		he_FreeAction((void*) eventBase);
		return;
	}
}

/* --- he_StartGebVerkaufen.c --- */
#pragma pack(1)
/* SIZE 0x24d */
struct good {
	unsigned char kind;
	char pad[0x24c];
};
#pragma pack()

/* SIZE 0x21c */

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
int gm_SumQueryEntryValues(int containerId);
#define gm_SumContainerCredits gm_SumQueryEntryValues
#endif

/* ADDRESS: GOLDDETL 0x005495b0 */
/* ADDRESS: GOLDDE 0x0055af70 */
void he_StartGebVerkaufen(char* u)
{
	struct BUILDING_PROTOTYPE* gd;
	char text[0x800];
	ENTITY_RECORD* h;
	BUILDING_RECORD* e;
	int i;
	int v;

	h = 0;
	*(pos14_7f4c00*) (u + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (u + 0x52), gm_RandomMod(3) + 4, 0, 0);
	e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) u)->f_ac.s32);
	if (e != 0) {
		gd = &((struct BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[e->type.u8];
		if (gd->category != 0xd && gd->category != 0xc && gd->category != 0xb) {
			cm_RequestChangeBits(e->entity_id.s32, 0x5a, 2, 2, 0);
			((HE_ACTION_RECORD*) u)->f_b8 = 0;
			if (e->owner_slot_index.u16 != 0xffff) {
				h = &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[e->owner_slot_index.u16];
				if (h != 0 && (u[0x78] & 2) != 0 && e->type.u8 != 0x27) {
					for (i = 0; i < 768; i++) {
						if ((((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_state == 6 ||
							 ((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_state == 7) &&
							((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_id !=
								h->entity_id) {
							io_FormatTextBuffer(text, 0x17f4, h->entity_index, e, ((HE_ACTION_RECORD*) u)->f_b0);
							he_MessageBoxQuickjump(
								((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_id,
								-1,
								text,
								0,
								0x5ec,
								e->entity_id.s32,
								-1,
								"",
								"_NACHRICHTEN_HS_43"
							);
						}
					}
				}
			}
			if (gd->category == 5 && h != 0 && h->entity_state != 6 && h->entity_state != 7) {
				v = gm_SumContainerCredits(e->object_list_head.s32);
				if (v != 0) {
					cm_RequestMoveCredits(h->entity_id, e->entity_id.s32, gm_ActiveTownIndex, v);
				}
			}
			((HE_ACTION_RECORD*) u)->pending_command_id = -1;
			return;
		}
	}
	he_FreeAction(u);
}

/* --- he_RunBuildingOfferAction.c --- */

#pragma pack(push, 1)
/* SIZE 0x24d */
typedef struct {
	char type;
	char pad1[0x24c];
} Kind_5635b0;
#pragma pack(pop)

#pragma pack(push, 2)
/* SIZE 0xe */

#pragma pack(pop)

/* SIZE 0x21c */

/* SIZE 0xbc */
typedef struct {
	char pad0[8];
	unsigned short ent;
	char pada[0x48];
	pos14_7f4c00 stamp;
	char pad60[0x10];
	int state;
	char pad74[4];
	unsigned char flags;
	char pad79[0xb];
	int event;
	char pad88[0x24];
	int who;
	int value;
	char padb4[4];
	int tries;
} Order_5635b0;

/* Order step: from the third try on, sends message 0x6e with a chance
 * scaled by the order's value, then re-arms the order. */
/* ADDRESS: GOLD 0x0055b390 */
/* ADDRESS: GOLDTL 0x005635b0 */
/* ADDRESS: GOLDDETL 0x00549780 */
/* ADDRESS: GOLDDE 0x0055b140 */
void he_RunBuildingOfferAction(Order_5635b0* o)
{
	char m[0xf8];
	float f;
	float d;
	int v;
	BUILDING_RECORD* p;
	BUILDING_PROTOTYPE* k;

	if ((o->flags & 2) && o->event != -1) {
		if (cm_GetCommandStatus(o->event) == 0) {
			return;
		}
		o->event = -1;
	}
	switch (o->state) {
	case 0:
		if (o->tries >= 2) {
			p = gm_StartFilteredEntitySearch(1, 1, o->who);
			if (p == 0) {
				he_FreeAction(o);
				return;
			}
			k = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[p->type.u8];
			if (((char) k->category) == 0xd || ((char) k->category) == 0xc || ((char) k->category) == 0xb) {
				he_FreeAction(o);
				return;
			}
			if (o->flags & 2) {
				if (p->type.c == 0x27) {
					if (p->slot_index.u16 == 0xffff) {
						goto next;
					}
					if (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[p->slot_index.u16]
								.entity_type != 6 &&
						((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[p->slot_index.u16]
								.entity_type != 7) {
						goto next;
					}
				}
				v = gm_CalculateGebaeudeValue((char*) p, p->condition_percent.c);
				d = v + 256.0f;
				f = o->value / d;
				if (gm_RandomMod(100) > f * 50.0f) {
					memset(m, 0, sizeof(m));
					m[4] = 0x6e;
					((HE_MESSAGE_HEADER*) m)->f_c.s32 = -1;
					m[0x36] = 1;
					((HE_MESSAGE_HEADER*) m)->f_8.s32 =
						((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[o->ent].entity_id;
					*(pos14_7f4c00*) (m + 0x28) = (*&gm_ClockTimestampNow);
					*(int*) (m + 0x60) = o->who;
					*(int*) (m + 0x68) = o->value;
					cm_SendCopyEntityData(m);
					o->event = cm_SendSetHE(-1, (unsigned char*) o);
					cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0, 2);
				}
			}
		}
	next:
		o->tries = o->tries + 1;
		o->stamp = (*&gm_ClockTimestampNow);
		gm_AddTime(&o->stamp, gm_RandomMod(3) + 4, 0, 0);
		return;
	case -2:
	case -1:
		p = gm_StartFilteredEntitySearch(1, 1, o->who);
		if (p == 0) {
			he_FreeAction(o);
			return;
		}
		cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0, 2);
		he_FreeAction(o);
		return;
	}
}

/* --- he_StartGebaeudeReparieren.c --- */

/* SIZE 0xc4 */
struct unit {
	char pad0[8];
	unsigned short house;
	char pada[6];
	int target;
	char pad14[0x30];
	pos14_7f4c00 p44;
	pos14_7f4c00 p52;
	pos14_7f4c00 p60;
	char pad6e[0xac - 0x6e];
	int search;
	int dist;
	char padb4[4];
	pos14_7f4c00 pb8;
	char padc6[2];
};

/* SIZE 0x21c */

/* ADDRESS: GOLD 0x0055b630 */
/* ADDRESS: GOLDDETL 0x00549a20 */
/* ADDRESS: GOLDDE 0x0055b3e0 */
void he_StartGebaeudeReparieren(struct unit* u)
{
	BUILDING_RECORD* e;
	ENTITY_RECORD* h;

	e = gm_StartFilteredEntitySearch(1, 1, u->search);
	if (e == 0) {
		he_FreeAction(u);
		return;
	}
	u->target = e->entity_id.s32;
	cm_RequestChangeBits(e->entity_id.s32, 0x5a, 2, 4, 0);
	u->p60 = gm_ClockTimestampNow;
	u->p52 = gm_ClockTimestampNow;
	u->p44 = gm_ClockTimestampNow;
	gm_AddTime(&u->p52, 0, 10, 0);
	u->pb8 = u->p52;
	h = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[u->house]);
	gm_AddTime(
		&u->pb8,
		0,
		(10.0 *
		 (h->mode >= 9   ? 0.4f
		  : h->mode == 8 ? 0.6f
		  : h->mode == 7 ? 0.8f
						 : 1.0f) *
		 u->dist),
		0
	);
}

/* --- he_RunGebaeudeReparieren.c --- */

void gm_AdjustGebaeudeCondition(void*, int);

/* ADDRESS: GOLD 0x0055b780 */
/* ADDRESS: GOLDTL 0x005639a0 */
/* ADDRESS: GOLDDETL 0x00549b70 */
/* ADDRESS: GOLDDE 0x0055b530 */
void he_RunGebaeudeReparieren(int a)
{
	char buf[0x100];
	BUILDING_RECORD* r;
	char* q;
	int t;
	int id;
	int ofs;

	if (((HE_ACTION_RECORD*) a)->action_state < -2) {
		return;
	}
	if (((HE_ACTION_RECORD*) a)->action_state >= 0) {
		if (((HE_ACTION_RECORD*) a)->action_state != 0) {
			return;
		}
		r = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) a)->f_ac.s32);
		if (r == 0) {
			he_FreeAction((void*) a);
			return;
		}
		t = gm_GetElapsedMinutes((void*) (a + 0x60), &gm_ClockTimestampNow);
		t = ((double) t * 0.1 + 0.5);
		((HE_ACTION_RECORD*) a)->f_b0 -= t;
		gm_AdjustGebaeudeCondition(r, t);
		if (((HE_ACTION_RECORD*) a)->f_b0 > 0) {
			*(pos14_7f4c00*) (a + 0x60) = *(pos14_7f4c00*) &gm_ClockTimestampNow;
			*(pos14_7f4c00*) (a + 0x52) = *(pos14_7f4c00*) &gm_ClockTimestampNow;
			gm_AddTime((void*) (a + 0x52), 0, 0xa, 0);
			return;
		}
		id = 0x5f6;
		q = gm_FindBuildingOwner((int) r);
		if (q != 0 && q[2] == 1 && (((ENTITY_SLOT*) q)->f_1b4.u8 & 1)) {
			id = 0x60b;
		}
		io_FormatTextBuffer(buf, 0x17cb, (int) (unsigned char) r->type.c * 0xe + TXT_BUILDING_NAMES);
		if (((HE_ACTION_RECORD*) a)->house != 0xffff) {
			ofs = ((HE_ACTION_RECORD*) a)->house * 0x21c;
			if (*(((char*) spiel_ActorSlots.gm_EntitySlotTable) + ofs + 2) == 6 ||
				*(((char*) spiel_ActorSlots.gm_EntitySlotTable) + ofs + 2) == 7) {
				he_MessageBoxQuickjump(
					*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + ofs + 4),
					-1,
					buf,
					0,
					id,
					r->entity_id.s32,
					-1,
					0,
					"_NACHRICHTEN_HS_68"
				);
			}
		}
		((HE_ACTION_RECORD*) a)->action_state = -1;
		return;
	}
	r = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) a)->f_ac.s32);
	if (r != 0) {
		cm_RequestChangeBits(r->entity_id.s32, 0x5a, 2, 0, 4);
	}
	he_FreeAction((void*) a);
}

/* --- he_FinalizeBuildingRepairNoop.c --- */
/* ADDRESS: GOLDTL 0x00563b90 */
void he_FinalizeBuildingRepairNoop(void)
{
}

/* --- he_LeaveBuildingActionUnchanged.c --- */
/* ADDRESS: GOLDTL 0x00563ba0 */
void he_LeaveBuildingActionUnchanged(void)
{
}

/* --- he_StartAction0x1e.c --- */

/* ADDRESS: GOLDDETL 0x00549d60 */
/* ADDRESS: GOLDDE 0x0055b720 */
void he_StartAction0x1e(char* e)
{
	BUILDING_RECORD* t;
	char* g;
	int d;

	*(pos14_7f4c00*) (e + 0x52) = gm_ClockTimestampNow;
	*(pos14_7f4c00*) (e + 0x44) = gm_ClockTimestampNow;
	t = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
	if (t == 0) {
		he_FreeAction(e);
		return;
	}
	if (gm_AllEntitiesControllable == 0) {
		g = (char*) &((struct good*) gm_QueryBaseRegistry.lpGebaeudePROT)[t->type.u8];
		d = (*(int*) (g + 0x490) - *(int*) (g + 0x243)) * 24;
		if (d <= 0) {
			d = 24;
		}
		gm_AddTime((pos14_7f4c00*) (e + 0x52), d, 0, 0);
	}
	else {
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 0x1e, 0);
	}
	((HE_ACTION_RECORD*) e)->f_10 = t->entity_id.s32;
	if ((t->state_flags.u16 & 0x40) != 0) {
		he_FreeAction(e);
		return;
	}
	t->state_flags.u16 |= 0x40;
	cm_RequestChangeBits(t->entity_id.s32, 0x5a, 2, 0x40, 0);
}

/* --- he_RunSetGebUpgrade.c --- */
/* ADDRESS: GOLDTL 0x00563cc0 */
/* ADDRESS: GOLDDETL 0x00549e70 */
/* ADDRESS: GOLDDE 0x0055b830 */
/* ADDRESS: GOLD 0x0055ba80 */
void he_RunSetGebUpgrade(char* action)
{
	char buf[0x400];
	ENTITY_SLOT* rec;
	int i;
	BUILDING_RECORD* ent;
	char* p;
	char* e;
	int mode;
	int state;

	state = ((HE_ACTION_RECORD*) action)->action_state;
	mode = 0x5f6;
	if (state < -2) {
		return;
	}
	if (state >= 0) {
		if (state != 0) {
			return;
		}
		ent = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (ent != 0) {
			p = gm_FindBuildingOwner((int) ent);
			if (p != 0) {
				if (((ENTITY_SLOT*) p)->f_1b4.u8 & 1) {
					mode = 0x60b;
				}
			}
			rec = (ENTITY_SLOT*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) +
								  (((HE_ACTION_RECORD*) action)->house) * 0x21c);
			if (rec->entity_state.u8 == 6) {
				io_FormatTextBuffer(buf, 0x17e7, ent);
				he_MessageBoxQuickjump(
					(
						(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					)[((HE_ACTION_RECORD*) action)->house]
						.entity_id,
					(
						(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					)[((HE_ACTION_RECORD*) action)->house]
						.entity_id,
					buf,
					0,
					mode,
					ent->entity_id.s32,
					-1,
					0,
					"_NACHRICHTEN_HS_51"
				);
			}
			if (rec->entity_state.u8 == 5 || rec->entity_state.u8 == 6) {
				i = 0;
				e = ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 2;
				do {
					int c;

					if ((*e == 6 || *e == 7) && i != rec->entity_index.u16) {
						c = (int) (ent->type.u8) * 14 + 0x49c;
						io_FormatTextBuffer(
							buf,
							0x1c32,
							(int) (((HE_ACTION_RECORD*) action)->house),
							(int) (((HE_ACTION_RECORD*) action)->house),
							c
						);
						he_MessageBoxQuickjump(
							*(int*) (e + 2),
							-1,
							buf,
							0,
							0x607,
							ent->entity_id.s32,
							-1,
							0,
							"_NACHRICHTEN_HS_52"
						);
					}
					e += 0x21c;
					i++;
				} while ((int) e < (int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x65402);
			}
			cm_SendSetGebUpgrade(ent->entity_id.s32);
			cm_RequestChangeBits(ent->entity_id.s32, 0x5a, 2, 0, 0x40);
		}
		he_FreeAction((void*) action);
	}
	else {
		BUILDING_RECORD* ne;

		ne = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (ne != 0) {
			cm_RequestChangeBits(ne->entity_id.s32, 0x5a, 2, 0, 0x40);
		}
		he_FreeAction((void*) action);
	}
}

/* --- he_StartSellGebaeudeObjekt.c --- */

/* ADDRESS: GOLDTL 0x00563e90 */
/* ADDRESS: GOLDDETL 0x0054a040 */
/* ADDRESS: GOLDDE 0x0055ba00 */
/* ADDRESS: GOLD 0x0055bc50 */
void he_StartSellGebaeudeObjekt(char* action)
{
	BUILDING_RECORD* rec;

	*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
	*(pos14_7f4c00*) (action + 0x44) = gm_ClockTimestampNow;
	if (gm_AllEntitiesControllable != 0) {
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 0, 1);
	}
	else {
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 5, 0, 0);
	}
	rec = (void*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
	if (rec == 0) {
		he_FreeAction((void*) action);
		return;
	}
	((HE_ACTION_RECORD*) action)->f_10 = rec->entity_id.s32;
	if (rec->state_flags.u8[0] & 0x80) {
		return;
	}
	cm_RequestChangeBits(rec->entity_id.s32, 0x5a, 2, 0x80, 0);
}

/* --- he_RunSellGebaeudeObjekt.c --- */

/* SIZE 0x7c */
typedef struct Req {
	int id;
	int x4;
	char pad8[0x74];
} Req;

typedef struct Ent {
	unsigned short id;
	char pad2[2];
	int handle;
	char pad8[0x21c - 8];
} Ent;
/* SIZE 0x21c */

/* ADDRESS: GOLD 0x0055bd20 */
/* ADDRESS: GOLDDETL 0x0054a110 */
/* ADDRESS: GOLDDE 0x0055bad0 */
void he_RunSellGebaeudeObjekt(char* o)
{
	int kind;
	BUILDING_RECORD* e;
	unsigned char* race;
	OBJECT_INSTANCE* p;
	char* q;
	char buf[0x400];

	kind = 0x606;
	switch (((HE_ACTION_RECORD*) o)->action_state) {
	case 0:
		e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) o)->f_ac.s32);
		if (e != 0) {
			cm_SendSellObjekt(e->entity_id.s32, -1, *(unsigned short*) (o + 0xb0), 1, ((char) gm_ActiveTownIndex), 0);
			cm_RequestChangeBits(e->entity_id.s32, 0x5a, 2, 0, 0x80);
		}
		(((HE_ACTION_RECORD*) o)->action_state)++;
		break;
	case 1:
		e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) o)->f_ac.s32);
		if (e != 0) {
			p = gm_QueryEntities(e->object_list_head.s32, 1, 0, *(unsigned short*) (o + 0xb0));
			if (p != 0) {
				race = (unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[e->type.u8];
				io_FormatTextBuffer(buf, 0x1c2b, e, *(unsigned short*) (o + 0xb0) * 2 + TXT_OBJEKT_NAMES);
				if ((((BUILDING_PROTOTYPE*) race)->category) != 6) {
					q = gm_FindBuildingOwner((int) e);
					if (q != 0 && q[2] == 1 && (q[0x1b4] & 1)) {
						kind = 0x60b;
					}
				}
				he_MessageBoxQuickjump(
					((Ent*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) o)->house].handle,
					((Ent*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) o)->house].handle,
					buf,
					0,
					kind,
					e->entity_id.s32,
					p->entity_id.s32,
					0,
					"_NACHRICHTEN_HS_53"
				);
			}
			if (gm_CheckEntityType((unsigned char*) e)) {
				Req m;

				p = gm_QueryEntities(e->object_list_head.s32, 1, 4, 2);
				*(pos14_7f4c00*) &m = gm_ClockTimestampNow;
				gm_AddTime((pos14_7f4c00*) &m, 0, 0, 1);
				m.id = e->entity_id.s32;
				m.x4 = p->entity_id.s32;
				cm_RequestSysMessage(4, &m);
			}
		}
		he_FreeAction(o);
		break;
	case -2:
	case -1:
		e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) o)->f_ac.s32);
		if (e != 0) {
			cm_RequestChangeBits(e->entity_id.s32, 0x5a, 2, 0, 0x80);
		}
		he_FreeAction(o);
		break;
	}
}

/* --- he_StartGebAbreissen.c --- */

/* ADDRESS: GOLD 0x0055bf70 */
/* ADDRESS: GOLDTL 0x005641b0 */
/* ADDRESS: GOLDDETL 0x0054a360 */
/* ADDRESS: GOLDDE 0x0055bd20 */
void he_StartGebAbreissen(void* event)
{
	BUILDING_RECORD* entity;

	entity = gm_StartFilteredEntitySearch(1, 1, *(int*) ((char*) event + 0xac));
	if (entity != 0) {
		cm_RequestChangeBits(entity->entity_id.s32, 0x5a, 2, 0x400, 0);
	}
	*(pos14_7f4c00*) ((char*) event + 0x52) = gm_ClockTimestampNow;
}

/* --- he_UpdateGebAbreissen.c --- */

/* ADDRESS: GOLDDETL 0x0054a3c0 */
/* ADDRESS: GOLDDE 0x0055bd80 */
void he_UpdateGebAbreissen(char* e)
{
	int a;
	int b;
	char buf[0x400];
	BUILDING_RECORD* t;
	int i;

	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		t = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (t == 0) {
			return;
		}
		for (i = 0; i < 768; i++) {
			if (((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].owner == (char*) t) {
				if (((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].busy != 0) {
					cm_RequestCancelEntityEvent(
						((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].handle
					);
				}
				if (gm_FindFallbackPublicBuilding(
						(char*) &((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i],
						&a,
						&b
					) != 0) {
					if (b != -1) {
						ch_StartMovement(
							((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].handle,
							a,
							b,
							0,
							0,
							"GebAbreissen"
						);
					}
					else {
						ch_StartMovement(
							((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].handle,
							a,
							-1,
							0,
							1,
							"GebAbreissen"
						);
					}
				}
			}
		}
		*(pos14_7f4c00*) (e + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 5, 0);
		((HE_ACTION_RECORD*) e)->action_state = ((HE_ACTION_RECORD*) e)->action_state + 1;
		return;
	case 1:
		t = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (t != 0 && ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[t->type.u8].category != 0xf) {
			for (i = 0; i < 768; i++) {
				if ((((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].type == 6 ||
					 ((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].type == 7) &&
					((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].id != t->slot_index.u16) {
					io_FormatTextBuffer(buf, 0x1c52, t->slot_index.u16, t);
					he_PostEntityMessage(
						((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].handle,
						-1,
						buf,
						0,
						0x5ed,
						"_NACHRICHTEN_HS_67"
					);
				}
			}
			cm_RequestDestroyBuilding(t->entity_id.s32);
		}
		he_FreeAction(e);
		return;
	case -2:
	case -1:
		he_FreeAction(e);
		return;
	}
}

/* --- he_StartGebaeudeKaufangebot.c --- */

/* ADDRESS: GOLDTL 0x005643e0 */
/* ADDRESS: GOLDDETL 0x0054a590 */
/* ADDRESS: GOLDDE 0x0055bf50 */
/* ADDRESS: GOLD 0x0055c1a0 */
void he_StartGebaeudeKaufangebot(char* e)
{
	BUILDING_RECORD* p;
	pos14_7f4c00* q;

	p = gm_SearchTable67(*(int*) (e + 0xac));
	q = (pos14_7f4c00*) (e + 0x52);
	*q = gm_ClockTimestampNow;
	gm_AddTime(q, 0, gm_RandomMod(0xa) + 0xa, 0);
	cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0x200, 0);
}

/* --- he_RunGebaeudeKaufangebot.c --- */
/* Float block used by the reward calculation. */
typedef struct Gfx {
	float f[10];
} Gfx;
/* SIZE 0x28 */

float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
void cm_SendSetGebBesitzer(int a, int b, int c);

#ifdef REBREW_GOLD
#define OFFER_OWNER_BUILDING(i)                                                                                        \
	(((ENTITY_SLOT*) ((char*) (&spiel_ActorSlots.gm_EntitySlotTable)))[(i)].current_building.up)
#define OFFER_ACCEPT_ACTION 0
#else
#define OFFER_OWNER_BUILDING(i)                                                                                        \
	(*(unsigned char**) ((i) * 0x21c + ((int) ((char*) (&spiel_ActorSlots.gm_EntitySlotTable)) + 0x170)))
#define OFFER_ACCEPT_ACTION 2
#endif
/* ADDRESS: GOLD 0x0055c220 */
/* ADDRESS: GOLDTL 0x00564460 */
/* ADDRESS: GOLDDETL 0x0054a610 */
/* ADDRESS: GOLDDE 0x0055bfd0 */
void he_RunGebaeudeKaufangebot(char* e)
{
	float f;
	float favor;
	int n;
	char buf[1024];
	BUILDING_RECORD* p;
	unsigned char* rec;
	ENTITY_SLOT* q;
	unsigned char type;
	int k;

	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		q = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b4.s32);
		p = gm_SearchTable67(((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (q == 0 || p == 0) {
			he_FreeAction(e);
			return;
		}
		type = *(unsigned char*) (p->owner_slot_index.u16 * 0x21c +
								  (char*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)));
		if (type == 6 || type == 7) {
			d2_CreateActionPopupSlot(e, 0, 0, "misc\\EventMessagebox_NULL", 0x5ec);
			d2_SetForm(*(int*) (*(char**) (e + 0x74) + 8), 0);
			io_AppendText((char*) (0x17e8), q->entity_index.u16, p, ((HE_ACTION_RECORD*) e)->f_b0);
			((HE_ACTION_RECORD*) e)->action_state = ((HE_ACTION_RECORD*) e)->action_state + 1;
			return;
		}
		if (gm_CompareGameTime((int*) (e + 0x52), &gm_ClockTimestampNow) >= 0) {
			return;
		}
		f = 15.0f;
		q = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b4.s32);
		p = gm_SearchTable67(((HE_ACTION_RECORD*) e)->f_ac.s32);
		rec = (unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[p->type.u8];
		n = gm_CalculateGebaeudeValue((unsigned char*) p, (char) p->condition_percent.u8);
		if ((((BUILDING_PROTOTYPE*) rec)->category) == 2) {
			if (OFFER_OWNER_BUILDING(p->owner_slot_index.u16) != 0 &&
				OFFER_OWNER_BUILDING(p->owner_slot_index.u16) == (unsigned char*) p) {
				f = 5.0f;
			}
			else if (
				OFFER_OWNER_BUILDING(p->owner_slot_index.u16) != 0 &&
				*OFFER_OWNER_BUILDING(p->owner_slot_index.u16) < p->type.u8
			) {
				f = 1.2f;
			}
		}
		else {
			k = 0;
			rec = (unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[p->type.u8];
			if (gm_StartFilteredEntitySearch(
					2,
					4,
					*(unsigned short*) (p->owner_slot_index.u16 * 0x21c +
										((char*) spiel_ActorSlots.gm_EntitySlotTable)),
					5,
					((BUILDING_PROTOTYPE*) rec)->category
				) != 0) {
				do {
					k++;
				} while (gm_FindNextFilteredEntity());
			}
			if (k <= 1) {
				type = *(unsigned char*) (p->owner_slot_index.u16 * 0x21c +
										  (char*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable +
																		  0x2)));
				if (type == 6 || type == 7 || type == 5) {
					f = 8.0f;
				}
				else {
					f = 1.6f;
				}
			}
			else {
				f = 1.6f;
			}
		}
		favor = gm_CalcEntityFavor(q->entity_index.u16, p->owner_slot_index.u16, 1) * 0.01f;
		f = (1.5 - favor) * f;
		if (((HE_ACTION_RECORD*) e)->f_b0 > f * n) {
			io_FormatTextBuffer(buf, 0x17e9, p->slot_index.u16, p);
			he_MessageBoxQuickjump(q->entity_id.s32, -1, buf, 0, 0x5ec, p->entity_id.s32, -1, 0, 0);
			cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 2, 0x200);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (p->owner_slot_index.u16 * 0x21c + ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)),
				q->entity_id.s32,
				gm_ActiveTownIndex,
				((HE_ACTION_RECORD*) e)->f_b0
			);
			if (p->slot_index.s16 == p->owner_slot_index.s16) {
				cm_SendSetGebBesitzer(p->entity_id.s32, q->entity_id.s32, q->entity_id.s32);
			}
			else {
				cm_SendSetGebBesitzer(p->entity_id.s32, q->entity_id.s32, -1);
			}
			cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0, 2);
		}
		else {
			io_FormatTextBuffer(buf, 0x17ea, p->slot_index.u16, p);
			he_MessageBoxQuickjump(q->entity_id.s32, -1, buf, 0, 0x5ec, p->entity_id.s32, -1, 0, 0);
			cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0, 0x200);
			d2_CloseActionPopup(e);
			he_FreeAction(e);
		}
		he_FreeAction(e);
		return;
	case 1:
		if (d2_mouse_TailRegistry.he_ActivePromptActorId != *(int*) (*(char**) (e + 0x74) + 8)) {
			return;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == -1) {
			return;
		}
		q = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b4.s32);
		p = gm_SearchTable67(((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (d2_MouseInputTables.d2_DialogButtonAction == OFFER_ACCEPT_ACTION) {
			io_FormatTextBuffer(buf, 0x17e9, p->slot_index.u16, p);
			he_MessageBoxQuickjump(q->entity_id.s32, -1, buf, 0, 0x5ec, p->entity_id.s32, -1, 0, 0);
			cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 2, 0x200);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (p->owner_slot_index.u16 * 0x21c + ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)),
				q->entity_id.s32,
				gm_ActiveTownIndex,
				((HE_ACTION_RECORD*) e)->f_b0
			);
			if (p->slot_index.s16 == p->owner_slot_index.s16) {
				cm_SendSetGebBesitzer(p->entity_id.s32, q->entity_id.s32, q->entity_id.s32);
			}
			else {
				cm_SendSetGebBesitzer(p->entity_id.s32, q->entity_id.s32, -1);
			}
			cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0, 2);
			d2_CloseActionPopup(e);
			he_FreeAction(e);
			return;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != 1) {
			return;
		}
		io_FormatTextBuffer(buf, 0x17ea, p->slot_index.u16, p);
		he_MessageBoxQuickjump(q->entity_id.s32, -1, buf, 0, 0x5ec, p->entity_id.s32, -1, 0, 0);
		cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0, 0x200);
		break;
	case -2:
	case -1:
		p = gm_SearchTable67(((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (p != 0) {
			cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0, 0x200);
		}
		break;
	default:
		return;
	}
	d2_CloseActionPopup(e);
	he_FreeAction(e);
}

/* --- he_AllocKredit.c --- */
/* SIZE 0x21c */

/* SIZE 0x2f4 */
struct rec {
	unsigned short v;
	char pad2[0x2f2];
};

/* ADDRESS: GOLDDETL 0x0054ab80 */
/* ADDRESS: GOLDDE 0x0055c540 */
void he_AllocKredit(char* e)
{
	ENTITY_SLOT* o;
	char buf[0x200];
	BUILDING_RECORD* q;
	ENTITY_RECORD* h;
	OBJECT_INSTANCE* r;
	int v;

	*(pos14_7f4c00*) (e + 0x52) = gm_ClockTimestampNow;
	*(pos14_7f4c00*) (e + 0xc4) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (e + 0xc4), *(int*) (e + 0xb8) * 24, 0, 0);
	*(short*) (e + 0xc8) = 8;
	*(int*) (e + 0xca) = 0;
	*(int*) (e + 0xce) = 0;
	*(int*) (e + 0xbc) = *(int*) (e + 0xb8);
	q = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xac));
	if (q == 0 || (e[0x78] & 2) == 0) {
		return;
	}
	h = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[q->slot_index.u16]);
	o = gm_LookupEntityRecordById(*(int*) (e + 0xb0));
	if (h->entity_state != 6 && h->entity_state != 7) {
		return;
	}
	v = 0;
	r = gm_QueryEntities(
		q->object_list_head.s32,
		1,
		0,
		((struct rec*) ((char*) gm_TownBaseBlock.gm_TownTable + 0x54))[gm_ActiveTownIndex].v
	);
	if (r != 0) {
		v = r->quantity;
	}
	io_FormatTextBuffer(
		buf,
		0x18d7,
		o->entity_index.u16,
		q,
		*(int*) (e + 0xb4),
		*(int*) (e + 0xc0),
		*(int*) (e + 0xb8),
		0x5d,
		v
	);
	he_MessageBoxQuickjump(h->entity_id, -1, buf, 0, 0x5ec, q->entity_id.s32, -1, 0, 0);
	gm_TryRecordCrime(0xe, *(int*) (e + 0xc0), h->entity_id, *(int*) (e + 0xb0), q->entity_id.s32);
}

/* --- he_RunKredit.c --- */
/* Run the credit window state machine: validate the open request, refresh the
 * slot message and record the activity time stamp. */

int gm_CollectPaymentOrLiquidate(int receiverId, char* ownerEntity, int requestedAmount, char* outLog);

/* ADDRESS: GOLD 0x0055c950 */
/* ADDRESS: GOLDTL 0x00564b90 */
/* ADDRESS: GOLDDETL 0x0054ad40 */
/* ADDRESS: GOLDDE 0x0055c700 */
void he_RunKredit(int loanEvent)
{
	char info[0x80];
	char buf[0x400];
	char msg[0x800];
	ENTITY_SLOT* slot;
	float f;
	BUILDING_RECORD* obj;
	int n;
	int time;

	if (((HE_ACTION_RECORD*) loanEvent)->pending_command_id != -1 &&
		!cm_GetCommandStatus(((HE_ACTION_RECORD*) loanEvent)->pending_command_id)) {
		return;
	}
	n = ((HE_ACTION_RECORD*) loanEvent)->action_state;
	((HE_ACTION_RECORD*) loanEvent)->pending_command_id = -1;
	if (n < -2) {
		return;
	}
	if (n >= 0) {
		if (n != 0) {
			return;
		}
		if (((HE_ACTION_RECORD*) loanEvent)->flags.u8 & 2) {
			obj = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) loanEvent)->f_ac.s32);
			if (obj) {
				n = (int) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) loanEvent)->f_b0);
				slot = (ENTITY_SLOT*) ((char*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
									   obj->slot_index.u16 * 0x21c);
				if (!n) {
					io_FormatTextBuffer(buf, 0x18e7, ((HE_ACTION_RECORD*) loanEvent)->f_b4.s32);
					he_PostEntityMessage(slot->entity_id.s32, -1, buf, 0, 0x5ff, 0);
					((HE_ACTION_RECORD*) loanEvent)->pending_command_id = cm_SendSetHE(-1, (unsigned char*) loanEvent);
					return;
				}
				f = (((HE_ACTION_RECORD*) loanEvent)->f_b4.s32 * (((HE_ACTION_RECORD*) loanEvent)->f_c0 * 0.01));
				time = gm_AccumulateTyped2((char*) n);
				if ((float) time < f) {
					time = f;
					io_FormatTextBuffer(msg, 0x18e8, time);
					n = gm_CollectPaymentOrLiquidate(obj->entity_id.s32, (char*) n, time, msg);
					obj->loan_interest_income += n;
					if (slot->entity_state.u8 == 6 || slot->entity_state.u8 == 7) {
						he_PostEntityMessage(((HE_ACTION_RECORD*) loanEvent)->f_b0, -1, msg, 0, 0x5ff, 0);
					}
				}
				else {
					cm_RequestTransferCurrencyNoKill(
						obj->entity_id.s32,
						((HE_ACTION_RECORD*) loanEvent)->f_b0,
						gm_ActiveTownIndex,
						f
					);
					obj->loan_interest_income = (obj->loan_interest_income + f);
				}
			}
			else {
				sprintf(
					info,
					"he_RunKredit(): Could not find GebaeudeId '%i'",
					((HE_ACTION_RECORD*) loanEvent)->f_ac.s32
				);
				he_FreeAction((void*) loanEvent);
				return;
			}
		}
		n = ((HE_ACTION_RECORD*) loanEvent)->f_bc - 1;
		((HE_ACTION_RECORD*) loanEvent)->f_bc = n;
		if (n >= 0) {
			return;
		}
		obj = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) loanEvent)->f_ac.s32);
		if (obj) {
			slot = (ENTITY_SLOT*) ((char*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
								   obj->slot_index.u16 * 0x21c);
			n = (int) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) loanEvent)->f_b0);
			if (((HE_ACTION_RECORD*) loanEvent)->flags.u8 & 2) {
				time = gm_AccumulateTyped2((char*) n);
				if (time < ((HE_ACTION_RECORD*) loanEvent)->f_b4.s32) {
					io_FormatTextBuffer(buf, 0x18ea, ((HE_ACTION_RECORD*) loanEvent)->f_b4.s32);
				}
				else {
					io_FormatTextBuffer(buf, 0x18e9, ((HE_ACTION_RECORD*) loanEvent)->f_b4.s32);
				}
				gm_CollectPaymentOrLiquidate(
					obj->entity_id.s32,
					(char*) n,
					((HE_ACTION_RECORD*) loanEvent)->f_b4.s32,
					buf
				);
				if (time < ((HE_ACTION_RECORD*) loanEvent)->f_b4.s32) {
					he_PostEntityMessage(
						((HE_ACTION_RECORD*) loanEvent)->f_b0,
						-1,
						buf,
						0,
						0x5ff,
						"_NACHRICHTEN_HS_69"
					);
				}
				else {
					he_PostEntityMessage(((HE_ACTION_RECORD*) loanEvent)->f_b0, -1, buf, 0, 0x5ff, "");
				}
				if (slot->entity_state.u8 == 6 || slot->entity_state.u8 == 7) {
					io_FormatTextBuffer(
						msg,
						0x18d8,
						*(unsigned short*) n,
						obj,
						((HE_ACTION_RECORD*) loanEvent)->f_b4.s32
					);
					he_PostEntityMessage(slot->entity_id.s32, -1, msg, 0, 0x5ff, 0);
				}
			}
		}
	}
	else {
		obj = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) loanEvent)->f_ac.s32);
		if (obj) {
			n = (int) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) loanEvent)->f_b0);
			slot = (ENTITY_SLOT*) ((char*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
								   obj->slot_index.u16 * 0x21c);
			if (!n) {
				io_FormatTextBuffer(msg, 0x18e7, ((HE_ACTION_RECORD*) loanEvent)->f_b4.s32);
				he_PostEntityMessage(slot->entity_id.s32, -1, msg, 0, 0x5ff, 0);
			}
		}
	}
	he_FreeAction((void*) loanEvent);
}

/* --- he_ResetActionEndTime.c --- */
#pragma pack(push, 1)
typedef struct {
	int f0;
	int f4;
	int f8;
	unsigned short fc;
} HE_END_TIME_REC;
#pragma pack(pop)
/* SIZE 0xe */

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00564f90 */
void he_ResetActionEndTime(char* action)
{
	*(HE_END_TIME_REC*) (action + 0x52) = *(HE_END_TIME_REC*) (action + 0x44);
}
#endif

/* --- he_RunMeisterpruefungFinish.c --- */

/* SIZE 0xf8 */
struct msg {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	pos14_7f4c00 when;
	unsigned char code;
	char pad37[0x21];
	int who;
	char pad5c[0x9c];
};

/* ADDRESS: GOLDDETL 0x0054b140 */
/* ADDRESS: GOLDDE 0x0055cb00 */
void he_RunMeisterpruefungFinish(char* action)
{
	struct msg msg;
	ENTITY_SLOT* entity;

	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case -2:
	case -1:
		he_FreeAction((void*) action);
		break;
	case 0:
		(((HE_ACTION_RECORD*) action)->f_b8)--;
		entity = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (((HE_ACTION_RECORD*) action)->f_b8 < 0 && entity != 0) {
			if (entity->entity_state.c == 6 || entity->entity_state.c == 7) {
				memset(&msg, 0, sizeof(msg));
				msg.kind = 0x26;
				msg.target = -1;
				msg.code = 9;
				msg.owner = ((HE_ACTION_RECORD*) action)->f_ac.s32;
				msg.when = gm_ClockTimestampNow;
				msg.who = ((HE_ACTION_RECORD*) action)->f_ac.s32;
				cm_SendCopyEntityData((char*) &msg);
			}
			((void (*)(int, int)) cm_RequestSetEntityLevel)(entity->entity_id.s32, entity->occupation_code.u8 - 1);
			he_FreeAction((void*) action);
		}
		break;
	}
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0055ce60 */
/* ADDRESS: GOLDDE 0x00541a50 */
/* he_SetActionDeadlineToCurrentTime: copy 0x770ae0 block into a+0x52. */
void he_SetActionDeadlineToCurrentTime(char* a)
{
	a += 0x52;
	*(int*) a = (*(int*) (&gm_ClockTimestampNow));
	*(int*) (a + 4) = *(int*) ((char*) &gm_ClockTimestampNow + 0x4);
	*(int*) (a + 8) = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	*(short*) (a + 0xc) = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
}
#endif

/* --- he_InitMeisterpruefungNotice.c --- */
/* ADDRESS: GOLDTL 0x005650d0 */
void he_InitMeisterpruefungNotice(char* action)
{
	action += 0x52;
	*(int*) action = *(int*) &gm_ClockTimestampNow;
	*(int*) (action + 4) = *(int*) ((char*) &gm_ClockTimestampNow + 0x4);
	*(int*) (action + 8) = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	*(unsigned short*) (action + 0xc) = *(unsigned short*) ((char*) &gm_ClockTimestampNow + 0xc);
}

/* --- he_RunMeisterpruefungNotice.c --- */

void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);

#if defined(REBREW_GOLD)
#define NOTICE_ACCEPT_ACTION 0
#else
#define NOTICE_ACCEPT_ACTION 2
#endif

/* ADDRESS: GOLDDETL 0x0054b250 */
/* ADDRESS: GOLDDE 0x0055cc10 */
void he_RunMeisterpruefungNotice(char* u)
{
	ENTITY_SLOT* h;
	int lvl;
	int n;
	int r;
	int text;
	OBJECT_INSTANCE* q;

	if (gm_CompareGameTime(&gm_ClockTimestampNow, u + 0x52) < 0) {
		return;
	}
	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		d2_CreateActionPopupSlot(u, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5fd);
		if (*(char**) (u + 0x74) == 0) {
			he_FreeAction(u);
			return;
		}
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (h != 0) {
			lvl = gm_GetOppositeStatIndex(h->occupation_code.u8) + 1;
			text = h->gender.c ? 0x15ab : 0x159b;
			n = gm_MapEntityStatRange(h->occupation_code.u8);
			if (h->gender.c == 0) {
				if (n <= 0xc) {
					r = (int) sb_FindBankByName((int) "BERUF_TRAINING_SPIELER_MAENNLICH");
					d3snd_QueueSound(-8, r, "BERUF_TRAINING_SPIELER_MAENNLICH", n - 1, 0);
				}
				else {
					r = (int) sb_FindBankByName((int) "ADDON_BERUF_TRAINING_SPIELER_MAENNLICH");
					d3snd_QueueSound(-8, r, "BERUF_TRAINING_SPIELER_MAENNLICH", n - 0xd, 0);
				}
			}
			else if (n <= 0xc) {
				r = (int) sb_FindBankByName((int) "BERUF_TRAINING_SPIELER_WEIBLICH");
				d3snd_QueueSound(-8, r, "BERUF_TRAINING_SPIELER_WEIBLICH", n - 1, 0);
			}
			else {
				r = (int) sb_FindBankByName((int) "ADDON_BERUF_TRAINING_SPIELER_WEIBLICH");
				d3snd_QueueSound(-8, r, "BERUF_TRAINING_SPIELER_WEIBLICH", n - 0xd, 0);
			}
			io_AppendText((char*) (0x159a), h->entity_index.u16, lvl + 0x1556, n + text, 4);
		}
		(((HE_ACTION_RECORD*) u)->action_state)++;
		break;
	case 1:
		if (d2_mouse_TailRegistry.he_ActivePromptActorId != *(int*) (*(char**) (u + 0x74) + 8) ||
			d2_MouseInputTables.d2_DialogButtonAction == -1) {
			break;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == NOTICE_ACCEPT_ACTION) {
			h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
			if (h->current_building.p != 0) {
				q = gm_QueryEntities(*(int*) (h->current_building.p + 0x5d), 2, 0, 0x13, 6);
				d2_EnterBuildingObjekt(h->current_building.p, q->entity_id.s32, "");
			}
			d2_CloseActionPopup(u);
			he_FreeAction(u);
			return;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != 1) {
			break;
		}
	case -2:
	case -1:
		d2_CloseActionPopup(u);
		he_FreeAction(u);
		break;
	}
}

/* --- he_InitMeisterpruefungPassed.c --- */
/* SIZE 0xe */

/* ADDRESS: GOLDDETL 0x0054b440 */
/* ADDRESS: GOLDDE 0x0055ce00 */
void he_InitMeisterpruefungPassed(char* action)
{
	HE_ACTION_RECORD* found;

	gm_LookupEntityRecordById(*(int*) (action + 0xac));
	found = he_StartHandlungSearch(2, 2, *(unsigned short*) (action + 8), 0, 0x25);
	if (found != 0) {
		found->action_state = -1;
	}
	*(pos14_7f4c00*) (action + 0x52) = (*&gm_ClockTimestampNow);
}

/* --- he_RunMeisterpruefungPassed.c --- */

void d2_CenterDialogWindows(int);

#if defined(REBREW_GOLD)
#define PASSED_ACCEPT_ACTION 0
#else
#define PASSED_ACCEPT_ACTION 2
#endif

/* ADDRESS: GOLDTL 0x00565350 */
/* ADDRESS: GOLDDETL 0x0054b4a0 */
/* ADDRESS: GOLDDE 0x0055ce60 */
void he_RunMeisterpruefungPassed(int action)
{
	ENTITY_SLOT* ent;
	char* p;
	int* slot;
	char buf[1024];
	char name[64];
	int x;
	int y;
	int z;
	char kind;
	int profession_names_bank;
	int statIndex;
	int exam_passed_bank;
	int building_names_bank;
	int guild_signature_bank;

	if (gm_LocalPlayerSlot != ((HE_ACTION_RECORD*) action)->house) {
		return;
	}
	if (!gm_InWorldHud) {
		return;
	}
	if (0 < gm_CompareGameTime((void*) (action + 0x44), (void*) &gm_ClockTimestampNow)) {
		return;
	}
	if (!*(unsigned char*) (action + 0xb1)) {
		profession_names_bank = (int) gm_LookupEntityRecordById(*(unsigned int*) (action + 0xac));
		if (profession_names_bank) {
			*(unsigned char*) (action + 0xb0) = *(char*) (profession_names_bank + 0x164);
			*(unsigned char*) (action + 0xb1) = *(char*) (profession_names_bank + 0x164) - 1;
		}
	}
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		d2_CreateActionPopupSlot((char*) action, 0, 0, "Berufe\\Meisterpruefung_BESTANDEN", 0x5ec);
		if (!*(int*) (action + 0x74)) {
			he_FreeAction((char*) action);
			return;
		}
		d2_SetForm(*(int*) (*(int*) (action + 0x74) + 8), 0);
		d2_CenterDialogWindows(*(int*) (*(int*) (action + 0x74) + 8));
		ent = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(unsigned int*) (action + 0xac));
		y = ent->gender.u8 ? 0x18f : 0x130;
		x = gm_MapEntityStatRange(*(unsigned char*) (action + 0xb0));
		z = gm_GetOppositeStatIndex(*(unsigned char*) (action + 0xb0)) + 1;
		d2_SetForm(*(int*) (*(int*) (action + 0x74) + 8), 1);
		io_AppendText(
			(char*) (0x15c3),
			gm_ActiveTownIndex * 0x2f4 + (int) ((char (*)[])((char*) gm_TownBaseBlock.gm_TownTable + 0x20)),
			(int) &gm_ClockTimestampNow,
			*(unsigned char*) (action + 0xb1) + y,
			(int) ((float) ((z - 1) * 0.5) + (3 * x + 0x155a)),
			x + 0x158a
		);
		((void (*)(int, int)) cm_RequestSetEntityLevel)(ent->entity_id.s32, *(unsigned char*) (action + 0xb1));
		kind = ent->entity_state.c;
		if (kind == 6 || kind == 7 || kind == 5) {
			io_FormatTextBuffer(
				buf,
				0x1c1f,
				ent->entity_index.u16,
				*(unsigned char*) (action + 0xb0) + y,
				*(unsigned char*) (action + 0xb1) + y
			);
			p = (char*) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4));
			do {
				kind = *(p - 2);
				if ((kind == 6 || kind == 7) && *(int*) p != ent->entity_id.s32) {
					he_PostEntityMessage(*(int*) p, -1, buf, 0, 0x5fe, 0);
				}
			} while (p += 0x21c, (int) p < (int) ((char (*)[])((char*) spiel_ActorSlots.g_entity_base + 0x4)));
			ent->f_1c8.u32 &= 0x7fffffff;
		}
		((HE_ACTION_RECORD*) action)->action_state = ((HE_ACTION_RECORD*) action)->action_state + 1;
		return;
	case 1:
		ent = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(unsigned int*) (action + 0xac));
		x = gm_MapEntityStatRange(*(unsigned char*) (action + 0xb0));
		statIndex = gm_GetOppositeStatIndex(*(unsigned char*) (action + 0xb0)) + 1;
		sprintf(name, "brk_%02i", x);
		exam_passed_bank = (int) sb_FindBankByName((int) "BERUF_BESTANDEN");
		if (x > 12) {
			if (!ent->gender.c) {
				profession_names_bank = (int) sb_FindBankByName((int) "ADDON_BERUF_LISTE_MAENNLICH");
			}
			else {
				profession_names_bank = (int) sb_FindBankByName((int) "ADDON_BERUF_LISTE_WEIBLICH");
			}
			building_names_bank = (int) sb_FindBankByName((int) "ADDON_GEBAEUDE_LISTE");
			guild_signature_bank = (int) sb_FindBankByName((int) "ADDON_BERUFE_VEREINIGUNG_UNTERSCHRIFT");
		}
		else {
			if (!ent->gender.c) {
				profession_names_bank = (int) sb_FindBankByName((int) "BERUF_LISTE_MAENNLICH");
			}
			else {
				profession_names_bank = (int) sb_FindBankByName((int) "BERUF_LISTE_WEIBLICH");
			}
			building_names_bank = (int) sb_FindBankByName((int) "GEBAEUDE_LISTE");
			guild_signature_bank = (int) sb_FindBankByName((int) "BERUFE_VEREINIGUNG_UNTERSCHRIFT");
		}
		if (statIndex < 3) {
			d3snd_QueueSound(-7, 0, "FanfarePositivKurz", -1, 0);
		}
		else if (statIndex < 5) {
			d3snd_QueueSound(-7, 0, "FanfarePositivMittel", -1, 0);
		}
		else {
			d3snd_QueueSound(-7, 0, "FanfarePositivLang", -1, 0);
		}
		d3snd_QueueSound(-6, exam_passed_bank, "SELBST", 1, 0);
		d3snd_QueueSound(-8, profession_names_bank, name, statIndex - 2, 0);
		d3snd_QueueSound(-6, exam_passed_bank, "SELBST", 0, 0);
		statIndex--;
		d3snd_QueueSound(-8, building_names_bank, name, (3.0 - ((double) statIndex + 1.0) * 0.5), 0);
		d3snd_QueueSound(-6, exam_passed_bank, "GEZEICHNET", -1, 0);
		d3snd_QueueSound(-8, guild_signature_bank, "_BERUFE_VEREINIGUNG_UNTERSCHRIFT", x > 12 ? x - 13 : x - 1, 0);
		d3snd_QueueSound(-7, 0, "MausclickLinks_s_01", -1, 0);
		((HE_ACTION_RECORD*) action)->action_state = ((HE_ACTION_RECORD*) action)->action_state + 1;
		return;
	case 2:
		break;
	case 0xfffffffe:
	case 0xffffffff:
		d2_CloseActionPopup((char*) action);
		he_FreeAction((char*) action);
		return;
	default:
		return;
	}
	slot = (int*) *(int*) (action + 0x74);
	if (!slot) {
		*(unsigned int*) (action + 0x70) = 0;
		return;
	}
	if (d2_mouse_TailRegistry.he_ActivePromptActorId != slot[2]) {
		if (!d2_UiActionModalActive) {
			return;
		}
		if ((int) tp_d2_ActiveHudSlot != (int) slot) {
			return;
		}
	}
	if (d2_MouseInputTables.d2_DialogButtonAction == -1) {
		if (!d2_UiActionModalActive) {
			return;
		}
		if ((int) tp_d2_ActiveHudSlot != (int) slot) {
			return;
		}
	}
	else {
		if (d2_MouseInputTables.d2_DialogButtonAction == PASSED_ACCEPT_ACTION) {
			d2_CloseActionPopup((char*) action);
			he_FreeAction((char*) action);
			return;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
			d2_CloseActionPopup((char*) action);
			he_FreeAction((char*) action);
			d2_UiActionModalActive = 0;
			return;
		}
	}
	if (!d2_UiActionModalActive) {
		return;
	}
	d2_CloseActionPopup((char*) action);
	he_FreeAction((char*) action);
	d2_UiActionModalActive = 0;
}

/* --- he_StartAction0x27.c --- */

/* ADDRESS: GOLDDETL 0x0054b950 */
/* ADDRESS: GOLDDE 0x0055d310 */
void he_StartAction0x27(char* o)
{
	char* e;

	e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) o)->f_ac.s32);
	if (e != 0) {
		gm_GetBuildingTechEffect(e, 0x10, 1);
		*(pos14_7f4c00*) (o + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((pos14_7f4c00*) (o + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) o)->due_minute = 0;
		return;
	}
	he_FreeAction(o);
}

/* --- he_RunAction0x27.c --- */
/* SIZE 0x2f4 */
struct player {
	char name[0x54];
	unsigned short id;
	char pad56[0x29e];
};

/* SIZE 0x21c */

/* ADDRESS: GOLDDETL 0x0054b9d0 */
/* ADDRESS: GOLDDE 0x0055d390 */
void he_RunAction0x27(char* u)
{
	char text[0x400];
	BUILDING_RECORD* e;

	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (e != 0) {
			io_FormatTextBuffer(
				text,
				0x190b,
				((struct player*) gm_TownBaseBlock.gm_TownTable)[*(unsigned char*) (u + 0xb0)].name,
				((HE_ACTION_RECORD*) u)->f_b4.s32
			);
			he_PostEntityMessage(
				((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) u)->house]
					.entity_id,
				-1,
				text,
				0,
				0x5ff,
				0
			);
			cm_SendSellObjekt(
				e->entity_id.s32,
				-1,
				((struct player*) gm_TownBaseBlock.gm_TownTable)[*(unsigned char*) (u + 0xb0)].id,
				((HE_ACTION_RECORD*) u)->f_b4.s32,
				gm_ActiveTownIndex,
				0
			);
		}
		he_FreeAction(u);
		return;
	case -2:
	case -1:
		he_FreeAction(u);
		break;
	}
}

/* --- he_StartErnten.c --- */

int cm_SendChainRecordLookup(
	int entity_id,
	char grid_x,
	char grid_y,
	int plant_type_id,
	char lookup_mode,
	int action_serial
);

/* ADDRESS: GOLDTL 0x00565980 */
/* ADDRESS: GOLDDE 0x0055d490 */
/* ADDRESS: GOLD 0x0055d710 */
void he_StartErnten(char* obj)
{
	BUILDING_RECORD* e;
	PLANT_RECORD* t;
	ENTITY_SLOT* pal;
	int v;
	int recordKey;

	*(pos14_7f4c00*) (obj + 0x52) = gm_ClockTimestampNow;
	gm_AddTime(obj + 0x52, 0, 0, 1);
	((HE_ACTION_RECORD*) obj)->action_state = 0;
	e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) obj)->f_ac.s32);
	if (e != 0) {
		recordKey = e->plant_map.s32;
		t = plt_FindRecordById((void*) recordKey, ((HE_ACTION_RECORD*) obj)->f_b8);
		pal = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) obj)->f_b0);
		if (t != 0 && t->f_10 == -1) {
			if (pal != 0) {
				if (pal->task_state != 0x28) {
					v = (int) gm_QueryEntities(e->object_list_head.s32, 1, 0, 0xfd);
					((void (*)(char* obj, int a, int id, int b))
						 he_AssignActionSlot)((char*) e, v, pal->entity_index.u16, (int) obj);
					((HE_ACTION_RECORD*) obj)->f_c0 = cm_SendChainRecordLookup(
						((HE_ACTION_RECORD*) obj)->f_ac.s32,
						t->f_8.c,
						t->f_9.c,
						t->f_a.u16,
						1,
						((HE_ACTION_RECORD*) obj)->serial
					);
					*(unsigned short*) (obj + 0xbc) = t->f_a.u16;
					((HE_ACTION_RECORD*) obj)->f_b4.s32 = -1;
					return;
				}
			}
		}
		else if (pal != 0) {
			((void (*)(char* obj, int a, int id, int b)) he_AssignActionSlot)((char*) e, 0, pal->entity_index.u16, 0);
		}
	}
	he_FreeAction(obj);
}

/* --- he_UpdateErnten.c --- */

EVT_SCRIPT_RECORD* evt_LoadScript(char*);
typedef struct VFS_FILE VFS_FILE;
typedef struct VFS_DIR VFS_DIR;
VFS_FILE* vfs_LookupPath(char*, VFS_DIR*, VFS_DIR**);
int cm_SendChainRecordLookup(
	int entity_id,
	char grid_x,
	char grid_y,
	int plant_type_id,
	char lookup_mode,
	int action_serial
);
char* plt_FindPlantInfo(int);

/* ADDRESS: GOLDTL 0x00565ab0 */
/* ADDRESS: GOLDDETL 0x0054bc00 */
/* ADDRESS: GOLDDE 0x0055d5c0 */
void he_UpdateErnten(char* harvest_action)
{
	char* worker_script_target;
	char* plantInfo;
	BUILDING_RECORD* building;
	ENTITY_SLOT* worker;
	char* plant_map;
	char spname[0x40];
	char path[0x80];
	char erm[0x80];
	PLANT_RECORD* harvest_plant;

	building = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) harvest_action)->f_ac.s32);
	if (building != 0) {
		plant_map = building->plant_map.p;
		harvest_plant = plt_FindRecordById(plant_map, ((HE_ACTION_RECORD*) harvest_action)->f_b8);
		worker = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) harvest_action)->f_b0);
		if (harvest_plant != 0) {
			if (worker != 0) {
				if (harvest_plant->f_10 == -1 || harvest_plant->f_10 == ((HE_ACTION_RECORD*) harvest_action)->serial) {
					worker_script_target = worker->character_instance.p;
					plantInfo = plt_FindPlantInfo(harvest_plant->f_a.u16);
					switch (((HE_ACTION_RECORD*) harvest_action)->action_state) {
					case 0:
						if (!cm_GetCommandStatus(((HE_ACTION_RECORD*) harvest_action)->f_c0)) {
							return;
						}
						if (d3_CurrentContextIndex == init_AllocateGebaeudeSceneSlot((unsigned char*) building)) {
							void* found;
							char* ent = (char*) &(
								(BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT
							)[(unsigned char) building->type.c];

							sprintf(erm, "Ernten_start_%s", plantInfo + 2);
							sprintf(path, "%slocations/%s/%s_%s.esc", evt_ScriptPath, ent + 1, erm, ent + 1);
							if (vfs_LookupPath(path, vfs_RootDir, (VFS_DIR**) &found)) {
								EVT_SCRIPT_RECORD* script = evt_LoadScript(path);

								if (script != 0) {
									sprintf(spname, "sp_%i", ((HE_ACTION_RECORD*) harvest_action)->f_b0);
									evt_CallScriptFunction(
										(char*) script,
										3,
										spname,
										harvest_plant->f_14,
										(int) harvest_plant->f_d.c /
											(int) ((PLANT_INFO_VIEW*) plantInfo)->growth_stage_divisor.u8
									);
									script->f_c94 = (int) worker_script_target;
									*(int*) (worker_script_target + 0x28) = script->f_100;
									((HE_ACTION_RECORD*) harvest_action)->f_b4.s32 = script->f_100;
								}
							}
						}
						else {
							((HE_ACTION_RECORD*) harvest_action)->f_c0 = -1;
						}
						*(pos14_7f4c00*) (harvest_action + 0x52) = gm_ClockTimestampNow;
						gm_AddTime(harvest_action + 0x52, 0, 0, 1);
						((HE_ACTION_RECORD*) harvest_action)->action_state =
							((HE_ACTION_RECORD*) harvest_action)->action_state + 1;
						return;
					case 1:
						((HE_ACTION_RECORD*) harvest_action)->f_c0 = -1;
						{
							unsigned short type = harvest_plant->f_a.u16;
							char* def = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[type]);

							*(pos14_7f4c00*) (harvest_action + 0x52) = gm_ClockTimestampNow;
							gm_AddTime(
								harvest_action + 0x52,
								0,
								((double) (harvest_plant->f_d.c * ((OBJECT_PROTOTYPE*) def)->value_022) * 0.25),
								0
							);
						}
						((HE_ACTION_RECORD*) harvest_action)->action_state =
							((HE_ACTION_RECORD*) harvest_action)->action_state + 1;
						return;
					case 2:
						if (((HE_ACTION_RECORD*) harvest_action)->f_b4.s32 != -1) {
							evt_RequestScriptExit(evt_FindScriptById(((HE_ACTION_RECORD*) harvest_action)->f_b4.s32));
						}
						if (d3_CurrentContextIndex == init_AllocateGebaeudeSceneSlot((unsigned char*) building)) {
							void* found;
							char* ent = (char*) &(
								(BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT
							)[(unsigned char) building->type.c];

							sprintf(erm, "Ernten_end_%s", plantInfo + 2);
							sprintf(path, "%slocations/%s/%s_%s.esc", evt_ScriptPath, ent + 1, erm, ent + 1);
							if (vfs_LookupPath(path, vfs_RootDir, (VFS_DIR**) &found)) {
								EVT_SCRIPT_RECORD* script = evt_LoadScript(path);

								if (script != 0) {
									sprintf(spname, "sp_%i", ((HE_ACTION_RECORD*) harvest_action)->f_b0);
									evt_CallScriptFunction(
										(char*) script,
										3,
										spname,
										harvest_plant->f_14,
										(int) harvest_plant->f_d.c /
											(int) ((PLANT_INFO_VIEW*) plantInfo)->growth_stage_divisor.u8
									);
									script->f_c94 = (int) worker_script_target;
									*(int*) (worker_script_target + 0x28) = script->f_100;
									((HE_ACTION_RECORD*) harvest_action)->f_b4.s32 = script->f_100;
								}
							}
						}
						*(pos14_7f4c00*) (harvest_action + 0x52) = gm_ClockTimestampNow;
						gm_AddTime(harvest_action + 0x52, 0, 10, 0);
						((HE_ACTION_RECORD*) harvest_action)->action_state =
							((HE_ACTION_RECORD*) harvest_action)->action_state + 1;
						return;
					case 3: {
						OBJECT_INSTANCE* rec;
						char* p;
						char* rec2;
						int k;

						cm_SendChainRecordLookup(
							((HE_ACTION_RECORD*) harvest_action)->f_ac.s32,
							harvest_plant->f_8.c,
							harvest_plant->f_9.c,
							0,
							0,
							-1
						);
						rec = gm_QueryEntities(building->object_list_head.s32, 2, 0, 0x2a, 6);
						if (rec != 0) {
							cm_SendSellObjekt(
								rec->entity_id.s32,
								-1,
								harvest_plant->f_a.u16,
								1 << (harvest_plant->f_d.u8 - 1),
								gm_ActiveTownIndex,
								0
							);
						}
						k = 0;
						p = plant_map + 0xd;
						for (;;) {
							if (*p != -1 && *(int*) (p - 0xd) != ((HE_ACTION_RECORD*) harvest_action)->f_b8 &&
								*p >= harvest_plant->f_d.c && harvest_plant->f_a.s16 == *(short*) (p - 3)) {
								if (harvest_plant->f_8.u8 < (unsigned char) p[-5] + 2 +
																((PLANT_INFO_VIEW*) plantInfo)->footprint_width.u8 &&
									(int) harvest_plant->f_8.u8 >
										((unsigned char) p[-5] - ((PLANT_INFO_VIEW*) plantInfo)->footprint_width.u8 -
										 2) &&
									harvest_plant->f_9.u8 < (unsigned char) p[-4] + 2 +
																((PLANT_INFO_VIEW*) plantInfo)->footprint_width.u8 &&
									(int) harvest_plant->f_9.u8 >
										((unsigned char) p[-4] - ((PLANT_INFO_VIEW*) plantInfo)->footprint_width.u8 -
										 2)) {
									rec2 = plant_map + k * 0x18;
									if (rec2 != 0) {
										char pkt[0xf8];
										int id;

										memset(pkt, 0, 0xf8);
										((HE_MESSAGE_HEADER*) pkt)->f_8.s32 =
											*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
													 ((HE_ACTION_RECORD*) harvest_action)->house *
														 (int) sizeof(ENTITY_RECORD));
										pkt[4] = 0x28;
										((HE_MESSAGE_HEADER*) pkt)->f_10 = 1;
										((HE_MESSAGE_HEADER*) pkt)->f_14 = 0;
										id = building->entity_id.s32;
										((HE_MESSAGE_HEADER*) pkt)->f_c.s32 = id;
										*(pos14_7f4c00*) (pkt + 0x28) = gm_ClockTimestampNow;
										*(int*) (pkt + 0x64) = *(int*) rec2;
										pkt[0x36] = 1;
										*(int*) (pkt + 0x58) = id;
										*(int*) (pkt + 0x5c) = ((HE_ACTION_RECORD*) harvest_action)->f_b0;
										cm_SendCopyEntityData(pkt);
									}
									break;
								}
							}
							p += 0x18;
							k += 1;
							if (k >= 0x40) {
								break;
							}
						}
						((void (*)(char*, int, int, int))
							 he_AssignActionSlot)((char*) building, 0, worker->entity_index.u16, 0);
						he_FreeAction(harvest_action);
						return;
					}
					case -1:
					case -2:
						cm_SendChainRecordLookup(
							((HE_ACTION_RECORD*) harvest_action)->f_ac.s32,
							harvest_plant->f_8.c,
							harvest_plant->f_9.c,
							harvest_plant->f_a.u16,
							0,
							((HE_ACTION_RECORD*) harvest_action)->serial
						);
						he_FreeAction(harvest_action);
						return;
					default:
						return;
					}
				}
			}
		}
		if (worker != 0) {
			((void (*)(char*, int, int, int)) he_AssignActionSlot)((char*) building, 0, worker->entity_index.u16, 0);
		}
	}
	he_FreeAction(harvest_action);
}

/* --- he_InitEntlassen.c --- */

void he_InitEntlassen(char* u)
{
	*(pos14_7f4c00*) (u + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 0, 1);
}

/* --- he_HandleEntlassen.c --- */

/* ADDRESS: GOLD 0x0055de60 */
/* ADDRESS: GOLDTL 0x00566110 */
/* ADDRESS: GOLDDETL 0x0054c220 */
/* ADDRESS: GOLDDE 0x0055dbe0 */
void he_HandleEntlassen(int event)
{
	ENTITY_SLOT* ent;
	int cleared_home_or_relation_delta;
	int fallback_object_id;
	int relation_delta;
	int fallback_building_id;
	unsigned short building_owner_slot;

	cleared_home_or_relation_delta = 0;
	switch (((HE_ACTION_RECORD*) event)->action_state) {
	case 0:
		ent = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_ac.s32);
		if (ent == 0 || ent->health.c == 0) {
			((HE_ACTION_RECORD*) event)->action_state = -1;
			return;
		}
		cleared_home_or_relation_delta = 0;
		if (ent->home_building.s32 != 0) {
			cm_BeginPacketFieldDelta((char*) ent, ent->entity_id.s32);
			cm_AppendCommandSyncField(
				4,
				1,
				(int) ent - (int) cm_AttrDeltaBase + 0x16c,
				&cleared_home_or_relation_delta
			);
			cm_SendSetAttribute();
			if (gm_GetEntityRelation(*(unsigned short*) (ent->home_building.s32 + 0x27), ent->entity_index.u16) >
				-0x1e) {
				cleared_home_or_relation_delta =
					-0x1e -
					gm_GetEntityRelation(*(unsigned short*) (ent->home_building.s32 + 0x27), ent->entity_index.u16);
			}
			building_owner_slot = *(unsigned short*) (ent->home_building.s32 + 0x27);
			relation_delta = cleared_home_or_relation_delta;
			cm_RequestCopyEntityData(
				*(int*) (building_owner_slot * 0x21c +
						 (int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))),
				ent->entity_id.s32,
				relation_delta,
				1
			);
		}
		cm_RequestChangePlayerHe(ent->entity_id.s32, 0, 0);
		cm_RequestCancelEntityEvent(ent->entity_id.s32);
		if (gm_FindFallbackPublicBuilding((char*) ent, &fallback_building_id, &fallback_object_id) != 0) {
			if (fallback_object_id != -1) {
				ch_StartMovement(ent->entity_id.s32, fallback_building_id, fallback_object_id, 0, 0, "Entlassen");
			}
			else {
				ch_StartMovement(ent->entity_id.s32, fallback_building_id, -1, 0, 1, "Entlassen");
			}
		}
		he_FreeAction((void*) event);
		break;
	case -2:
	case -1:
		he_FreeAction((void*) event);
		break;
	}
}

/* --- he_StartBefoerdern.c --- */

/* ADDRESS: GOLDDETL 0x0054c3b0 */
/* ADDRESS: GOLDDE 0x0055dd70 */
void he_StartBefoerdern(char* o)
{
	char* p;
	char* e;

	for (p = he_StartHandlungSearch(1, 0, 0x32); p != 0; p = he_fn_Handlung()) {
		if (p != o && ((HE_ACTION_RECORD*) o)->f_ac.s32 == ((HE_ACTION_RECORD*) p)->f_ac.s32) {
			he_FreeAction(o);
			return;
		}
	}
	((HE_ACTION_RECORD*) o)->f_b0 = -1;
	*(pos14_7f4c00*) (o + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 0, 1);
	e = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) o)->f_ac.s32);
	if (e == 0) {
		he_FreeAction(o);
		return;
	}
	if (o[0x78] & 2) {
		cm_RequestChangeBits(((ENTITY_SLOT*) e)->entity_id.s32, 0x1cc, 4, 0x1000000, 0);
	}
}

/* --- he_RunBefoerdern.c --- */

int gm_ApplyPromotionRoleChange(char*);
int d3_GetContextIndex(int);
char* ch_SpawnEntityCharacter(char*, int, float*, float*, int, int);
char* evt_LoadGfxScript(char*);

/* ADDRESS: GOLDTL 0x00566360 */
/* ADDRESS: GOLDDETL 0x0054c470 */
/* ADDRESS: GOLDDE 0x0055de30 */
void he_RunBefoerdern(char* action)
{
	int saved_character_link;
	int saved_scene_context;
	int old_character;
	float pos[4];
	float rot[4];
	int character_scene_context;
	char name[0x80];
	char* o;
	ENTITY_SLOT* ent;
	char* handle;
	char* p;
	int saved_visitor_id;
	char* s;
	char* d;

	o = action;
	if (((HE_ACTION_RECORD*) o)->pending_command_id != -1) {
		if (!cm_GetCommandStatus(((HE_ACTION_RECORD*) o)->pending_command_id)) {
			return;
		}
	}
	ent = gm_LookupEntityRecordById(*(unsigned int*) (o + 0xac));
	if (ent != 0) {
		if (ent->character_instance.s32 != 0) {
			p = gm_SearchTable67(*(unsigned int*) (o + 0x10));
			if (p != 0 && *(int*) (ent->character_instance.s32 + 0x2c) != *(int*) (p + 1)) {
				return;
			}
		}

		switch (((HE_ACTION_RECORD*) o)->action_state) {
		case 0:
			if ((unsigned char) o[0x78] & 2) {
				((HE_ACTION_RECORD*) o)->f_b0 = gm_ApplyPromotionRoleChange((char*) ent);
			}
			((HE_ACTION_RECORD*) o)->action_state = ((HE_ACTION_RECORD*) o)->action_state + 1;
			return;
		case 1:
			if ((unsigned char) o[0x78] & 4) {
				return;
			}
			handle = (char*) ((HE_ACTION_RECORD*) o)->f_b0;
			if (handle != (char*) -1 && !cm_GetCommandStatus((int) handle)) {
				return;
			}
			((HE_ACTION_RECORD*) o)->f_b0 = -1;
			((HE_ACTION_RECORD*) o)->pending_command_id = cm_SendSetHE(2, o);
			return;
		case 2:
			if (ent->character_instance.s32 == 0) {
				if ((unsigned char) o[0x78] & 2) {
					cm_RequestChangeBits(ent->entity_id.u32, 0x1cc, 4, 0, 0x1000000);
				}
				break;
			}
			handle = (char*) *(int*) (ent->character_instance.s32 + 0x28);
			if (handle != (char*) -1) {
				evt_RequestScriptExit(evt_FindScriptById((int) handle));
			}
			((HE_ACTION_RECORD*) o)->action_state = ((HE_ACTION_RECORD*) o)->action_state + 1;
			return;
		case 3:
			old_character = ent->character_instance.s32;
			if (*(int*) (old_character + 0x28) != -1) {
				return;
			}
			if (ent->character_instance.s32 != 0) {
				saved_scene_context = d3_CurrentContextIndex;
				character_scene_context = d3_GetContextIndex(*(unsigned int*) (old_character + 0x88));
				name[0] = ""[0];
				memset(name + 1, 0, 0x7f);
				d3_SelectSceneContext(character_scene_context, 1);
				old_character = ent->character_instance.s32;
				pos[0] = *(float*) (*(int*) (old_character + 0x34) + 0x4c);
				pos[1] = *(float*) (*(int*) (old_character + 0x34) + 0x50);
				pos[2] = *(float*) (*(int*) (old_character + 0x34) + 0x54);
				rot[0] = *(float*) (*(int*) (old_character + 0x34) + 0x84);
				rot[1] = *(float*) (*(int*) (old_character + 0x34) + 0x88);
				rot[2] = *(float*) (*(int*) (old_character + 0x34) + 0x8c);
				saved_character_link = *(int*) (old_character + 0x2c);
				saved_visitor_id = *(int*) (old_character + 0x30);
				s = (char*) (old_character + 0x1a8);
				d = name;
				while ((*d++ = *s++) != 0)
					;
				ch_DestroyCharacter((char*) old_character);
				ent->character_instance.u32 = 0;
				ent->f_1f4.c = 0;
				p = ch_SpawnEntityCharacter((char*) ent, character_scene_context, pos, rot, 0, 0);
				ent->character_instance.p = p;
				if (p != 0) {
					*(unsigned int*) (p + 0x2c) = saved_character_link;
					*(int*) (ent->character_instance.s32 + 0x30) = saved_visitor_id;
					if (name[0]) {
						ch_SetBodyAttachment((char*) ent->character_instance.s32, 2, name);
					}
					p = evt_LoadGfxScript("Effekte/befoerdern.esc");
					if (p != 0) {
						evt_CallScriptFunction(p, 5, (int) pos[0], (int) pos[1], (int) pos[2], 0x28, 0xb4);
						if (saved_visitor_id != -1) {
							*(int*) (p + 0x104) = saved_visitor_id;
						}
						else {
							*(unsigned int*) (p + 0x104) = saved_character_link;
						}
						*(unsigned int*) (p + 0xc8c) = 1;
					}
				}
				d3_SelectSceneContext(saved_scene_context, 1);
				o = action;
			}
			if ((unsigned char) o[0x78] & 2) {
				cm_RequestChangeBits(ent->entity_id.u32, 0x1cc, 4, 0, 0x1000000);
			}
			break;
		case -2:
		case -1:
			if ((unsigned char) o[0x78] & 2) {
				cm_RequestChangeBits(ent->entity_id.u32, 0x1cc, 4, 0, 0x1000000);
			}
			break;
		default:
			return;
		}
	}
	he_FreeAction(o);
}

/* --- he_RunWorkerQuitAction.c --- */
/* SIZE 0x21c */

/* ADDRESS: GOLDTL 0x005666b0 */
/* Timed action 0x33 (HE_PERSONAL_KUENDIGEN) START: if the person still exists and is not
 * class 0x14, due = start; otherwise the action is freed. */
/* ADDRESS: GOLD 0x0055e400 */
/* ADDRESS: GOLDDETL 0x0054c7c0 */
/* ADDRESS: GOLDDE 0x0055e180 */
void he_StartWorkerQuitAction(char* h)
{
	char* p;

	p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) h)->f_ac.s32);
	if (p != 0 && p[2] != 0x14) {
		*(pos14_7f4c00*) (h + 0x52) = *(pos14_7f4c00*) (h + 0x44);
		return;
	}
	he_FreeAction(h);
}

/* ADDRESS: GOLDDETL 0x0054c810 */
/* ADDRESS: GOLDDE 0x0055e1d0 */
void he_RunWorkerQuitAction(char* u)
{
	int v;
	int a;
	int b;
	char text[0x400];
	char* h;
	char* q;

	v = 0;
	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (h == 0 || *(char**) (h + 0x16c) == 0 ||
			gm_GetEntityRelation(*(unsigned short*) (*(char**) (h + 0x16c) + 0x27), *(unsigned short*) h) > -0x1a) {
			goto kill;
		}
		cm_RequestChangePlayerHe(*(int*) (h + 4), 0, 0);
		cm_RequestCancelEntityEvent(*(int*) (h + 4));
		cm_BeginPacketFieldDelta(h, *(int*) (h + 4));
		cm_AppendCommandSyncField(4, 1, h - cm_AttrDeltaBase + 0x16c, &v);
		cm_SendSetAttribute();
		if (gm_FindFallbackPublicBuilding(h, &a, &b) != 0) {
			if (b != -1) {
				ch_StartMovement(*(int*) (h + 4), a, b, 0, 0, "Entlassen");
			}
			else {
				ch_StartMovement(*(int*) (h + 4), a, -1, 0, 1, "Entlassen");
			}
		}
		v = -5;
		cm_RequestCopyEntityData(
			(&(
				 (ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
			 )[*(unsigned short*) (*(char**) (h + 0x16c) + 0x27)])
				->entity_id,
			*(int*) (h + 4),
			v,
			1
		);
		q = gm_FindBuildingPrimarySlot(*(char**) (h + 0x16c));
		io_FormatTextBuffer(text, 0x1bac, *(unsigned short*) h, *(char**) (h + 0x16c));
#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLDDE)
		h = *(char**) (h + 0x16c);
		he_MessageBoxQuickjump(
			(&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[*(unsigned short*) (h + 0x27)])
				->entity_id,
			-1,
			text,
			0,
			0x5f2,
			*(int*) (h + 1),
			((OBJECT_INSTANCE*) q)->entity_id.s32,
			0,
			"_NACHRICHTEN_HS_01"
		);
#else
		if (q != 0) {
			h = *(char**) (h + 0x16c);
			he_MessageBoxQuickjump(
				(&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[*(unsigned short*) (h + 0x27)])
					->entity_id,
				-1,
				text,
				0,
				0x5f2,
				*(int*) (h + 1),
				((OBJECT_INSTANCE*) q)->entity_id.s32,
				0,
				"_NACHRICHTEN_HS_01"
			);
		}
		else {
			he_PostEntityMessage(
				(&(
					 (ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
				 )[*(unsigned short*) (*(char**) (h + 0x16c) + 0x27)])
					->entity_id,
				-1,
				text,
				0,
				0x5f2,
				"_NACHRICHTEN_HS_01"
			);
		}
#endif
		he_FreeAction(u);
		return;
	case -2:
	case -1:
	kill:
		he_FreeAction(u);
		break;
	}
}

/* --- he_StartWorkerStealAction.c --- */
#pragma pack(push, 1)
typedef struct {
	int f0;
	int f4;
	int f8;
	unsigned short fc;
} HE_ACTION_TIMESTAMP;
#pragma pack(pop)
/* SIZE 0xe */

void he_StartWorkerStealAction(char* obj)
{
	*(HE_ACTION_TIMESTAMP*) (obj + 0x52) = *(HE_ACTION_TIMESTAMP*) (obj + 0x44);
}

#if defined(REBREW_GOLDDE)
/* ADDRESS: GOLDDE 0x0055e3a0 */
void he_ResetActionEndTime(char* action)
{
	*(HE_END_TIME_REC*) (action + 0x52) = *(HE_END_TIME_REC*) (action + 0x44);
}
#endif

/* --- he_RunWorkerStealAction.c --- */

/* SIZE 0x21c */

/* ADDRESS: GOLDDETL 0x0054c9e0 */
/* ADDRESS: GOLDDE 0x0055e3d0 */
void he_RunWorkerStealAction(char* e)
{
	char* q;
	ENTITY_SLOT* o;
	char* list[32];
	char buf[0x400];
	BUILDING_RECORD* p;
	char* r;
	char* c;
	char* sel;
	int n;
	int amt;

	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case -2:
	case -1:
		he_FreeAction(e);
		return;
	case 0:
		break;
	default:
		return;
	}
	o = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
	if (o == 0 || (p = (BUILDING_RECORD*) o->home_building.p) == 0 ||
		gm_GetEntityRelation(p->slot_index.u16, o->entity_index.u16) > -26) {
		he_FreeAction(e);
		return;
	}
	r = gm_QueryEntities(p->object_list_head.s32, 2, 6, 0, 0x2a);
	if (r == 0) {
		r = gm_QueryEntities(p->object_list_head.s32, 2, 6, r, 0x116);
	}
	q = gm_FindBuildingPrimarySlot((char*) p);
	if (r != 0) {
		n = 0;
		memset(list, 0, sizeof(list));
		for (c = gm_QueryEntities(((OBJECT_INSTANCE*) r)->children, 1, 5); c != 0; c = gm_NextEntityQueryMatch()) {
			list[n++] = c;
		}
		if (n != 0) {
			sel = list[gm_RandomMod(n)];
			if (sel != 0) {
				amt = gm_GetSeasonPrice(*(unsigned short*) sel, gm_ActiveTownIndex);
				cm_SendSellObjekt(
					-1,
					((OBJECT_INSTANCE*) r)->entity_id.s32,
					*(unsigned short*) sel,
					1,
					gm_ActiveTownIndex,
					0
				);
				io_FormatTextBuffer(
					buf,
					0x1bb9,
					o->home_building.s32,
					*(unsigned short*) sel * 2 + TXT_OBJEKT_NAMES,
					amt
				);
				he_MessageBoxQuickjump(
					(
						(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					)[((HE_ACTION_RECORD*) e)->house]
						.entity_id,
					-1,
					buf,
					0,
					0x5f2,
					p->entity_id.s32,
					((OBJECT_INSTANCE*) q)->entity_id.s32,
					0,
					"_NACHRICHTEN_HS_09"
				);
			}
		}
	}
	he_FreeAction(e);
}

/* --- he_InitAction0x38.c --- */

/* ADDRESS: GOLDDETL 0x0054cbd0 */
/* ADDRESS: GOLDDE 0x0055e5c0 */
void he_InitAction0x38(char* action)
{
	*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (action + 0x52), 4, 0, 0);
}

/* --- he_RunWorkerBonus.c --- */

/* ADDRESS: GOLDTL 0x00566b80 */
/* ADDRESS: GOLDDETL 0x0054cc10 */
/* ADDRESS: GOLDDE 0x0055e600 */
/* ADDRESS: GOLD 0x0055e8a0 */
void he_RunWorkerBonus(char* obj)
{
	char buf[0x100];
	BUILDING_RECORD* e;
	int n;
	int step;
	int i;
	int v;
	int id;

	v = ((HE_ACTION_RECORD*) obj)->action_state;
	if (v < -2) {
		return;
	}
	if (v >= 0) {
		if (v != 0) {
			return;
		}
		e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) obj)->f_10);
		if (e != 0) {
			n = gm_ConvertUnitsToAmount(1000, gm_ActiveTownIndex);
			step = (((HE_ACTION_RECORD*) obj)->f_ac.s32 / n) * 0x14;
			for (i = 0; i < 768; i++) {
				if (*(unsigned short*) ((
						(char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]
					)) != 0xffff &&
					*(char**) (((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]) +
							   0x16c) == ((char*) e)) {
					id = *(int*) (((char*) &(
									  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								  )[(unsigned int) ((HE_ACTION_RECORD*) obj)->house]) +
								  4);
					cm_RequestCopyEntityData(
						id,
						*(int*) (((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]) + 4),
						step,
						0
					);
				}
			}
			if (*(unsigned char*) ((char*) &(
									   (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
				)[(unsigned int) ((HE_ACTION_RECORD*) obj)->house]
									   .entity_state) == 6 ||
				*(unsigned char*) ((char*) &(
									   (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
				)[(unsigned int) ((HE_ACTION_RECORD*) obj)->house]
									   .entity_state) == 7) {
				io_FormatTextBuffer(buf, 0x19ab, e);
				id = *(int*) (((char*) &(
								  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							  )[(unsigned int) ((HE_ACTION_RECORD*) obj)->house]) +
							  4);
				he_MessageBoxQuickjump(id, id, buf, 0, 0x5ec, e->entity_id.s32, -1, 0, 0);
			}
		}
	}
	he_FreeAction(obj);
}

/* --- he_StartCaptiveReleaseOffer.c --- */

#if !defined(REBREW_GOLDDE)
/* ADDRESS: GOLDTL 0x00566cb0 */
/* ADDRESS: GOLD 0x0055e9d0 */
void he_StartCaptiveReleaseOffer(char* e)
{
	*(pos14_7f4c00*) (e + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 1, gm_RandomMod(0x1e) - 0x14, 0);
}
#endif

/* --- he_RunCaptiveReleaseOffer.c --- */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"

/* ADDRESS: GOLD 0x0055ea20 */
/* ADDRESS: GOLDDE 0x0055e730 */
/* ADDRESS: GOLDTL 0x00566d00 */
/* ADDRESS: GOLDDETL 0x0054cd40 */
void he_RunCaptiveReleaseOffer(int action)
{
	char buf[256];
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;
	int entityId;

	int state;
	int selection;

	a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b0);
	if (!a || !b) {
		he_FreeAction((void*) action);
		return;
	}
	if (b->entity_state.c != 6 && b->entity_state.c != 7) {
		if (gm_CompareGameTime((char*) action + 0x52, &gm_ClockTimestampNow) > 0) {
			return;
		}
		((HE_ACTION_RECORD*) action)->action_state = 2;
	}
	state = ((HE_ACTION_RECORD*) action)->action_state;
	switch (state) {
	case 0:
		d2_CreateActionPopupSlot((void*) action, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5ec);
		d2_SetForm(*(int*) (*(int*) (action + 0x74) + 8), 0);
		entityId = a->entity_index.u16;
		io_AppendText((char*) (0x19b2), entityId, ((HE_ACTION_RECORD*) action)->f_b4.s32, entityId, entityId);
		((HE_ACTION_RECORD*) action)->action_state = ((HE_ACTION_RECORD*) action)->action_state + 1;
		return;
	case 1:
		if (d2_mouse_TailRegistry.he_ActivePromptActorId != *(int*) (*(int*) (action + 0x74) + 8)) {
			return;
		}
		selection = *&d2_MouseInputTables.d2_DialogButtonAction;
		if (selection == -1) {
			return;
		}
#if defined(REBREW_GOLD)
		if (selection == 0) {
#else
		if (selection == 2) {
#endif
			io_FormatTextBuffer(buf, 0x19b3, b->entity_index.u16);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa, 0);
			cm_SendBlockCharacter(a->entity_id.s32, -(unsigned int) a->f_1b1.u8, 0);
		}
		else if (selection == 1) {
			io_FormatTextBuffer(buf, 0x19b4, b->entity_index.u16, ((HE_ACTION_RECORD*) action)->f_b4.s32);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa, 0);
		}
		d2_CloseActionPopup((char*) action);
		he_FreeAction((void*) action);
		return;
	case -1:
	case -2:
		d2_CloseActionPopup((char*) action);
		he_FreeAction((void*) action);
		return;
	case 2:

		if (gm_RollFavorRatioCheck(
				a->entity_index.u16,
				b->entity_index.u16,
				((HE_ACTION_RECORD*) action)->f_b4.s32,
				a->f_1b1.u8 * 16000
			)) {
			io_FormatTextBuffer(buf, 0x19b3, b->entity_index.u16);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa, 0);
			cm_SendBlockCharacter(a->entity_id.s32, -(unsigned int) a->f_1b1.u8, 0);
		}
		else {
			io_FormatTextBuffer(buf, 0x19b4, b->entity_index.u16, ((HE_ACTION_RECORD*) action)->f_b4.s32);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa, 0);
			cm_RequestCopyEntityData(a->entity_id.s32, b->entity_id.s32, 10, 1);
		}
		he_FreeAction((void*) action);
		return;
	}
	return;
}

/* --- he_GetEntityReturnTarget.c --- */

/* ADDRESS: GOLDTL 0x00566fa0 */
/* Timed action 0x3a (HE_SIM_PERSONAL) START: start = now, due = today 06:15:00. */
/* ADDRESS: GOLDDETL 0x0054cfe0 */
/* ADDRESS: GOLDDE 0x0055e9d0 */
/* ADDRESS: GOLD 0x0055ecc0 */
void he_StartSimPersonal(char* h)
{
	*(int*) (h + 0xb0) = 3;
	*(int*) (h + 0xac) = 0;
	gm_GetSeason((int*) &gm_ClockTimestampNow);
	*(pos14_7f4c00*) (h + 0x52) = gm_ClockTimestampNow;
	*(pos14_7f4c00*) (h + 0x44) = gm_ClockTimestampNow;
	sim_SetSyncParams((int) (h + 0x52), 6, 0xf, 0);
}

/* ADDRESS: GOLDDETL 0x0054d070 */
/* ADDRESS: GOLDDE 0x0055ea60 */
int he_GetEntityReturnTarget(char* h, int* out1, int* out2)
{
	int id;
	char* q;
	unsigned char k;

	id = -1;
	if (h == 0 || h[2] == 0xd || h[2] == 0xe || *(char**) (h + 0x16c) == 0 || *(char**) (h + 0x184) == 0) {
		return 0;
	}
	k = h[0x180];
	if (k == 0x3f || k == 0x40 || k == 0x48 || k == 0x3c || k == 0x49 || k == 0x44 || k == 0x62 || k == 0x61 ||
		k == 0x65 || k == 0x64 || k == 0x14 || k == 0x75 || k == 0x1a || k == 0x18 || k == 0xa1) {
		return 0;
	}
	if (h[0x1b1] != 0) {
		return 0;
	}
	if (gm_CheckEntityType(*(char**) (h + 0x16c)) == 0) {
		if (*(int*) (*(char**) (h + 0x184) + 0x2c) == *(int*) (*(char**) (h + 0x16c) + 1) ||
			(q = gm_FindBuildingPrimarySlot(*(char**) (h + 0x16c))) == 0) {
			return 0;
		}
	}
	else {
		if (h[0x180] == 3 || h[0x180] == 8 || h[0x180] == 9) {
			q = gm_QueryEntities(*(int*) (*(char**) (h + 0x16c) + 0x5d), 1, 0, 0x37);
		}
		else {
			q = gm_QueryEntities(*(int*) (*(char**) (h + 0x16c) + 0x5d), 1, 0, 0xfd);
		}
		if (q == 0) {
			goto out;
		}
		if (((OBJECT_INSTANCE*) q)->entity_id.s32 == *(int*) (*(char**) (h + 0x184) + 0x30)) {
			return 0;
		}
		if (((OBJECT_INSTANCE*) q)->type.s16 == 0xfd) {
			goto out;
		}
	}
	id = ((OBJECT_INSTANCE*) q)->entity_id.s32;
out:
	*out1 = *(int*) (*(char**) (h + 0x16c) + 1);
	*out2 = id;
	return 1;
}

int ch_CountCharacters(int, int);

/* --- he_GetEntityHomeTarget.c --- */
int init_EnsureObjektSceneContext(char*);
char* sim_StartEntityQueryByType(char*);

/* ADDRESS: GOLDTL 0x00567170 */
/* ADDRESS: GOLDDETL 0x0054d1b0 */
/* ADDRESS: GOLDDE 0x0055eba0 */
int he_GetEntityHomeTarget(char* h, int* out1, int* out2, int* out3)
{
	char* q;
	char* t;
	char* e;
	char* r;
	int id;
	unsigned char k;
	unsigned char* ty;

	q = 0;
	t = 0;
	id = -1;
	if (h[2] == 0xd || h[2] == 0xe) {
		return 0;
	}
	if (*(unsigned char**) (h + 0x16c) != 0) {
		ty = ((unsigned char*) &(
			(BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT
		)[**(unsigned char**) (h + 0x16c)]);
		if (*ty == 4 || *ty == 0x10 || *ty == 0x13 || *ty == 0x1d || *ty == 0x1e) {
			return 0;
		}
		k = h[0x180];
		if (k == 0x3f || k == 0x40 || k == 0x48 || k == 0x3c || k == 0x49 || k == 0x44 || k == 0x62 || k == 0x61 ||
			k == 0x65 || k == 0x64 || k == 0x14 || k == 0x75 || k == 0x1a || k == 0x18 || k == 0xa1) {
			return 0;
		}
		if (h[0x1b1] != 0) {
			return 0;
		}
	}
	if (*(char**) (h + 0x170) == 0) {
		e = gm_FindFallbackPublicBuilding(h, out1, out2);
		if (e == 0) {
			return 0;
		}
		if (out3 != 0) {
			r = gm_FindRecordById(*out2);
			if (gm_CheckEntityType(e) != 0) {
				*out3 = init_AllocateGebaeudeSceneSlot(e);
				return 1;
			}
			if (r != 0) {
				*out3 = init_EnsureObjektSceneContext(r);
				return 1;
			}
			*out3 = 0;
			return 1;
		}
	}
	else {
		if (*(char**) (h + 0x16c) != 0 && gm_CheckEntityType(*(char**) (h + 0x16c)) != 0) {
			q = gm_QueryEntities(*(int*) (*(char**) (h + 0x16c) + 0x5d), 1, 0, 0x2c);
			if (q == 0) {
				q = gm_QueryEntities(*(int*) (*(char**) (h + 0x16c) + 0x5d), 1, 0, 0x109);
				if (q == 0) {
					return 0;
				}
			}
			t = *(char**) (h + 0x16c);
		}
		if (q == 0 && *(char**) (h + 0x170) != 0 &&
			(*(char**) (h + 0x16c) == 0 || gm_CheckEntityType(*(char**) (h + 0x16c)) == 0)) {
			q = sim_StartEntityQueryByType(*(char**) (h + 0x170));
			t = *(char**) (h + 0x170);
		}
		if (t == 0) {
			return 0;
		}
		if (q != 0) {
			id = *(int*) (q + 2);
		}
		if (out3 != 0) {
			if (gm_CheckEntityType(t) != 0) {
				*out3 = init_AllocateGebaeudeSceneSlot(t);
			}
			else if (q != 0) {
				*out3 = init_EnsureObjektSceneContext(q);
			}
			else {
				*out3 = -1;
			}
		}
		*out1 = *(int*) (t + 1);
		*out2 = id;
	}
	return 1;
}

/* --- he_PickNearestWirtshaus.c --- */

/* ADDRESS: GOLDDETL 0x0054d450 */
/* ADDRESS: GOLDDE 0x0055ee40 */
int he_PickNearestWirtshaus(char* h, int n, char** list, int* out1, int* out2)
{
	float dist[0x20];
	float hi;
	float best;
	float inv;
	float dx;
	float dy;
	float dz;
	char* a;
	char* b;
	OBJECT_INSTANCE* q;
	int i;
	int bi;
	int r;

	bi = 0;
	hi = 0.01f;
	best = -1.0f;
	for (i = 0; i < n; i++) {
		if ((list[i][0x5a] & 1) == 0 && (a = *(char**) (list[i] + 0x61)) != 0 && *(char**) (h + 0x170) != 0 &&
			(b = *(char**) (*(char**) (h + 0x170) + 0x61)) != 0) {
			dx = *(float*) (a + 0x4c) - *(float*) (b + 0x4c);
			dy = *(float*) (a + 0x50) - *(float*) (b + 0x50);
			dz = *(float*) (a + 0x54) - *(float*) (b + 0x54);
			dist[i] = sqrt(dz * dz + dy * dy + dx * dx);
			if (dist[i] > hi) {
				hi = dist[i];
			}
		}
	}
	for (i = 0; i < n; i++) {
		inv = 1.0f / hi;
		r = gm_GetBuildingTechEffect(list[i], 9, 1);
		dist[i] = (r * 0.0125 + (1.0f - inv * dist[i]));
		if (best < dist[i]) {
			best = dist[i];
			bi = i;
		}
	}
	q = gm_QueryEntities(*(int*) (list[bi] + 0x5d), 1, 0, 0x120);
	*out1 = *(int*) (list[bi] + 1);
	*out2 = q->entity_id.s32;
	return *(int*) (list[bi] + 0x61) != 0;
}

/* One 0x21c-byte entity slot, as far as this function reads it. */
typedef struct DAILY_ENTITY {
	unsigned char pad_0[2];
	unsigned char kind; /* +0x002 */
	unsigned char pad_3[1];
	int id; /* +0x004 */
	unsigned char pad_8[0x15c];
	unsigned char occupation; /* +0x164 */
	unsigned char f_165;      /* +0x165 */
	unsigned char pad_166[6];
	BUILDING_RECORD* building; /* +0x16c */
	int home;                  /* +0x170 */
	unsigned char pad_174[0x10];
	int* instance; /* +0x184 */
	unsigned char pad_188[0x40];
	unsigned int flags; /* +0x1c8 */
	unsigned char pad_1cc[0x50];
} DAILY_ENTITY;

/* ADDRESS: GOLDTL 0x00567590 */
/* ADDRESS: GOLDDETL 0x0054d5d0 */
/* ADDRESS: GOLDDE 0x0055efc0 */
/* ADDRESS: GOLD 0x0055f2b0 */
void he_RunDailyRoutine(char* action)
{
	BUILDING_RECORD* q;
	BUILDING_RECORD* other;
	int hour;
	int home_building_or_move_count;
	int idx;
	int count;
	char* def;
	float dist;
	float dx;
	float dy;
	float dz;
	char* list[0x20];
	float home_world_position[4];
	float current_building_world_position[4];

	home_building_or_move_count = 0;
	hour = gm_GetSeason((int*) &gm_ClockTimestampNow);
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		for (idx = 0; idx < 768; idx++) {
			int out1;
			int out2;

			if (home_building_or_move_count >= 1) {
				break;
			}
			if ((((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].f_165 != 0 ||
				 ((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].occupation != 0) &&
				((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].building != 0 &&
				((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].instance != 0 &&
				(((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].flags & 0x1000) == 0) {
				if (he_GetEntityReturnTarget(
						(char*) &((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx],
						&out1,
						&out2
					) == 0) {
					continue;
				}
				if (out1 != ((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].instance[11]) {
					if (gm_CheckEntityType(
							(char*) ((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].building
						) == 0 &&
						((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx]
								.building->scene_object.s32 != 0) {
						if ((
								(DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							)[((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx]
								  .building->slot_index.u16]
									.kind != 6 &&
							((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))
									[((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx]
										 .building->slot_index.u16]
										.kind != 7 &&
							ch_CountCharacters(0, 0) < 0x20) {
							other = gm_SearchTable67(
								((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].instance[11]
							);
							if (other != 0 && other->scene_object.s32 != 0) {
								d3_TransformPoint(
									((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx]
										.building->scene_object.p,
									(float*) (((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx]
												  .building->scene_object.p +
											  0x4c),
									home_world_position
								);
								d3_TransformPoint(
									other->scene_object.p,
									(float*) (other->scene_object.p + 0x4c),
									current_building_world_position
								);
								dx = home_world_position[0] - current_building_world_position[0];
								dy = home_world_position[1] - current_building_world_position[1];
								dz = home_world_position[2] - current_building_world_position[2];
								dist = sqrt(dz * dz + dy * dy + dx * dx);
								if (!(dist < 7000.0f)) {
									goto store0;
								}
							}
							if ((float) (*(int*) ((char*) &gm_ClockTimestampNow + 0x4) & 0xffff) <
								gm_BuildingOpenHours[hour] - 1.0f) {
								cm_RequestCancelEntityEvent(
									((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id
								);
								ch_StartMovement(
									((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
									out1,
									out2,
									0,
									0,
									"Go to work"
								);
								((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].flags |= 0x1000;
								home_building_or_move_count += 1;
							}
						}
					}
					else {
						cm_RequestCancelEntityEvent(
							((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id
						);
						cm_RequestChrMoveToUniverse(
							((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
							out1,
							out2,
							"dummy_EINGANG"
						);
						cm_RequestChrWalkToDummy(
							((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
							out1,
							out2,
							""
						);
						((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].flags |= 0x1000;
					}
				store0:
					((HE_ACTION_RECORD*) action)->f_ac.s32 = idx;
				}
			}
		}
		if (home_building_or_move_count != 0) {
			*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
			gm_AddTime(action + 0x52, 0, 5, 0);
		}
		if ((float) (*(int*) ((char*) &gm_ClockTimestampNow + 0x4) & 0xffff) >= gm_BuildingOpenHours[hour]) {
			for (idx = 0; idx < 768; idx++) {
				int out1;
				int out2;

				if ((((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].f_165 != 0 ||
					 ((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].occupation != 0) &&
					((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].building != 0 &&
					((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].instance != 0 &&
					(((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].flags & 0x1000) == 0 &&
					he_GetEntityReturnTarget(
						(char*) &((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx],
						&out1,
						&out2
					) != 0) {
					if (out1 != ((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].instance[11]) {
						cm_RequestCancelEntityEvent(
							((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id
						);
						cm_RequestChrMoveToUniverse(
							((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
							out1,
							out2,
							"dummy_EINGANG"
						);
						cm_RequestChrWalkToDummy(
							((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
							out1,
							out2,
							""
						);
						((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].flags |= 0x1000;
					}
				}
			}
			*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
			sim_SetSyncParams((int) (action + 0x52), gm_BuildingCloseHours[hour], 0, 0);
			((HE_ACTION_RECORD*) action)->action_state = 1;
			((HE_ACTION_RECORD*) action)->f_ac.s32 = 0;
		}
		return;
	case 1:
		if ((gm_ClientModeFlags & 0x80) != 0) {
			he_FreeAction((void*) action);
			return;
		}
		if (*(int*) &gm_ClockTimestampNow != ((HE_ACTION_RECORD*) action)->f_44) {
			he_FreeAction((void*) action);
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
		for (idx = 0; idx < 768; idx++) {
			int out1;
			int out2;

			if ((((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].f_165 != 0 ||
				 ((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].occupation != 0) &&
				((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].building != 0 &&
				((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].instance != 0 &&
				(def =
					 (gm_QueryBaseRegistry.lpGebaeudePROT +
					  (((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].building)->type.u8 * 0x24d),
				 *def != 4) &&
				*def != 0x10 && *def != 0x13 &&
				he_GetEntityHomeTarget(
					(char*) &((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx],
					&out1,
					&out2,
					0
				) != 0 &&
				(out1 != ((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].instance[11] ||
				 out2 != ((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].instance[12])) {
				if ((((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].flags & 0x800) == 0) {
					if ((
							(DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].building->slot_index.u16]
								.kind == 6 ||
						((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))
								[((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx]
									 .building->slot_index.u16]
									.kind == 7) {
						cm_RequestCancelEntityEvent(
							((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id
						);
						if (count != 0 &&
							gm_AccumulateTyped2(
								(char*) &((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx]
							) > 0xc80 &&
							(short) gm_RandomMod(2) != 0) {
							if (he_PickNearestWirtshaus(
									(char*) &((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx],
									count,
									list,
									&out1,
									&out2
								) != 0) {
								ch_StartMovement(
									((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
									out1,
									out2,
									0,
									0,
									"Go to wirtshaus"
								);
							}
						}
						else {
							if (out2 == -1) {
								ch_StartMovement(
									((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
									out1,
									out2,
									0,
									1,
									"Go home"
								);
							}
							else if (home_building_or_move_count < 0x40) {
								ch_StartMovement(
									((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
									out1,
									out2,
									0,
									0,
									"Go home"
								);
							}
						}
						((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].flags |= 0x800;
						cm_RequestChangeBits(
							((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
							0x1c8,
							4,
							0x800,
							0x1000
						);
						((HE_ACTION_RECORD*) action)->f_ac.s32 = idx;
						home_building_or_move_count += 1;
					}
				}
			}
		}
		for (idx = 0; idx < 768; idx++) {
			int out1;
			int out2;

			if (home_building_or_move_count >= 1) {
				break;
			}
			if ((((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].f_165 != 0 ||
				 ((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].occupation != 0) &&
				((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].building != 0 &&
				((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].instance != 0 &&
				(def =
					 (gm_QueryBaseRegistry.lpGebaeudePROT +
					  (((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].building)->type.u8 * 0x24d),
				 *def != 4) &&
				*def != 0x10 && *def != 0x13 &&
				he_GetEntityHomeTarget(
					(char*) &((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx],
					&out1,
					&out2,
					0
				) != 0 &&
				(out1 != ((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].instance[11] ||
				 out2 != ((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].instance[12]) &&
				(((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].flags & 0x800) == 0) {
				cm_RequestCancelEntityEvent(((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id);
				if (count != 0 &&
					gm_AccumulateTyped2((char*) &((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx]) >
						0xc80 &&
					(short) gm_RandomMod(2) != 0) {
					if (he_PickNearestWirtshaus(
							(char*) &((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx],
							count,
							list,
							&out1,
							&out2
						) != 0) {
						ch_StartMovement(
							((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
							out1,
							out2,
							0,
							0,
							"Go to wirtshaus"
						);
					}
				}
				else {
					if (out2 == -1) {
						ch_StartMovement(
							((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
							out1,
							out2,
							0,
							1,
							"Go home"
						);
					}
					else {
						ch_StartMovement(
							((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
							out1,
							out2,
							0,
							0,
							"Go home"
						);
					}
				}
				((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].flags |= 0x800;
				cm_RequestChangeBits(
					((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
					0x1c8,
					4,
					0x800,
					0x1000
				);
				home_building_or_move_count += 1;
				((HE_ACTION_RECORD*) action)->f_ac.s32 = idx;
			}
		}
		if (home_building_or_move_count != 0) {
			*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
			gm_AddTime(action + 0x52, 0, 5, 0);
		}
		if ((float) (*(int*) ((char*) &gm_ClockTimestampNow + 0x4) & 0xffff) > gm_BuildingCloseHours[hour] + 2.0f) {
			for (idx = 0; idx < 768; idx++) {
				int out1;
				int out2;

				if ((((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].f_165 != 0 ||
					 ((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].occupation != 0) &&
					((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].building != 0 &&
					((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].home != 0 &&
					((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].instance != 0 &&
					(def =
						 (gm_QueryBaseRegistry.lpGebaeudePROT +
						  (((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].building)->type.u8 *
							  0x24d),
					 *def != 4) &&
					*def != 0x10 && *def != 0x13 &&
					he_GetEntityHomeTarget(
						(char*) &((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx],
						&out1,
						&out2,
						0
					) != 0 &&
					(out1 != ((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].instance[11] ||
					 out2 != ((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].instance[12])) {
					if ((((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].flags & 0x800) == 0) {
						cm_RequestCancelEntityEvent(
							((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id
						);
						if (count != 0 &&
							gm_AccumulateTyped2(
								(char*) &((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx]
							) > 0xc80 &&
							(short) gm_RandomMod(2) != 0) {
							if (he_PickNearestWirtshaus(
									(char*) &((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx],
									count,
									list,
									&out1,
									&out2
								) != 0) {
								cm_RequestChrMoveToUniverse(
									((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
									out1,
									out2,
									"dummy_EINGANG"
								);
								cm_RequestChrWalkToDummy(
									((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
									out1,
									out2,
									""
								);
							}
						}
						else {
							if (out2 != -1) {
								cm_RequestChrMoveToUniverse(
									((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
									out1,
									out2,
									"dummy_EINGANG"
								);
								cm_RequestChrWalkToDummy(
									((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
									out1,
									out2,
									""
								);
							}
							else {
								cm_RequestChrMoveToUniverse(
									((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
									out1,
									-1,
									"dummy_TUER"
								);
							}
						}
						((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].flags |= 0x800;
						cm_RequestChangeBits(
							((DAILY_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].id,
							0x1c8,
							4,
							0x800,
							0x1000
						);
					}
				}
			}
			he_FreeAction((void*) action);
		}
		return;
	case -2:
	case -1:
		he_FreeAction((void*) action);
		return;
	default:
		return;
	}
}

/* --- he_StartMarktSupervisor.c --- */

/* ADDRESS: GOLDDETL 0x0054e030 */
/* ADDRESS: GOLDDE 0x0055fa20 */
void he_StartMarktSupervisor(char* o)
{
	pos14_7f4c00* p;

	p = (pos14_7f4c00*) (o + 0x52);
	*p = gm_ClockTimestampNow;
	sim_SetSyncParams((int) p, 5, 0, 0);
	*(pos14_7f4c00*) (o + 0x60) = *p;
	gm_AddTime(p, 1, 0, 0);
}

/* --- he_RunMarktSupervisor.c --- */
/* Market supervisor tick: refills the per-player market stock (gm_MarketStockTable), re-prices the
 * open slots and runs the trade lager cycles over the three market halls of towns 1 to 3.
 *
 * The native frame (0x1a8, no EBP frame) packs nine four/eight byte scratch slots, one 0x80 slot
 * record and one 0xf0 spare buffer; the three passes reuse the untyped scratch slots with different
 * meanings, so they are named after the pass that owns them. */

/* gm_ClockTimestampNow: 14-byte market stamp, word view of the second field is compared. */

/* one market slot record, 0x80 bytes */
typedef struct {
	unsigned short id;
	short pad2;
	int f4;
	int f8;
	int fc;
	int f10;
	int f14;
	int f18;
	int f1c;
	float f20;
	float f24;
	float f28;
	float f2c;
	int f30;
	int f34;
	float f38;
	char pad3c[0x44];
} MarktSlot;

char* gm_FindCityItemHolder(int);
int cm_SendMarktSlotDelta(MarktSlot*, unsigned char);
char* gm_FindKind47ByOwner(int);
int gm_eval_SlotVoll(char*, int, int);

/* ADDRESS: GOLDTL 0x00568060 */
/* ADDRESS: GOLDDETL 0x0054e0a0 */
/* ADDRESS: GOLDDE 0x0055fa90 */
void he_RunMarktSupervisor(char* action)
{
	float umlauf_faktor;
	int i;
	float gewichtung;
	union {
		int n;
		char* p;
	} ub;
	union {
		int n;
		char* p;
	} up;
	double d;
	int v;
	int t;
	int units;
	MarktSlot rec;
	MarktSlot* slot;
	char* ent;
	char* q;
	int menge;
	unsigned char* kindp;
	char* hall;

	if (gm_MarketEntity == 0) {
		he_FreeAction((void*) action);
		return;
	}
	v = gm_GetElapsedMinutes((action + 0x60), &gm_ClockTimestampNow);
	if ((unsigned short) gm_ClockTimestampNow.b > 0x14) {
		he_FreeAction((void*) action);
		return;
	}
	if (v == 0) {
		return;
	}
	*(GAME_TIMESTAMP*) (action + 0x60) = *(GAME_TIMESTAMP*) &gm_ClockTimestampNow;
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		if (gm_GetSeasonTreasury(gm_CityEntity, gm_ActiveTownIndex) < 0x4e2000) {
			cm_RequestMoveCredits(*(int*) (gm_CityEntity + 4), -1, gm_ActiveTownIndex, 0x4e2000);
		}
		/* pass 1: refill the player's own stock */
		for (i = 0; i < 0x55; i++) {
			slot = (MarktSlot*) &((MARKET_STOCK_SLOT*) (((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) +
														gm_ActiveTownIndex * 0x2a90))[i];
			if (((MARKET_STOCK_SLOT*) slot)->objekt_id == 0) {
				continue;
			}
			kindp = &((OBJECT_PROTOTYPE*) lpObjektePROT)[((MARKET_STOCK_SLOT*) slot)->objekt_id].kind;
			memcpy(&rec, slot, 0x80);
			if (((MARKET_STOCK_SLOT*) slot)->active == 0) {
				continue;
			}
			if (*kindp != 0x25 && *kindp != 0x17) {
				continue;
			}
			ent = gm_FindCityItemHolder(rec.id);
			if (ent == 0) {
				char scratch[0x100];

				sprintf(
					scratch,
					"he_RunMarktSupervisor(): Could not find markt-lager:%s",
					*(char**) ((char*) &txt_TextTable.txt_TextEntries[TXT_OBJEKT_NAMES] + rec.id * 8)
				);
				continue;
			}
			q = (char*) gm_QueryEntities(((OBJECT_INSTANCE*) ent)->children, 2, 6, 0, rec.id);
			if (q != 0) {
				ub.n = gm_GetMsgField(ent, q);
			}
			else {
				ub.n = 0;
			}
			gm_RandomMod(10);
			d = (double) v * 0.016666666666666666;
			umlauf_faktor = (rec.f34 * 0.0714285746f * d);
			umlauf_faktor = ((gm_RandomMod(100) & 0xffff) + 80.0f) * umlauf_faktor * 0.01f;
			if (umlauf_faktor != 0.0f) {
				if (1.0f > umlauf_faktor) {
					umlauf_faktor = 1.0f;
				}
			}
			if (ub.n < rec.f34 * 0.5) {
				rec.f10 = (rec.f10 + umlauf_faktor);
				if (rec.f24 > rec.f20 * 0.5) {
					cm_SendSellObjekt(
						((OBJECT_INSTANCE*) ent)->entity_id.s32,
						-1,
						rec.id,
						umlauf_faktor,
						gm_ActiveTownIndex,
						0
					);
				}
				umlauf_faktor = rec.f34 * 0.0714285746f * d;
				rec.f24 = umlauf_faktor * 0.8f + rec.f24;
			}
			else if (ub.n > rec.f34 * 0.75) {
				rec.f24 = rec.f24 - (umlauf_faktor = (rec.f34 * 0.0714285746f * d)) * 0.6f;
				rec.f24 = rec.f24 > rec.f20 * 0.25 ? rec.f24 : rec.f20 * 0.25;
				if (1.0f > rec.f24) {
					rec.f24 = 1.0f;
				}
				if (1.0f > umlauf_faktor) {
					umlauf_faktor = 1.0f;
				}
				cm_SendSellObjekt(
					-1,
					((OBJECT_INSTANCE*) ent)->entity_id.s32,
					rec.id,
					umlauf_faktor,
					gm_ActiveTownIndex,
					0
				);
				rec.f14 = (rec.f14 + umlauf_faktor);
			}
			if (rec.f20 * 1.5f < rec.f24) {
				if (gm_RandomFloat01() > (rec.f20 * 1.5f) / rec.f24) {
					rec.f24 = rec.f20 * 0.400000006f;
				}
			}
			else if (rec.f20 * 0.400000006f > rec.f24) {
				if (gm_RandomFloat01() > rec.f24 / (rec.f20 * 0.400000006f)) {
					rec.f24 = rec.f20 * 1.5f;
				}
			}
			if ((unsigned short) gm_RandomMod(100) > 0xa || (unsigned short) gm_ClockTimestampNow.b == 0xc) {
				rec.f38 = gm_CalcMarketSlotPrice(gm_ActiveTownIndex, i);
			}
			cm_SendMarktSlotDelta(&rec, gm_ActiveTownIndex);
		}
		/* pass 2: price the slots the player does not hold */
		for (i = 0; i < 0x55; i++) {
			slot = (MarktSlot*) &((MARKET_STOCK_SLOT*) (((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) +
														gm_ActiveTownIndex * 0x2a90))[i];
			if (((MARKET_STOCK_SLOT*) slot)->objekt_id == 0) {
				continue;
			}
			kindp = &((OBJECT_PROTOTYPE*) lpObjektePROT)[((MARKET_STOCK_SLOT*) slot)->objekt_id].kind;
			if (((MARKET_STOCK_SLOT*) slot)->active == 0) {
				continue;
			}
			if (*kindp == 0x25 || *kindp == 0x17) {
				continue;
			}
			memcpy(&rec, slot, 0x80);
			ent = gm_FindCityItemHolder(rec.id);
			if (ent == 0) {
				continue;
			}
			q = (char*) gm_QueryEntities(((OBJECT_INSTANCE*) ent)->children, 1, 0, rec.id);
			if (q != 0) {
				menge = gm_GetMsgField(ent, q);
			}
			else {
				menge = 0;
			}
			gm_RandomMod(10);
			gewichtung = (rec.f20 * 0.0714285746f * ((double) v * 0.016666666666666666));
			if (gewichtung != 0.0f) {
				rec.f2c = rec.f2c + gewichtung;
			}
			if (rec.f2c >= 1.0f) {
				up.n = rec.f2c;
				rec.f2c = rec.f2c - (float) up.n;
			}
			else {
				up.n = 0;
			}
			units = (int) (float) menge;
			if (menge != up.n) {
				up.n = menge;
			}
			menge = units < up.n ? units : up.n;
			if (menge != 0) {
				rec.f14 = rec.f14 + menge;
				rec.f24 = rec.f24 - gewichtung * 0.6f > 1.0 ? rec.f24 - gewichtung * 0.6f : 1.0;
				units = (menge * 0.33);
				if (units < 1) {
					units = 1;
				}
				if ((gm_ClientModeFlags & 0x80) == 0) {
					cm_SendSellObjekt(
						-1,
						((OBJECT_INSTANCE*) ent)->entity_id.s32,
						rec.id,
						units,
						gm_ActiveTownIndex,
						0
					);
				}
			}
			else {
				rec.f24 = rec.f24 + gewichtung * 0.8f;
				if (gm_RandomFloat01() < 0.25) {
					units = (gm_RandomMod(3) & 0xffff) + 1;
					cm_SendSellObjekt(
						((OBJECT_INSTANCE*) ent)->entity_id.s32,
						-1,
						rec.id,
						units,
						gm_ActiveTownIndex,
						0
					);
					rec.f24 = units * gewichtung * 0.6f + rec.f24;
				}
				rec.f24 = rec.f24 < rec.f20 * 3.0 ? rec.f24 : rec.f20 * 3.0;
			}
			if (rec.f20 * 1.5f < rec.f24) {
				if (gm_RandomFloat01() > (rec.f20 * 1.5f) / rec.f24) {
					rec.f24 = menge > rec.f20 * 0.5 ? rec.f20 * 0.400000006f : rec.f20 * 0.8f;
				}
			}
			else if (rec.f20 * 0.400000006f > rec.f24) {
				if (gm_RandomFloat01() > rec.f24 / (rec.f20 * 0.400000006f)) {
					if (menge == 0) {
						rec.f24 = rec.f20 * 1.5f;
					}
					else {
						rec.f24 = rec.f20 * 1.2f;
					}
				}
			}
			if ((unsigned short) gm_RandomMod(100) > 0xa || (unsigned short) gm_ClockTimestampNow.b == 0xc) {
				rec.f38 = gm_CalcMarketSlotPrice(gm_ActiveTownIndex, i);
			}
			cm_SendMarktSlotDelta(&rec, gm_ActiveTownIndex);
		}
		/* pass 3: the three trade lagers next to each market hall */
		for (i = 1; i < 4; i++) {
			if (gm_TownBaseBlock.gm_TownTable[i * 0x2f4] == 0) {
				break;
			}
			hall = gm_FindKind47ByOwner(i);
			if (hall == 0) {
				continue;
			}
			ent = (char*) gm_QueryEntities(*(int*) (hall + 0x5d), 2, 0, 0x1db, 6);
			if (ent == 0) {
				continue;
			}
			for (t = 0; t < 0x55; t++) {
				memcpy(
					&rec,
					&((MARKET_STOCK_SLOT*) (((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) + i * 0x2a90))[t],
					0x80
				);
				if (rec.id == 0) {
					continue;
				}
				q = (char*) gm_QueryEntities(((OBJECT_INSTANCE*) ent)->children, 1, 0, rec.id);
				if (q == 0) {
					continue;
				}
				menge = gm_GetMsgField(ent, q);
				gewichtung = (rec.f20 * 0.0714285746f * ((double) v * 0.016666666666666666));
				rec.f2c = rec.f2c + gewichtung;
				if (rec.f2c >= 1.0f) {
					up.n = rec.f2c;
					rec.f2c = rec.f2c - (float) up.n;
				}
				else {
					up.n = 0;
				}
				if (menge != 0) {
					if (up.n < menge) {
						menge = up.n;
					}
					if (menge > 0) {
						if (menge < 1) {
							menge = 1;
						}
						cm_SendSellObjekt(
							-1,
							((OBJECT_INSTANCE*) ent)->entity_id.s32,
							rec.id,
							menge,
							gm_ActiveTownIndex,
							0
						);
					}
				}
				if (menge < gewichtung) {
					rec.f24 = rec.f24 + (gewichtung - menge) * 0.4;
					rec.f24 = rec.f24 < rec.f20 * 3.0 ? rec.f24 : rec.f20 * 3.0;
				}
				else {
					rec.f24 = rec.f24 - gewichtung * 0.5;
					rec.f24 = rec.f24 > rec.f20 * 0.25 ? rec.f24 : rec.f20 * 0.25;
					if (1.0f > rec.f24) {
						rec.f24 = 1.0f;
					}
				}
				if (rec.f20 * 2.5f < rec.f24) {
					if (gm_RandomFloat01() > (rec.f20 * 2.5f) / rec.f24) {
						rec.f24 = rec.f20 * 0.8f;
					}
				}
				else if (rec.f20 * 0.8f > rec.f24) {
					if (gm_RandomFloat01() > rec.f24 / (rec.f20 * 0.8f)) {
						rec.f24 = rec.f20 * 2.5f;
					}
				}
				if ((unsigned short) gm_RandomMod(100) > 0x4b) {
					rec.f38 = gm_CalcMarketSlotPrice(i, t);
				}
				cm_SendMarktSlotDelta(&rec, i);
			}
			ent = (char*) gm_QueryEntities(*(int*) (hall + 0x5d), 2, 0, 0x1dc, 6);
			if (ent == 0) {
				continue;
			}
			for (t = 0; t < 0x55; t++) {
				MarktSlot posten;

				memcpy(
					&posten,
					&((MARKET_STOCK_SLOT*) (((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) + i * 0x2a90))[t],
					0x80
				);
				if (posten.id == 0) {
					continue;
				}
				q = (char*) gm_QueryEntities(((OBJECT_INSTANCE*) ent)->children, 1, 0, posten.id);
				if (q == 0) {
					continue;
				}
				gewichtung = (posten.f20 * 0.0714285746f * ((double) v * 0.016666666666666666));
				umlauf_faktor = (float) (gm_RandomMod(3) & 0xffff) + gewichtung;
				umlauf_faktor = gm_eval_SlotVoll(ent, posten.id, 1.0f > umlauf_faktor ? 1.0f : umlauf_faktor);
				if (gm_GetMsgField(ent, q) < posten.f20 * 0.5) {
					cm_SendSellObjekt(
						((OBJECT_INSTANCE*) ent)->entity_id.s32,
						-1,
						posten.id,
						umlauf_faktor,
						gm_ActiveTownIndex,
						0
					);
					posten.f24 = posten.f24 + (gewichtung * 0.5);
					posten.f24 = posten.f24 < posten.f20 * 3.0 ? posten.f24 : posten.f20 * 3.0;
				}
				else {
					posten.f24 = posten.f24 - gewichtung * 0.1;
					posten.f24 = posten.f24 > posten.f20 * 0.25 ? posten.f24 : posten.f20 * 0.25;
					if (1.0f > posten.f24) {
						posten.f24 = 1.0f;
					}
				}
				if ((unsigned short) gm_RandomMod(100) > 0x4b) {
					posten.f38 = gm_CalcMarketSlotPrice(i, t);
				}
				cm_SendMarktSlotDelta(&posten, i);
			}
		}
		if ((unsigned short) gm_ClockTimestampNow.b < 0x16) {
			*(GAME_TIMESTAMP*) (action + 0x52) = *(GAME_TIMESTAMP*) &gm_ClockTimestampNow;
			gm_AddTime(action + 0x52, 1, 0, 0);
			((HE_ACTION_RECORD*) action)->action_state = 0;
			return;
		}
		he_FreeAction((void*) action);
		return;
	case -2:
	case -1:
		he_SetActionSubject(action, *(unsigned short*) gm_CityEntity);
		((HE_ACTION_RECORD*) action)->action_state = 0;
		return;
	}
}

/* --- he_StartEntfuehren.c --- */

/* ADDRESS: GOLDDETL 0x0054ee30 */
/* ADDRESS: GOLDDE 0x00560820 */
void he_StartEntfuehren(char* o)
{
	char* p;
	char* e;
	char* x;

	for (p = he_StartHandlungSearch(1, 0, 0x3c); p != 0; p = he_fn_Handlung()) {
		if (p != o && (((HE_ACTION_RECORD*) p)->f_b4.s32 == *(int*) (o + 0xb4) ||
					   ((HE_ACTION_RECORD*) p)->f_ac.s32 == *(int*) (o + 0xac))) {
			break;
		}
	}
	e = gm_StartFilteredEntitySearch(1, 1, *(int*) (o + 0xb4));
	if (p != 0 || (e != 0 && ((BUILDING_RECORD*) e)->f_65.s32 != -1)) {
		*(int*) (o + 0x70) = -1;
	}
	x = gm_LookupEntityRecordById(*(int*) (o + 0xac));
	if (x != 0 && x[0x1b1] != 0) {
		*(int*) (o + 0x70) = -1;
	}
	*(pos14_7f4c00*) (o + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 0, 1);
}

/* --- he_RunEntfuehren.c --- */

void cm_RequestChangeAttribute(void);

/* queued scene action handed to the packet builder */
/* SIZE 0xf8 */
typedef struct {
	int pad00;
	unsigned char kind; /* +0x04 */
	char pad05[3];
	int who;    /* +0x08 */
	int target; /* +0x0c */
	char pad10[0x18];
	pos14_7f4c00 when;  /* +0x28 */
	unsigned char flag; /* +0x36 */
	char pad37[0x21];
	int ent;   /* +0x58 */
	int house; /* +0x5c */
	char pad60[0x98];
} Msg_568ed0;

/* Runs the three-step trade window: open it, wait until a scene slot reports
 * the matching partner, then queue the packet for the selected house. */
/* ADDRESS: GOLDTL 0x00568ed0 */
/* ADDRESS: GOLDDETL 0x0054ef10 */
/* ADDRESS: GOLD 0x00560bf0 */
/* ADDRESS: GOLDDE 0x00560900 */
void he_RunEntfuehren(char* action)
{
	char buf[0x200];
	char* obj;
	BUILDING_RECORD* ent;
	ENTITY_SLOT* hs;
	char* ent2;
	char* p;
	char* r;
	int i = 0;
	int sel = 0;
	int cnt = 0;
	int n;
	int upto;
	float total;
	float countf;
	float chance;

	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		obj = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b0);
		if (obj == 0) {
			((HE_ACTION_RECORD*) action)->action_state = -1;
			return;
		}
		ent = gm_SetupEntityQuery(obj);
		if (ent == 0) {
			((HE_ACTION_RECORD*) action)->action_state = -1;
			return;
		}
		i = 8;
		p = action + 0x8c;
		do {
			if (*(int*) p != -1) {
				hs = gm_LookupEntityRecordById(*(int*) p);
				he_AssignActionSlot(0, 0, hs->entity_index.u16, (unsigned char*) action);
				cm_SendCancelCharacterActions(*(int*) p);
				ch_StartMovement(
					*(int*) p,
					*(int*) (obj + 1),
					*(int*) (((char*) ent) + 2),
					0,
					1,
					(char*) ((int) "Entf\xfchren")
				);
			}
			p += 4;
		} while (--i != 0);
		*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 0x1e, 0);
		((HE_ACTION_RECORD*) action)->action_state = 1;
		return;
	case 1:
		ent2 = (char*) gm_SearchTable67(((HE_ACTION_RECORD*) action)->f_b0);
		if (ent2 == 0) {
			((HE_ACTION_RECORD*) action)->action_state = -1;
			return;
		}
		for (i = 0, p = action + 0x8c; i < 8; i++, p += 4) {
			if (*(int*) p == -1) {
				continue;
			}
			hs = gm_LookupEntityRecordById(*(int*) p);
			if (hs->character_instance.s32 == 0) {
				continue;
			}
			if (gm_IsEntityAtBuilding((char*) hs, ent2) == 0) {
				goto used;
			}
		}
		*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 0, 1);
		((HE_ACTION_RECORD*) action)->action_state = 2;
		return;
	used:
		*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 0xa, 0);
		return;
	case 2:
		obj = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
		hs = gm_LookupEntityRecordById(*(int*) (((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) +
												((HE_ACTION_RECORD*) action)->house * 0x21c));
		ent = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b4.s32);
		/* Native jumps the null checks to the local 0x1b1 exit, not case 0's exit. */
		if (ent != 0 && obj != 0 && hs != 0) {
			if (*(unsigned char*) (obj + 0x1b1) != 0) {
				*(unsigned int*) (action + 0x70) = 0xffffffff;
				return;
			}
			ent2 = (char*) gm_SetupEntityQuery((char*) ent);
			total = 0;
			n = 8;
			p = action + 0x8c;
			do {
				if (*(int*) p != -1) {
					cm_SendCancelCharacterActions(*(int*) p);
					ch_StartMovement(
						*(int*) p,
						ent->entity_id.s32,
						*(int*) (ent2 + 2),
						0,
						0,
						(char*) ((int) "Entf\xfchren")
					);
					cnt++;
					r = (char*) gm_LookupEntityRecordById(*(int*) p);
					total = total + (float) *(unsigned char*) (r + 0x83);
				}
				p += 4;
			} while (--n != 0);
			countf = cnt;
			chance = ((float) gm_GetBuildingTechEffect((unsigned char*) ent, 0xf, 1) * 0.01f + 1.0) *
					 ((countf * 0.1f + 1.0f) * total / countf);
			if (chance / (float) *(unsigned char*) (obj + 0x83) > gm_RandomFloat01() + 0.5f) {
				sel = 1;
			}
			if (gm_HasActiveSpecialObject(obj, 0x17c) != 0) {
				if (hs->entity_state.u8 == 6 || hs->entity_state.u8 == 7) {
					io_FormatTextBuffer(buf, 0xff4);
					he_PostEntityMessage(hs->entity_id.s32, -1, buf, 0, 0x5fa, 0);
				}
				((HE_ACTION_RECORD*) action)->action_state = -1;
				return;
			}
			if (sel != 0) {
				if (ent->f_65.s32 != -1) {
					((HE_ACTION_RECORD*) action)->action_state = -1;
					return;
				}
				r = (char*) gm_QueryEntities(ent->object_list_head.s32, 1, 0, 0x65);
				if (*(int*) (obj + 0x184) != 0) {
					cm_SendCancelCharacterActions(*(int*) (obj + 4));
					cm_RequestChrMoveToUniverse(
						*(int*) (obj + 4),
						ent->entity_id.s32,
						*(int*) (r + 2),
						(char*) ((int) "dummy_EINGANG_ZELLE")
					);
				}
				if (hs->entity_state.u8 == 6 || hs->entity_state.u8 == 7) {
					io_FormatTextBuffer(buf, 0x19bc, 0x19c1, *(unsigned short*) obj, *(unsigned short*) obj, ent);
					he_MessageBoxQuickjump(
						hs->entity_id.s32,
						hs->entity_id.s32,
						buf,
						0,
						0x5fa,
						ent->entity_id.s32,
						*(int*) (r + 2),
						0,
						(char*) ((int) "_NACHRICHTEN_HS_71")
					);
				}
				if (*(unsigned char*) (obj + 2) == 6 || *(unsigned char*) (obj + 2) == 7) {
					io_FormatTextBuffer(buf, 0x19be);
					he_PostEntityMessage(
						*(int*) (obj + 4),
						*(int*) (obj + 4),
						buf,
						0,
						0x5fb,
						(char*) ((int) "_NACHRICHTEN_HS_26")
					);
				}
				if (*(unsigned char*) (obj + 2) == 6 || *(unsigned char*) (obj + 2) == 5) {
					for (n = ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4));
						 n < ((int) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + 0x65400));
						 n += 0x21c) {
						if (*(unsigned char*) (n - 2) != 6 && *(unsigned char*) (n - 2) != 7) {
							continue;
						}
						if (*(int*) n == *(int*) (obj + 4) || *(int*) n == hs->entity_id.s32) {
							continue;
						}
						io_FormatTextBuffer(buf, 0x19c0, *(unsigned short*) obj);
						he_PostEntityMessage(*(int*) n, -1, buf, 0, 0x5ec, (char*) ((int) "_NACHRICHTEN_HS_73"));
					}
				}
				cm_BeginPacketFieldDelta((char*) ent, ent->entity_id.s32);
				cm_AppendPacketFieldDelta(4, 1, (((char*) ent) - cm_AttrDeltaBase + 0x65), obj + 4);
				cm_RequestChangeAttribute();
				cm_SendBlockCharacter(*(int*) (obj + 4), 5, 0);
				{
					Msg_568ed0 msg;

					memset(&msg, 0, sizeof(msg));
					msg.kind = 0x3d;
					msg.who = hs->entity_id.s32;
					msg.target = ent->entity_id.s32;
					msg.when = gm_ClockTimestampNow;
					msg.flag = 0x12;
					msg.ent = *(int*) (obj + 4);
					msg.house = ent->entity_id.s32;
					cm_SendCopyEntityData((char*) &msg);
				}
			}
			else {
				if (hs->entity_state.u8 == 6 || hs->entity_state.u8 == 7) {
					io_FormatTextBuffer(buf, 0x19bd, *(unsigned short*) obj, 0x19c1);
					he_PostEntityMessage(
						hs->entity_id.s32,
						hs->entity_id.s32,
						buf,
						1,
						0x5f0,
						(char*) ((int) "_NACHRICHTEN_HS_72")
					);
				}
				if (*(unsigned char*) (obj + 2) == 6 || *(unsigned char*) (obj + 2) == 7) {
					io_FormatTextBuffer(buf, 0x19bf, hs->entity_index.u16);
					he_PostEntityMessage(*(int*) (obj + 4), *(int*) (obj + 4), buf, 1, 0x5fa, 0);
				}
				i = 8;
				p = action + 0x8c;
				do {
					if (*(int*) p != -1) {
						r = (char*) gm_LookupEntityRecordById(*(int*) p);
						upto = (unsigned short) gm_RandomMod((int) *(float*) (r + 0x1c));
						gm_ApplyEntityHealthDelta(
							*(unsigned short*) r,
							-((double) (upto * 0.7) + (double) *(float*) (r + 0x1c) * 0.5)
						);
					}
					p += 4;
				} while (--i != 0);
			}
			p = action + 0x8c;
			for (i = 8; i != 0; i--) {
				if (*(int*) p != -1) {
					r = (char*) gm_LookupEntityRecordById(*(int*) p);
					if (r != 0) {
						((void (*)(unsigned char*, char*, unsigned int, unsigned char*))
							 he_AssignActionSlot)((unsigned char*) ent, 0, *(unsigned short*) r, 0);
					}
				}
				p += 4;
			}
			he_FreeAction(action);
			return;
		}
		*(unsigned int*) (action + 0x70) = 0xffffffff;
		return;
	case -2:
	case -1:
		obj = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b0);
		if (obj != 0) {
			i = (int) gm_SetupEntityQuery(obj);
		}
		p = action + 0x8c;
		n = 8;
		do {
			if (*(int*) p != -1) {
				hs = gm_LookupEntityRecordById(*(int*) p);
				if (hs != 0) {
					cm_SendCancelCharacterActions(*(int*) p);
					if (obj != 0) {
						if (i != 0) {
							ch_StartMovement(
								*(int*) p,
								*(int*) (obj + 1),
								*(int*) (i + 2),
								0,
								0,
								(char*) ((int) "Entf\xfchren")
							);
						}
						((void (*)(unsigned char*, char*, unsigned int, unsigned char*))
							 he_AssignActionSlot)((unsigned char*) obj, 0, hs->entity_index.u16, 0);
					}
				}
			}
			p += 4;
		} while (--n != 0);
		he_FreeAction(action);
		return;
	}
}

/* --- he_InitAction0x3d.c --- */
/* SIZE 0xe */

/* ADDRESS: GOLDDETL 0x0054f740 */
/* ADDRESS: GOLDDE 0x00561130 */
void he_InitAction0x3d(char* action)
{
	*(pos14_7f4c00*) (action + 0x52) = (*&gm_ClockTimestampNow);
	*(pos14_7f4c00*) (action + 0xb4) = (*&gm_ClockTimestampNow);
}

/* --- he_RunEntfuehrungHostage.c --- */
void cm_RequestChangeAttribute(void);
char* he_RegisterApEvent(int, char*, int, int);
int gm_CalcPersonWealth(unsigned short);

/* Entity event handler: state 0 builds and posts the event message, state -1
 * clears the entity's event flag and frees its track. */
/* ADDRESS: GOLD 0x00561480 */
/* ADDRESS: GOLDTL 0x00569760 */
/* ADDRESS: GOLDDETL 0x0054f7a0 */
/* ADDRESS: GOLDDE 0x00561190 */
void he_RunEntfuehrungHostage(char* eventTrack)
{
	float anteil;
	ENTITY_SLOT* gebaeude_slot;
	int vermoegen;
	ENTITY_SLOT* geisel;
	BUILDING_RECORD* gebaeude;
	char* besitzer;
	int geisel_id;
	int loesegeld;
	char text[0x200];

	if (((HE_ACTION_RECORD*) eventTrack)->action_state < -2) {
		return;
	}
	if (((HE_ACTION_RECORD*) eventTrack)->action_state >= 0) {
		if (((HE_ACTION_RECORD*) eventTrack)->action_state != 0) {
			return;
		}

		geisel = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) eventTrack)->f_ac.s32);
		gebaeude = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) eventTrack)->f_b0);
		if (gebaeude == 0 || geisel == 0) {
			((HE_ACTION_RECORD*) eventTrack)->action_state = -1;
			return;
		}
		gebaeude_slot =
			(ENTITY_SLOT*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gebaeude->slot_index.u16];
		if (gebaeude->f_65.s32 == -1) {
			gebaeude->f_65.s32 = geisel->entity_id.s32;
		}
		if (geisel->f_1b1.u8 <= 0) {
			int kein_halter;
			kein_halter = -1;
			if ((((HE_ACTION_RECORD*) eventTrack)->flags.u8 & 2) != 0) {
				io_FormatTextBuffer(text, 0x19da);
				he_PostEntityMessage(geisel->entity_id.s32, geisel->entity_id.s32, text, 0, 0x5fb, 0);
				if (geisel->character_instance.s32 != 0) {
					int heim_x;
					int heim_y;
					if (he_GetEntityHomeTarget((char*) geisel, &heim_x, &heim_y, 0) != 0) {
						ch_StartMovement(geisel->entity_id.s32, heim_x, heim_y, 0, 0, "L\xf6segeld");
					}
				}
				cm_BeginPacketFieldDelta((char*) gebaeude, gebaeude->entity_id.s32);
				cm_AppendPacketFieldDelta(4, 1, ((int) gebaeude - (int) cm_AttrDeltaBase + 0x65), (char*) &kein_halter);
				cm_RequestChangeAttribute();
			}
			he_FreeAction(eventTrack);
			return;
		}

		besitzer = gm_FindBuildingOwner((int) gebaeude);
		if ((((HE_ACTION_RECORD*) eventTrack)->flags.u8 & 2) == 0) {
			return;
		}
		he_RegisterApEvent(gebaeude_slot->entity_index.u16, txt_TextTable.txt_TextEntries[16344], -2, 0);
		io_FormatTextBuffer(text, 0x19c2, eventTrack + 0xb4);
		he_PostEntityMessage(geisel->entity_id.s32, geisel->entity_id.s32, text, 0, 0x5f0, 0);
		if (besitzer == 0) {
			return;
		}
		if ((besitzer[0x1b4] & 1) == 0) {
			return;
		}
		if (geisel->f_1b1.u8 >= 4) {
			anteil = 0.1f;
		}
		else if (geisel->f_1b1.u8 == 3) {
			anteil = 0.06f;
		}
		else if (geisel->f_1b1.u8 == 2) {
			anteil = 0.04f;
		}
		else if (geisel->f_1b1.u8 == 1) {
			anteil = 0.02f;
		}
		vermoegen = gm_CalcPersonWealth(geisel->entity_index.u16);
		loesegeld = ((1604000.0f < (float) vermoegen ? 1604000.0f : (float) vermoegen) * anteil);
		{
			struct {
				char nachricht[0xf8];
			} HE_89_buf;
			geisel_id = geisel->entity_id.s32;
			*(unsigned char*) (HE_89_buf.nachricht + 4) = 0x3e;
			*(int*) (HE_89_buf.nachricht + 8) = geisel_id;
			*(int*) (HE_89_buf.nachricht + 0xc) = gebaeude->entity_id.s32;
			*(unsigned char*) (HE_89_buf.nachricht + 0x36) = 9;
			*(int*) (HE_89_buf.nachricht + 0x58) = geisel_id;
			*(int*) (HE_89_buf.nachricht + 0x60) = loesegeld;
			*(int*) (HE_89_buf.nachricht + 0x5c) =
				((ENTITY_RECORD*) ((char*) (&spiel_ActorSlots
												 .gm_EntitySlotTable)))[((HE_ACTION_RECORD*) eventTrack)->house]
					.entity_id;
			cm_SendCopyEntityData(HE_89_buf.nachricht);
		}
	}
	else {
		geisel = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) eventTrack)->f_ac.s32);
		if (geisel != 0) {
			geisel->f_1b1.c = 0;
		}
		he_FreeAction(eventTrack);
	}
}

/* --- he_StartLoesegeld.c --- */

/* ADDRESS: GOLDDETL 0x0054fa80 */
void he_StartLoesegeld(char* e)
{
	*(pos14_7f4c00*) (e + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 1, gm_RandomMod(0x1e) - 0x14, 0);
}

#if defined(REBREW_GOLDDE)
/* ADDRESS: GOLDDE 0x00561470 */
void he_StartCaptiveReleaseOffer(char* e)
{
	*(pos14_7f4c00*) (e + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 1, gm_RandomMod(0x1e) - 0x14, 0);
}
#endif

/* --- gm_HandleLoesegeld.c --- */

#ifdef REBREW_GOLD
#define LOESEGELD_PAY_ACTION 0
#else
#define LOESEGELD_PAY_ACTION 2
#endif

/* ADDRESS: GOLD 0x00561760 */
/* ADDRESS: GOLDTL 0x00569a90 */
/* ADDRESS: GOLDDETL 0x0054fad0 */
/* ADDRESS: GOLDDE 0x005614c0 */
void gm_HandleLoesegeld(char* action)
{
	ENTITY_SLOT* hostage;
	ENTITY_SLOT* ransom_payer;
	int home_target_and_clear_value[3];
	char notice_text[0x200];
	int building_or_hostage_action;
	int payer_entry_or_id;

	hostage = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	ransom_payer = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b0);
	if (hostage != 0 && ransom_payer != 0) {
		if (hostage->entity_state.c != 6 && hostage->entity_state.c != 7) {
			if (((HE_ACTION_RECORD*) action)->action_state == 0 || ((HE_ACTION_RECORD*) action)->action_state == 2) {
				if (gm_CompareGameTime(action + 0x52, (char*) &gm_ClockTimestampNow) > 0) {
					return;
				}
				((HE_ACTION_RECORD*) action)->action_state = 2;
			}
		}
		switch (((HE_ACTION_RECORD*) action)->action_state) {
		case 0:
			d2_CreateActionPopupSlot(action, 0, 0, "locations\\diebesgilde\\Diebesgilde_Loesegeld_Msg", 0x5ec);
			d2_SetForm(*(int*) (*(int*) (action + 0x74) + 8), 0);
			io_AppendText((char*) (0x19cb), ((HE_ACTION_RECORD*) action)->f_b4.s32);
			(((HE_ACTION_RECORD*) action)->action_state)++;
			return;
		case 1:
			if (d2_mouse_TailRegistry.he_ActivePromptActorId != *(int*) (*(int*) (action + 0x74) + 8)) {
				return;
			}
			if (d2_MouseInputTables.d2_DialogButtonAction == -1) {
				return;
			}
			if (d2_MouseInputTables.d2_DialogButtonAction == LOESEGELD_PAY_ACTION) {
				home_target_and_clear_value[2] = -1;
				building_or_hostage_action =
					(int) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_10);
				io_FormatTextBuffer(
					notice_text,
					0x19d4,
					hostage->entity_index.u16,
					((HE_ACTION_RECORD*) action)->f_b4.s32,
					hostage->entity_index.u16
				);
				he_PostEntityMessage(
					ransom_payer->entity_id.s32,
					ransom_payer->entity_id.s32,
					(void*) notice_text,
					0,
					0x5fa,
					0
				);
				if (building_or_hostage_action != 0) {
					cm_BeginPacketFieldDelta(
						(char*) building_or_hostage_action,
						*(int*) (building_or_hostage_action + 1)
					);
					cm_AppendPacketFieldDelta(
						4,
						1,
						(building_or_hostage_action - (int) cm_AttrDeltaBase) + 0x65,
						&home_target_and_clear_value[2]
					);
					cm_RequestChangeAttribute();
				}
				cm_SendBlockCharacter(hostage->entity_id.s32, -(int) hostage->f_1b1.u8, 0);
				cm_RequestTransferCurrencyNoKill(
					ransom_payer->entity_id.s32,
					hostage->entity_id.s32,
					gm_ActiveTownIndex,
					((HE_ACTION_RECORD*) action)->f_b4.s32
				);
				if (hostage->character_instance.s32 != 0 && he_GetEntityHomeTarget(
																(char*) hostage,
																&home_target_and_clear_value[1],
																&home_target_and_clear_value[0],
																0
															) != 0) {
					ch_StartMovement(
						hostage->entity_id.s32,
						home_target_and_clear_value[1],
						home_target_and_clear_value[0],
						0,
						0,
						"L\xf6segeld"
					);
				}
				if (building_or_hostage_action != 0) {
					payer_entry_or_id = (int) gm_GetEntityTableEntry((char*) ransom_payer);
					cm_BeginPacketFieldDelta(
						(char*) building_or_hostage_action,
						*(int*) (building_or_hostage_action + 1)
					);
					cm_AppendPacketFieldValue(4, 1, 0x69, (action + 0xb4));
					cm_RequestChangeAttribute();
					if (payer_entry_or_id != 0) {
						*(int*) (payer_entry_or_id + 0x20) += ((HE_ACTION_RECORD*) action)->f_b4.s32;
					}
					*(int*) (building_or_hostage_action + 0x4d) += ((HE_ACTION_RECORD*) action)->f_b4.s32;
				}
				((HE_ACTION_RECORD*) action)->action_state = 3;
				goto done_case1;
			}
			if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				building_or_hostage_action =
					(int) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_10);
				if (building_or_hostage_action == 0) {
					break;
				}
				io_FormatTextBuffer(notice_text, 0x19d5, hostage->entity_index.u16);
				payer_entry_or_id = ransom_payer->entity_id.s32;
				he_MessageBoxQuickjump(
					payer_entry_or_id,
					payer_entry_or_id,
					notice_text,
					0,
					0x5f0,
					*(int*) (building_or_hostage_action + 1),
					-1,
					0,
					0
				);
			}
		done_case1:
			((HE_ACTION_RECORD*) action)->action_state = -1;
			return;
		case 2:
			if ((unsigned short) gm_RandomMod(100) > 0x14) {
				home_target_and_clear_value[1] = -1;
				building_or_hostage_action =
					(int) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_10);
				if (building_or_hostage_action == 0) {
					break;
				}
				io_FormatTextBuffer(
					notice_text,
					0x19d4,
					hostage->entity_index.u16,
					((HE_ACTION_RECORD*) action)->f_b4.s32,
					hostage->entity_index.u16
				);
				he_PostEntityMessage(
					ransom_payer->entity_id.s32,
					((HE_ACTION_RECORD*) action)->f_10,
					(void*) notice_text,
					0,
					0x5fa,
					0
				);
				cm_BeginPacketFieldDelta((char*) building_or_hostage_action, *(int*) (building_or_hostage_action + 1));
				cm_AppendPacketFieldDelta(
					4,
					1,
					(building_or_hostage_action - (int) cm_AttrDeltaBase) + 0x65,
					&home_target_and_clear_value[1]
				);
				cm_RequestChangeAttribute();
				cm_SendBlockCharacter(hostage->entity_id.s32, -(int) hostage->f_1b1.u8, 0);
				cm_RequestTransferCurrencyNoKill(
					ransom_payer->entity_id.s32,
					hostage->entity_id.s32,
					gm_ActiveTownIndex,
					((HE_ACTION_RECORD*) action)->f_b4.s32
				);
				if (hostage->character_instance.s32 != 0 && he_GetEntityHomeTarget(
																(char*) hostage,
																&home_target_and_clear_value[2],
																&home_target_and_clear_value[0],
																0
															) != 0) {
					ch_StartMovement(
						hostage->entity_id.s32,
						home_target_and_clear_value[2],
						home_target_and_clear_value[0],
						0,
						0,
						"L\xf6segeld"
					);
				}
				cm_BeginPacketFieldDelta((char*) building_or_hostage_action, *(int*) (building_or_hostage_action + 1));
				cm_AppendPacketFieldValue(4, 1, 0x69, (action + 0xb4));
				cm_RequestChangeAttribute();
				payer_entry_or_id = (int) gm_GetEntityTableEntry((char*) ransom_payer);
				if (payer_entry_or_id != 0) {
					*(int*) (payer_entry_or_id + 0x20) += ((HE_ACTION_RECORD*) action)->f_b4.s32;
				}
				*(int*) (building_or_hostage_action + 0x4d) += ((HE_ACTION_RECORD*) action)->f_b4.s32;
				((HE_ACTION_RECORD*) action)->action_state = 3;
				return;
			}
			io_FormatTextBuffer(notice_text, 0x19d5, hostage->entity_index.u16);
			payer_entry_or_id = ransom_payer->entity_id.s32;
			he_PostEntityMessage(payer_entry_or_id, payer_entry_or_id, (void*) notice_text, 0, 0x5fb, 0);
			he_FreeAction(action);
			return;
		case 3:
			building_or_hostage_action = (int) he_StartHandlungSearch(1, 0, 0x3d);
			if (building_or_hostage_action != 0) {
				while (*(int*) (building_or_hostage_action + 0xac) != ((HE_ACTION_RECORD*) action)->f_ac.s32) {
					building_or_hostage_action = (int) he_fn_Handlung();
					if (building_or_hostage_action != 0) {
						continue;
					}
					he_FreeAction(action);
					return;
				}
				((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
			}
			break;
		case -2:
		case -1:
			break;
		default:
			return;
		}
	}
	he_FreeAction(action);
}
#undef LOESEGELD_PAY_ACTION

/* --- he_RunEinbruch.c --- */

/* Out-parameter block of the einbrecher search helper at 0x55be70. */
typedef struct {
	void* obj;    /* +0x00 */
	float radius; /* +0x04 */
	void* owner;  /* +0x08 */
	void* found;  /* +0x0c */
} SEARCH;

void cm_RequestChangeAttribute(void);
int __ftol(void);
int he_HasNoActiveAction0x62(char*);

/* Slot of the entity table by index. */

/* The callers pass the slot index third and the action last. */

/* Finds a record other than the entity whose 0xac field matches the entity's,
 * flags that entity, then copies the current selection into it. */
/* ADDRESS: GOLD 0x00561c40 */
/* ADDRESS: GOLDDE 0x005619a0 */
/* ADDRESS: GOLDDETL 0x0054ffb0 */
/* ADDRESS: GOLDTL 0x00569f70 */
void he_StartEinbruch(char* action)
{
	pos14_7f4c00* clockPtr;
	char* cur;

	cur = (char*) he_StartHandlungSearch(1, 0, 0x3f);
	if (cur != 0) {
		do {
			if (cur != action && ((HE_ACTION_RECORD*) cur)->f_ac.s32 == *(int*) (action + 0xac)) {
				break;
			}
			cur = (char*) he_fn_Handlung();
		} while (cur != 0);
		if (cur != 0) {
			*(int*) (action + 0x70) = -1;
		}
	}
	clockPtr = (pos14_7f4c00*) (action + 0x52);
	*clockPtr = gm_ClockTimestampNow;
	gm_AddTime(clockPtr, 0, 0, 1);
}

/* Advances the active message of the player object through its states. */
/* ADDRESS: GOLDTL 0x00569ff0 */
/* ADDRESS: GOLDDETL 0x00550030 */
/* ADDRESS: GOLDDE 0x00561a20 */
/* ADDRESS: GOLD 0x00561cc0 */
void he_RunEinbruch(char* aktions_rec)
{
	HE_ACTION_RECORD* aktion = (HE_ACTION_RECORD*) aktions_rec;
	OBJECT_INSTANCE* eingang;
	OBJECT_INSTANCE* versteck;
	ENTITY_SLOT* auftraggeber;
	int einbrecher_zahl;
	OBJECT_INSTANCE* loot_container;
	BUILDING_RECORD* gebaeude;
	BUILDING_RECORD* lager;
	ENTITY_SLOT* besitzer;
	ENTITY_SLOT* einbrecher;
	int* charakter_id_cursor;
	int anzahl;
	char nachricht_buf[0x200];

	eingang = 0;
	versteck = 0;
	auftraggeber = 0;
	einbrecher_zahl = 0;
	loot_container = 0;
	switch (aktion->action_state) {
	case 0:
		gebaeude = gm_StartFilteredEntitySearch(1, 1, aktion->f_ac.s32);
		if (gebaeude == 0) {
			aktion->action_state = -1;
			break;
		}
		charakter_id_cursor = &aktion->first_actor_entity_id;
		for (anzahl = 0; anzahl < 8; anzahl++, charakter_id_cursor++) {
			if (*charakter_id_cursor != -1) {
				einbrecher = gm_LookupEntityRecordById(*charakter_id_cursor);
				if (einbrecher != 0) {
					((void (*)(char*, int, int, int))
						 he_AssignActionSlot)((char*) (gebaeude), 0, einbrecher->entity_index.u16, (int) (aktion));
					cm_SendCancelCharacterActions(*charakter_id_cursor);
					ch_StartMovement(*charakter_id_cursor, gebaeude->entity_id.s32, -1, 0, 1, "Einbruch");
				}
			}
		}
		*(pos14_7f4c00*) (aktions_rec + 0x52) = gm_ClockTimestampNow;
		gm_AddTime(aktions_rec + 0x52, 0, 4, 0);
		aktion->action_state = 1;
		break;
	case 1:
		gebaeude = gm_StartFilteredEntitySearch(1, 1, aktion->f_ac.s32);
		if (gebaeude == 0) {
			aktion->action_state = -1;
			break;
		}
		for (anzahl = 0, charakter_id_cursor = &aktion->first_actor_entity_id; anzahl < 8;
			 anzahl++, charakter_id_cursor++) {
			if (*charakter_id_cursor != -1) {
				einbrecher = gm_LookupEntityRecordById(*charakter_id_cursor);
				if (einbrecher != 0 && einbrecher->character_instance.s32 != 0) {
					if (gm_IsEntityAtBuilding((char*) einbrecher, (char*) gebaeude) == 0) {
						*(pos14_7f4c00*) (aktions_rec + 0x52) = gm_ClockTimestampNow;
						gm_AddTime(aktions_rec + 0x52, 0, 4, 0);
						return;
					}
				}
			}
		}
		*(pos14_7f4c00*) (aktions_rec + 0x52) = gm_ClockTimestampNow;
		gm_AddTime(aktions_rec + 0x52, 0, 0, 1);
		aktion->action_state = 2;
		break;
	case 2:
		gebaeude = gm_StartFilteredEntitySearch(1, 1, aktion->f_ac.s32);
		if (gebaeude != 0) {
			SEARCH patrol_search;
			HE_ACTION_RECORD* patrouille;

			besitzer = ((ENTITY_SLOT*) &(
				(char*) (&spiel_ActorSlots.gm_EntitySlotTable)
			)[(gebaeude->slot_index.u16) * sizeof(ENTITY_SLOT)]);
			patrol_search.obj = gebaeude;
			patrol_search.radius = 5000.0f;
			patrol_search.owner = aktion;
			patrol_search.found = 0;
			if (he_DetectNearbyPatrolAction((struct search*) &patrol_search) != 0) {
				patrouille = *(HE_ACTION_RECORD* volatile*) &patrol_search.found;
				aktion->f_b4.s32 = gm_TryRecordCrime(
					0x17,
					1,
					((ENTITY_SLOT*) &(
						 (char*) (&spiel_ActorSlots.gm_EntitySlotTable)
					 )[(aktion->house) * sizeof(ENTITY_SLOT)])
						->entity_id.s32,
					besitzer->entity_id.s32,
					gebaeude->entity_id.s32
				);
				aktion->f_b8 = patrouille->serial;
				aktion->f_bc = patrouille->f_b0;
				aktion->action_state = 3;
				*(pos14_7f4c00*) (aktions_rec + 0x52) = gm_ClockTimestampNow;
				break;
			}
		}
		aktion->action_state = 5;
		*(pos14_7f4c00*) (aktions_rec + 0x52) = gm_ClockTimestampNow;
		gm_AddTime(aktions_rec + 0x52, 0, 0xf, 0);
		break;
	case 3: {
		HE_ACTION_RECORD* patrouille;
		int* beweis;

		if (aktion->f_b4.s32 != -1 && cm_GetCommandStatus(aktion->f_b4.s32) == 0) {
			break;
		}
		gebaeude = gm_StartFilteredEntitySearch(1, 1, aktion->f_ac.s32);
		patrouille = he_StartHandlungSearch(1, 1, aktion->f_b8);
		if (gebaeude == 0 || patrouille == 0 || patrouille->f_d4 != aktion->serial || aktion->f_b4.s32 == -1) {
			aktion->action_state = -1;
			break;
		}
		besitzer = ((ENTITY_SLOT*) &(
			(char*) (&spiel_ActorSlots.gm_EntitySlotTable)
		)[(patrouille->house) * sizeof(ENTITY_SLOT)]);
		beweis = (int*) cm_GetCommandResult(aktion->f_b4.s32);
		if (besitzer != 0 && beweis != 0) {
			cm_RequestLinkEvidence(*beweis, besitzer->entity_id.s32);
		}
		aktion->action_state = 4;
		gm_AddTime(aktions_rec + 0x52, 0, 0xa, 0);
		break;
	}
	case 4: {
		HE_ACTION_RECORD* patrouille;
		int betrag;

		patrouille = he_StartHandlungSearch(1, 1, aktion->f_b8);
		if (patrouille == 0) {
			aktion->action_state = -1;
			return;
		}
		if (patrouille->f_d4 == aktion->serial) {
			gm_AddTime(aktions_rec + 0x52, 0, 6, 0);
			break;
		}
		gebaeude = gm_StartFilteredEntitySearch(1, 1, aktion->f_ac.s32);
		if (gebaeude != 0) {
			lager = gm_StartFilteredEntitySearch(1, 1, aktion->f_b0);
			if (lager != 0) {
				auftraggeber = gm_LookupEntityRecordById(((ENTITY_SLOT*) &(
															  (char*) (&spiel_ActorSlots.gm_EntitySlotTable)
														  )[(lager->slot_index.u16) * sizeof(ENTITY_SLOT)])
															 ->entity_id.s32);
			}
			besitzer = ((ENTITY_SLOT*) &(
				(char*) (&spiel_ActorSlots.gm_EntitySlotTable)
			)[(patrouille->house) * sizeof(ENTITY_SLOT)]);
			if (besitzer != 0 && auftraggeber != 0) {
				betrag = gm_ConvertUnitsToAmount(gm_RandomMod(0xc8) + 0x226, gm_ActiveTownIndex);
				io_FormatTextBuffer(nachricht_buf, 0x19ea, gebaeude, betrag, besitzer->entity_index.u16);
				he_PostEntityMessage(
					auftraggeber->entity_id.s32,
					auftraggeber->entity_id.s32,
					nachricht_buf,
					1,
					0x5f0,
					"_NACHRICHTEN_HS_76"
				);
				io_FormatTextBuffer(nachricht_buf, 0x19eb, gebaeude, betrag);
				he_PostEntityMessage(
					besitzer->entity_id.s32,
					besitzer->entity_id.s32,
					nachricht_buf,
					1,
					0x5f0,
					"_NACHRICHTEN_HS_77"
				);
				cm_RequestTransferCurrencyNoKill(
					besitzer->entity_id.s32,
					auftraggeber->entity_id.s32,
					gm_ActiveTownIndex,
					betrag
				);
			}
			lager = gm_StartFilteredEntitySearch(1, 1, aktion->f_bc);
			if (lager != 0) {
				cm_BeginPacketFieldDelta((char*) lager, lager->entity_id.s32);
				cm_AppendPacketFieldValue(4, 1, 0x65, &betrag);
				cm_RequestChangeAttribute();
			}
		}
		charakter_id_cursor = &aktion->first_actor_entity_id;
		for (anzahl = 0; anzahl < 8; anzahl++, charakter_id_cursor++) {
			if (*charakter_id_cursor != -1) {
				einbrecher = gm_LookupEntityRecordById(*charakter_id_cursor);
				if (einbrecher != 0) {
					gm_ApplyEntityHealthDelta(einbrecher->entity_index.s16, -100 - gm_RandomMod(0x64));
				}
			}
		}
		lager = gm_StartFilteredEntitySearch(1, 1, aktion->f_b0);
		if (lager != 0) {
			eingang = gm_SetupEntityQuery((char*) lager);
			charakter_id_cursor = &aktion->first_actor_entity_id;
			for (anzahl = 0; anzahl < 8; anzahl++, charakter_id_cursor++) {
				if (*charakter_id_cursor != -1) {
					cm_SendCancelCharacterActions(*charakter_id_cursor);
					ch_StartMovement(
						*charakter_id_cursor,
						lager->entity_id.s32,
						eingang->entity_id.s32,
						0,
						0,
						"Entdeckt"
					);
				}
			}
		}
		aktion->action_state = -1;
		break;
	}
	case 5: {
		int beute;
		BUILDING_RECORD* tatort;
		float chance;

		tatort = gm_StartFilteredEntitySearch(1, 1, aktion->f_ac.s32);
		lager = gm_StartFilteredEntitySearch(1, 1, aktion->f_b0);
		if (lager != 0) {
			auftraggeber = gm_LookupEntityRecordById(((ENTITY_SLOT*) &(
														  (char*) (&spiel_ActorSlots.gm_EntitySlotTable)
													  )[(lager->slot_index.u16) * sizeof(ENTITY_SLOT)])
														 ->entity_id.s32);
		}
		if (tatort == 0 || auftraggeber == 0) {
			aktion->action_state = -1;
			break;
		}
		besitzer = ((ENTITY_SLOT*) &(
			(char*) (&spiel_ActorSlots.gm_EntitySlotTable)
		)[(tatort->slot_index.u16) * sizeof(ENTITY_SLOT)]);
		if (besitzer == 0) {
			aktion->action_state = -1;
			break;
		}
		if (lager != 0) {
			eingang = gm_SetupEntityQuery((char*) lager);
			versteck = gm_QueryEntities(lager->object_list_head.s32, 2, 6, 0, 0x116);
			charakter_id_cursor = &aktion->first_actor_entity_id;
			for (anzahl = 0; anzahl < 8; anzahl++) {
				if (*charakter_id_cursor == -1) {
					charakter_id_cursor++;
					continue;
				}
				einbrecher = gm_LookupEntityRecordById(*charakter_id_cursor);
				if (einbrecher != 0) {
					cm_SendCancelCharacterActions(*charakter_id_cursor);
					ch_StartMovement(
						*charakter_id_cursor,
						lager->entity_id.s32,
						eingang->entity_id.s32,
						0,
						0,
						"Einbruch"
					);
					einbrecher_zahl++;
					gm_GetScaledEntitySkill((char*) einbrecher, 2);
					((void (*)(char*, int, int, int))
						 he_AssignActionSlot)((char*) (lager), 0, einbrecher->entity_index.u16, (int) (0));
				}
				charakter_id_cursor++;
			}
			loot_container = gm_QueryEntities(lager->object_list_head.s32, 1, 0, 0xca);
			while (loot_container != 0) {
				if (*(int*) ((char*) loot_container + 0x2a) == tatort->entity_id.s32) {
					break;
				}
				loot_container = gm_NextEntityQueryMatch();
			}
			if (loot_container != 0) {
				chance = loot_container->f_37 * 0.01;
			}
			else {
				chance = 0.0f;
			}
			if (0.001f > chance) {
				chance = 0.001f;
			}
			{
				float schutz;

				besitzer = ((ENTITY_SLOT*) &(
					(char*) (&spiel_ActorSlots.gm_EntitySlotTable)
				)[(tatort->slot_index.u16) * sizeof(ENTITY_SLOT)]);
				schutz = gm_GetBuildingTechEffect((char*) tatort, 7, 1) * 0.01f;
				beute = gm_RandomFloat01() < (chance = chance - schutz * 0.35);
			}
		}
		else {
			beute = 0;
		}
		if (he_HasNoActiveAction0x62((char*) tatort) == 0) {
			beute = 0;
		}
		gm_TryRecordCrime(
			0x17,
			1,
			((ENTITY_SLOT*) &(
				 (char*) (&spiel_ActorSlots.gm_EntitySlotTable)
			 )[(lager->slot_index.u16) * sizeof(ENTITY_SLOT)])
				->entity_id.s32,
			besitzer->entity_id.s32,
			tatort->entity_id.s32
		);
		if (beute != 0) {
			char beute_summe_buf[0x400] = "";
			char beute_zeile_buf[0x100];
			OBJECT_INSTANCE* truhe;
			OBJECT_INSTANCE* ware;
			ENTITY_TABLE_ENTRY* tabelle;
			int wert[4];

			tatort = gm_StartFilteredEntitySearch(1, 1, aktion->f_ac.s32);
			truhe = gm_QueryEntities(tatort->object_list_head.s32, 2, 6, 0, 0x2a);
			gm_EvalEntityInventoryValue((char*) tatort, wert);
			beute = wert[0];
			beute = (gm_RandomMod(0x32) * 0.001f + 1.0) * beute;
			beute = (gm_GetBuildingTechEffect((char*) lager, 1, 1) * 0.0025f + 1.0f) * beute;
			beute = beute < 0 ? 0 : beute;
			io_FormatTextBuffer(beute_zeile_buf, (int) "$Z%T$A", beute);
			strcat(beute_summe_buf, beute_zeile_buf);
			cm_RequestTransferCurrencyNoKill(
				auftraggeber->entity_id.s32,
				besitzer->entity_id.s32,
				gm_ActiveTownIndex,
				beute
			);
			cm_BeginPacketFieldDelta((char*) lager, lager->entity_id.s32);
			cm_AppendPacketFieldValue(4, 1, 0x69, &beute);
			cm_RequestChangeAttribute();
			if (truhe != 0) {
				if (versteck != 0) {
					ware = gm_QueryEntities(truhe->children, 1, 5);
					while (ware != 0) {
						int menge;

						if (gm_RandomMod(0x64) <= 0x32 || ware->type.u16 == 0x1c7 || ware->type.u16 == 0x1c4 ||
							ware->type.u16 == 0x1c5 || ware->type.u16 == 0x1c6 || ware->type.u16 == 0x2af ||
							ware->type.u16 == 0x2b0 || ware->type.u16 == 0x1c1 || ware->type.u16 == 0x1c2 ||
							ware->type.u16 == 0x1c3) {
							ware = gm_NextEntityQueryMatch();
							continue;
						}
						menge = gm_GetMsgField((char*) truhe, (char*) ware) * (einbrecher_zahl * 0.1);
						if (menge < 1) {
							menge = 1;
						}
						sprintf(
							beute_zeile_buf,
							"%i %s$A",
							menge,
							*(char**) (ware->type.u16 * 8 + (int) &txt_TextTable.txt_TextEntries[TXT_OBJEKT_NAMES])
						);
						strcat(beute_summe_buf, beute_zeile_buf);
						cm_SendSellObjekt(
							versteck->entity_id.s32,
							truhe->entity_id.s32,
							ware->type.u16,
							menge,
							gm_ActiveTownIndex,
							0
						);
						beute = gm_GetSeasonPrice(ware->type.u16, gm_ActiveTownIndex) * menge + beute;
						ware = gm_NextEntityQueryMatch();
					}
				}
				else {
					strcpy(beute_summe_buf, *(char**) (((int) txt_TextTable.txt_TextEntries + 0x67b0)));
				}
			}
			tabelle = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) auftraggeber);
			if (tabelle != 0) {
				tabelle->f_14 += beute;
			}
			lager->round_activity_value += beute;
			if (auftraggeber->entity_state.c == 6 || auftraggeber->entity_state.c == 7) {
				io_FormatTextBuffer(nachricht_buf, 0x19e6, 0x19c1, besitzer->entity_index.u16, tatort);
				strcat(nachricht_buf, beute_summe_buf);
				he_MessageBoxQuickjump(
					auftraggeber->entity_id.s32,
					auftraggeber->entity_id.s32,
					nachricht_buf,
					1,
					0x5f0,
					tatort->entity_id.s32,
					-1,
					0,
					"_NACHRICHTEN_HS_74"
				);
			}
			if (besitzer->entity_state.c == 6 || besitzer->entity_state.c == 7) {
				io_FormatTextBuffer(nachricht_buf, 0x19e8, tatort, beute);
				he_MessageBoxQuickjump(
					besitzer->entity_id.s32,
					besitzer->entity_id.s32,
					nachricht_buf,
					0,
					0x5f0,
					tatort->entity_id.s32,
					-1,
					0,
					"_NACHRICHTEN_HS_27"
				);
			}
		}
		else {
			tatort = gm_StartFilteredEntitySearch(1, 1, aktion->f_ac.s32);
			if (tatort != 0) {
				if (auftraggeber->entity_state.c == 6 || auftraggeber->entity_state.c == 7) {
					io_FormatTextBuffer(nachricht_buf, 0x19e7, besitzer->entity_index.u16, tatort, 0x19c1);
					he_MessageBoxQuickjump(
						auftraggeber->entity_id.s32,
						auftraggeber->entity_id.s32,
						nachricht_buf,
						1,
						0x5f0,
						tatort->entity_id.s32,
						-1,
						0,
						"_NACHRICHTEN_HS_75"
					);
				}
				if (besitzer->entity_state.c == 6 || besitzer->entity_state.c == 7) {
					io_FormatTextBuffer(nachricht_buf, 0x19e9, tatort);
					he_MessageBoxQuickjump(
						besitzer->entity_id.s32,
						besitzer->entity_id.s32,
						nachricht_buf,
						1,
						0x5f0,
						tatort->entity_id.s32,
						-1,
						0,
						0
					);
				}
			}
		}
		if (loot_container != 0) {
			lager = gm_StartFilteredEntitySearch(1, 1, aktion->f_b0);
			if (lager != 0) {
				cm_SendRemoveLinkedObject(lager->entity_id.s32, -1, loot_container->entity_id.s32);
			}
		}
		he_FreeAction(aktions_rec);
		break;
	}
	case -2:
	case -1:
		lager = gm_StartFilteredEntitySearch(1, 1, aktion->f_b0);
		if (lager != 0) {
			eingang = gm_SetupEntityQuery((char*) lager);
		}
		charakter_id_cursor = &aktion->first_actor_entity_id;
		for (anzahl = 0; anzahl < 8; anzahl++, charakter_id_cursor++) {
			if (*charakter_id_cursor != -1) {
				einbrecher = gm_LookupEntityRecordById(*charakter_id_cursor);
				if (einbrecher != 0) {
					cm_SendCancelCharacterActions(*charakter_id_cursor);
					if (lager != 0 && eingang != 0) {
						ch_StartMovement(
							*charakter_id_cursor,
							lager->entity_id.s32,
							eingang->entity_id.s32,
							0,
							0,
							"Einbruch"
						);
					}
					else {
						ch_StartMovement(*charakter_id_cursor, -1, -1, 0, 0, "Einbruch");
					}
					((void (*)(char*, int, int, int))
						 he_AssignActionSlot)((char*) (0), 0, einbrecher->entity_index.u16, (int) (0));
				}
			}
		}
		he_FreeAction(aktions_rec);
		break;
	}
}

/* --- he_InitGebSpionage.c --- */

#if !defined(REBREW_GOLDDE)
/* ADDRESS: GOLDTL 0x0056aeb0 */
/* ADDRESS: GOLD 0x00562b80 */
void he_InitGebSpionage(char* action)
{
	*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 0, 1);
}
#endif

/* --- he_RunGebSpionage.c --- */
#pragma pack(1)
/* message record handed to cm_RequestAllocWarEvent */
typedef struct {
	pos14_7f4c00 stamp; /* +0x00 */
	int f0e;            /* +0x0e */
	int f12;            /* +0x12 */
	int f16;            /* +0x16 */
	char f1a;           /* +0x1a */
	char f1b;           /* +0x1b */
} Msg56;
/* SIZE 0x1c */
#pragma pack()

extern int gm_CalcPersonWealth(unsigned short raw_idx);
extern void cm_RequestAllocWarEvent(char*, char*);

/* ADDRESS: GOLDTL 0x0056aef0 */
/* ADDRESS: GOLDDETL 0x00550ef0 */
/* ADDRESS: GOLD 0x00562bc0 */
/* ADDRESS: GOLDDE 0x005628e0 */
void he_RunGebSpionage(char* action)
{
	char* e;
	char* q;
	char* h;
	BUILDING_RECORD* h2;
	ENTITY_SLOT* r;
	ENTITY_SLOT* ent;
	char* u;
	int n;
	int v;
	int t;
	int k;
	int i;
	double d;
	float x;
	float amount;
	Msg56 m;
	char buf[0x400];

	q = 0;
	u = 0;
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		h = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (h == 0) {
			((HE_ACTION_RECORD*) action)->action_state = -1;
			return;
		}
		for (n = 0; n < 8; n++) {
			e = gm_LookupEntityRecordById(((int*) (action + 0x8c))[n]);
			if (e != 0) {
				cm_SendCancelCharacterActions(*(int*) (e + 4));
				ch_StartMovement(*(int*) (e + 4), ((BUILDING_RECORD*) h)->entity_id.s32, -1, 0, 1, "GebSpionage");
				((void (*)(char*, char*, unsigned int, char*)) he_AssignActionSlot)(h, 0, *(unsigned short*) e, action);
			}
		}
		*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 0xa, 0);
		((HE_ACTION_RECORD*) action)->action_state = 1;
		return;

	case 1:
		v = 1;
		h = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (h == 0) {
			((HE_ACTION_RECORD*) action)->action_state = -1;
			return;
		}
		for (n = 0; n < 8; n++) {
			e = gm_LookupEntityRecordById(((int*) (action + 0x8c))[n]);
			if (e != 0 && *(int*) (e + 0x184) != 0) {
				if (gm_IsEntityAtBuilding(e, h) == 0) {
					e = *(char**) (e + 0x184);
					if (*(int*) (e + 0x128) != 0) {
						v = 0;
					}
				}
			}
		}
		if (v != 0) {
			t = 0;
			k = 0;
			for (n = 0; n < 8; n++) {
				e = gm_LookupEntityRecordById(((int*) (action + 0x8c))[n]);
				if (e != 0) {
					t += gm_GetScaledEntitySkill(e, 2);
					k++;
				}
			}
			if (k == 0) {
				he_FreeAction((void*) action);
				return;
			}
			t = t / k;
			d = (1.0 > (double) t) ? 1.0 : (double) t;
			h = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
			if (h == 0) {
				((HE_ACTION_RECORD*) action)->action_state = -1;
				return;
			}
			v = gm_GetBuildingProtLevel((unsigned char*) h);
			x = (v * 120.0);
			x = x * (252.0f / (int) d) / k;
			if (2880.0f < x) {
				x = 2880.0f;
			}
			*(pos14_7f4c00*) (action + 0x44) = gm_ClockTimestampNow;
			*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, x, 0);
			((HE_ACTION_RECORD*) action)->action_state = 2;
			return;
		}
		*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 5, 0);
		return;

	case 2:
		h = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b0);
		if (h == 0) {
			((HE_ACTION_RECORD*) action)->action_state = -1;
			return;
		}
		ent = (ENTITY_SLOT*) gm_LookupEntityRecordById(
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((BUILDING_RECORD*) h)->slot_index.u16]
				.entity_id
		);
		q = (char*) gm_SetupEntityQuery((unsigned char*) h);
		t = 0;
		k = 0;
		for (n = 0; n < 8; n++) {
			e = gm_LookupEntityRecordById(((int*) (action + 0x8c))[n]);
			if (e != 0) {
				t += gm_GetScaledEntitySkill(e, 2);
				u = e;
				cm_SendCancelCharacterActions(((int*) (action + 0x8c))[n]);
				ch_StartMovement(
					((int*) (action + 0x8c))[n],
					((BUILDING_RECORD*) h)->entity_id.s32,
					*(int*) (q + 2),
					0,
					0,
					"GebSpionage"
				);
				((void (*)(char*, char*, unsigned int, char*)) he_AssignActionSlot)(h, 0, *(unsigned short*) e, 0);
				k++;
			}
		}
		if (k == 0) {
			he_FreeAction((void*) action);
			return;
		}
		t = t / k;
		t = ((42.0f > t) ? 42.0f : t);
		h2 = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (h2 == 0) {
			((HE_ACTION_RECORD*) action)->action_state = -1;
			return;
		}
		h2 = (BUILDING_RECORD*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) +
								 ((char*) h2 - ((char*) spiel_ActorSlots.gm_EntitySlotTable)));
		r = (ENTITY_SLOT*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[h2->slot_index.u16];
		q = (char*) gm_QueryEntities(h2->object_list_head.s32, 2, 6, 0, 0x2a);
		i = gm_CalcPersonWealth(r->entity_index.u16);
		if (i >= 1600000) {
			i = 1600000;
		}
		m.f12 = (i * 0.1);
		v = 0;
		if (q != 0) {
			e = (char*) gm_QueryEntities(*(int*) (q + 0x14), 1, 5);
			while (e != 0) {
				amount = gm_GetMsgField(q, e);
				amount = gm_GetSeasonPrice(*(unsigned short*) e, gm_ActiveTownIndex) * amount;
				v = (amount + v);
				e = gm_NextEntityQueryMatch();
			}
		}
		amount = (float) k * t * 0.25f;
		k = (amount / gm_GetBuildingProtLevel((unsigned char*) h2));
		k = k + (gm_RandomMod(4) & 0xffff) - 2;
		if (k > 100) {
			k = 100;
		}
		else if (k < 2) {
			k = 2;
		}
		*(int*) &m.stamp = *(int*) &gm_ClockTimestampNow;
		m.stamp.b = gm_ClockTimestampNow.b;
		m.stamp.c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		m.stamp.d = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		m.f0e = h2->entity_id.s32;
		m.f16 = v;
		m.f1a = gm_GetBuildingTechEffect((unsigned char*) h2, 7, 1);
		m.f1b = k;
		cm_RequestAllocWarEvent(h, (char*) &m);
		if (ent->entity_state.c == 6 || ent->entity_state.c == 7) {
			e = gm_FindBuildingOwner((int) h);
			if (u != 0) {
				if (e == 0 || (e[0x1b4] & 1) == 0) {
					io_FormatTextBuffer(buf, 0x19f8, *(unsigned short*) u, r->entity_index.u16, h2);
					i = (int) gm_FindBuildingPrimarySlot((unsigned char*) h);
					he_MessageBoxQuickjump(
						ent->entity_id.s32,
						ent->entity_id.s32,
						buf,
						1,
						0x5f0,
						((HE_ACTION_RECORD*) action)->f_b0,
						*(int*) ((char*) i + 2),
						0,
						"_NACHRICHTEN_HS_78"
					);
				}
			}
		}
		he_FreeAction((void*) action);
		return;

	case -2:
	case -1:
		h = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b0);
		if (h != 0) {
			q = (char*) gm_SetupEntityQuery((unsigned char*) h);
		}
		for (n = 0; n < 8; n++) {
			e = gm_LookupEntityRecordById(((int*) (action + 0x8c))[n]);
			if (e != 0) {
				cm_SendCancelCharacterActions(((int*) (action + 0x8c))[n]);
				if (h != 0) {
					ch_StartMovement(
						((int*) (action + 0x8c))[n],
						((BUILDING_RECORD*) h)->entity_id.s32,
						*(int*) (q + 2),
						0,
						0,
						"GebSpionage"
					);
				}
				he_AssignActionSlot(0, 0, *(unsigned short*) e, 0);
			}
		}
		he_FreeAction((void*) action);
		return;
	}
}

/* --- he_StartUeberfall.c --- */

/* ADDRESS: GOLD 0x00563350 */
/* ADDRESS: GOLDTL 0x0056b680 */
/* ADDRESS: GOLDDETL 0x00551680 */
/* ADDRESS: GOLDDE 0x00563070 */
void he_StartUeberfall(char* o)
{
	pos14_7f4c00* p;

	p = (pos14_7f4c00*) (o + 0x52);
	*p = gm_ClockTimestampNow;
	*(pos14_7f4c00*) (o + 0xcc) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (o + 0xcc), 0x30, 0, 0);
	gm_AddTime(p, 0, 0, 1);
}

/* --- he_RunUeberfall.c --- */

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
} Stats;

typedef union {
	Stats stats;
	unsigned char msg[0x114];
} MsgBuf;

extern unsigned short gm_LocalPlayerSlot;
extern int gm_AllEntitiesControllable;
extern int d3_CurrentContextIndex;

extern void* cut_FindCutscene(int, int);
extern int CompareVector3WithinTolerance(float*, float*, float);
/* ADDRESS: GOLDTL 0x0056b700 */
/* ADDRESS: GOLDDETL 0x00551700 */
/* ADDRESS: GOLD 0x005633d0 */
/* ADDRESS: GOLDDE 0x005630f0 */
void he_RunUeberfall(char* obj)
{
	char* door;
	int i;
	int prev;
	int count;
	char* list[4];
	int saved;
	int nearby;
	pos14_7f4c00 pos;
	MsgBuf buf;
	char* sel[3];
	ENTITY_SLOT* rec;
	BUILDING_RECORD* slot;
	char* cur;
	char* iter;
	char* ent;
	int code;
	int limit;
	int r;
	int tier;

	code = ((HE_ACTION_RECORD*) obj)->pending_command_id;
	if (code != -1 && !cm_GetCommandStatus(code)) {
		return;
	}
	((HE_ACTION_RECORD*) obj)->pending_command_id = -1;
	switch (((HE_ACTION_RECORD*) obj)->action_state) {
	case 0:
		if (((HE_ACTION_RECORD*) obj)->flags.u8 & 2) {
			count = 0;
			iter = obj + 0x8c;
			((HE_ACTION_RECORD*) obj)->f_e4 = 0;
			for (i = 8; i != 0; i--) {
				if (*(int*) iter != -1) {
					rec = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) iter);
					if (rec != 0) {
						he_AssignActionSlot(0, 0, rec->entity_index.u16, obj);
						ch_StartMovement(
							*(int*) iter,
							-1,
							-1,
							obj + 0xac,
							1,
							"\xdc"
							"berfall"
						);
						((HE_ACTION_RECORD*) obj)->f_e4 += rec->slot_name.u8[2];
						count++;
					}
				}
				iter += 4;
			}
			if (count != 0) {
				*(unsigned int*) (obj + 0xe4) /= count;
			}
			else {
				((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(-1, obj);
				((HE_ACTION_RECORD*) obj)->f_e4 = 0;
				return;
			}
		}
		*(pos14_7f4c00*) (obj + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((pos14_7f4c00*) (obj + 0x52), 0, 0x1e, 0);
		((HE_ACTION_RECORD*) obj)->action_state = ((HE_ACTION_RECORD*) obj)->action_state + 1;
		return;
	case 1:
		goto check_raid_proximity;
	case 2:
		if (!cm_GetCommandStatus(((HE_ACTION_RECORD*) obj)->f_dc.s32)) {
			return;
		}
		cur = cm_GetCommandResult(((HE_ACTION_RECORD*) obj)->f_dc.s32);
		if (cur == 0) {
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(1, obj);
			return;
		}
		((HE_ACTION_RECORD*) obj)->f_e0 = *(int*) cur;
		*(pos14_7f4c00*) (obj + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((pos14_7f4c00*) (obj + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) obj)->action_state = 3;
		return;
	case 3:
		if (cut_FindCutsceneById(((HE_ACTION_RECORD*) obj)->f_e0)) {
			*(pos14_7f4c00*) (obj + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((pos14_7f4c00*) (obj + 0x52), 0, 5, 0);
			return;
		}
		*(pos14_7f4c00*) (obj + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((pos14_7f4c00*) (obj + 0x52), 0, 0, 1);
		((HE_ACTION_RECORD*) obj)->action_state = -1;
		return;
	case -2:
	case -1:
		if (((HE_ACTION_RECORD*) obj)->flags.u8 & 2) {
			ent = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) obj)->f_10);
			iter = obj + 0x8c;
			for (i = 8; i != 0; i--) {
				if (*(int*) iter != -1) {
					rec = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) iter);
					if (rec != 0) {
						if (ent != 0) {
							ch_StartMovement(
								rec->entity_id.s32,
								*(int*) (ent + 1),
								-1,
								0,
								0,
								"\xdc"
								"berfall"
							);
						}
						he_AssignActionSlot(0, 0, rec->entity_index.u16, 0);
					}
				}
				iter += 4;
			}
		}
		he_FreeAction(obj);
		return;
	default:
		return;
	}
check_raid_proximity:
	if (((HE_ACTION_RECORD*) obj)->flags.u8 & 2) {
		nearby = 1;
		list[0] = 0;
		list[1] = 0;
		list[2] = 0;
		count = 0;
		prev = -1;
		saved = d3_CurrentContextIndex;
		d3_SelectSceneContext(0, 1);
		door = d3_FindSceneObject(0, 0x100, 0, obj + 0xac);
		if (door != 0) {
			d3_TransformPoint(door, (float*) (door + 0x4c), (float*) &pos);
		}
		i = 0;
		iter = obj + 0x8c;
	loop_nearby:
		if (*(int*) iter != -1) {
			cur = gm_LookupEntityRecordById(*(int*) iter);
			if (cur != 0) {
				if (!CompareVector3WithinTolerance(
						(float*) (*(int*) (*(int*) (cur + 0x184) + 0x34) + 0x4c),
						(float*) &pos,
						25000.0f
					)) {
					nearby = 0;
					goto nearby_done;
				}
			}
		}
		i++;
		iter += 4;
		if (i < 8) {
			goto loop_nearby;
		}
	nearby_done:
		he_CharacterBehavior(obj, (int) &pos);
		list[3] = he_StartHandlungSearch(1, 0, 0x51);
		ent = he_StartHandlungSearch(1, 0, 0xf);
		{
			while (nearby && door != 0 && ent != 0 && count < 3) {
				if (ent[0xf0] == 0 && *(unsigned short*) (ent + 8) != ((HE_ACTION_RECORD*) obj)->house &&
					(prev == -1 ||
					 prev == *(int*) ((unsigned int) *(unsigned short*) (ent + 8) * 0x21c +
									  (unsigned long) &((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)[0]))) {
					r = 0;
					cur = gm_FindRecordById(*(int*) (ent + 0xac));
					if (cur == 0) {
						goto next;
					}
					iter = *(char**) (cur + 0x3b);
					if (CompareVector3WithinTolerance(
							(float*) (*(char**) (iter + 0x34) + 0x4c),
							(float*) &pos,
							1500.0f
						)) {
						r = 1;
					}
					gm_CalcEntityInventoryStats(cur, &buf.stats);
					code = buf.stats.total_value;
					if (code <= 0) {
						goto next;
					}
					if ((int) ((float) *(unsigned int*) (obj + 0xe4) * 0.023809524f) == 0 && code > 100 && code < 500) {
						goto accept;
					}
					tier = (int) ((float) *(unsigned int*) (obj + 0xe4) * 0.023809524f);
					if (tier == 1) {
						if (code <= 200) {
							goto check_r;
						}
						if (code >= 750) {
							goto check_r;
						}
						goto accept;
					}
					if (tier == 2) {
						if (code <= 300) {
							goto check_r;
						}
						if (code >= 1000) {
							goto check_r;
						}
						goto accept;
					}
					if (tier == 3) {
						if (code <= 500) {
							goto check_r;
						}
						if (code >= 1500) {
							goto check_r;
						}
						goto accept;
					}
					if (tier == 4) {
						if (code <= 600) {
							goto check_r;
						}
						if (code >= 1750) {
							goto check_r;
						}
						goto accept;
					}
					if (tier == 5 && code > 700) {
						goto accept;
					}
				check_r:
					if (!r) {
						goto next;
					}
				accept:
					sel[count] = ent;
					prev = *(int*) ((unsigned int) *(unsigned short*) (ent + 8) * 0x21c +
									(unsigned long) &((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)[0]);
					ent[0xf0] = 1;
					list[count] = gm_QueryEntities(0, 2, 7, 1, *(int*) (ent + 0xac));
					count++;
				}
			next:
				ent = he_fn_Handlung();
			}
		}
		limit = list[3] != 0 ? 0x1e : 0x50;
		if (gm_AllEntitiesControllable) {
			limit = 0;
		}
		d3_SelectSceneContext(saved, 1);
		if (count != 0 && cut_FindCutscene(3, -1) == 0 && (gm_RandomMod(100) & 0xffff) > limit) {
			slot = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) obj)->f_10);
			if (slot != 0) {
				memset(buf.msg, 0, sizeof(buf.msg));
				buf.msg[8] = 3;
				buf.msg[0x26] = 0xa2;
				*(int*) (buf.msg + 0x14) = -1;
				*(int*) (buf.msg + 0xc) =
					*(int*) ((unsigned int) gm_LocalPlayerSlot * 0x21c +
							 (unsigned long) &((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)[0]);
				buf.msg[0x30] = 2;
				*(int*) (buf.msg + 0x34) =
					*(int*) ((unsigned int) slot->slot_index.u16 * 0x21c +
							 (unsigned long) &((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)[0]);
				*(int*) (buf.msg + 0x38) = prev;
				buf.msg[0x7c] = 1;
				if (door != 0 && strstr(door, "STADT") != 0) {
					buf.msg[0x7c] |= 8;
				}
				for (i = 0; i < 0x10; i++) {
					*(int*) (buf.msg + 0xc0 + i * 4) = -1;
					*(int*) (buf.msg + 0x80 + i * 4) = -1;
				}
				for (i = 0; i < 3; i++) {
					if (list[i] != 0) {
						*(int*) (buf.msg + 0x100 + i * 4) = *(int*) (list[i] + 2);
					}
					else {
						*(int*) (buf.msg + 0x100 + i * 4) = -1;
					}
				}
				for (i = 0; i < count; i++) {
					if (*(char*) (list[i] + 0x28) == 2 && count == 1) {
						gm_EquipDuelist((char*) buf.msg, *(char*) (list[i] + 0x28));
						gm_EquipDuelist((char*) buf.msg, 1);
					}
					else {
						gm_EquipDuelist((char*) buf.msg, *(char*) (list[i] + 0x28));
					}
				}
				*(int*) (buf.msg + 0x10c) = slot->entity_id.s32;
				memcpy(buf.msg + 0xc0, obj + 0x8c, 0x20);
				*(pos14_7f4c00*) (buf.msg + 0x18) = gm_ClockTimestampNow;
				gm_AddTime((pos14_7f4c00*) (buf.msg + 0x18), 0, 0xf, 0);
				((HE_ACTION_RECORD*) obj)->f_dc.s32 = cm_EnqueueStagedPacket((char*) buf.msg);
				*(pos14_7f4c00*) (obj + 0x52) = gm_ClockTimestampNow;
				((HE_ACTION_RECORD*) obj)->action_state = 2;
				return;
			}
			he_FreeAction(obj);
			return;
		}
	}
	if (gm_CompareGameTime(&gm_ClockTimestampNow, (pos14_7f4c00*) (obj + 0xcc)) < 0) {
		*(pos14_7f4c00*) (obj + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((pos14_7f4c00*) (obj + 0x52), 0, (gm_RandomMod(5) & 0xffff) + 10, 0);
		return;
	}
	((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(-1, obj);
	return;
}

/* --- he_InitAngriff.c --- */

/* ADDRESS: GOLDDETL 0x00551f90 */
void he_InitAngriff(char* e)
{
	*(pos14_7f4c00*) (e + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 0, 1);
}

#if defined(REBREW_GOLDDE)
/* ADDRESS: GOLDDE 0x00563980 */
void he_InitGebSpionage(char* action)
{
	*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 0, 1);
}
#endif

/* --- he_RunAngriff.c --- */
int cut_GetBuildingCombatType(char* e);
void* memset(void*, int, unsigned int);
/* ADDRESS: GOLDTL 0x0056bfd0 */
/* ADDRESS: GOLDDETL 0x00551fd0 */
/* ADDRESS: GOLD 0x00563c60 */
/* ADDRESS: GOLDDE 0x005639c0 */
void he_RunAngriff(char* ent)
{
#if defined(REBREW_GOLD)
#define gm_ClockTimestampNow ((*(pos14_7f4c00*) &(*(int*) (&gm_ClockTimestampNow))))
#endif
	int entry;
	int count;
	float value;
	float prob;
	int slot;
	int rnd;
	int n;
	char* e2;
	char* target;
	int i;
	int j;
	char* owner;
	char* house;
	unsigned char msg[0x114];
	char text[0x800];
	entry = 0;
	value = 1.0f;
	switch (((HE_ACTION_RECORD*) ent)->action_state) {
	case 0:
		e2 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_ac.s32);
		target = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_b0);
		if (e2 != 0 && target != 0) {
			int* p;
			int k;
			char* u;

			p = (int*) (ent + 0x8c);
			k = 8;
			do {
				if (*p != -1) {
					u = gm_LookupEntityRecordById(*p);
					cm_SendCancelCharacterActions(*p);
					ch_StartMovement(*p, *(int*) (e2 + 1), -1, 0, 0, (char*) ((int) "Angriff"));
					((int (*)(int a, int b, int c, int d))
						 he_AssignActionSlot)((int) e2, 0, *(unsigned short*) u, (int) ent);
				}
				p++;
				k--;
			} while (k != 0);
			*(pos14_7f4c00*) (ent + 0x52) = gm_ClockTimestampNow;

			gm_AddTime(ent + 0x52, 0, 10, 0);
			((HE_ACTION_RECORD*) ent)->action_state = 1;
			return;
		}
		he_FreeAction(ent);
		return;
	case 1:
		for (i = 0; i < 8; i++) {
			j = *(int*) (ent + 0x8c + i * 4);
			if (j != -1) {
				target = gm_LookupEntityRecordById(j);
				if (*(int*) (target + 0x184) != 0 && *(int*) (*(int*) (target + 0x184) + 0x128) != 0) {
					*(pos14_7f4c00*) (ent + 0x52) = gm_ClockTimestampNow;

					gm_AddTime(ent + 0x52, 0, 10, 0);
					return;
				}
			}
		}
		*(pos14_7f4c00*) (ent + 0x52) = gm_ClockTimestampNow;

		gm_AddTime(ent + 0x52, 0, 0, 1);
		((HE_ACTION_RECORD*) ent)->action_state = 2;
		return;
	case 2:
		e2 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_ac.s32);
		if (e2 == 0) {
			((HE_ACTION_RECORD*) ent)->action_state = -1;
			return;
		}
		owner = ((char*) spiel_ActorSlots.gm_EntitySlotTable) + *(unsigned short*) (e2 + 0x27) * 0x21c;
		house =
			((char*) spiel_ActorSlots.gm_EntitySlotTable) + (unsigned short) ((HE_ACTION_RECORD*) ent)->house * 0x21c;
		slot = gm_GetBuildingTechEffect(e2, 5, 1);
		prob = ((double) slot * 0.01 + 1.0);
		target = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_b0);
		count = (int) gm_QueryEntities(*(int*) (target + 0x5d), 1, 0, 0xca);
		while (count != 0) {
			if (*(int*) ((char*) count + 0x2a) == *(int*) (e2 + 1)) {
				value = (float) ((double) (unsigned char) ((char*) count)[0x37] + 100.0) * 0.01;
				break;
			}
			count = (int) gm_NextEntityQueryMatch();
		}
		if (gm_AllEntitiesControllable != 0) {
			value = 10.0f;
		}
		rnd = gm_RandomMod(0x4b) & 0xffff;
		if ((float) rnd + value * 100.0f > prob * 125.0f) {
			memset(msg, 0, 0x114);
			msg[8] = 3;
			msg[0x26] = 0xa2;
			*(int*) (msg + 0x14) = *(int*) (e2 + 1);
			msg[0x30] = 2;
			*(int*) (msg + 0xc) =
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c);
			*(int*) (msg + 0x34) = *(int*) (house + 4);
			*(int*) (msg + 0x38) = *(int*) (owner + 4);
			msg[0x7c] = 2;
			for (i = 0; i < 0x10; i++) {
				*(int*) (msg + 0xc0 + i * 4) = -1;
				*(int*) (msg + 0x80 + i * 4) = -1;
			}
			n = 0;
			for (i = ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x16c);
				 i < ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x16c) + 0x65400;
				 i += 0x21c) {
				if (n >= 6) {
					break;
				}
				if (*(char*) (i - 0x164) != 0 && *(int*) i == (int) e2) {
					*(int*) (msg + 0x80 + n * 4) = *(int*) (i - 0x168);
					n++;
				}
			}
			memset(msg + 0x100, 0xff, 12);
			e2 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_b0);
			*(int*) (msg + 0x10c) = *(int*) (e2 + 1);
			slot = 0;
			for (i = 0; i < 8; i++) {
				if (slot >= 6) {
					break;
				}
				if (*(int*) (ent + 0x8c + i * 4) != -1) {
					*(int*) (msg + 0xc0 + slot * 4) = *(int*) (ent + 0x8c + i * 4);
					slot++;
				}
			}
			if (slot != 0 && n != 0) {
				*(pos14_7f4c00*) (msg + 0x18) = gm_ClockTimestampNow;

				gm_AddTime((char*) msg + 0x18, 0, 0x1e, 0);
				((HE_ACTION_RECORD*) ent)->f_b4.s32 = cm_EnqueueStagedPacket(msg);
				*(pos14_7f4c00*) (ent + 0x52) = gm_ClockTimestampNow;

				gm_AddTime(ent + 0x52, 0, 0, 1);
				((HE_ACTION_RECORD*) ent)->action_state = 3;
				goto tail;
			}
			e2 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_b0);
			target = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_ac.s32);
			j = gm_TransferAndSellAssets(
				target,
				e2,
				(char*) (((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable)) +
						 (unsigned short) ((HE_ACTION_RECORD*) ent)->house * 0x21c),
				(char*) (((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable)) +
						 *(unsigned short*) (target + 0x27) * 0x21c)
			);
			if (e2 != 0) {
				*(int*) (e2 + 0x4d) += j;
			}
			io_FormatTextBuffer(text, 0x1c54, target, j);
			he_MessageBoxQuickjump(
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
						 *(unsigned short*) (target + 0x27) * 0x21c),
				-1,
				text,
				0,
				0x5f0,
				*(int*) (target + 1),
				-1,
				0,
				0
			);
			io_FormatTextBuffer(text, 0x1c55, (int) *(unsigned short*) (target + 0x27), target, j);
			he_MessageBoxQuickjump(
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
						 (unsigned short) ((HE_ACTION_RECORD*) ent)->house * 0x21c),
				-1,
				text,
				0,
				0x5f0,
				*(int*) (target + 1),
				-1,
				0,
				0
			);
			*(pos14_7f4c00*) (ent + 0x52) = gm_ClockTimestampNow;

			gm_AddTime(ent + 0x52, 0, 0, 1);
			((HE_ACTION_RECORD*) ent)->action_state = 5;
		tail:
			if (count != 0) {
				e2 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_b0);
				if (e2 != 0) {
					cm_SendRemoveLinkedObject(*(int*) (e2 + 1), -1, *(int*) ((char*) count + 2));
				}
			}
			return;
		}
		e2 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_b0);
		target = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_ac.s32);
		j = cut_GetBuildingCombatType(e2) + 0x1125;
		io_FormatTextBuffer(text, 0x114b, j, (int) *(unsigned short*) (target + 0x27), target, j);
		he_MessageBoxQuickjump(
			*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + ((HE_ACTION_RECORD*) ent)->house * 0x21c),
			-1,
			text,
			0,
			0x5f0,
			*(int*) (target + 1),
			-1,
			0,
			0
		);
		if (*(unsigned char*) (((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x2) +
							   *(unsigned short*) (target + 0x27) * 0x21c) == 6 ||
			*(unsigned char*) (((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x2) +
							   *(unsigned short*) (target + 0x27) * 0x21c) == 7) {
			io_FormatTextBuffer(text, 0x1c56, target);
			he_MessageBoxQuickjump(
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
						 *(unsigned short*) (target + 0x27) * 0x21c),
				-1,
				text,
				0,
				0x5f0,
				*(int*) (target + 1),
				-1,
				0,
				0
			);
		}
		((HE_ACTION_RECORD*) ent)->action_state = 5;
		return;
	case 3:
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) ent)->f_b4.s32) == 0) {
			return;
		}
		target = (char*) cm_GetCommandResult(((HE_ACTION_RECORD*) ent)->f_b4.s32);
		((HE_ACTION_RECORD*) ent)->f_b8 = *(int*) target;
		*(pos14_7f4c00*) (ent + 0x52) = gm_ClockTimestampNow;

		gm_AddTime(ent + 0x52, 0, 1, 0);
		((HE_ACTION_RECORD*) ent)->action_state = 4;
		return;
	case 4:
		if (cut_FindCutsceneById(((HE_ACTION_RECORD*) ent)->f_b8) != 0) {
			*(pos14_7f4c00*) (ent + 0x52) = gm_ClockTimestampNow;

			gm_AddTime(ent + 0x52, 0, 5, 0);
			return;
		}
		*(pos14_7f4c00*) (ent + 0x52) = gm_ClockTimestampNow;

		gm_AddTime(ent + 0x52, 0, 0, 1);
		((HE_ACTION_RECORD*) ent)->action_state = 5;
		return;
	case -2:
	case -1:
	case 5: {
		char* own;
		int* p;
		int k;
		char* u;

		own = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_b0);
		if (own != 0) {
			entry = (int) gm_SetupEntityQuery(own);
		}
		p = (int*) (ent + 0x8c);
		k = 8;
		do {
			if (*p != -1) {
				u = gm_LookupEntityRecordById(*p);
				if (u != 0) {
					cm_SendCancelCharacterActions(*(int*) (u + 4));
					if (own != 0) {
						ch_StartMovement(
							*(int*) (u + 4),
							*(int*) (own + 1),
							*(int*) ((char*) entry + 2),
							0,
							0,
							(char*) ((int) "Angriff")
						);
					}
					he_AssignActionSlot(0, 0, *(unsigned short*) u, 0);
				}
			}
			p++;
			k--;
		} while (k != 0);
		he_FreeAction(ent);
		return;
	}
	}
	(void) prob;
	(void) rnd;
	(void) i;
#if defined(REBREW_GOLD)
#undef gm_ClockTimestampNow
#endif
}

/* --- he_StartFireEvent.c --- */

char* gm_AddObjekt(void);

/* ADDRESS: GOLDDETL 0x005528f0 */
/* ADDRESS: GOLDDE 0x005642e0 */
void he_StartFireEvent(char* u)
{
	unsigned short n;
	unsigned short m;
	float targetPos[4];
	float sourcePos[4];
	char* list[0x100];
	char* e;
	char* t;
	char* pick;
	int i;

	n = 0;
	m = 1;
	for (e = gm_StartFilteredEntitySearch(1, 6); e != 0; e = gm_FindNextFilteredEntity()) {
		t = (char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) e];
		if (gm_CheckEntityType(e) == 0 && gm_IsWarehouse(e) == 0 && *(char**) (e + 0x61) != 0 &&
			((char) (((BUILDING_PROTOTYPE*) t)->category)) != 3) {
			list[n++] = e;
		}
	}
	for (i = 0; i < 15; i++) {
		((int*) (u + 0xb0))[i] = -1;
	}
	if (*(int*) (u + 0xac) == -1) {
		pick = list[gm_RandomMod(n)];
		*(int*) (u + 0xac) = *(int*) (pick + 1);
	}
	else {
		pick = gm_StartFilteredEntitySearch(1, 1, *(int*) (u + 0xac));
	}
	for (i = 0; i < n && m < 0x10; i++) {
		e = list[i];
		d3_TransformPoint(*(char**) (e + 0x61), (float*) (*(char**) (e + 0x61) + 0x4c), sourcePos);
		d3_TransformPoint(*(char**) (pick + 0x61), (float*) (*(char**) (pick + 0x61) + 0x4c), targetPos);
		if (e != pick && CompareVector3WithinTolerance(sourcePos, targetPos, *(int*) (u + 0xf0)) != 0) {
			((int*) (u + 0xac))[m++] = *(int*) (e + 1);
		}
	}
	*(int*) (u + 0xec) = *(int*) (pick + 1);
	*(pos14_7f4c00*) (u + 0x52) = gm_ClockTimestampNow;
	if (*(unsigned short*) (u + 0x56) > 0x14) {
		*(unsigned short*) (u + 0x56) = gm_RandomMod(10) + 8;
		(*(int*) (u + 0x52))++;
	}
	*(pos14_7f4c00*) (u + 0x52) = gm_ClockTimestampNow;
	if (*(unsigned short*) (u + 0x56) < 7) {
		*(unsigned short*) (u + 0x56) = gm_RandomMod(10) + 8;
	}
}

/* --- he_RunFireEvent.c --- */
/* Native Gold fire-event sound operands at 0x005647b9/0x00564a6d. */

/* ADDRESS: GOLDTL 0x0056caf0 */
/* ADDRESS: GOLDDETL 0x00552af0 */
/* Five-state job machine. State 0 queues the search request, state 1 stores the nearest of the
 * sixteen stored entity ids as the new target, state 2 drops that target and reports the removal,
 * state 3 re-resolves an existing target and copies its clock position. States -2 and -1 share the
 * release body. */
/* ADDRESS: GOLDDE 0x005644e0 */
void he_RunFireEvent(char* action)
{
	int zero;
	float best;
	BUILDING_RECORD* found;
	int i;
	int n;
	float p1[4];
	float p2[4];
	float d;
	float dx;
	float dy;
	float dz;
	char* rec;
	BUILDING_RECORD* cand;
	char* e;
	int hi;

	zero = 0;
	found = (BUILDING_RECORD*) zero;
	best = 1.0e8f;
	n = 0;
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		d3snd_QueueSound(-8, zero, "Brand_Beginn", -1, 100);
		((HE_ACTION_RECORD*) action)->action_state += 1;
		return;
	case 1:
		rec = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ec);
		for (i = 0x10, e = action + 0xac; i != 0; i--, e += 4) {
			if (rec == 0) {
				continue;
			}
			if (*(int*) e == -1) {
				continue;
			}
			if (*(int*) e == *(int*) (rec + 1)) {
				continue;
			}
			cand = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, *(int*) e);
			if (cand == 0) {
				continue;
			}
			d3_TransformPoint((char*) *(int*) (rec + 0x61), (float*) (*(int*) (rec + 0x61) + 0x4c), p1);
			d3_TransformPoint((char*) cand->scene_object.s32, (float*) (cand->scene_object.s32 + 0x4c), p2);
			dx = p1[0] - p2[0];
			dy = p1[1] - p2[1];
			dz = p1[2] - p2[2];
			d = sqrt(dz * dz + dy * dy + dx * dx);
			if (d < best) {
				best = d;
				found = cand;
			}
		}
		if (found != 0) {
			((HE_ACTION_RECORD*) action)->f_ec = found->entity_id.s32;
		}
		else {
			((HE_ACTION_RECORD*) action)->f_ec = -1;
		}
		*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
		((HE_ACTION_RECORD*) action)->action_state += 1;
		return;
	case 2:
		if (((HE_ACTION_RECORD*) action)->f_ec != -1) {
			rec = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ec);
			n = zero;
			if (rec != (char*) zero) {
				e = action + 0xac;
				while (1) {
					if (n >= 0x10) {
						break;
					}
					if (*(int*) e == *(int*) (rec + 1)) {
						struct {
							int f_0;
							char type;
							char pad_5[3];
							int sender;
							int recipient;
							char pad_10[0x18];
							pos14_7f4c00 when; /* +0x028 */
							char mode;         /* +0x036 */
							char pad_37[0x21];
							int target; /* +0x058 */
							int f_5c;
							char pad_60[0x44];
							int f_a4;
							char pad_a8[0x8];
							char f_b0;
							char pad_b1[0x47];
						} m; /* 0xf8 */

						*(int*) e = -1;
						hi = ((HE_ACTION_RECORD*) action)->house;
						m.type = 0x4f;
						m.sender = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + hi * 0x21c);
						hi = *(int*) (rec + 1);
						m.recipient = hi;
						m.when = gm_ClockTimestampNow;
						m.mode = 2;
						m.target = hi;
						m.f_5c = 0x19;
						m.f_b0 = 1;
						m.f_a4 = ((HE_ACTION_RECORD*) action)->serial;
						cm_SendCopyEntityData((char*) &m);
					}
					n++;
					e += 4;
				}
			}
			*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((pos14_7f4c00*) (action + 0x52), zero, 10, zero);
			((HE_ACTION_RECORD*) action)->action_state = 1;
			return;
		}
		((HE_ACTION_RECORD*) action)->action_state += 1;
		return;
	case 3:
		rec = he_StartHandlungSearch(1, zero, 0x4f);
		if (rec != (char*) zero) {
			do {
				if (*(int*) (rec + 0xf8) == ((HE_ACTION_RECORD*) action)->serial) {
					break;
				}
				rec = he_fn_Handlung();
			} while (rec != (char*) zero);
		}
		if (rec == (char*) zero) {
			d3snd_QueueSound(-8, zero, "Brand_Ende", -1, 100);
			he_FreeAction(action);
			return;
		}
		*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((pos14_7f4c00*) (action + 0x52), zero, 10, zero);
		return;
	case -2:
	case -1:
		he_FreeAction(action);
		return;
	}
}

/* --- he_StartHausbrand.c --- */

typedef struct GameTime {
	short parts[7];
} GameTime;

char* gm_FindNearestBuildingByKind(char*, int);

/* ADDRESS: GOLDDETL 0x00552e70 */
/* ADDRESS: GOLDTL 0x0056ce70 */
/* ADDRESS: GOLDDE 0x00564860 */
void he_StartHausbrand(char* obj)
{
	float posA[4];
	float posB[4];
	double x, y, z;
	float distance;
	int i;
	char* entity;
	char* building;
	char* a;
	char* b;

	for (i = 0; i < 16; ++i) {
		((int*) (obj + 0xb8))[i] = -1;
	}
	*(GameTime*) (obj + 0x52) = (*(GameTime*) (&gm_ClockTimestampNow));
	*(GameTime*) (obj + 0x60) = (*(GameTime*) (&gm_ClockTimestampNow));
	obj[0xb4] = 0;

	entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (obj + 0xac));
	if (entity == 0) {
		he_FreeAction(obj);
		return;
	}

	building = gm_FindNearestBuildingByKind(entity, 3);
	if (building != 0) {
		a = *(char**) (entity + 0x61);
		d3_TransformPoint(a, (float*) (a + 0x4c), posA);
		b = *(char**) (building + 0x61);
		d3_TransformPoint(b, (float*) (b + 0x4c), posB);
		x = posA[0] - posB[0];
		y = posA[1] - posB[1];
		z = posA[2] - posB[2];
		distance = (float) sqrt(z * z + y * y + x * x) * 0.001;
	}
	else {
		distance = 1.0f;
	}
	if ((z = distance) > 1.5) {
		z = (float) 1.5;
	}
	z = (float) (z * *(int*) (obj + 0xb0));
	*(int*) (obj + 0x84) = -1;
	*(int*) (obj + 0xb0) = (int) z;
}

/* --- he_RunHausbrand.c --- */
/* Gold scan/time operands and cleanup field verified at 0x00564c50. */
#if defined(REBREW_GOLD)
#define HAUSBRAND_VOICE_FIELD (0x20c)
#else
#define HAUSBRAND_VOICE_FIELD (0x210)
#endif

int gm_CalcWorkMinutesBetween(int*, int*);
int evt_FindScriptByName(char*);
void d3snd_StopSourceVoiceSafe(int);
int d3snd_AttachSoundSource(int, int, int, float);
void d3snd_PlaySource(int, int, int, int);
char* evt_LoadGfxScript(char*);
char* gm_FindNearestBuildingByKind(char*, int);
void cm_RequestChangePlayerHe(int, int, int);

/* Gold native pushes name these existing string views and lookup callee. */

/* ADDRESS: GOLDTL 0x0056cfc0 */
/* ADDRESS: GOLDDETL 0x00552fc0 */
/* ADDRESS: GOLDDE 0x005649b0 */
void he_RunHausbrand(char* action)
{
	BUILDING_RECORD* e;
	char* r;
	char* m;
	char* h;
	int* p;
	int* q;
	int i;
	int n;
	int d;
	float f;
	char slot_state;

	if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) && (n = ((HE_ACTION_RECORD*) action)->pending_command_id) != -1) {
		if (!cm_GetCommandStatus(n)) {
			return;
		}
		((HE_ACTION_RECORD*) action)->pending_command_id = -1;
	}
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (e != 0) {
			if (e->state_flags.u8[0] & 1) {
				((HE_ACTION_RECORD*) action)->action_state = -1;
				return;
			}
			if (((HE_ACTION_RECORD*) action)->f_b4.u8 >= 3) {
				goto inc_step;
			}
			{
				float pos[4] = {-243.0f, -90.0f, 190.0f, 0.0f};
				char names[3][64] = {"dummy_FAHNE", "dummy_RAUCH_0", "dummy_BRAND"};
				char text[0x400];
				int saved_scene_context = d3_CurrentContextIndex;

				if (e->scene_object.s32 != 0) {
					d3_SelectSceneContext(0, 1);
					if (action[0xb4] == 1) {
						r = sb_PrepareVoice(0, "Brand_l");
						if (r != 0 &&
							(r = (char*) d3snd_AttachSoundSource((int) r, e->scene_object.s32, 0x6b, 2200.0f)) != 0) {
							d3snd_PlaySource((int) r, 0, 0, 0);
						}
					}
					else if (action[0xb4] == 0) {
						r = sb_PrepareVoice(0, "Stichflamme_s");
						if (r != 0) {
							d3snd_PlayObjectSound((int) r, (char*) e->scene_object.s32, 0x6b, 2200.0f);
						}
						if (e->slot_index.u16 == gm_LocalPlayerSlot) {
							d3snd_QueueSound(-8, 0, "Brand_Betroffen", 0, 100);
							if (action[0x104]) {
								io_FormatTextBuffer(text, 0x42d6, e);
								he_MessageBoxQuickjump(
									((int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable +
											 0x4))[gm_LocalPlayerSlot * 0x87],
									-1,
									text,
									0,
									0x5ed,
									e->entity_id.s32,
									-1,
									0,
									""
								);
							}
						}
					}
					r = d3_FindSceneObject(
						(char*) e->scene_object.s32,
						0x100,
						0,
						&names[((HE_ACTION_RECORD*) action)->f_b4.u8][0]
					);
					if (r != 0) {
						d3_TransformPoint(r, (float*) (r + 0x4c), pos);
					}
					else {
						r = d3_FindSceneObject((char*) e->scene_object.s32, 0x100, 0, "dummy_FAHNE");
					}
					if (r != 0) {
						d3_TransformPoint(r, (float*) (r + 0x4c), pos);
						pos[0] = (float) (gm_RandomMod(0x40) & 0xffff) + pos[0] - 32.0f;
						pos[2] = (float) (gm_RandomMod(0x40) & 0xffff) + pos[2] - 32.0f;
						pos[1] = pos[1] - 20.0;
						m = evt_LoadGfxScript("specialEvents\\hausbrand.esc");
						if (m != 0) {
							sprintf(
								m,
								"brand_he_%i_%i",
								((HE_ACTION_RECORD*) action)->serial,
								((HE_ACTION_RECORD*) action)->f_b4.u8
							);
							evt_CallScriptFunction(m, 3, (int) pos[0], (int) pos[1], (int) pos[2]);
							*(int*) (m + 0x104) = 0;
						}
					}
				}
				else if (((HE_ACTION_RECORD*) action)->flags.u8 & 2) {
					((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
					return;
				}
				*(pos14_7f4c00*) (action + 0x52) = *(pos14_7f4c00*) &gm_ClockTimestampNow;

				*(pos14_7f4c00*) (action + 0x60) = *(pos14_7f4c00*) &gm_ClockTimestampNow;

				gm_AddTime(action + 0x52, 0, 4, 0);
				d3_SelectSceneContext(saved_scene_context, 1);
			}
		}
		else {
		inc_step:
			(((HE_ACTION_RECORD*) action)->action_state)++;
		}
		if (e == 0) {
			*(pos14_7f4c00*) (action + 0x52) = *(pos14_7f4c00*) &gm_ClockTimestampNow;
		}
		if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) && ((HE_ACTION_RECORD*) action)->f_b4.u8 == 1) {
			i = 0;
			n = (int) gm_FindNearestBuildingByKind((char*) e, 3);
			if (n != 0) {
				h = ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + 0x180;
				q = (int*) (action + 0xb8);
				do {
					if (*(h - 0x17c) != 0 && *(int*) h != 0 && *(int*) (*(int*) h + 0x2c) == e->entity_id.s32 &&
						((slot_state = *(h - 4)) == 0 || slot_state == 4) && i < 0x10) {
						m = (char*) *(int*) (h - 0x180);
						*q = (int) m;
						cm_RequestChangePlayerHe((int) m, 0, 0);
						cm_SendCancelCharacterActions(*q);
						ch_StartMovement(*q, *(int*) (n + 1), -1, 0, 1, "Brand");
						((void (*)(int, int, int))
							 cm_RequestPlayAnimation)(*q, (int) "arbeit/schoepfen", (gm_RandomMod(2) & 0xffff) + 1);
						i++;
						q++;
					}
					h += 0x21c;
				} while ((int) h < (int) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + 0x65580));
			}
		}
		if (((HE_ACTION_RECORD*) action)->f_b4.u8 >= 3) {
			break;
		}
		((HE_ACTION_RECORD*) action)->f_b4.u8 = ((HE_ACTION_RECORD*) action)->f_b4.u8 + 1;
		return;
	case 1:
		if (!(((HE_ACTION_RECORD*) action)->flags.u8 & 2)) {
			return;
		}
		e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (((HE_ACTION_RECORD*) action)->f_b0 > 0) {
			if (e != 0) {
				float pos[3];
				float tmp;
				double dtmp;

				f = 1.0f;
				p = (int*) (action + 0x60);
				tmp = (float) gm_CalcWorkMinutesBetween(p, (int*) &gm_ClockTimestampNow) * (1.0f / 6.0f);
				i = (tmp + tmp);
				if ((*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).rain_effect != 0) {
					dtmp = *(int*) (*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4))
								.rain_effect *
						   0.002;
					f = 1.0 + dtmp * 0.7;
				}
				((HE_ACTION_RECORD*) action)->f_b0 = ((float) ((HE_ACTION_RECORD*) action)->f_b0 - i * f);
				gm_AdjustGebaeudeCondition((char*) e, -i);
				if (e->slot_index.u16 == gm_LocalPlayerSlot &&
					(unsigned int) tb_TimerTicks > ((HE_ACTION_RECORD*) action)->f_fc.u32 + 0x20d) {
					d = e->condition_percent.c - i;
					if (d <= 0) {
						d3snd_QueueSound(-8, 0, "Brand_Zerstoert", 2, 100);
						((HE_ACTION_RECORD*) action)->f_fc.s32 = tb_TimerTicks;
					}
					else if (d <= 0xa) {
						d3snd_QueueSound(-8, 0, "Brand_Zerstoert", 1, 100);
						((HE_ACTION_RECORD*) action)->f_fc.s32 = tb_TimerTicks;
					}
					else if (d <= 0x19) {
						d3snd_QueueSound(-8, 0, "Brand_Zerstoert", 0, 100);
						((HE_ACTION_RECORD*) action)->f_fc.s32 = tb_TimerTicks;
					}
				}
				*(pos14_7f4c00*) (action + 0x52) = *(pos14_7f4c00*) &gm_ClockTimestampNow;

				*(pos14_7f4c00*) (action + 0x60) = *(pos14_7f4c00*) &gm_ClockTimestampNow;

				e = 0;
				gm_AddTime(action + 0x52, 0, 4, 0);
				if (((HE_ACTION_RECORD*) action)->f_b4.u8 < 3) {
					((HE_ACTION_RECORD*) action)->action_state = 0;
				}
				n = 0;
				p = (int*) (action + 0xb8);
				i = 0x10;
				do {
					if (*p != -1) {
						if (e == 0) {
							e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
							n = (int) gm_FindNearestBuildingByKind((char*) e, 3);
						}
						r = gm_LookupEntityRecordById(*p);
						if (r != 0 && (m = *(char**) (r + 0x184)) != 0 && *(int*) (m + 0x2c) == -1 &&
							*(int*) (m + 0x128) == 0 &&
							(m = d3_FindSceneObject((char*) e->scene_object.s32, 0x100, 0, "dummy_TUER")) != 0) {
							d3_TransformPoint(m, (float*) (m + 0x4c), pos);
							if (CompareVector3WithinTolerance(
									(float*) (*(int*) (*(int*) (r + 0x184) + 0x34) + 0x4c),
									pos,
									80.0f
								) == 0) {
								ch_StartMovement(*p, e->entity_id.s32, -1, 0, 1, "Brand");
							}
							else {
								if (n != 0) {
									ch_StartMovement(*p, *(int*) (n + 1), -1, 0, 1, "Brand");
								}
							}
						}
					}
					p++;
				} while (--i);
			}
			if (((HE_ACTION_RECORD*) action)->f_b0 > 0 && e != 0) {
				return;
			}
		}
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
		return;
	case 0xfffffffe:
	case 0xffffffff: {
		char buf[0x100];

		e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) && e != 0) {
			p = (int*) (action + 0xb8);
			i = 0x10;
			do {
				if (*p != -1) {
					cm_SendCancelCharacterActions(*p);
					ch_StartMovement(*p, e->entity_id.s32, -1, 0, 0, "Brand");
				}
				p++;
			} while (--i);
		}
		for (i = 0; i < 3; i++) {
			sprintf(buf, "brand_he_%i_%i", ((HE_ACTION_RECORD*) action)->serial, i);
			n = evt_FindScriptByName(buf);
			if (n != 0) {
				evt_RequestScriptExit((char*) n);
			}
		}
		if (e != 0 && e->scene_object.s32 != 0 && (n = *(int*) (e->scene_object.s32 + HAUSBRAND_VOICE_FIELD)) != 0) {
			d3snd_StopSourceVoiceSafe(n);
		}
		he_FreeAction((void*) action);
		break;
	}
	default:
		break;
	}
}

/* --- he_StartWeatherStorm.c --- */

char* gm_AddObjekt(void);

/* ADDRESS: GOLDDETL 0x005538c0 */
/* ADDRESS: GOLDDE 0x005652b0 */
void he_StartWeatherStorm(char* u)
{
	int i;
	unsigned short k;
	char* list[0x100];
	char* e;
	char* p;
	unsigned short n;

	n = 0;
	k = 1;
	for (e = gm_StartFilteredEntitySearch(1, 6); e != 0; e = gm_FindNextFilteredEntity()) {
		if (gm_CheckEntityType(e) == 0 && gm_IsWarehouse(e) == 0 && *(char**) (e + 0x61) != 0) {
			list[n++] = e;
		}
	}
	memset(u + 0xb0, 0xff, 0x3c);
	if (*(int*) (u + 0xac) == -1) {
		p = list[gm_RandomMod(n)];
		*(int*) (u + 0xac) = *(int*) (p + 1);
	}
	else {
		p = gm_StartFilteredEntitySearch(1, 1, *(int*) (u + 0xac));
	}
	for (i = 0; i < n; i++) {
		if (k >= 0x10) {
			break;
		}
		e = list[i];
		if (e != p && CompareVector3WithinTolerance(
						  (float*) (*(char**) (e + 0x61) + 0x4c),
						  (float*) (*(char**) (p + 0x61) + 0x4c),
						  *(int*) (u + 0xf0)
					  ) != 0) {
			*(int*) (u + 0xac + k++ * 4) = *(int*) (e + 1);
		}
	}
	*(int*) (u + 0x100) = 0;
	*(int*) (u + 0x104) = 0;
	*(pos14_7f4c00*) (u + 0x52) = gm_ClockTimestampNow;
}

/* --- he_RunWeatherStorm.c --- */
/* SIZE 0x188 */

/* ADDRESS: GOLDDETL 0x00553a20 */
/* ADDRESS: GOLDDE 0x00565410 */
void he_RunWeatherStorm(char* p)
{
	int i;
	char* e;
	int d;

	switch (((HE_ACTION_RECORD*) p)->action_state) {
	case 0:
		for (i = ((*(int*) ((char*) &gm_ClockTimestampNow + 0x4)) & 0xffff) + 1;
			 i < ((*(int*) ((char*) &gm_ClockTimestampNow + 0x4)) & 0xffff) + 4;
			 i++) {
			(*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4))
				.samples.weather_effect_strength_by_hour[i] = 1000;
			(*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4))
				.samples.weather_variant_by_hour[i] = 3;
		}
		((HE_ACTION_RECORD*) p)->due_hour.s16 = ((*(int*) ((char*) &gm_ClockTimestampNow + 0x4)) + 2);
		((HE_ACTION_RECORD*) p)->due_minute = 0;
		((HE_ACTION_RECORD*) p)->action_state += 1;
		return;
	case 1:
		if ((p[0x78] & 2) != 0 && p[0xec] != 0) {
			for (i = 0; i < 16; i++) {
				if (((int*) (p + 0xac))[i] != -1) {
					e = gm_StartFilteredEntitySearch(1, 1, ((int*) (p + 0xac))[i]);
					if (e != 0) {
						d = gm_RandomMod(5) + 5;
						gm_AdjustGebaeudeCondition(e, -d);
					}
				}
			}
			p[0xec] = 0;
		}
		he_FreeAction(p);
		return;
	case -1:
	case -2:
		he_FreeAction(p);
		return;
	}
}

/* --- he_StartHeilen.c --- */

/* ADDRESS: GOLDDETL 0x00553b10 */
/* ADDRESS: GOLDDE 0x00565500 */
void he_StartHeilen(char* u)
{
	ENTITY_SLOT* h;
	char* t;
	char* rec;

	rec = 0;
	h = gm_LookupEntityRecordById(*(int*) (u + 0xac));
	t = gm_SearchTable67(*(int*) (u + 0x10));
	if (*(int*) (u + 0xc4) != -1) {
		rec = gm_FindRecordById(*(int*) (u + 0xc4));
	}
	he_AssignActionSlot((struct BUILDING_RECORD*) t, rec, h->entity_index.u16, (unsigned char*) u);
	*(int*) (u + 0xb0) = 200;
	*(pos14_7f4c00*) (u + 0xb4) = gm_ClockTimestampNow;
	*(pos14_7f4c00*) (u + 0x44) = gm_ClockTimestampNow;
	*(pos14_7f4c00*) (u + 0x52) = gm_ClockTimestampNow;
	*(pos14_7f4c00*) (u + 0x60) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (u + 0xb4), 0, 400, 0);
}

/* --- he_RunHeilen.c --- */
/* SIZE 0x21c */

/* ADDRESS: GOLDDETL 0x00553c30 */
/* ADDRESS: GOLDDE 0x00565620 */
void he_RunHeilen(char* u)
{
	float x;
	char text[0x200];
	ENTITY_SLOT* h;
	char* b;
	float r;

	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (h == 0) {
			break;
		}
		x = gm_GetElapsedMinutes((pos14_7f4c00*) (u + 0x60), &gm_ClockTimestampNow) * 0.1f;
		x *= 5.0f;
		r = gm_GetEntityHealthRatio((char*) h) * 100.0;
		if (*(unsigned int*) (u + 0xb0) > 0 && x + r < 100.0f) {
			gm_ApplyEntityHealthDelta(h->entity_index.u16, x);
			*(unsigned int*) (u + 0xb0) = (*(unsigned int*) (u + 0xb0) - x);
			*(pos14_7f4c00*) (u + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 10, 0);
		}
		else {
			(((HE_ACTION_RECORD*) u)->action_state)++;
		}
		*(pos14_7f4c00*) (u + 0x60) = gm_ClockTimestampNow;
		return;
	case 1:
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		b = gm_SearchTable67(((HE_ACTION_RECORD*) u)->f_10);
		if (h == 0 || b == 0) {
			break;
		}
		((void (*)(char*, int, int, char*)) he_AssignActionSlot)(b, 0, h->entity_index.u16, 0);
		io_FormatTextBuffer(text, 0x1a18, b, h->entity_index.u16);
		he_MessageBoxQuickjump(
			(&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) u)->house])
				->entity_id,
			-1,
			text,
			0,
			0x5f2,
			((HE_ACTION_RECORD*) u)->f_10,
			-1,
			0,
			"_NACHRICHTEN_HS_80"
		);
		he_FreeAction(u);
		return;
	case -2:
	case -1:
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (h != 0) {
			he_AssignActionSlot(0, 0, h->entity_index.u16, 0);
		}
		break;
	default:
		return;
	}
	he_FreeAction(u);
}

/* --- he_StartInitBetrieb.c --- */

int cm_RequestAssignWorker(int player, char assignment_flag, int role_id, int worker_kind);
int gm_GetRangeStatId(int, int);
int cm_RequestAllocSpieler(int, int, int, short, int, int, int, int);

/* ADDRESS: GOLDDETL 0x00553e60 */
/* ADDRESS: GOLDDE 0x00565850 */
void he_StartInitBetrieb(char* o)
{
	int x;
	unsigned char* t;
	unsigned char* r;
	int i;
	int k;

	k = 0;
	r = gm_SearchTable67(((HE_ACTION_RECORD*) o)->f_b4.s32);
	if (r == 0) {
		he_FreeAction(o);
		return;
	}
	t = (unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*r];
	if (*t != 2) {
		for (i = 5; i >= 0; i--) {
			if (t[0x223 + i] != 0) {
				k = t[0x223 + i];
				break;
			}
		}
		((HE_ACTION_RECORD*) o)->f_ac.s32 = cm_RequestAssignWorker((int) r, 1, t[0x230], k);
	}
	else {
		x = gm_GetRangeStatId(gm_RandomMod(12) + 1, 1);
		((HE_ACTION_RECORD*) o)->f_ac.s32 = cm_RequestAllocSpieler(2, -1, -1, gm_RandomMod(5) + 0x16, -1, x, 0, 2);
	}
	*(pos14_7f4c00*) (o + 0x52) = gm_ClockTimestampNow;
}

/* --- he_RunInitBetrieb.c --- */
/* SIZE 0x21c */

void cm_SendSetGebBesitzer(int, int, int);

/* ADDRESS: GOLDDETL 0x00553f50 */
/* ADDRESS: GOLDDE 0x00565940 */
void he_RunInitBetrieb(char* u)
{
	int site;
	int target;
	char text[0x400];
	char* p;
	BUILDING_RECORD* t;
	ENTITY_RECORD* h;

	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->f_ac.s32) == 0) {
			break;
		}
		p = cm_GetCommandResult(((HE_ACTION_RECORD*) u)->f_ac.s32);
		t = gm_SearchTable67(((HE_ACTION_RECORD*) u)->f_b4.s32);
		if (p == 0 || t == 0) {
			goto kill;
		}
		if (t->owner_slot_index.u16 != 0xffff) {
			cm_SendSetGebBesitzer(
				t->entity_id.s32,
				((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[t->owner_slot_index.u16]
					.entity_id,
				*(int*) (p + 4)
			);
		}
		else {
			cm_SendSetGebBesitzer(t->entity_id.s32, *(int*) (p + 4), *(int*) (p + 4));
		}
		cm_RequestMoveCredits(
			*(int*) (p + 4),
			-1,
			gm_ActiveTownIndex,
			gm_ConvertUnitsToAmount(0xbb8, gm_ActiveTownIndex)
		);
		if (((HE_ACTION_RECORD*) u)->f_bc == 0) {
			goto kill;
		}
		h = ((ENTITY_RECORD*) &(
			(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
		)[t->owner_slot_index.u16]);
		if (h != 0) {
			if (h->entity_state == 6 || h->entity_state == 7) {
				io_FormatTextBuffer(text, 0x17e6, t, *(unsigned short*) p, ((HE_ACTION_RECORD*) u)->f_bc);
				he_MessageBoxQuickjump(h->entity_id, -1, text, 0, 0x5ec, t->entity_id.s32, -1, 0, "_NACHRICHTEN_HS_30");
			}
			cm_RequestMoveCredits(h->entity_id, -1, gm_ActiveTownIndex, ((HE_ACTION_RECORD*) u)->f_bc);
		}
		cm_SendSetGebBesitzer(t->entity_id.s32, *(int*) (p + 4), *(int*) (p + 4));
		if (he_GetEntityReturnTarget(p, &site, &target) != 0) {
			ch_StartMovement(*(int*) (p + 4), site, target, 0, 0, "InitBetrieb");
		}
	case -2:
	case -1:
	kill:
		he_FreeAction(u);
		break;
	}
}

/* --- he_AllocDiePlayer.c --- */
/* SIZE 0xe */

/* ADDRESS: GOLDDETL 0x00554110 */
/* ADDRESS: GOLDDE 0x00565b00 */
void he_AllocDiePlayer(char* e)
{
	char* p;

	p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
	if (p == 0) {
		ReportMessage("he_AllocDiePlayer: player not found!");
		he_FreeAction(e);
		return;
	}
	p[8] = 0;
	*(pos14_7f4c00*) (e + 0x52) = (*&gm_ClockTimestampNow);
}

/* --- he_RunDeathAnimation.c --- */

/* ADDRESS: GOLDDETL 0x00554170 */
/* ADDRESS: GOLDDE 0x00565b60 */
void he_RunDeathAnimation(char* u)
{
	char* h;

	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (h == 0) {
			goto kill;
		}
		if (*(char**) (h + 0x184) != 0 && *(int*) (*(char**) (h + 0x184) + 0x28) != -1) {
			evt_RequestScriptExit(evt_FindScriptById(*(int*) (*(char**) (h + 0x184) + 0x28)));
		}
		he_AssignActionSlot(0, 0, *(unsigned short*) h, 0);
		(((HE_ACTION_RECORD*) u)->action_state)++;
		break;
	case 1:
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (h == 0) {
			goto kill;
		}
		if (*(char**) (h + 0x184) == 0 || *(int*) (*(char**) (h + 0x184) + 0x28) == -1) {
			(((HE_ACTION_RECORD*) u)->action_state)++;
		}
		break;
	case 2:
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (h == 0) {
			goto kill;
		}
		h[8] = 0;
		he_AssignActionSlot(0, 0, *(unsigned short*) h, 0);
		*(int*) (h + 0x16c) = 0;
		if (*(char**) (h + 0x184) != 0) {
			ch_CancelActionQueue(*(char**) (h + 0x184));
			h = ch_CreateAction(*(char**) (h + 0x184), 0x36, 1);
			strcpy(h + 0xf0, "bewegung/zu_boden_sinken");
		}
		*(pos14_7f4c00*) (u + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 1, 0, 0);
		(((HE_ACTION_RECORD*) u)->action_state)++;
		break;
	case 3:
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (h != 0 && (u[0x78] & 2) != 0) {
			cm_RequestKillSpieler(*(int*) (h + 4), 1);
		}
	case -2:
	case -1:
	kill:
		he_FreeAction(u);
		break;
	}
}

/* --- he_AllocKillPlayer.c --- */

/* ADDRESS: GOLDDETL 0x00554320 */
/* ADDRESS: GOLDDE 0x00565d10 */
void he_AllocKillPlayer(char* e)
{
	char* o;

	if (gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32) == 0) {
		ReportMessage("he_AllocKillPlayer: player not found!");
		he_FreeAction(e);
		return;
	}
	for (o = he_StartHandlungSearch(1, 0, 0x72); o != 0; o = he_fn_Handlung()) {
		if (o != e && ((HE_ACTION_RECORD*) o)->f_ac.s32 == ((HE_ACTION_RECORD*) e)->f_ac.s32) {
			he_FreeAction(e);
			return;
		}
	}
	((HE_ACTION_RECORD*) e)->f_b4.s32 = -1;
	*(struct pos14*) (e + 0x52) = *(struct pos14*) (e + 0x44);
	((HE_ACTION_RECORD*) e)->f_b0 = -1;
	((HE_ACTION_RECORD*) e)->pending_command_id = -1;
}

/* --- he_RunCharacterDeath.c --- */

void gm_TransferEntityBuildings(void* fromEntity, void* toEntity);
void cm_RequestChangeAttribute(void);
int gm_CanDeleteEntity(char*);

/* ADDRESS: GOLDTL 0x0056e3c0 */
/* ADDRESS: GOLDDE 0x00565db0 */
/* ADDRESS: GOLD 0x00566050 */
/* ADDRESS: GOLDDETL 0x005543c0 */
void he_RunCharacterDeath(char* eventState)
{
	char* s;
	char* obj;
	char* p;
	char c;
	int v;
	int i;
	char buf[0x514];

	if (((HE_ACTION_RECORD*) eventState)->action_state != -1) {
	}
	else {
		goto tail;
	}
	s = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) eventState)->f_ac.s32);
	if (s == 0) {
		goto tail;
	}
	if (*(int*) (s + 0x20c) != -1 && ((HE_ACTION_RECORD*) eventState)->action_state != 6) {
		*(pos14_7f4c00*) (eventState + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((int*) (eventState + 0x52), 0, 5, 0);
		return;
	}
	switch (((HE_ACTION_RECORD*) eventState)->action_state) {
	case -2:
	case -1:
		goto tail;
	case 0:
		obj = *(char**) (s + 0x184);
		if (obj == 0) {
			if ((((HE_ACTION_RECORD*) eventState)->flags.u8 & 2) == 0) {
				goto tail;
			}
			((HE_ACTION_RECORD*) eventState)->action_state = 3;
			return;
		}
		if (*(int*) (obj + 0x28) != -1) {
			evt_RequestScriptExit(evt_FindScriptById(*(int*) (obj + 0x28)));
		}
		he_AssignActionSlot(0, 0, *(unsigned short*) s, 0);
		if ((((HE_ACTION_RECORD*) eventState)->flags.u8 & 2) != 0) {
			if (*(char**) (s + 0x16c) != 0) {
				c = *(char*) &(
						 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
				)[*(unsigned short*) (*(char**) (s + 0x16c) + 0x27)]
						 .entity_state;
				if (c == 6 || c == 7) {
					io_FormatTextBuffer(
						(int*) (buf + 0x114),
						0x42f4,
						*(unsigned short*) s,
						(int) *(char**) (s + 0x16c)
					);
					v = *(int*) (*(char**) (s + 0x16c) + 1);
					he_MessageBoxQuickjump(
						*(unsigned int*) &(
							 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[*(unsigned short*) (*(char**) (s + 0x16c) + 0x27)]
							 .entity_id,
						v,
						buf + 0x114,
						0,
						0x60a,
						v,
						-1,
						"",
						""
					);
				}
			}
		}
		*(int*) (s + 0x16c) = 0;
		((HE_ACTION_RECORD*) eventState)->action_state = ((HE_ACTION_RECORD*) eventState)->action_state + 1;
		return;
	case 1:
		obj = *(char**) (s + 0x184);
		if (obj != 0 && *(int*) (obj + 0x28) != -1) {
			return;
		}
		((HE_ACTION_RECORD*) eventState)->action_state = ((HE_ACTION_RECORD*) eventState)->action_state + 1;
		return;
	case 2:
		obj = *(char**) (s + 0x184);
		if (obj != 0) {
			ch_CancelActionQueue(obj);
			p = ch_CreateAction(*(char**) (s + 0x184), 0x36, 1);
			if (p != 0) {
				memcpy(p + 0xf0, "bewegung/zu_boden_sinken", 0x19);
			}
		}
		*(pos14_7f4c00*) (eventState + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((int*) (eventState + 0x52), 0, 0x1e, 0);
		((HE_ACTION_RECORD*) eventState)->action_state = ((HE_ACTION_RECORD*) eventState)->action_state + 1;
		if ((((HE_ACTION_RECORD*) eventState)->flags.u8 & 4) != 0) {
			goto tail;
		}
		return;
	case 3:
		c = s[2];
		if (c != 6 && c != 7) {
			gm_AddTime((int*) (eventState + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) eventState)->action_state = 4;
			return;
		}
		for (i = 0; i < 0x45; i++) {
			*(int*) (buf + i * 4) = 0;
		}
		buf[0x08] = 8;
		buf[0x26] = 0xa0;
		*(pos14_7f4c00*) (buf + 0x18) = gm_ClockTimestampNow;
		gm_AddTime((int*) (buf + 0x18), 0, 0x1e, 0);
		s = *(char**) (s + 4);
		*(int*) (buf + 0x14) = -1;
		buf[0x30] = 1;
		*(int*) (buf + 0x0c) = (int) s;
		*(int*) (buf + 0x34) = (int) s;
		((HE_ACTION_RECORD*) eventState)->f_b4.s32 = cm_EnqueueStagedPacket(buf);
		gm_AddTime((int*) (eventState + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) eventState)->action_state = 6;
		return;
	case 4:
		p = gm_SelectEntityHeir(s);
		if (p == 0) {
			((HE_ACTION_RECORD*) eventState)->action_state = 5;
			return;
		}
		gm_TransferEntityBuildings(s, p);
		c = s[2];
		if ((c == 6 || c == 7 || c == 5) && *(unsigned char*) (s + 0xd) > *(unsigned char*) (p + 0xd)) {
			cm_BeginPacketFieldDelta(p, *(int*) (p + 4));
			cm_AppendPacketFieldDelta(1, 1, 0xd, (int*) (s + 0xd));
			cm_RequestChangeAttribute();
		}
		cm_RequestKillSpieler(*(int*) (s + 4), gm_CanDeleteEntity(s));
		he_FreeAction(eventState);
		return;
	case 5:
		gm_TransferEntityBuildings(s, (char*) gm_CityEntity);
		cm_RequestKillSpieler(*(int*) (s + 4), gm_CanDeleteEntity(s));
		he_FreeAction(eventState);
		return;
	case 6:
		v = cm_GetCommandStatus(((HE_ACTION_RECORD*) eventState)->f_b4.s32);
		if (v == 0) {
			return;
		}
		if (v == 2) {
			*(pos14_7f4c00*) (eventState + 0x52) = gm_ClockTimestampNow;
			((HE_ACTION_RECORD*) eventState)->action_state = 4;
		}
		else {
			*(pos14_7f4c00*) (eventState + 0x52) = gm_ClockTimestampNow;
			((HE_ACTION_RECORD*) eventState)->f_b0 =
				*(int*) cm_GetCommandResult(((HE_ACTION_RECORD*) eventState)->f_b4.s32);
			gm_AddTime((int*) (eventState + 0x52), 2, 0, 0);
			((HE_ACTION_RECORD*) eventState)->action_state = 7;
		}
		return;
	case 7:
		if (*(unsigned char*) (s + 8) > 0) {
			goto tail;
		}
		if (cut_FindCutsceneById(((HE_ACTION_RECORD*) eventState)->f_b0) == 0) {
			((HE_ACTION_RECORD*) eventState)->f_b4.s32 = -1;
			((HE_ACTION_RECORD*) eventState)->f_b0 = -1;
			*(pos14_7f4c00*) (eventState + 0x52) = gm_ClockTimestampNow;
			((HE_ACTION_RECORD*) eventState)->action_state = 4;
			return;
		}
		*(pos14_7f4c00*) (eventState + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((int*) (eventState + 0x52), 2, 0, 0);
		return;
	default:
		return;
	}
tail:
	he_FreeAction(eventState);
}

/* --- he_RunNightWatchmanAnnouncements.c --- */

/* Night-watchman action 0x73 START: due and start are now, picks a random id offset and
 * the announce hour from the table. */
/* ADDRESS: GOLDTL 0x0056e8e0 */
/* ADDRESS: GOLDDETL 0x005548e0 */
/* ADDRESS: GOLD 0x00566570 */
/* ADDRESS: GOLDDE 0x005662d0 */
void he_StartNightWatchmanAnnouncements(char* action)
{
	*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
	*(pos14_7f4c00*) (action + 0x44) = gm_ClockTimestampNow;
	*(int*) (action + 0xac) = (int) gm_RandomMod(5) - 5;
	*(unsigned short*) (action + 0x56) =
		(int) *(float*) (gm_GetSeason((char*) &gm_ClockTimestampNow) * 4 + (int) &gm_BuildingOpenHours);
	*(int*) (action + 0x58) = 0;
}

/* Night-watchman clock action: starts the evening/morning announce sequence
 * when the game time enters the action's window. */
/* ADDRESS: GOLD 0x00566610 */
/* ADDRESS: GOLDTL 0x0056e980 */
/* ADDRESS: GOLDDETL 0x00554980 */
/* ADDRESS: GOLDDE 0x00566370 */
void he_RunNightWatchmanAnnouncements(char* action)
{
	int idx;
	int w;

	if (*(int*) &gm_ClockTimestampNow != ((HE_ACTION_RECORD*) action)->f_44) {
		he_FreeAction((void*) action);
		return;
	}
	idx = gm_GetSeason((char*) &gm_ClockTimestampNow);
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		w = *(int*) ((char*) &gm_ClockTimestampNow + 0x4) & 0xffff;

		if (!((float) w >= *(float*) (idx * 4 + (int) &gm_BuildingOpenHours)) ||
			!((float) w < *(float*) (idx * 4 + (int) &gm_BuildingOpenHours) + 1.0f)) {
			*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
			goto sync_time;
		}
		if (*&gm_InWorldHud) {
			d3snd_QueueSound(-7, 0, "_NACHTWAECHTER_GLOCKEN_SFX_SHORT", -1, 0xfa);
		}
		if (*(char*) ((char (*)[])(&io_GameOptions.io_OptNightWatchman)) != 0 && *&gm_InWorldHud != 0 &&
			(gm_RandomMod(10) & 0xffff) > 7 && *&gm_InWorldHud != 0) {
			d3snd_QueueSound(((HE_ACTION_RECORD*) action)->f_ac.s32, 0, "_NACHTWAECHTER_ANKUENDIGUNGEN", -1, 0xfa);
			if (*(float*) (idx * 4 + (int) &gm_BuildingOpenHours) == 7.0f) {
				d3snd_QueueSound(((HE_ACTION_RECORD*) action)->f_ac.s32, 0, "_NACHTWAECHTER_MORGENS_ZEIT_7", -1, 0xfa);
			}
			else if (*(float*) (idx * 4 + (int) &gm_BuildingOpenHours) == 8.0f) {
				if (idx == 2) {
					d3snd_QueueSound(
						((HE_ACTION_RECORD*) action)->f_ac.s32,
						0,
						"_NACHTWAECHTER_MORGENS_ZEIT_HERBST",
						-1,
						0xfa
					);
				}
				else {
					d3snd_QueueSound(
						((HE_ACTION_RECORD*) action)->f_ac.s32,
						0,
						"_NACHTWAECHTER_MORGENS_ZEIT_8",
						-1,
						0xfa
					);
				}
			}
			else if (*(float*) (idx * 4 + (int) &gm_BuildingOpenHours) == 9.0f) {
				d3snd_QueueSound(((HE_ACTION_RECORD*) action)->f_ac.s32, 0, "_NACHTWAECHTER_MORGENS_ZEIT_9", -1, 0x3e8);
			}
			if ((gm_RandomMod(10) & 0xffff) > 7) {
				d3snd_QueueSound(
					((HE_ACTION_RECORD*) action)->f_ac.s32,
					0,
					"_NACHTWAECHTER_MORGENS_SPRUECHE",
					-1,
					0x3e8
				);
			}
		}
		*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
		((HE_ACTION_RECORD*) action)->due_hour.u16 = (int) *(float*) (idx * 4 + (int) gm_BuildingCloseHours);
		((HE_ACTION_RECORD*) action)->due_minute = 0;
		((HE_ACTION_RECORD*) action)->action_state += 1;
		return;
	case 1:
		w = *(int*) ((char*) &gm_ClockTimestampNow + 0x4) & 0xffff;

		if (!((float) w >= *(float*) (idx * 4 + (int) gm_BuildingCloseHours)) ||
			!((float) w < *(float*) (idx * 4 + (int) gm_BuildingCloseHours) + 1.0f)) {
			*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
			goto sync_time;
		}
		if (*&gm_InWorldHud) {
			d3snd_QueueSound(-7, 0, "_NACHTWAECHTER_GLOCKEN_SFX_SHORT", -1, 0xfa);
		}
		if (*(char*) ((char (*)[])(&io_GameOptions.io_OptNightWatchman)) != 0 && *&gm_InWorldHud != 0 &&
			(gm_RandomMod(10) & 0xffff) > 7 && *&gm_InWorldHud != 0) {
			d3snd_QueueSound(((HE_ACTION_RECORD*) action)->f_ac.s32, 0, "_NACHTWAECHTER_ANKUENDIGUNGEN", -1, 0xfa);
			if (*(float*) (idx * 4 + (int) gm_BuildingCloseHours) == 19.0f) {
				d3snd_QueueSound(((HE_ACTION_RECORD*) action)->f_ac.s32, 0, "_NACHTWAECHTER_ABENDS_ZEIT_7", -1, 0xfa);
			}
			else if (*(float*) (idx * 4 + (int) gm_BuildingCloseHours) == 20.0f) {
				if (idx == 2) {
					d3snd_QueueSound(
						((HE_ACTION_RECORD*) action)->f_ac.s32,
						0,
						"_NACHTWAECHTER_ABENDS_ZEIT_8_HERBST",
						-1,
						0xfa
					);
				}
				else {
					d3snd_QueueSound(
						((HE_ACTION_RECORD*) action)->f_ac.s32,
						0,
						"_NACHTWAECHTER_ABENDS_ZEIT_8",
						-1,
						0xfa
					);
				}
			}
			else if (*(float*) (idx * 4 + (int) gm_BuildingCloseHours) == 21.0f) {
				d3snd_QueueSound(((HE_ACTION_RECORD*) action)->f_ac.s32, 0, "_NACHTWAECHTER_ABENDS_ZEIT_9", -1, 0xfa);
			}
			if ((gm_RandomMod(10) & 0xffff) > 7) {
				d3snd_QueueSound(
					((HE_ACTION_RECORD*) action)->f_ac.s32,
					0,
					"_NACHTWAECHTER_ABENDS_SPRUECHE",
					-1,
					0x3e8
				);
			}
		}
		*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
		((HE_ACTION_RECORD*) action)->due_hour.u16 = 0x16;
		((HE_ACTION_RECORD*) action)->due_minute = 0x1e;
		((HE_ACTION_RECORD*) action)->action_state += 1;
		return;
	case 2:
		if (*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4) < 0x16 ||
			*&(*(int*) ((char*) &gm_ClockTimestampNow + 0x6)) < 0x1e ||
			*&(*(int*) ((char*) &gm_ClockTimestampNow + 0x6)) >= 0x32) {
			*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
			goto sync_time;
		}
		if (*&gm_InWorldHud) {
			d3snd_QueueSound(-7, 0, "_NACHTWAECHTER_GLOCKEN_SFX_SHORT", -1, 0xfa);
			if (*(char*) ((char (*)[])(&io_GameOptions.io_OptNightWatchman)) != 0 && (gm_RandomMod(10) & 0xffff) > 7) {
				d3snd_QueueSound(((HE_ACTION_RECORD*) action)->f_ac.s32, 0, "_NACHTWAECHTER_NACHTS_ENDE", -1, 0xfa);
			}
		}
		he_FreeAction((void*) action);
		return;
	case -2:
	case -1:
		he_FreeAction((void*) action);
		return;
	default:
		return;
	}
sync_time:
	gm_AddTime((char*) &gm_ClockTimestampNow, 0, 0, 1);
}

/* --- he_InitRaubzug.c --- */

void he_InitRaubzug(char* e)
{
	*(pos14_7f4c00*) (e + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 0, 1);
}

/* --- he_RunRaubzug.c --- */

#pragma intrinsic(memcpy, memset, strcpy, strlen, strcat)

void cm_RequestChangeAttribute(void);
int he_HasNoActiveAction0x62(char*);
int __ftol(void);

/* ADDRESS: GOLDTL 0x0056ee80 */
/* ADDRESS: GOLDDETL 0x00554e40 */
/* ADDRESS: GOLDDE 0x00566830 */
/* ADDRESS: GOLD 0x00566ad0 */
void he_RunRaubzug(char* actionRecord)
{
	char nachricht_buf[0x400];
	char namen_buf[0x100];
	char text_buf[0x200];
	int i = 0;
	int anfrage = 0;
	int anzahl = 0;
	char gestik_buf[3][0x40] = {"gestik/mit_faust_droh", "gestikg/herranwinken", "spezial/meckern"};
	int anforderung[4];
	BUILDING_RECORD* rec1;
	int skript_hnd;
	int zeile;
	int entity_id;
	int treffer_zahl;

	switch (((HE_ACTION_RECORD*) actionRecord)->action_state) {
	case 0: {
		ENTITY_SLOT* raueber;

		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		if (!rec1) {
			goto tail;
		}
		for (treffer_zahl = 0; treffer_zahl < 8; treffer_zahl++) {
			if (*(int*) (actionRecord + 0x8c + treffer_zahl * 4) != -1) {
				raueber = gm_LookupEntityRecordById(*(int*) (actionRecord + 0x8c + treffer_zahl * 4));
				if (raueber) {
					((void (*)(int, int, int, int))
						 he_AssignActionSlot)((int) rec1, 0, raueber->entity_index.u16, (int) actionRecord);
					cm_SendCancelCharacterActions(*(int*) (actionRecord + 0x8c + treffer_zahl * 4));
					ch_StartMovement(
						*(int*) (actionRecord + 0x8c + treffer_zahl * 4),
						rec1->entity_id.s32,
						-1,
						0,
						1,
						"Raubzug"
					);
				}
			}
		}
		*(pos14_7f4c00*) (actionRecord + 0x52) = gm_ClockTimestampNow;
		gm_AddTime(actionRecord + 0x52, 0, 4, 0);
		((HE_ACTION_RECORD*) actionRecord)->action_state = 1;
		return;
	}
	case 1: {
		ENTITY_SLOT* raueber;

		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		treffer_zahl = 1;
		for (i = 0; i < 8; i++) {
			if (*(int*) (actionRecord + 0x8c + i * 4) != -1) {
				raueber = gm_LookupEntityRecordById(*(int*) (actionRecord + 0x8c + i * 4));
				if (raueber != 0 && raueber->character_instance.s32 != 0 && gm_IsEntityAtBuilding(raueber, rec1) == 0) {
					treffer_zahl = 0;
					break;
				}
			}
		}
		if (treffer_zahl) {
			*(pos14_7f4c00*) (actionRecord + 0x52) = gm_ClockTimestampNow;
			gm_AddTime(actionRecord + 0x52, 0, 0, 1);
			((HE_ACTION_RECORD*) actionRecord)->action_state = 2;
			return;
		}
		*(pos14_7f4c00*) (actionRecord + 0x52) = gm_ClockTimestampNow;
		gm_AddTime(actionRecord + 0x52, 0, 4, 0);
		return;
	}
	case 2: {
		ENTITY_SLOT* raueber;

		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		if (rec1) {
			zeile = rec1->slot_index.u16;
			zeile = ((int) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[zeile]);
			anforderung[0] = (int) rec1;
			anforderung[1] = 0x451c4000;
			anforderung[2] = (int) actionRecord;
			anforderung[3] = 0;
			if (he_DetectNearbyPatrolAction((struct search*) anforderung) != 0) {
				skript_hnd = anforderung[3];
				((HE_ACTION_RECORD*) actionRecord)->f_b4.s32 = gm_TryRecordCrime(
					0x17,
					1,
					*(int*) ((char*) &(
								 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							 )[((HE_ACTION_RECORD*) actionRecord)->house] +
							 4),
					*(int*) (zeile + 4),
					rec1->entity_id.s32
				);
				((HE_ACTION_RECORD*) actionRecord)->f_b8 = *(int*) (skript_hnd + 4);
				((HE_ACTION_RECORD*) actionRecord)->f_bc = *(int*) (skript_hnd + 0xb0);
				((HE_ACTION_RECORD*) actionRecord)->action_state = 3;
				*(pos14_7f4c00*) (actionRecord + 0x52) = gm_ClockTimestampNow;
				return;
			}
		}
		for (treffer_zahl = 0; treffer_zahl < 8; treffer_zahl++) {
			if (*(int*) (actionRecord + 0x8c + treffer_zahl * 4) != -1) {
				raueber = gm_LookupEntityRecordById(*(int*) (actionRecord + 0x8c + treffer_zahl * 4));
				if (raueber != 0) {
					((void (*)(int, int, int, int))
						 he_AssignActionSlot)((int) rec1, 0, raueber->entity_index.u16, (int) actionRecord);
					cm_SendCancelCharacterActions(*(int*) (actionRecord + 0x8c + treffer_zahl * 4));
					ch_StartMovement(
						*(int*) (actionRecord + 0x8c + treffer_zahl * 4),
						rec1->entity_id.s32,
						-1,
						0,
						0,
						"Raubzug"
					);
					cm_RequestPlayAnimation(
						*(int*) (actionRecord + 0x8c + treffer_zahl * 4),
						(int) gestik_buf[gm_RandomMod(3)],
						1
					);
				}
			}
		}
		((HE_ACTION_RECORD*) actionRecord)->action_state = 5;
		*(pos14_7f4c00*) (actionRecord + 0x52) = gm_ClockTimestampNow;
		gm_AddTime(actionRecord + 0x52, 0, 0xf, 0);
		return;
	}
	case 3: {
		ENTITY_SLOT* raueber;

		if (((HE_ACTION_RECORD*) actionRecord)->f_b4.s32 != -1 &&
			cm_GetCommandStatus(((HE_ACTION_RECORD*) actionRecord)->f_b4.s32) == 0) {
			return;
		}
		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		anfrage = (int) he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_b8);
		if (rec1 && anfrage && *(int*) (anfrage + 0xd4) == ((HE_ACTION_RECORD*) actionRecord)->serial &&
			((HE_ACTION_RECORD*) actionRecord)->f_b4.s32 != -1) {
			raueber = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) actionRecord)->f_b8);
			skript_hnd = (int) cm_GetCommandResult(((HE_ACTION_RECORD*) actionRecord)->f_b4.s32);
			if (raueber != 0 && skript_hnd != 0) {
				cm_RequestLinkEvidence(*(int*) skript_hnd, raueber->entity_id.s32);
			}
			((HE_ACTION_RECORD*) actionRecord)->action_state = 4;
			gm_AddTime(actionRecord + 0x52, 0, 10, 0);
			return;
		}
		((HE_ACTION_RECORD*) actionRecord)->action_state = -1;
		return;
	}
	case 4: {
		ENTITY_SLOT* raueber;
		int wert;

		anfrage = (int) he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_b8);
		if (!anfrage) {
			((HE_ACTION_RECORD*) actionRecord)->action_state = -1;
			return;
		}
		if (*(int*) (anfrage + 0xd4) == ((HE_ACTION_RECORD*) actionRecord)->serial) {
			gm_AddTime(actionRecord + 0x52, 0, 6, 0);
			return;
		}
		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		if (rec1) {
			entity_id = (int) gm_LookupEntityRecordById(
				*(int*) ((char*) &(
							 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						 )[((HE_ACTION_RECORD*) actionRecord)->house] +
						 4)
			);
			zeile = *(unsigned short*) (anfrage + 8);
			zeile = ((int) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[zeile]);
			if (zeile != 0 && entity_id != 0) {
				wert = gm_ConvertUnitsToAmount(gm_RandomMod(200) + 0x226, gm_ActiveTownIndex);
				io_FormatTextBuffer(text_buf, 0x19ea, rec1, wert, *(unsigned short*) zeile);
				he_PostEntityMessage(
					*(int*) (entity_id + 4),
					*(int*) (entity_id + 4),
					text_buf,
					1,
					0x5f0,
					"_NACHRICHTEN_HS_76"
				);
				io_FormatTextBuffer(text_buf, 0x19eb, rec1, wert);
				he_PostEntityMessage(
					*(int*) (zeile + 4),
					*(int*) (zeile + 4),
					text_buf,
					1,
					0x5f0,
					"_NACHRICHTEN_HS_77"
				);
				cm_RequestTransferCurrencyNoKill(
					*(int*) (zeile + 4),
					*(int*) (entity_id + 4),
					gm_ActiveTownIndex,
					wert
				);
			}
			anfrage = (int) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_bc);
			if (anfrage != 0) {
				cm_BeginPacketFieldDelta((char*) anfrage, *(int*) (anfrage + 1));
				cm_AppendPacketFieldValue(4, 1, 0x65, &wert);
				cm_RequestChangeAttribute();
			}
		}
		for (treffer_zahl = 0; treffer_zahl < 8; treffer_zahl++) {
			if (*(int*) (actionRecord + 0x8c + treffer_zahl * 4) != -1) {
				raueber = gm_LookupEntityRecordById(*(int*) (actionRecord + 0x8c + treffer_zahl * 4));
				if (raueber != 0) {
					gm_ApplyEntityHealthDelta(*(unsigned short*) raueber, 0xffffff9c - gm_RandomMod(100));
				}
			}
		}
		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_b0);
		if (!rec1) {
			goto tail;
		}
		anfrage = (int) gm_SetupEntityQuery((char*) rec1);
		for (i = 0; i < 8; i++) {
			if (*(int*) (actionRecord + 0x8c + i * 4) != -1) {
				cm_SendCancelCharacterActions(*(int*) (actionRecord + 0x8c + i * 4));
				ch_StartMovement(
					*(int*) (actionRecord + 0x8c + i * 4),
					rec1->entity_id.s32,
					*(int*) (anfrage + 2),
					0,
					0,
					"Entdeckt"
				);
			}
		}
		he_FreeAction(actionRecord);
		return;
	}
	case 5: {
		ENTITY_SLOT* raueber;
		int wert;
		int ziel_abfrage;

		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		entity_id =
			(int) gm_LookupEntityRecordById(*(int*) ((char*) &(
														 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
													 )[((HE_ACTION_RECORD*) actionRecord)->house] +
													 4));
		if (!rec1 || !entity_id) {
			((HE_ACTION_RECORD*) actionRecord)->action_state = 0xfffffffe;
			return;
		}
		zeile = rec1->slot_index.u16;
		zeile = ((int) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[zeile]);
		skript_hnd = (int) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_b0);
		if (skript_hnd != 0) {
			ziel_abfrage = (int) gm_SetupEntityQuery((char*) skript_hnd);
			i = (int) gm_QueryEntities(*(int*) (skript_hnd + 0x5d), 2, 6, 0, 0x116);
			for (treffer_zahl = 0; treffer_zahl < 8; treffer_zahl++) {
				if (*(int*) (actionRecord + 0x8c + treffer_zahl * 4) != -1) {
					raueber = gm_LookupEntityRecordById(*(int*) (actionRecord + 0x8c + treffer_zahl * 4));
					if (raueber != 0) {
						cm_SendCancelCharacterActions(*(int*) (actionRecord + 0x8c + treffer_zahl * 4));
						ch_StartMovement(
							*(int*) (actionRecord + 0x8c + treffer_zahl * 4),
							*(int*) (skript_hnd + 1),
							*(int*) (ziel_abfrage + 2),
							0,
							0,
							"Raubzug"
						);
						anzahl++;
						gm_GetScaledEntitySkill((char*) raueber, 2);
						((void (*)(int, int, int, int))
							 he_AssignActionSlot)(skript_hnd, 0, *(unsigned short*) raueber, 0);
					}
				}
			}
			treffer_zahl = 1;
			gm_TryRecordCrime(
				0x17,
				1,
				*(int*) ((char*) &(
							 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						 )[((HE_ACTION_RECORD*) actionRecord)->house] +
						 4),
				*(int*) (zeile + 4),
				rec1->entity_id.s32
			);
		}
		else {
			treffer_zahl = 0;
		}
		if (he_HasNoActiveAction0x62((char*) rec1) == 0 || treffer_zahl == 0) {
			goto search_action_target;
		}
		nachricht_buf[0] = ""[0];
		memset(nachricht_buf + 1, 0, 0x3ff);
		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		anfrage = (int) gm_QueryEntities(rec1->object_list_head.s32, 2, 6, 0, 0x2a);
		gm_EvalEntityInventoryValue((char*) rec1, anforderung);
		wert = (*anforderung * 0.35);
		io_FormatTextBuffer(namen_buf, (int) "$Z%T$A", wert);
		strcat(nachricht_buf, namen_buf);
		cm_RequestMoveCredits(*(int*) (entity_id + 4), *(int*) (zeile + 4), gm_ActiveTownIndex, wert);
		cm_BeginPacketFieldDelta((char*) skript_hnd, *(int*) (skript_hnd + 1));
		cm_AppendPacketFieldValue(4, 1, 0x69, &wert);
		cm_RequestChangeAttribute();
		if (anfrage != 0) {
			if (i != 0) {
				skript_hnd = (int) gm_QueryEntities(*(int*) (anfrage + 0x14), 1, 5);
				while (skript_hnd != 0) {
					if (gm_RandomMod(100) > 0x32) {
						treffer_zahl = gm_GetMsgField((void*) anfrage, (int*) skript_hnd);
						treffer_zahl = ((double) treffer_zahl * ((double) anzahl * 0.1));
						if (treffer_zahl < 1) {
							treffer_zahl = 1;
						}
						sprintf(
							namen_buf,
							"%i %s$A",
							treffer_zahl,
							*(int*) (*(unsigned short*) skript_hnd * 8 +
									 (int) &txt_TextTable.txt_TextEntries[TXT_OBJEKT_NAMES])
						);
						strcat(nachricht_buf, namen_buf);
						cm_SendSellObjekt(
							*(int*) (i + 2),
							*(int*) (anfrage + 2),
							*(unsigned short*) skript_hnd,
							treffer_zahl,
							gm_ActiveTownIndex,
							0
						);
						wert =
							((double) gm_GetSeasonPrice(*(unsigned short*) skript_hnd, gm_ActiveTownIndex) *
								 treffer_zahl +
							 wert);
					}
					skript_hnd = (int) gm_NextEntityQueryMatch();
				}
			}
			else {
				memcpy(
					nachricht_buf,
					"Leider besitzt Ihr keinen Lagerraum und m\xfc\xdft einiges Diebsgut zur\xfc"
					"cklassen!",
					0x4c
				);
			}
		}
		anfrage = (int) gm_GetEntityTableEntry((char*) entity_id);
		if (anfrage != 0) {
			*(int*) (anfrage + 0x14) = *(int*) (anfrage + 0x14) + wert;
		}
		if (*(char*) (entity_id + 2) == 6 || *(char*) (entity_id + 2) == 7) {
			io_FormatTextBuffer(text_buf, 0x1a85, *(unsigned short*) zeile, rec1);
			strcat(text_buf, nachricht_buf);
			he_MessageBoxQuickjump(
				*(int*) (entity_id + 4),
				*(int*) (entity_id + 4),
				text_buf,
				1,
				0x5f0,
				rec1->entity_id.s32,
				-1,
				0,
				""
			);
		}
		if (*(char*) (zeile + 2) == 6 || *(char*) (zeile + 2) == 7) {
			io_FormatTextBuffer(text_buf, 0x1a86, rec1, wert);
			he_MessageBoxQuickjump(
				*(int*) (zeile + 4),
				*(int*) (zeile + 4),
				text_buf,
				0,
				0x5f0,
				rec1->entity_id.s32,
				-1,
				0,
				""
			);
		}
		goto tail;
	search_action_target:
		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		if (!rec1) {
			goto tail;
		}
		if (*(char*) (entity_id + 2) == 6 || *(char*) (entity_id + 2) == 7) {
			io_FormatTextBuffer(text_buf, 0x19e7, *(unsigned short*) zeile, rec1, 0x19c1);
			he_MessageBoxQuickjump(
				*(int*) (entity_id + 4),
				*(int*) (entity_id + 4),
				text_buf,
				1,
				0x5f0,
				rec1->entity_id.s32,
				-1,
				0,
				""
			);
		}
		if (*(char*) (zeile + 2) == 6 || *(char*) (zeile + 2) == 7) {
			io_FormatTextBuffer(text_buf, 0x19e9, rec1);
			he_MessageBoxQuickjump(
				*(int*) (zeile + 4),
				*(int*) (zeile + 4),
				text_buf,
				1,
				0x5f0,
				rec1->entity_id.s32,
				-1,
				0,
				0
			);
		}
		goto tail;
	}
	case -2:
	case -1: {
		ENTITY_SLOT* raueber;

		skript_hnd = (int) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_b0);
		if (skript_hnd != 0) {
			anfrage = (int) gm_SetupEntityQuery((char*) skript_hnd);
		}
		for (i = 0; i < 8; i++) {
			if (*(int*) (actionRecord + 0x8c + i * 4) != -1) {
				raueber = gm_LookupEntityRecordById(*(int*) (actionRecord + 0x8c + i * 4));
				if (raueber != 0) {
					cm_SendCancelCharacterActions(*(int*) (actionRecord + 0x8c + i * 4));
					if (skript_hnd != 0 && anfrage != 0) {
						ch_StartMovement(
							*(int*) (actionRecord + 0x8c + i * 4),
							*(int*) (skript_hnd + 1),
							*(int*) (anfrage + 2),
							0,
							0,
							"Raubzug"
						);
					}
					else {
						ch_StartMovement(*(int*) (actionRecord + 0x8c + i * 4), -1, -1, 0, 0, "Raubzug");
					};
					he_AssignActionSlot(0, 0, *(unsigned short*) raueber, 0);
				}
			}
		}
		break;
	}
	default:
		return;
	}
tail:
	he_FreeAction(actionRecord);
}

/* --- he_InitAction0x7c.c --- */

/* ADDRESS: GOLDDETL 0x00555c30 */
/* ADDRESS: GOLDDE 0x00567620 */
void he_InitAction0x7c(char* action)
{
	*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 0x14, 0);
}

/* --- he_RunEntityFatigue.c --- */

float gm_CalcActionCompletionTime(int idx, int* info);

/* Drives the dozing state of one entity: a negative record flag resets the
 * timer, a sub-1.0 rest value keeps it idle for 0x14, otherwise a 0x25 packet
 * is queued and the record is marked busy. */
/* ADDRESS: GOLDTL 0x0056fcb0 */
/* ADDRESS: GOLDDETL 0x00555c70 */
/* ADDRESS: GOLDDE 0x00567660 */
/* ADDRESS: GOLD 0x00567900 */
void he_RunEntityFatigue(char* e)
{
	int info[4];
	char msg[0xf8];
	int state;

	state = ((HE_ACTION_RECORD*) e)->action_state;
	if (state < -2) {
		return;
	}
	if (state >= 0) {
		if (state != 0) {
			return;
		}
		if ((*(int*) (spiel_ActorSlots.gm_EntitySlotTable + (((HE_ACTION_RECORD*) e)->house) * 0x21c + 0x1c8) &
			 0x80000000) != 0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_ClockTimestampNow;
			gm_AddTime(e + 0x52, 4, 0, 0);
			return;
		}
		if (gm_CalcActionCompletionTime(((HE_ACTION_RECORD*) e)->house, info) >= 1.0) {
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x25;
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
			msg[0x36] = 9;
			*(int*) (msg + 0x60) = 2;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
				*(int*) (spiel_ActorSlots.gm_EntitySlotTable + (((HE_ACTION_RECORD*) e)->house) * 0x21c + 4);
			*(int*) (msg + 0x58) =
				*(int*) (spiel_ActorSlots.gm_EntitySlotTable + (((HE_ACTION_RECORD*) e)->house) * 0x21c + 4);
			cm_SendCopyEntityData(msg);
			*(int*) (spiel_ActorSlots.gm_EntitySlotTable + (((HE_ACTION_RECORD*) e)->house) * 0x21c + 0x1c8) |=
				0x80000000;
			*(pos14_7f4c00*) (e + 0x52) = gm_ClockTimestampNow;
			gm_AddTime(e + 0x52, 4, 0, 0);
			return;
		}
		*(pos14_7f4c00*) (e + 0x52) = gm_ClockTimestampNow;
		gm_AddTime(e + 0x52, 0, 0x14, 0);
	}
	else {
		he_FreeAction(e);
	}
}

/* --- he_OpenHelpEvents.c --- */

/* SIZE 0x10 */
struct helpev {
	int a;
	int b;
	int c;
	int label;
};

int txt_FindEntryIndex(char*);
int atoi(const char*);
extern char main_GamePath[];

/* ADDRESS: GOLDDETL 0x00555e20 */
/* ADDRESS: GOLDDE 0x00567810 */
void he_OpenHelpEvents(char* name)
{
	char delim[2] = ":";
	char line[0x100];
	char label[0x100];
	char path[0x104];
	char msg[0x400];
	FILE* f;
	int n;
	char* tok;
	int i;

	sprintf(path, "%s\\tutorial\\%s.ini", main_GamePath, name);
	memset(((struct helpev*) he_actions_Storage.he_HelpEvents), 0, sizeof(struct helpev[0x80]));
	f = fopen(path, "rt");
	if (f == 0) {
		MessageBoxA(0, "he_OpenHelpEvents(): Could not open help-definition!", "Error", 0x30);
		return;
	}
	n = 0;
	do {
		memset(line, 0, sizeof(line));
		fgets(line, 0x100, f);
		if (strstr(line, "//") == 0) {
			i = 0;
			for (tok = strtok(line, delim); tok != 0; tok = strtok(0, delim)) {
				if (i == 0) {
					strcpy(label, tok);
					((struct helpev*) he_actions_Storage.he_HelpEvents)[n].label = txt_FindEntryIndex(label);
					if (((struct helpev*) he_actions_Storage.he_HelpEvents)[n].label == -1) {
						sprintf(msg, "he_OpenHelpEvents(): invalid textlabel:%s", label);
					}
				}
				else if (i == 1) {
					((struct helpev*) he_actions_Storage.he_HelpEvents)[n].a = atoi(tok);
				}
				else if (i == 2) {
					((struct helpev*) he_actions_Storage.he_HelpEvents)[n].b = atoi(tok);
				}
				else if (i == 3) {
					((struct helpev*) he_actions_Storage.he_HelpEvents)[n].c = atoi(tok);
				}
				i++;
			}
			n++;
			if (n > 0x80) {
				return;
			}
		}
	} while (!feof(f));
	fclose(f);
}

/* --- he_OpenProfessionHelpEvents.c --- */

/* SIZE 0x21c */

/* ADDRESS: GOLDDETL 0x00555fc0 */
/* ADDRESS: GOLDDE 0x005679b0 */
void he_OpenProfessionHelpEvents(char* o)
{
	int k;

	k = gm_MapEntityStatRange(
		((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot])
			->stat_category
	);
	if (k == 1 || k == 2 || k == 3) {
		he_OpenHelpEvents("help_events_hw");
	}
	else if (k == 5 || k == 6) {
		he_OpenHelpEvents("help_events_alpa");
	}
	else if (k == 7) {
		he_OpenHelpEvents("help_events_kirche");
	}
	else if (k == 4) {
		he_OpenHelpEvents("help_events_wirt");
	}
	else if (k == 11) {
		he_OpenHelpEvents("help_events_dieb");
	}
	*(pos14_7f4c00*) (o + 0x52) = gm_ClockTimestampNow;
	*(int*) (o + 0x52) = (*(int*) he_actions_Storage.he_HelpEvents);
	*(short*) (o + 0x56) = (*(short*) ((char*) he_actions_Storage.he_HelpEvents + 0x4));
	*(int*) (o + 0x58) = (*(int*) ((char*) he_actions_Storage.he_HelpEvents + 0x8));
}

/* --- he_RunEvent0x83TextQueue.c --- */
/* SIZE 0x10 */
struct step {
	int when;
	short dur;
	short pad;
	int arg;
	int msg;
};

/* SIZE 0x21c */

/* ADDRESS: GOLDDETL 0x00556090 */
/* ADDRESS: GOLDDE 0x00567a80 */
void he_RunEvent0x83TextQueue(char* u)
{
	int t;

	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case -2:
	case -1:
		he_FreeAction(u);
		break;
	case 0:
		t = ((struct step*) he_actions_Storage.he_HelpEvents)[((HE_ACTION_RECORD*) u)->f_ac.s32].msg;
		if (t != 0 && t != -1 && io_GameOptions.io_OptHelpEvents != 0) {
			he_PostEntityMessage(
				((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id,
				-1,
				txt_TextTable.txt_TextEntries[t],
				0x40,
				0x5f9,
				0
			);
		}
		(((HE_ACTION_RECORD*) u)->f_ac.s32)++;
		if (((struct step*) he_actions_Storage.he_HelpEvents)[((HE_ACTION_RECORD*) u)->f_ac.s32].msg == 0) {
			((HE_ACTION_RECORD*) u)->action_state = 1;
			return;
		}
		*(pos14_7f4c00*) (u + 0x52) = gm_ClockTimestampNow;
		((HE_ACTION_RECORD*) u)->due_year =
			((struct step*) he_actions_Storage.he_HelpEvents)[((HE_ACTION_RECORD*) u)->f_ac.s32].when;
		((HE_ACTION_RECORD*) u)->due_hour.s16 =
			((struct step*) he_actions_Storage.he_HelpEvents)[((HE_ACTION_RECORD*) u)->f_ac.s32].dur;
		((HE_ACTION_RECORD*) u)->due_minute =
			((struct step*) he_actions_Storage.he_HelpEvents)[((HE_ACTION_RECORD*) u)->f_ac.s32].arg;
		break;
	}
}

/* --- he_InitEvent0x84Rumors.c --- */

/* ADDRESS: GOLDDETL 0x00556190 */
/* ADDRESS: GOLDDE 0x00567b80 */
void he_InitEvent0x84Rumors(char* action)
{
	pos14_7f4c00* ts;

	ts = (pos14_7f4c00*) (action + 0x52);
	*ts = gm_ClockTimestampNow;
	if (he_StartHandlungSearch(1, 0, 0x83) != 0) {
		ts->a = gm_ClockTimestampNow.a + 4;
	}
	else {
		ts->a = gm_ClockTimestampNow.a;
	}
	*(short*) (action + 0x56) = 8;
	*(int*) (action + 0x58) = 0;
	gm_GenerateShuffledIndices(0x1a, he_RumorMessageOrder);
}

/* --- he_RunEvent0x84Rumors.c --- */
/* SIZE 0x21c */

/* ADDRESS: GOLDDETL 0x00556210 */
/* ADDRESS: GOLDDE 0x00567c00 */
void he_RunEvent0x84Rumors(char* u)
{
	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case -2:
	case -1:
		he_FreeAction(u);
		break;
	case 0:
		if (io_GameOptions.io_OptHints != 0) {
			he_PostEntityMessage(
				(&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot])->entity_id,
				-1,
				txt_TextTable
					.txt_TextEntries[8348 + (((int*) he_RumorMessageOrder)[((HE_ACTION_RECORD*) u)->f_ac.s32])],
				0,
				0x5f9,
				0
			);
			(((HE_ACTION_RECORD*) u)->f_ac.s32)++;
			if (((HE_ACTION_RECORD*) u)->f_ac.s32 > 0x1a) {
				((HE_ACTION_RECORD*) u)->action_state = 1;
			}
			*(pos14_7f4c00*) (u + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), gm_RandomMod(4) + 8, 0, 0);
		}
		else {
			*(pos14_7f4c00*) (u + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 1, 0, 0);
		}
		break;
	}
}

/* --- he_StartEvent0x85.c --- */
/* SIZE 0xe */

/* ADDRESS: GOLDDETL 0x00556330 */
/* ADDRESS: GOLDDE 0x00567d20 */
void he_StartEvent0x85(char* e)
{
	*(pos14_7f4c00*) (e + 0x52) = (*&gm_ClockTimestampNow);
	*(short*) (e + 0x56) = 7;
	*(int*) (e + 0x58) = 0;
}

/* --- he_RunEvent0x85.c --- */
/* SIZE 0x21c */

char* gm_AddObjekt(void);
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);

/* ADDRESS: GOLDDETL 0x00556370 */
/* ADDRESS: GOLDDE 0x00567d60 */
void he_RunEvent0x85(char* action)
{
	char* candidates[0x40];
	int candidate_count;
	char* entity;
	char* selected_building;

	candidate_count = 0;
	if (he_Event0x85Enabled == 0) {
		((HE_ACTION_RECORD*) action)->action_state = -1;
	}
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		if (gm_InWorldHud != 0) {
			((ENTITY_RECORD_VIEW*) ((char*) (&spiel_ActorSlots
												  .gm_EntitySlotTable)))[((HE_ACTION_RECORD*) action)->house]
				.entity_type = 5;
			(((HE_ACTION_RECORD*) action)->action_state)++;
		}
		break;
	case 1:
		if ((*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) >= 0x16) {
			(((HE_ACTION_RECORD*) action)->action_state)++;
			break;
		}
		for (entity = gm_StartFilteredEntitySearch(1, 4, ((HE_ACTION_RECORD*) action)->house);
			 entity != 0 && candidate_count < 0x40;
			 entity = gm_FindNextFilteredEntity()) {
			candidates[candidate_count++] = entity;
		}
		candidates[candidate_count++] = gm_MarketEntity;
		if (candidate_count != 0) {
			selected_building = candidates[gm_RandomMod(candidate_count)];
			if (gm_RandomMod(4) != 0 && selected_building != gm_MarketEntity &&
				((entity = gm_FindBuildingPrimarySlot(selected_building)) != 0 ||
				 (entity = gm_SetupEntityQuery(selected_building)) != 0)) {
				d2_EnterBuildingObjekt(selected_building, *(int*) (entity + 2), "");
			}
			else {
				d2_EnterBuildingObjekt(selected_building, -1, "");
			}
		}
		*(pos14_7f4c00*) (action + 0x52) = gm_ClockTimestampNow;
		((HE_ACTION_RECORD*) action)->due_hour.s16 += gm_RandomMod(2);
		((HE_ACTION_RECORD*) action)->due_minute = gm_RandomMod(0x3c);
		break;
	case 2:
		((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) action)->house]
			.entity_type = 6;
	case -2:
	case -1:
		he_FreeAction((void*) action);
		break;
	}
}

/* --- he_StartTradeCartRoutes.c --- */

/* ADDRESS: GOLDTL 0x00570550 */
/* ADDRESS: GOLDDETL 0x00556510 */
/* ADDRESS: GOLDDE 0x00567f00 */
/* ADDRESS: GOLD 0x005681a0 */
void he_StartTradeCartRoutes(char* p)
{
	*(pos14_7f4c00*) (p + 0x52) = gm_ClockTimestampNow;
	*(int*) (p + 0x84) = -1;
	*(short*) (p + 0x56) = 6;
	*(int*) (p + 0x58) = 0;
}

/* --- he_ProcessTradeCartRoute.c --- */

extern float eval_ObjektPreis2Credits(int id, int pct);
extern void* gm_EntityAccumulate(void* record);

#pragma pack(push, 1)
typedef struct {
	unsigned char p00[4];
	unsigned char f04;
	unsigned char p05[3];
	int f08;
	int f0c;
	unsigned char p10[0x18];
	pos14_7f4c00 timestamp;
	unsigned char e36;
	unsigned char p37[0x21];
	int f58;
	int f5c;
	int f60;
	int f64;
	unsigned char p68[0x1c];
	int f84;
	unsigned char p88[0x16];
	unsigned char f9e;
	unsigned char p_9f[0x59];
} TIME_JOB;
#pragma pack(pop)

/* ADDRESS: GOLDTL 0x005705a0 */
/* ADDRESS: GOLDDETL 0x00556560 */
/* ADDRESS: GOLDDE 0x00567f50 */
void he_ProcessTradeCartRoute(int action, OBJECT_INSTANCE* rec)
{
	ROUTING_NODE* route_point;
	char* target_building;
	char* entity;
	char* found;
	int steps[5];
	int age;
	int next;
	int threshold;
	int value;
	unsigned char previous;
	float price;

	if (*(int*) (((char*) rec) + 0x24) != 0) {
		return;
	}
	entity = (char*) gm_ResolveParentEntity((short*) rec);
	threshold = (gm_RandomMod(0x20) & 0xffff) + 0x28;
	age = (unsigned char) rec->condition_percent.c;
	if (age < threshold) {
		TIME_JOB job;
		unsigned int eid;
		memset(&job, 0, sizeof(job));
		eid = ((ENTITY_SLOT*) entity)->entity_id.u32;
		job.f08 = eid;
		job.f0c = eid;
		job.f04 = 0x10;
		job.e36 = 1;
		job.timestamp = *(pos14_7f4c00*) &gm_ClockTimestampNow;
		gm_AddTime(&job.timestamp, 0, 0, 10);
		job.f58 = rec->entity_id.u32;
		job.f64 = 5;
		job.f84 = 0;
		job.f5c = 100 - (unsigned char) rec->condition_percent.c;
		price = eval_ObjektPreis2Credits(rec->type.u16, 100) * 0.008f;
		value = (price * (float) (100 - (unsigned char) rec->condition_percent.c));
		cm_RequestMoveCredits(-1, ((ENTITY_SLOT*) entity)->entity_id.u32, gm_ActiveTownIndex, value);
		cm_SendCopyEntityData((char*) &job);
		return;
	}
	route_point = (ROUTING_NODE*) gm_GetChainNodeAtIndex(rec->route_points.u32, rec->transport_route_index.u32);
	target_building = route_point != 0 ? gm_SearchTable67(route_point->target_table_id) : 0;
	if (target_building != 0) {
		TIME_JOB job;
		if (rec->transport_route_index.s32 == 0) {
			previous = rec->transport_step_progress;
			steps[0] = 0x0c;
			steps[1] = 8;
			steps[2] = 4;
			steps[3] = 2;
			steps[4] = 0;
			next = steps[(unsigned char) rec->transport_step_pattern_index];
			rec->transport_step_progress = (previous + 1);
			if ((int) (unsigned char) (previous + 1) < next) {
				return;
			}
			rec->transport_step_progress = 0;
		}
		if (ch_IsEntityNearBuildingDoor(rec, target_building) != 0 &&
			(gm_IsWarehouse(target_building) == 0 ||
			 rec->parent_entity_id.s32 == *(int*) ((char*) he_TradeCartSearchList + 1))) {
			int next_idx;
			next = rt_CountRoutePoints((char*) rec->route_points.u32);
			next_idx = rec->transport_route_index.s32 + 1;
			if (next_idx >= next) {
				next_idx = 0;
			}
			cm_BeginPacketFieldDelta((char*) rec, rec->entity_id.u32);
			cm_AppendCommandSyncField(4, 1, (int) (((char*) rec) + 0x2d) - (int) cm_AttrDeltaBase, &next_idx);
			*(unsigned int*) (action + 0x84) = ((unsigned int (*)(void)) cm_SendSetAttribute)();
			return;
		}
		found = gm_EntityAccumulate(rec);
		if (found != 0) {
			memset(&job, 0, sizeof(job));
			job.f04 = 0x0f;
			job.f08 = ((ENTITY_SLOT*) entity)->entity_id.u32;
			job.f0c = -1;
			job.e36 = 2;
			job.timestamp = *(pos14_7f4c00*) &gm_ClockTimestampNow;
			job.f58 = rec->entity_id.u32;
			job.f5c = *(unsigned int*) (found + 1);
			job.f60 = *(unsigned int*) (target_building + 1);
			job.f9e = 1;
			cm_SendCopyEntityData((char*) &job);
		}
	}
}

/* Timed action 0xA6 (route supervisor) FINISH: once the linked record is gone or the
 * phase is 0, walks every matching cart and hands it to he_ProcessTradeCartRoute, then reschedules. */
/* ADDRESS: GOLDTL 0x00570870 */
/* ADDRESS: GOLDDETL 0x00556830 */
/* ADDRESS: GOLDDE 0x00568220 */
/* ADDRESS: GOLD 0x005684c0 */
void he_RunRouteSupervisor(char* h)
{
	char* e;
	int phase;

	if (!gm_InWorldHud) {
		return;
	}
	if (((HE_ACTION_RECORD*) h)->pending_command_id != -1 &&
		!cm_GetCommandStatus(((HE_ACTION_RECORD*) h)->pending_command_id)) {
		return;
	}
	phase = ((HE_ACTION_RECORD*) h)->action_state;
	((HE_ACTION_RECORD*) h)->pending_command_id = -1;
	if (phase >= -2) {
		if (phase >= 0) {
			if (phase == 0) {
				he_TradeCartSearchList = gm_StartFilteredEntitySearch(1, 0, 0x44);
				e = gm_QueryEntities(0, 2, 7, 4, 0x1d);
				if (e) {
					do {
						if (((OBJECT_INSTANCE*) e)->route_points.s32 && !(e[0x20] & 1) && !(e[0x13] & 0x20) &&
							e[0x33]) {
							he_ProcessTradeCartRoute((int) h, (OBJECT_INSTANCE*) e);
						}
						e = (char*) gm_NextEntityQueryMatch();
					} while (e);
				}
				*(pos14_7f4c00*) (h + 0x52) = *(pos14_7f4c00*) &gm_ClockTimestampNow;
				gm_AddTime(h + 0x52, 0, 0xf, 0);
			}
		}
		else {
			he_FreeAction(h);
		}
	}
}

/* --- he_RegisterActionHandlers.c --- */
void he_StartUpgradeDummy();
void he_RunUpgradeDummy();
void he_RunHireWorkerJob();
void he_InitAction0x07Kugel();
void he_AllocTransport();
void he_RunTransport();
void he_StartReparatur();
void he_StartEventMessagebox();
void he_RunEventMessagebox();
void he_RunBuildingExpansion();
void he_StartLagerErweitern();
void he_RunLagerErweitern();
void he_StartKraeuter();
void he_RunKraeuter();
void he_StartGetier();
void he_RunGetier();
void he_RunTrainierenSkill();
void he_InitAction0x17();
void he_ScheduleSabotage();
void he_RunSabotage();
void he_InitSpionage();
void he_RunSpionage();
void he_AllocPruegelAction();
void he_RunPruegel();
void he_RunBuildingOfferAction();
void he_StartGebaeudeReparieren();
void he_RunGebaeudeReparieren();
void he_StartAction0x1e();
void he_RunSetGebUpgrade();
void he_StartGebAbreissen();
void he_UpdateGebAbreissen();
void he_StartGebaeudeKaufangebot();
void he_RunSellGebaeudeObjekt();
void he_AllocKredit();
void he_RunKredit();
void he_ResetActionEndTime();
void he_RunMeisterpruefungFinish();
void he_InitMeisterpruefungNotice();
void he_RunMeisterpruefungNotice();
void he_InitMeisterpruefungPassed();
void he_RunMeisterpruefungPassed();
void he_StartAction0x27();
void he_RunAction0x27();
void he_StartErnten();
void he_UpdateErnten();
void he_InitEntlassen();
void he_HandleEntlassen();
void he_StartBefoerdern();
void he_RunBefoerdern();
void he_RunWorkerQuitAction();
void he_StartWorkerQuitAction(char* h);
void he_StartSimPersonal(char* h);
void he_StartNightWatchmanAnnouncements(char* h);
void he_RunRouteSupervisor(char* h);
void he_StartWorkerStealAction();
void he_RunWorkerBonus();
void he_StartCaptiveReleaseOffer();
void he_RunCaptiveReleaseOffer();
void he_RunDailyRoutine();
void he_StartMarktSupervisor();
void he_RunMarktSupervisor();
void he_RunEntfuehren();
void he_InitAction0x3d();
void he_RunEntfuehrungHostage();
void he_StartEinbruch();
void he_RunEinbruch();
void he_InitGebSpionage();
void he_RunGebSpionage();
void he_InitAngriff();
void he_RunAngriff();
void he_StartFireEvent();
void he_StartHausbrand();
void he_StartWeatherStorm();
void he_RunWeatherStorm();
void he_StartHeilen();
void he_RunHeilen();
void he_StartInitBetrieb();
void he_RunInitBetrieb();
void he_AllocDiePlayer();
void he_RunNightWatchmanAnnouncements();
void he_InitRaubzug();
void he_RunRaubzug();
void he_InitAction0x7c();
void he_RunEntityFatigue();
void he_OpenProfessionHelpEvents();
void he_RunEvent0x84Rumors();
void he_StartEvent0x85();
void he_RunEvent0x85();
void he_StartTradeCartRoutes();

unsigned int he_RegisterHandler(int, unsigned int, unsigned int);

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
void he_SetActionDeadlineToCurrentTime();
#define he_StartHireWorkerJob he_InitAction0x07Kugel
#define he_StartBuildingExpansion he_StartLagerErweitern
#define he_InitMeisterpruefungNotice he_SetActionDeadlineToCurrentTime
#define he_InitEntlassen he_InitGebSpionage
#define he_StartWorkerStealAction he_ResetActionEndTime
#define he_StartLoesegeld he_StartCaptiveReleaseOffer
#define he_InitAngriff he_InitGebSpionage
#define he_InitRaubzug he_InitGebSpionage
#elif defined(REBREW_GOLDDETL)
void he_StartFriedhofStealAction();
void he_StartSkillDuelEvent();
#define he_StartHireWorkerJob he_InitAction0x07Kugel
#define he_StartBuildingExpansion he_StartLagerErweitern
#define he_ResetActionEndTime he_StartFriedhofStealAction
#define he_InitMeisterpruefungNotice he_StartSkillDuelEvent
#define he_InitEntlassen he_InitAngriff
#define he_StartWorkerStealAction he_StartFriedhofStealAction
#define he_StartCaptiveReleaseOffer he_StartLoesegeld
#define he_InitGebSpionage he_InitAngriff
#define he_InitRaubzug he_InitAngriff
#endif

/* ADDRESS: GOLDTL 0x00570960 */
/* ADDRESS: GOLDDETL 0x00556920 */
/* ADDRESS: GOLDDE 0x00568310 */
unsigned int he_RegisterActionHandlers(void)
{
	if (he_RegisterHandler(2, (int) he_StartUpgradeDummy, (int) he_RunUpgradeDummy)) {
		return 1;
	}
	if (he_RegisterHandler(6, (int) he_StartHireWorkerJob, (int) he_RunHireWorkerJob)) {
		return 1;
	}
	if (he_RegisterHandler(7, (int) he_InitAction0x07Kugel, (int) he_RunHireMasterJob)) {
		return 1;
	}
	if (he_RegisterHandler(0xf, (int) he_AllocTransport, (int) he_RunTransport)) {
		return 1;
	}
	if (he_RegisterHandler(0x10, (int) he_StartReparatur, (int) he_RunObjektReparatur)) {
		return 1;
	}
	if (he_RegisterHandler(0x11, (int) he_StartEventMessagebox, (int) he_RunEventMessagebox)) {
		return 1;
	}
	if (he_RegisterHandler(0x12, (int) he_StartBuildingExpansion, (int) he_RunBuildingExpansion)) {
		return 1;
	}
	if (he_RegisterHandler(0x13, (int) he_StartLagerErweitern, (int) he_RunLagerErweitern)) {
		return 1;
	}
	if (he_RegisterHandler(0x14, (int) he_StartKraeuter, (int) he_RunKraeuter)) {
		return 1;
	}
	he_RegisterActionMeta(0x14, 0, 1, 0x500, 0xae);
	if (he_RegisterHandler(0x15, (int) he_StartGetier, (int) he_RunGetier)) {
		return 1;
	}
	he_RegisterActionMeta(0x15, "Getier", 1, 0x500, 0xae);
	if (he_RegisterHandler(0x16, (int) he_InitTrainieren, (int) he_RunTrainierenSkill)) {
		return 1;
	}
	he_RegisterActionMeta(0x16, "Trainieren", 0, 0x509, -1);
	if (he_RegisterHandler(0x17, (int) he_InitAction0x17, (int) he_RunAction0x17)) {
		return 1;
	}
	if (he_RegisterHandler(0x19, (int) he_ScheduleSabotage, (int) he_RunSabotage)) {
		return 1;
	}
	if (he_RegisterHandler(0x18, (int) he_InitSpionage, (int) he_RunSpionage)) {
		return 1;
	}
	if (he_RegisterHandler(0x1a, (int) he_AllocPruegelAction, (int) he_RunPruegel)) {
		return 1;
	}
	if (he_RegisterHandler(0x1b, (int) he_StartGebVerkaufen, (int) he_RunBuildingOfferAction)) {
		return 1;
	}
	if (he_RegisterHandler(0x1c, (int) he_StartGebaeudeReparieren, (int) he_RunGebaeudeReparieren)) {
		return 1;
	}
	if (he_RegisterHandler(0x1e, (int) he_StartAction0x1e, (int) he_RunSetGebUpgrade)) {
		return 1;
	}
	if (he_RegisterHandler(0x20, (int) he_StartGebAbreissen, (int) he_UpdateGebAbreissen)) {
		return 1;
	}
	if (he_RegisterHandler(0x21, (int) he_StartGebaeudeKaufangebot, (int) he_RunGebaeudeKaufangebot)) {
		return 1;
	}
	if (he_RegisterHandler(0x1f, (int) he_StartSellGebaeudeObjekt, (int) he_RunSellGebaeudeObjekt)) {
		return 1;
	}
	if (he_RegisterHandler(0x23, (int) he_AllocKredit, (int) he_RunKredit)) {
		return 1;
	}
	if (he_RegisterHandler(0x24, (int) he_ResetActionEndTime, (int) he_RunMeisterpruefungFinish)) {
		return 1;
	}
	if (he_RegisterHandler(0x25, (int) he_InitMeisterpruefungNotice, (int) he_RunMeisterpruefungNotice)) {
		return 1;
	}
	if (he_RegisterHandler(0x26, (int) he_InitMeisterpruefungPassed, (int) he_RunMeisterpruefungPassed)) {
		return 1;
	}
	if (he_RegisterHandler(0x27, (int) he_StartAction0x27, (int) he_RunAction0x27)) {
		return 1;
	}
	if (he_RegisterHandler(0x28, (int) he_StartErnten, (int) he_UpdateErnten)) {
		return 1;
	}
	he_RegisterActionMeta(0x28, 0, 1, 0x4ff, 0xbc);
	if (he_RegisterHandler(0x31, (int) he_InitEntlassen, (int) he_HandleEntlassen)) {
		return 1;
	}
	if (he_RegisterHandler(0x32, (int) he_StartBefoerdern, (int) he_RunBefoerdern)) {
		return 1;
	}
	if (he_RegisterHandler(0x33, (int) he_StartWorkerQuitAction, (int) he_RunWorkerQuitAction)) {
		return 1;
	}
	if (he_RegisterHandler(0x34, (int) he_StartWorkerStealAction, (int) he_RunWorkerStealAction)) {
		return 1;
	}
	if (he_RegisterHandler(0x38, (int) he_InitAction0x38, (int) he_RunWorkerBonus)) {
		return 1;
	}
	if (he_RegisterHandler(0x39, (int) he_StartCaptiveReleaseOffer, (int) he_RunCaptiveReleaseOffer)) {
		return 1;
	}
	if (he_RegisterHandler(0x3a, (int) he_StartSimPersonal, (int) he_RunDailyRoutine)) {
		return 1;
	}
	if (he_RegisterHandler(0x3b, (int) he_StartMarktSupervisor, (int) he_RunMarktSupervisor)) {
		return 1;
	}
	if (he_RegisterHandler(0x3c, (int) he_StartEntfuehren, (int) he_RunEntfuehren)) {
		return 1;
	}
	he_RegisterActionMeta(0x3c, 0, 0, 0x504, -1);
	if (he_RegisterHandler(0x3d, (int) he_InitAction0x3d, (int) he_RunEntfuehrungHostage)) {
		return 1;
	}
	if (he_RegisterHandler(0x3e, (int) he_StartLoesegeld, (int) gm_HandleLoesegeld)) {
		return 1;
	}
	if (he_RegisterHandler(0x3f, (int) he_StartEinbruch, (int) he_RunEinbruch)) {
		return 1;
	}
	he_RegisterActionMeta(0x3f, 0, 0, 0x50a, -1);
	if (he_RegisterHandler(0x40, (int) he_InitGebSpionage, (int) he_RunGebSpionage)) {
		return 1;
	}
	he_RegisterActionMeta(0x40, 0, 0, 0x503, -1);
	if (he_RegisterHandler(0x48, (int) he_StartUeberfall, (int) he_RunUeberfall)) {
		return 1;
	}
	he_RegisterActionMeta(0x48, 0, 0, 0x502, -1);
	if (he_RegisterHandler(0x49, (int) he_InitAngriff, (int) he_RunAngriff)) {
		return 1;
	}
	he_RegisterActionMeta(0x49, 0, 0, 0x50a, -1);
	if (he_RegisterHandler(0x4e, (int) he_StartFireEvent, (int) he_RunFireEvent)) {
		return 1;
	}
	if (he_RegisterHandler(0x4f, (int) he_StartHausbrand, (int) he_RunHausbrand)) {
		return 1;
	}
	if (he_RegisterHandler(0x50, (int) he_StartWeatherStorm, (int) he_RunWeatherStorm)) {
		return 1;
	}
	if (he_RegisterHandler(0x6c, (int) he_StartHeilen, (int) he_RunHeilen)) {
		return 1;
	}
	he_RegisterActionMeta(0x6c, "Heilen", 0, 0x505, -1);
	if (he_RegisterHandler(0x6e, (int) he_StartInitBetrieb, (int) he_RunInitBetrieb)) {
		return 1;
	}
	if (he_RegisterHandler(0x71, (int) he_AllocDiePlayer, (int) he_RunDeathAnimation)) {
		return 1;
	}
	if (he_RegisterHandler(0x72, (int) he_AllocKillPlayer, (int) he_RunCharacterDeath)) {
		return 1;
	}
	if (he_RegisterHandler(0x73, (int) he_StartNightWatchmanAnnouncements, (int) he_RunNightWatchmanAnnouncements)) {
		return 1;
	}
	if (he_RegisterHandler(0x75, (int) he_InitRaubzug, (int) he_RunRaubzug)) {
		return 1;
	}
	he_RegisterActionMeta(0x75, 0, 0, 0x502, -1);
	if (he_RegisterHandler(0x7c, (int) he_InitAction0x7c, (int) he_RunEntityFatigue)) {
		return 1;
	}
	if (he_RegisterHandler(0x83, (int) he_OpenProfessionHelpEvents, (int) he_RunEvent0x83TextQueue)) {
		return 1;
	}
	if (he_RegisterHandler(0x84, (int) he_InitEvent0x84Rumors, (int) he_RunEvent0x84Rumors)) {
		return 1;
	}
	if (he_RegisterHandler(0x85, (int) he_StartEvent0x85, (int) he_RunEvent0x85)) {
		return 1;
	}
	if (he_RegisterHandler(0xa6, (int) he_StartTradeCartRoutes, (int) he_RunRouteSupervisor)) {
		return 1;
	}
	gm_GenerateShuffledIndices(0x1a, &he_RumorMessageOrder);
	return 0;
}

#if defined(REBREW_GOLD) && !defined(REBREW_GOLDDE)
/* ADDRESS: GOLD 0x00573260 */
void he_ResetActionEndTime(char* action)
{
	*(HE_END_TIME_REC*) (action + 0x52) = *(HE_END_TIME_REC*) (action + 0x44);
}
#endif

HE_ACTIONS_STORAGE he_actions_Storage;
