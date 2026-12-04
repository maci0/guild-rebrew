#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

extern char* g_entity_type_table;

extern int gm_AllEntitiesControllable;
int gm_MapBuildingCatToGuildSlot(int);

/* ADDRESS: GOLD 0x005020e0 */
int gm_IsBuildingTypeAllowed(unsigned int arg0, int arg1)
{
	int list[8];
	int cat;
	unsigned char* type;
	int stat;
	unsigned char* rec;
	int i;
	int n;
	unsigned char* p;
	unsigned char c;

	cat = gm_GetBuildingTypeCategory(arg0);
	type = (unsigned char*) (g_entity_type_table + arg0 + arg0 * 588);
	stat = gm_CheckStatLevel(arg1, gm_MapBuildingCatToGuildSlot(*type));
	if (arg1 == 0xffff) {
		return 0;
	}
	rec = (unsigned char*) gm_EntitySlotTable + arg1 * 0x21c;
	if (gm_AllEntitiesControllable != 0 && (rec[2] == 6 || rec[2] == 7)) {
		return 1;
	}
	if (cat == 1) {
		for (i = 0; i < 6; i++) {
			if (type[0x223 + i] == 0) {
				break;
			}
			if (stat == type[0x223 + i]) {
				return 1;
			}
		}
		n = gm_FindBuildingPrototypesByCategory(*type, list);
		for (i = 0; i < n; i++) {
			p = (unsigned char*) (g_entity_type_table + list[i] + list[i] * 588);
			{
				int j;

				for (j = 0; j < 6; j++) {
					if (p[0x223 + j] == 0) {
						break;
					}
					if (stat == p[0x223 + j]) {
						return 2;
					}
				}
			}
		}
		return 0;
	}
	if (cat == 2) {
		return 0;
	} else if (cat == 3) {
		if (!((rec[0x166] == 0xf && (*type == 1 || *type == rec[0x166] || *type == 6))
		    || (rec[0x166] == 0xa && *type == 3))) {
			return 0;
		}
		return 1;
	} else if (cat == 7) {
		if (*type == 0x13) {
			for (i = 0; i < 6; i++) {
				if (type[0x223 + i] == 0) {
					break;
				}
				if (stat == type[0x223 + i]) {
					return 1;
				}
			}
			n = gm_FindBuildingPrototypesByCategory(0x13, list);
			for (i = 0; i < n; i++) {
				p = (unsigned char*) (g_entity_type_table + list[i] + list[i] * 588);
				{
					int j;

					for (j = 0; j < 6; j++) {
						if (p[0x223 + j] == 0) {
							break;
						}
						if (stat == p[0x223 + j]) {
							return 2;
						}
					}
				}
			}
		}
		return 0;
	}
	if (cat == 4) {
		for (i = 0; i < 6; i++) {
			if (type[0x223 + i] == 0) {
				break;
			}
			if (stat == type[0x223 + i]) {
				return 1;
			}
		}
		return 0;
	}
	if (cat == 6) {
		int thresh = 0;

		switch (arg0) {
		case 4:
			thresh = 1;
			break;
		case 5:
			thresh = 3;
			break;
		case 6:
		case 0x4b:
		case 0x4c:
		case 0x4d:
			thresh = 4;
			break;
		case 7:
			thresh = 5;
			break;
		}
		return (rec[0xd] < thresh) + 1;
	}
	if (cat == 8) {
		for (i = 0; i < 6; i++) {
			if (type[0x223 + i] == 0) {
				break;
			}
			if (stat == type[0x223 + i]) {
				return 1;
			}
		}
		n = gm_FindBuildingPrototypesByCategory(*type, list);
		for (i = 0; i < n; i++) {
			p = (unsigned char*) (g_entity_type_table + list[i] + list[i] * 588);
			{
				int j;

				for (j = 0; j < 6; j++) {
					if (p[0x223 + j] == 0) {
						break;
					}
					if (stat == p[0x223 + j]) {
						return 2;
					}
				}
			}
		}
		return 0;
	}
	return 1;
}
