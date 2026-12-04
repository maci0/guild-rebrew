#include "Develop/DieGildeAddOn/command/cm_sell_objekt_cmd.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char gm_EntitySlotTable[];
int __cdecl cm_ResolveSpecialEntityId(char*, int);
int __cdecl gm_ResolveEntityById(int*, char**, int*, int);
int __cdecl gm_QueryEntities(int, int, int, int);
int __cdecl gm_eval_SlotVoll(char*, int, int);
short* __cdecl gm_ResolveParentEntity(short*);
int __cdecl gm_CheckInventoryCapacity(int, int, int);
int __cdecl gm_QueryEntitySum(int, char);

/* ADDRESS: GOLDTL 0x004c6f70 */
/* ADDRESS: GOLDDE 0x004b4760 */
int __cdecl cm_ChkClientSellObjekt(CM_SELL_OBJEKT_CMD* request)
{
	int v12;
	int v13;
	int v14;
	int id;
	int obj;
	char* p;
	unsigned short type;
	char* record;

	if (request->f_14 != -1) {
		id = cm_ResolveSpecialEntityId((char *) request, request->f_14);
		request->f_14 = id;
		if (gm_ResolveEntityById(&v13, &record, &v12, id) == 0) {
			return 1;
		}
		if (v13 != 0) {
			p = (char*) v13 + 0x5d;
		} else if (record != 0) {
			p = record + 0x14;
		} else {
			p = (char*) v12 + 0x178;
		}
		obj = gm_QueryEntities(*(int*) p, 1, 0, request->f_18);
		if (obj == 0) {
			return 1;
		}
		if (*(int*) (obj + 0xe) < request->f_1f) {
			return 1;
		}
	}
	if (request->f_10 != -1) {
		id = cm_ResolveSpecialEntityId((char *) request, request->f_10);
		request->f_10 = id;
		if (gm_ResolveEntityById(&v14, &record, &v12, id) == 0) {
			return 1;
		}
		if (v14 != 0) {
			if (((BUILDING_RECORD*) v14)->slot_index.u16 != 0xffff) {
				obj = ((BUILDING_RECORD*) v14)->slot_index.u16 * 0x21c + (int) &gm_EntitySlotTable;
			} else {
				obj = 0;
			}
		} else if (record != 0) {
			type = ((OBJECT_INSTANCE*) record)->type.u16;
			if ((type == 0x2a || type == 0x116 || type == 0x1dd) &&
			    gm_eval_SlotVoll(record, request->f_18, request->f_1f) <
				    request->f_1f) {
				return 1;
			}
			obj = (int) gm_ResolveParentEntity((short*)record);
		} else {
			if (gm_CheckInventoryCapacity(v12, request->f_18, request->f_1f) <
			    request->f_1f) {
				return 1;
			}
			obj = v12;
		}
		if (request->f_23 != 0 && obj != 0) {
			if (gm_QueryEntitySum(*(int*) (obj + 0x178), request->f_1e.c) <
			    request->f_1f * request->f_23) {
				return 1;
			}
		}
	}
	return 0;
}
