#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#if defined(REBREW_GOLD)
extern char* lpObjektePROT;
#endif
OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
OBJECT_INSTANCE* gm_FindRecordById(unsigned int);
BUILDING_RECORD* gm_SearchTable67(unsigned int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_GetSeasonTreasury(char*, char);
float gm_GetSeasonPrice(int, unsigned char);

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
		tbl = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned int) ent->type.u8];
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
		tbl = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned int) ent->type.u8];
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
			bld = (char*) ((unsigned int) ent->slot_index.u16 * 0x21c + ((int) gm_EntitySlotTable));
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
		i = gm_GetSeasonTreasury(bld, gm_ActiveTownIndex);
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
