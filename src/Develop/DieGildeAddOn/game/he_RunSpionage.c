#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char str_Spionage_next_target_G[];
/* Spionage job.  Picks a spy target in the watched house's neighbourhood,
   books the operation and walks it through the spy states until the report
   is delivered.  State 1 scans the residential descriptors for a matching
   house type, state 2 waits for the target, state 3 hands the record over. */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/client_types.h"

extern char gm_EntitySlotTable[];
#include "game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#ifdef REBREW_GOLD
extern unsigned char* lpGebaeudeINST;
#endif
typedef struct SpyProto { unsigned char kind; unsigned char rest[0x24c]; } SpyProto;
extern pos14_7f4c00 gm_GameTime;
extern char s_6a6578[];
extern char s_67ed14[];

char* __cdecl gm_LookupEntityRecordById(int);
float __cdecl gm_GetHireWage(unsigned char*, int, int, int);
int __cdecl gm_AccumulateTyped2(char*);
int __cdecl gm_GetSeasonTreasury(char*, int);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, char*);
void __cdecl he_FreeAction(void*);
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
int __cdecl cm_GetCommandStatus(int);
char* __cdecl cm_GetCommandResult(int);
int __cdecl cm_SendSetHE(int, void*);
void __cdecl cm_RequestKillSpieler(int, int);
void __cdecl cm_SendCancelCharacterActions(unsigned int);
int __cdecl ch_StartMovement(int who, int key, int target, char* name, int mode, char* text);
void __cdecl gm_AddTime(void*, int, int, int);
int __cdecl gm_CompareGameTime(void*, void*);
int __cdecl gm_IsEntityAtBuilding(void*, void*);

