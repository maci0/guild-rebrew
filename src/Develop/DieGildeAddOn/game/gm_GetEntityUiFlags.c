#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
int gm_MapBuildingCatToGuildSlot(unsigned char typ);
int gm_GetBuildingUiFlags(void* geb, void* a1, void* a2);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int, int, int);
#include "Develop/DieGildeAddOn/game/entity_record.h"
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
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#if defined(REBREW_GOLD)
	extern int gm_AllEntitiesControllable;
#endif
	result = 0;
	rec = 0;
	if (building != 0) {
		rec = (((unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned int) *building]));
		found = gm_CheckStatLevel(playerIndex, gm_MapBuildingCatToGuildSlot(*rec));
		if (*rec == 0x1d) {
			return gm_GetBuildingUiFlags(
				(((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[playerIndex])),
				building,
				object
			);
		}
		switch (*rec) {
		case 33:
			if (*(unsigned short*) (building + 0x25) == playerIndex) {
				result = 0x3c;
			}
			if (*(unsigned short*) (building + 0x27) == playerIndex) {
				result |= 0x620;
			}
			break;
		case 2:
		case 30:
			if (*(unsigned short*) (building + 0x25) == playerIndex) {
				result = 0x3c;
			}
			if (*(unsigned short*) (building + 0x27) == playerIndex) {
				result |= 0x5661;
			}
			break;
		case 9:
			result = 1;
			if (*(unsigned short*) (building + 0x25) == playerIndex) {
				result = 0x403d;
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
				result = 0x50bd;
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
				result = 0x10bd;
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
			if ((*rec == 0x17 &&
				 *((unsigned char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[playerIndex] + 0x169) == 0x1e) ||
				(*rec == 0x18 &&
				 *((unsigned char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[playerIndex] + 0x169) == 0x1f) ||
				(*rec == 0x19 &&
				 *((unsigned char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[playerIndex] + 0x169) == 0x20) ||
				(*rec == 0x1a &&
				 *((unsigned char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[playerIndex] + 0x169) == 0x21)) {
				result = 0x52f1;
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
			if (object == 0) {
				goto finish;
			}
			if (*object == 0xfd) {
				result |= 0x4001;
			}
			break;
		case 16:
			if (*(unsigned short*) (building + 0x27) == playerIndex) {
				result = 0x54e1;
				for (i = 0; i < 6; i++) {
					if (rec[0x223 + i] == 0) {
						break;
					}
					if (found == rec[0x223 + i]) {
						result = 0x76e1;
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
			geb = (ENTITY_SLOT*) (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[playerIndex]));
			ch = geb->f_166.u8;
			if (*rec != 3) {
				result = 0x5081;
			}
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
				result = 0x50bd;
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
			geb = (ENTITY_SLOT*) (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[playerIndex]));
			result = 0x5001;
			if (*(unsigned short*) (building + 0x25) == playerIndex) {
				result = 0x503d;
			}
			if (*(unsigned short*) (building + 0x27) == playerIndex) {
				result |= 0x5660;
			}
			if (geb->f_166.u8 == 0xf) {
				result |= 0x30;
			}
			break;
		case 28:
			geb = (ENTITY_SLOT*) (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[playerIndex]));
			if (gm_MapEntityStatRange(geb->occupation_code.u8) != 8) {
				if (gm_StartFilteredEntitySearch(2, 5, 9, 4, geb->entity_index.u16) == 0) {
					break;
				}
			}
			result = 1;
			break;
		case 10:
			result = 1;
			break;
		case 7:
			result = 1;
			if (object != 0 && (*object == 0xe6 || *object == 0xe5)) {
				result = 0x1001;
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
			else {
				if (object == 0) {
					goto finish;
				}
				if (*object != 0xf3) {
					result |= 0x5000;
				}
			}
			break;
		}
		goto common;
	}
	else if (actor != 0) {
		if (*(int*) (actor + 0x16c) != 0 && *(unsigned short*) (*(int*) (actor + 0x16c) + 0x27) == playerIndex) {
			result = 0x800;
		}
	}
	else {
		if (object == 0) {
			goto finish;
		}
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
		else {
			if (id >= 0x91 && id <= 0x97) {
				result = 1;
			}
			else {
				result = id == 0xfd ? 0x4001 : 0xffffffff;
			}
		}
	}
common:
	if (object != 0) {
		id = *object;
		if (id == 0x27f || id == 0x21b || id == 0x28a || id == 0x120) {
			result |= 0x5000;
		}
		if (id == 0x12e) {
			result |= 0x4000;
		}
	}
finish:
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
