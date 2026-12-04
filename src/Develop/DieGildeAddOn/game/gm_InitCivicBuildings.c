#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
extern unsigned char gm_ActiveTownIndex;
extern char str_Home_Sweet_Home[];
/* SIZE 0x10: record copied from g_6a3bb4 */
typedef struct {
	int w[4];
} CIVIC_BLK16;

BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int a, int b, int id);
char* __cdecl gm_QueryEntities(int a, int b, int c, int d, ...);
void __cdecl gm_AssignBuildingOwner(char* e, int a, int b);
void __cdecl d3_UpdateEntityStageMeshes(char* e, char* q, int a);
int __cdecl cm_SendSellObjekt(int a, int b, int c, int d, unsigned char k, int n);
void __cdecl cm_RequestAssignWorker(char* e, int a, int b, int c);
void __cdecl cm_BeginCommandSync(void);
void __cdecl cm_EndCommandSync(void);
char* __cdecl cm_AreQueuedCommandsDone(void);
void __cdecl cm_StepCommandQueue(void);

/* ADDRESS: GOLDTL 0x0053abe0 */
/* ADDRESS: GOLDDE 0x005223e0 */
void __cdecl gm_InitCivicBuildings(unsigned int ownerSlot)
{
	BUILDING_RECORD* bld;
	OBJECT_INSTANCE* slot;
	int n;

	bld = gm_StartFilteredEntitySearch(1, 0, 6);
	if (bld != 0) {
		*(CIVIC_BLK16*) (((char *) bld) + 5) = *(CIVIC_BLK16*) str_Home_Sweet_Home;
		gm_AssignBuildingOwner((char *) bld, ownerSlot, ownerSlot);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->f_5d.s32, 1, 0, 0x13);
		if (slot != 0) {
			d3_UpdateEntityStageMeshes((char *) bld, (char *) slot, ownerSlot);
		}
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0x15, 1, gm_ActiveTownIndex, 0);
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0x17, 1, gm_ActiveTownIndex, 0);
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0x18, 1, gm_ActiveTownIndex, 0);
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0x14, 1, gm_ActiveTownIndex, 0);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x20);
	if (bld != 0) {
		bld->filter_25.s16 = (short) ownerSlot;
		bld->slot_index.s16 = (short) ownerSlot;
		n = 3;
		do {
			cm_RequestAssignWorker((char *) bld, 0, 10, 0);
			n--;
		} while (n);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->f_5d.s32, 2, 6, 0, 0x2a);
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
		gm_AssignBuildingOwner((char *) bld, ownerSlot, ownerSlot);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->f_5d.s32, 2, 6, 0, 0x2a);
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
		gm_AssignBuildingOwner((char *) bld, ownerSlot, ownerSlot);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x1f);
	if (bld != 0) {
		gm_AssignBuildingOwner((char *) bld, ownerSlot, ownerSlot);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x12);
	if (bld != 0) {
		gm_AssignBuildingOwner((char *) bld, ownerSlot, ownerSlot);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x14);
	if (bld != 0) {
		gm_AssignBuildingOwner((char *) bld, ownerSlot, ownerSlot);
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0xf7, 1, gm_ActiveTownIndex, 0);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x32);
	if (bld != 0) {
		gm_AssignBuildingOwner((char *) bld, ownerSlot, ownerSlot);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->f_5d.s32, 2, 6, 0, 0x2a);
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
		gm_AssignBuildingOwner((char *) bld, ownerSlot, ownerSlot);
		gm_QueryEntities(bld->f_5d.s32, 2, 6, 0, 0x2a);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x19);
	if (bld != 0) {
		gm_AssignBuildingOwner((char *) bld, ownerSlot, ownerSlot);
		gm_QueryEntities(bld->f_5d.s32, 2, 6, 0, 0x2a);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x34);
	if (bld != 0) {
		gm_AssignBuildingOwner((char *) bld, ownerSlot, ownerSlot);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->f_5d.s32, 2, 6, 0, 0x2a);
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
	gm_AssignBuildingOwner((char *) bld, ownerSlot, ownerSlot);
	gm_QueryEntities(bld->f_5d.s32, 2, 6, 0, 0x2a);
}
