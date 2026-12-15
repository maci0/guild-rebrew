#include "Develop/DieGildeAddOn/game/aemter.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdlib.h>

int amt_GetRoleTemplate(int, OFFICE_ROLE_TEMPLATE*);
#include "Develop/DieGildeAddOn/game/game_law.h"

/* Inferred name; Gold office and title tables are native operands 4e5e81..4e5f84. */
/* ADDRESS: GOLD 0x004e5e50 */
float amt_CalcRoleFavor(int actor, int target, unsigned int buildingQual, int includeRoleBonus)
{
	float v;
	OFFICE_ROLE_TEMPLATE office_role_template;
	int law_entry[9];
	float bonus;
	int i;
	int j;
	int code;
	volatile int v7;
	int* tbl;

	i = amt_GetOfficeGroup(*(unsigned char*) (target + 0x166));
	v = 0.0f;
	if (i > 0 && i < 7) {
		j = 0;
		tbl = (int*) 0x5edc90;
		do {
			if (gm_MapEntityStatRange(*(unsigned char*) (actor + 0x164)) == *tbl) {
				code = i + j * 10;
				v = *(float*) (code * 4 + 0x5edc94);
				if (buildingQual >= 2) {
					v = v + (float) abs(*(float*) (code * 4 + 0x5edc94));
				}
				break;
			}
			tbl += 10;
			j++;
		} while ((int) tbl < 0x5edee8);
	}
	code = *(int*) (target + 0x1cc);
	code = (code & 0x1000)   ? 0x26
		   : (code & 0x2000) ? 0x27
		   : (code & 0x800)  ? 0x25
		   : (code & 0x400)  ? 0x24
		   : (code & 0x200)  ? 0x23
							 : 0;
	if (code != 0) {
		if ((*(int*) (actor + 0x1cc) & 0x3c00) == 0) {
			v7 = (*(int*) (actor + 0x1cc) & 0x200) ? 0x23 : 0;
			if (v7 == 0) {
				j = 0;
				tbl = (int*) 0x5edef0;
				do {
					if (*tbl == code) {
						v = v +
							*(float*) ((amt_GetOfficeGroup(*(unsigned char*) (actor + 0x166)) + j * 10) * 4 + 0x5edef4);
						break;
					}
					tbl += 10;
					j++;
				} while ((int) tbl < 0x5edfb8);
			}
		}
		if (buildingQual >= 3) {
			v = v + 10.0f;
		}
	}
	if (includeRoleBonus != 0) {
		amt_GetRoleTemplate(*(unsigned char*) (target + 0x166), &office_role_template);
		gm_GetLawEntry(2, law_entry);
		bonus = *(float*) ((char*) &office_role_template + 0x14);
		if (law_entry[6] == 2) {
			bonus = bonus * 0.75f;
		}
		if (*(char*) (actor + 0xc) == *(char*) (target + 0xc)) {
			return bonus + v;
		}
		if (buildingQual == 0) {
			return v - bonus;
		}
	}
	return v;
}
