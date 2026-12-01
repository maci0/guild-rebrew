#include <stdlib.h>
#include "Develop/game_structs.h"

int __cdecl amt_GetOfficeGroup(int);
int __cdecl gm_MapEntityStatRange(int);
int __cdecl amt_GetRoleTemplate(int, OFFICE_ROLE_TEMPLATE*);
int __cdecl gm_GetLawEntry(int, void*);

/* Inferred name; Gold office and title tables are native operands 4e5e81..4e5f84. */
/* ADDRESS: GOLD 0x004e5e50 */
float __cdecl amt_CalcRoleFavor(int actor, int target, unsigned int buildingQual, int includeRoleBonus)
{
	float v;
	OFFICE_ROLE_TEMPLATE v9;
	int v10[9];
	float bonus;
	int i;
	int j;
	int code;
	int v7;
	int* tbl;

	i = amt_GetOfficeGroup(*(unsigned char*) (target + 0x166));
	v = 0.0f;
	if (i > 0 && i < 7) {
		j = 0;
		tbl = (int*) 0x5edc90;
		do {
			if (gm_MapEntityStatRange(*(unsigned char*) (actor + 0x164)) == *tbl) {
				v = *(float*) ((i + j * 10) * 4 + 0x5edc94);
				if (buildingQual >= 2) {
					v = v + (float) abs((int) v);
				}
				break;
			}
			tbl += 10;
			j++;
		} while ((int) tbl < 0x5edee8);
	}
	code = *(int*) (target + 0x1cc);
	if (code & 0x1000) {
		code = 0x26;
	} else if (code & 0x2000) {
		code = 0x27;
	} else if (code & 0x800) {
		code = 0x25;
	} else if (code & 0x400) {
		code = 0x24;
	} else {
		code = (code & 0x200) ? 0x23 : 0;
	}
	if (code != 0) {
		if ((*(int*) (actor + 0x1cc) & 0x3c00) == 0) {
			v7 = (*(int*) (actor + 0x1cc) & 0x200) ? 0x23 : 0;
			if (v7 == 0) {
				j = 0;
				tbl = (int*) 0x5edef0;
				do {
					if (*tbl == code) {
						v = v + *(float*) ((amt_GetOfficeGroup(*(unsigned char*) (actor + 0x166)) + j * 10) * 4 +
								   0x5edef4);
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
		amt_GetRoleTemplate(*(unsigned char*) (target + 0x166), &v9);
		gm_GetLawEntry(2, v10);
		bonus = *(float*) ((char*) &v9 + 0x14);
		if (v10[6] == 2) {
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
