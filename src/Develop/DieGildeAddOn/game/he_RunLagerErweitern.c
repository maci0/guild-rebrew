#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern char* cm_PacketDeltaBase;

int gm_CompareGameTime(void*, char*);
void gm_AddTime(void*, int, int, int);
int gm_ResolveEntityById(void**, void**, void**, int);
void ReportClientMessage(const char*);
void he_FreeAction(char*);
void cm_BeginPacketFieldDelta(char*, int);
int cm_AppendPacketFieldValue(unsigned char, unsigned char, int, void*);
void cm_RequestChangeAttribute(void);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
int gm_FindBuildingOwner(int);
int gm_FindBuildingPrimarySlot(void*);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
/* ADDRESS: GOLD 0x00557dc0 */
/* ADDRESS: GOLDTL 0x0055ffe0 */
/* ADDRESS: GOLDDE 0x005461b0 */
void he_RunLagerErweitern(char* action)
{
	char* q;
	char buf[1024];
	int warehouse_object_and_quantity[2];
	BUILDING_RECORD* ent;
	char* info;
	int cat;
	int msg;
	int px;
	int entityId;
	int categoryId;

	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		((HE_ACTION_RECORD*) action)->action_state = ((HE_ACTION_RECORD*) action)->action_state + 1;
		return;
	case 1:
		q = action + 0x52;
		break;
	case 0xfffffffe:
	case 0xffffffff:
		he_FreeAction(action);
		return;
	default:
		return;
	}
	if (gm_CompareGameTime(q, (char*) &gm_GameTime) >= 0) {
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
			(warehouse_object_and_quantity[0] - (int) cm_PacketDeltaBase) + 0xe,
			&warehouse_object_and_quantity[1]
		);
		cm_RequestChangeAttribute();
		if (--((HE_ACTION_RECORD*) action)->f_b0 <= 0) {
			msg = 0x606;
			ent = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
			if (ent) {
				info = (char*) gm_FindBuildingOwner((int) ent);
				if (info != 0 && (((ENTITY_SLOT*) info)->f_1b4.u8 & 1)) {
					msg = 0x60b;
				}
				cat = gm_FindBuildingPrimarySlot(ent);
				io_FormatTextBuffer(buf, 0x1bbb, ent);

				if (cat) {
					categoryId = ((OBJECT_INSTANCE*) cat)->entity_id.s32;
					entityId = ent->entity_id.s32;
					px = *(int*) (gm_EntityIdField + (((HE_ACTION_RECORD*) action)->house) * 0x21c);
					he_MessageBoxQuickjump(px, -1, buf, 0, msg, entityId, categoryId, 0, 0);
				}
				else {
					entityId = ent->entity_id.s32;
					px = *(int*) (gm_EntityIdField + (((HE_ACTION_RECORD*) action)->house) * 0x21c);
					he_MessageBoxQuickjump(px, -1, buf, 0, msg, entityId, -1, 0, 0);
				}
				he_FreeAction(action);
				return;
			}
		}
		else {
			*(pos14_7f4c00*) q = gm_GameTime;
			gm_AddTime(q, 0, 0xf, 0);
			return;
		}
	}
	else {
		ReportClientMessage("he_RunLagerErweitern():Wrong LagerID...");
		he_FreeAction(action);
		return;
	}
	he_FreeAction(action);
}

void fcn_00557fc0(void)
{
}