/* ADDRESS: GOLD 0x0055a280 */
/* ADDRESS: GOLDTL 0x005624a0 */
/* ADDRESS: GOLDDE 0x00548670 */
void __cdecl he_RunSpionage(char* ctx)
{
	char text[0x400];
	unsigned char* rec;
	unsigned char* ent;
	BUILDING_RECORD* hit;
	ENTITY_TABLE_ENTRY* house;

	hit = 0;
	if (((HE_ACTION_RECORD*) ctx)->f_70 == -1 || ((HE_ACTION_RECORD*) ctx)->f_70 == -2) {
		if ((((HE_ACTION_RECORD*) ctx)->flags.u8 & 2)
		    && ((HE_ACTION_RECORD*) ctx)->f_d8 != -1) {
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
	if (((HE_ACTION_RECORD*) ctx)->f_84 != -1 && !cm_GetCommandStatus(((HE_ACTION_RECORD*) ctx)->f_84)) {
		return;
	}
	switch (((HE_ACTION_RECORD*) ctx)->f_70) {
	case 0:
		if (((HE_ACTION_RECORD*) ctx)->f_d8 != -1 && !cm_GetCommandStatus(((HE_ACTION_RECORD*) ctx)->f_d8)) {
			return;
		}
		ent = cm_GetCommandResult(((HE_ACTION_RECORD*) ctx)->f_d8);
		if (ent != 0) {
			house = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(gm_EntitySlotTable
			    + ((HE_ACTION_RECORD*) ctx)->house * 0x21c);
			if (house != 0) {
				house->f_28 += ((HE_ACTION_RECORD*) ctx)->f_e4;
			}
			((HE_ACTION_RECORD*) ctx)->f_d8 = *(int*) (ent + 4);
			cm_RequestTransferCurrencyNoKill(-1, *(int*) (gm_EntitySlotTable
			    + ((HE_ACTION_RECORD*) ctx)->house * 0x21c + 4), gm_ActiveTownIndex, ((HE_ACTION_RECORD*) ctx)->f_e4);
			he_AssignActionSlot(0, 0, *(unsigned short*) ent, ctx);
			*(pos14_7f4c00*)(ctx + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) ctx)->f_84 = cm_SendSetHE(1, ctx);
			return;
		}
		((HE_ACTION_RECORD*) ctx)->f_d8 = -1;
		*(pos14_7f4c00*)(ctx + 0x52) = *(pos14_7f4c00*)(ctx + 0xc8);
		((HE_ACTION_RECORD*) ctx)->f_84 = cm_SendSetHE(4, ctx);
		return;
	case 1:
	{
		int mask;
		int mask2;
		int tries;
		int idx;
		unsigned char* proto;

		idx = ((HE_ACTION_RECORD*) ctx)->f_bc;
		tries = 0x100;
		do {
			hit = (BUILDING_RECORD*) (lpGebaeudeINST + idx * 0xa9);
			proto = (unsigned char*)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[hit->type.u8];
			mask = 0;
			mask2 = 0;
			if ((((BUILDING_PROTOTYPE*)proto)->category) > 0x1f) {
				mask2 = 1 << ((((BUILDING_PROTOTYPE*)proto)->category) - 0x20);
			} else {
				mask = 1 << (((BUILDING_PROTOTYPE*)proto)->category);
			}
			if (((mask & 0xa7fcc3a6) || (mask2 & 1))
			    && hit->entity_id.s32 != ((HE_ACTION_RECORD*) ctx)->f_ac.s32) {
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
			((HE_ACTION_RECORD*) ctx)->f_84 = cm_SendSetHE(-1, ctx);
			return;
		}
		io_FormatTextBuffer(text, (int) &str_Spionage_next_target_G, hit);
		ent = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) ctx)->f_d8);
		if (ent != 0) {
			cm_SendCancelCharacterActions(*(int*) (ent + 4));
			ch_StartMovement(*(int*) (ent + 4), hit->entity_id.s32, -1, 0, 1, s_67ed14);
			gm_AddTime(ctx + 0x52, 0, 5, 0);
			((HE_ACTION_RECORD*) ctx)->f_b4.s32 = hit->entity_id.s32;
			((HE_ACTION_RECORD*) ctx)->f_84 = cm_SendSetHE(2, ctx);
			return;
		}
		gm_AddTime(ctx + 0x52, 0, 1, 0);
		((HE_ACTION_RECORD*) ctx)->f_84 = cm_SendSetHE(-1, ctx);
		return;
	}
	case 2:
		gm_ResolveEntityById((void**) &hit, 0, 0, ((HE_ACTION_RECORD*) ctx)->f_b4.s32);
		gm_AddTime(ctx + 0x52, 0, 5, 0);
		if (hit == 0) {
			((HE_ACTION_RECORD*) ctx)->f_84 = cm_SendSetHE(-1, ctx);
			return;
		}
		ent = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) ctx)->f_d8);
		if (ent == 0) {
			gm_AddTime(ctx + 0x52, 0, 1, 0);
			((HE_ACTION_RECORD*) ctx)->f_84 = cm_SendSetHE(-1, ctx);
			return;
		}
		if (gm_IsEntityAtBuilding(ent, hit) == 0) {
			((HE_ACTION_RECORD*) ctx)->f_70 = 2;
			gm_AddTime(ctx + 0x52, 0, 5, 0);
			((HE_ACTION_RECORD*) ctx)->f_84 = cm_SendSetHE(2, ctx);
			return;
		}
		gm_ResolveEntityById((void**) &hit, 0, 0, ((HE_ACTION_RECORD*) ctx)->f_ac.s32);
		if (hit != 0 && hit->slot_index.u16 != 0xffff) {
			if (gm_CompareGameTime(ctx + 0xc8, &gm_GameTime) == -1) {
				cm_SendCancelCharacterActions(*(int*) (ent + 4));
				ch_StartMovement(*(int*) (ent + 4), hit->entity_id.s32,
				    -1, 0, 1, s_67ed14);
				((HE_ACTION_RECORD*) ctx)->f_84 = cm_SendSetHE(3, ctx);
				return;
			}
			((HE_ACTION_RECORD*) ctx)->f_84 = cm_SendSetHE(1, ctx);
			return;
		}
		((HE_ACTION_RECORD*) ctx)->f_84 = cm_SendSetHE(-1, ctx);
		return;
	case 3:
		gm_AddTime(ctx + 0x52, 0, 5, 0);
		gm_ResolveEntityById((void**) &hit, 0, 0, ((HE_ACTION_RECORD*) ctx)->f_ac.s32);
		if (hit != 0 && hit->slot_index.u16 != 0xffff) {
			ent = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) ctx)->f_d8);
			if (ent != 0 && gm_IsEntityAtBuilding(ent, hit) == 0) {
				((HE_ACTION_RECORD*) ctx)->f_70 = 3;
				gm_AddTime(ctx + 0x52, 0, 5, 0);
				((HE_ACTION_RECORD*) ctx)->f_84 = cm_SendSetHE(3, ctx);
				return;
			}
			rec = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) ctx)->f_c4.s32);
			if (rec != 0) {
				io_FormatTextBuffer(text, 0x1734, ((ENTITY_SLOT*) rec)->entity_index.u16);
				he_PostEntityMessage(*(int*) (gm_EntitySlotTable
				    + ((HE_ACTION_RECORD*) ctx)->house * 0x21c + 4),
				    -1, text, 0, 0x5fa, 0);
			}
		}
		((HE_ACTION_RECORD*) ctx)->f_84 = cm_SendSetHE(-1, ctx);
		return;
	case 4:
		gm_AddTime(ctx + 0x52, 0, 1, 0);
		((HE_ACTION_RECORD*) ctx)->f_84 = cm_SendSetHE(-1, ctx);
		return;
	default:
		return;
	}
}
