#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char str_Home_Sweet_Home[];
/* SIZE 0x10: record copied from g_6a3bb4 */
typedef struct {
	int w[4];
} CIVIC_BLK16;

BUILDING_RECORD* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int id);
char* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, ...);
void gm_AssignBuildingOwner(char* e, int a, int b);
void d3_UpdateEntityStageMeshes(char* e, char* q, int a);
int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags);
int cm_RequestAssignWorker(int player, char assignment_flag, int role_id, int worker_kind);
void cm_BeginCommandSync(void);
void cm_EndCommandSync(void);
char* cm_AreQueuedCommandsDone(void);
void cm_StepCommandQueue(void);

/* ADDRESS: GOLDTL 0x0053abe0 */
/* ADDRESS: GOLDDETL 0x005223e0 */
/* ADDRESS: GOLDDE 0x00534040 */
void gm_InitCivicBuildings(unsigned int ownerSlot)
{
	BUILDING_RECORD* bld;
	OBJECT_INSTANCE* slot;
	int n;

	bld = gm_StartFilteredEntitySearch(1, 0, 6);
	if (bld != 0) {
		*(CIVIC_BLK16*) (((char*) bld) + 5) = *(CIVIC_BLK16*) str_Home_Sweet_Home;
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->object_list_head.s32, 1, 0, 0x13);
		if (slot != 0) {
			d3_UpdateEntityStageMeshes((char*) bld, (char*) slot, ownerSlot);
		}
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0x15, 1, gm_ActiveTownIndex, 0);
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0x17, 1, gm_ActiveTownIndex, 0);
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0x18, 1, gm_ActiveTownIndex, 0);
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0x14, 1, gm_ActiveTownIndex, 0);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x20);
	if (bld != 0) {
		bld->owner_slot_index.s16 = ownerSlot;
		bld->slot_index.s16 = ownerSlot;
		n = 3;
		do {
			cm_RequestAssignWorker((char*) bld, 0, 10, 0);
			n--;
		} while (n);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
		if (slot != 0) {
			cm_BeginCommandSync();
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1d0, 0x19, gm_ActiveTownIndex, 0);
			cm_EndCommandSync();
			while (!cm_AreQueuedCommandsDone()) {
				cm_StepCommandQueue();
			}
		}
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x2a);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
		if (slot != 0) {
			cm_BeginCommandSync();
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1d0, 0x14, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1d7, 0x0f, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1d6, 0x0f, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x158, 10, gm_ActiveTownIndex, 0);
			cm_EndCommandSync();
			while (!cm_AreQueuedCommandsDone()) {
				cm_StepCommandQueue();
			}
		}
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x1e);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x1f);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x12);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x14);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0xf7, 1, gm_ActiveTownIndex, 0);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x32);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
		if (slot != 0) {
			cm_BeginCommandSync();
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1cb, 10, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1cc, 10, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1d0, 10, gm_ActiveTownIndex, 0);
			cm_EndCommandSync();
			while (!cm_AreQueuedCommandsDone()) {
				cm_StepCommandQueue();
			}
		}
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x21);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x19);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x34);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
		if (slot != 0) {
			cm_BeginCommandSync();
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1cb, 10, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1cc, 10, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1d0, 10, gm_ActiveTownIndex, 0);
			cm_EndCommandSync();
			while (!cm_AreQueuedCommandsDone()) {
				cm_StepCommandQueue();
			}
		}
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x36);
	if (bld == 0) {
		return;
	}
	gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
	gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
}
