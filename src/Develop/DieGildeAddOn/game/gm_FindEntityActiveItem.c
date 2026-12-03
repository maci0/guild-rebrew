


#include "Develop/DieGildeAddOn/game/weapon_spec.h"
unsigned short* __cdecl gm_QueryEntities(int, int, int);
unsigned short* __cdecl gm_NextEntityQueryMatch(void);
WEAPON_SPEC* __cdecl gm_LookupWeaponSpec(int);

/* ADDRESS: GOLDDE 0x004bbe20 */
unsigned short* __cdecl gm_FindEntityActiveItem(char* entity)
{
	unsigned short* p;
	WEAPON_SPEC* r;

	for (p = gm_QueryEntities(*(int*) (entity + 0x178), 1, 5); p != 0; p = gm_NextEntityQueryMatch()) {
		r = gm_LookupWeaponSpec(*p);
		if (r != 0) {
			if ((r->f_58 == 1 || r->f_58 == 2) && *(int*) ((char*) p + 0x20) <= 0) {
				return 0;
			}
			return p;
		}
	}
	return 0;
}
