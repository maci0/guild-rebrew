/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */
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
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern int gm_AllEntitiesControllable;
#endif

extern char* g_entity_type_table;
int gm_GetBuildingTypeCategory(int id);
int gm_MapBuildingCatToGuildSlot(int kind);

/* ADDRESS: GOLD 0x005020e0 */
/* ADDRESS: GOLDDE 0x005020e0 */
unsigned int gm_IsBuildingTypeAllowed(int buildingType, int playerIndex)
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
	rec = &((Loc*) g_entity_type_table)[buildingType];
	slot = gm_MapBuildingCatToGuildSlot(rec->kind);
	loc = gm_CheckStatLevel(playerIndex, slot);
	if (playerIndex == 0xffff) {
		return 0;
	}
	rb = (unsigned char*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[playerIndex]);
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
			rec = &((Loc*) g_entity_type_table)[arr[j]];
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
				rec = &((Loc*) g_entity_type_table)[arr[j]];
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
			rec = &((Loc*) g_entity_type_table)[arr[j]];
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
