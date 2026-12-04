/* Resident-capacity message job.  A four-state machine: wait for the clock,
   book the move-in, wait for the booking to be accepted, then take one
   resident out of the house counters and report the result. */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern int gm_EntityIdField;
extern unsigned char gm_ActiveTownIndex;
extern pos14_7f4c00 gm_GameTime;
extern char s_675908[];
extern char s_6a625c[];
extern char s_6a5b54[];

int __cdecl gm_CompareGameTime(void*, void*);
void __cdecl gm_AddTime(void*, int, int, int);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
float __cdecl gm_GetHireWage(unsigned char*, int, int, int);
int __cdecl gm_AccumulateTyped2(char*);
int __cdecl gm_GetSeasonTreasury(char*, int);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, char*);
void __cdecl he_FreeAction(void*);
char* __cdecl cm_GetCommandResult(int);
int __cdecl cm_RequestAssignWorker(unsigned char*, int, int, int);
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
char* __cdecl gm_FindBuildingPrimarySlot(char*);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
char* __cdecl gm_FindBuildingOwner(char*);
char* __cdecl gm_GetEntityTableEntry(char*);
int __cdecl gm_RandomMod(int);

/* ADDRESS: GOLDTL 0x0055c740 */
/* ADDRESS: GOLDDE 0x00542990 */
void __cdecl he_RunHireWorkerJob(char* ctx)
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

	state = ((HE_ACTION_RECORD*) ctx)->f_70;
	switch (state) {
	case 0:
		((HE_ACTION_RECORD*) ctx)->f_70 = state + 1;
		return;
	case 1:
		if (gm_CompareGameTime(ctx + 0x52, &gm_GameTime) >= 0) {
			return;
		}
		rec = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ctx)->f_10);
		if (rec == 0) {
			break;
		}
		ver = rec->type.u8;
		ver = gm_GetHireWage((unsigned char*) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[rec->slot_index.u16]),
		    ver, -1, 1);
		if (ver > gm_AccumulateTyped2((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[rec->slot_index.u16])) {
			io_FormatTextBuffer(text, 0x1a40, rec);
			he_MessageBoxQuickjump(((ENTITY_RECORD*)gm_EntitySlotTable)[rec->slot_index.u16].entity_id,
			    ((HE_ACTION_RECORD*) ctx)->f_10, text, 0, 0x5f2, rec->entity_id.s32,
			    ((HE_ACTION_RECORD*) ctx)->f_e0, 0, 0);
			he_FreeAction(ctx);
			return;
		}
		for (i = 0; i < 0xc; i++) {
			if (*(int*) (ctx + 0xb0 + i * 4) > 0) {
				((HE_ACTION_RECORD*) ctx)->f_e4 = cm_RequestAssignWorker((unsigned char*) rec,
				    0, ((HE_ACTION_RECORD*) ctx)->f_ac.u8[0], 0);
				*(pos14_7f4c00*) (ctx + 0x52) = gm_GameTime;


				gm_AddTime(ctx + 0x52, 0, 0, 1);
				((HE_ACTION_RECORD*) ctx)->f_70 = ((HE_ACTION_RECORD*) ctx)->f_70 + 1;
				return;
			}
		}
		break;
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
			he_PostEntityMessage(((ENTITY_RECORD*)gm_EntitySlotTable)
			    [((HE_ACTION_RECORD*) ctx)->house].entity_id,
			    -1, s_6a625c, 0, 0x5f2, 0);
			he_FreeAction(ctx);
			return;
		}
		((HE_ACTION_RECORD*) ctx)->f_e8 = *(int*) (ent + 4);
		rec = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ctx)->f_10);
		if (rec == 0) {
			break;
		}
		if (((HE_ACTION_RECORD*) ctx)->f_e0 == -1) {
			h = gm_FindBuildingPrimarySlot((char *) rec);
			if (h != 0) {
				((HE_ACTION_RECORD*) ctx)->f_e0 = *(int*) (h + 2);
			}
		}
		cm_RequestChrMoveToUniverse(((HE_ACTION_RECORD*) ctx)->f_e8, ((HE_ACTION_RECORD*) ctx)->f_10,
		    ((HE_ACTION_RECORD*) ctx)->f_e0, s_675908);
		((HE_ACTION_RECORD*) ctx)->f_70 = 3;
		*(pos14_7f4c00*) (ctx + 0x52) = gm_GameTime;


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
			ver = gm_GetHireWage((unsigned char*) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)
			    [rec->slot_index.u16]), rec->type.u8, -1, 1);
			*(int*) (ctx + 0xb0 + i * 4) = *(int*) (ctx + 0xb0 + i * 4) - 1;
			bank = ((HE_ACTION_RECORD*) ctx)->house;
			kind = ((ENTITY_RECORD*)gm_EntitySlotTable)[bank].entity_state;
			if (kind == 6 || kind == 7) {
				h = gm_FindBuildingOwner((char *) rec);
				io_FormatTextBuffer(text, 0x1bab, ver, obj->entity_index.u16, rec);
				if (h != 0 && (*(unsigned char*) (h + 0x1b4) & 1)) {
					he_MessageBoxQuickjump(((ENTITY_RECORD*)gm_EntitySlotTable)[((HE_ACTION_RECORD*) ctx)->house].entity_id,
					    rec->entity_id.s32, text, 0, 0x60c, rec->entity_id.s32,
					    ((HE_ACTION_RECORD*) ctx)->f_e0, 0, s_6a5b54);
				} else {
					he_MessageBoxQuickjump(((ENTITY_RECORD*)gm_EntitySlotTable)[((HE_ACTION_RECORD*) ctx)->house].entity_id,
					    rec->entity_id.s32, text, 0, 0x5f2, rec->entity_id.s32,
					    ((HE_ACTION_RECORD*) ctx)->f_e0, 0, s_6a5b54);
				}
			}
			cm_RequestTransferCurrencyNoKill(obj->entity_id.s32,
			    ((ENTITY_RECORD*)gm_EntitySlotTable)[((HE_ACTION_RECORD*) ctx)->house].entity_id, gm_ActiveTownIndex, ver);
			h = gm_GetEntityTableEntry(((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[((HE_ACTION_RECORD*) ctx)->house]));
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
		*(pos14_7f4c00*) (ctx + 0x52) = gm_GameTime;


		gm_AddTime(ctx + 0x52, 0, (gm_RandomMod(10) & 0xffff) + 0x1e, 0);
		((HE_ACTION_RECORD*) ctx)->f_70 = 1;
		return;
	case -2:
	case -1:
		break;
	default:
		return;
	}
	he_FreeAction(ctx);
}
