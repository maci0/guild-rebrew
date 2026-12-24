#include "../command/command.h"

unsigned short* gm_QueryEntities(int, int, ...);
unsigned short* gm_NextEntityQueryMatch(void);

/* ADDRESS: GOLD 0x004cd9d0 */
/* ADDRESS: GOLDDE 0x004cd9d0 */
/* ADDRESS: GOLDDETL 0x004bbd30 */
/* ADDRESS: GOLDTL 0x004ce590 */
/* ADDRESS: SERVERDE 0x1000b930 */
int* gm_LookupWeaponSpec(int entity_id)
{
	int i;
	int* table_cursor;

	for (i = 0, table_cursor = (int*) ahm_CombatActionRecords;
		 (int) table_cursor < (int) (ahm_CombatActionRecords + 0x5c * 10);
		 table_cursor += 0x17, i++) {
		if (*table_cursor == entity_id) {
			return (int*) (ahm_CombatActionRecords + i * 0x5c);
		}
	}
	return (int*) 0;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDDETL 0x004bbd60 */
/* ADDRESS: GOLDDE 0x004cda00 */
int* gm_GetUnitWeaponSpec(char* obj)
{
	unsigned short* p;
	int* r;

	for (p = gm_QueryEntities(*(int*) (obj + 0x178), 1, 5); p != 0; p = gm_NextEntityQueryMatch()) {
		r = gm_LookupWeaponSpec(*p);
		if (r != 0) {
			return r;
		}
	}
	return gm_LookupWeaponSpec(0);
}
#endif

/* The weapon record of the entity's first equipped combat item, or record 0 when it is worn out
 * or missing. */
/* ADDRESS: GOLD 0x004cda50 */
/* ADDRESS: GOLDDE 0x004cda50 */
/* ADDRESS: GOLDDETL 0x004bbdb0 */
/* ADDRESS: GOLDTL 0x004ce610 */
/* ADDRESS: SERVERDE 0x1000b960 */
int* gm_GetEquippedCombatGear(int arg1)
{
	unsigned short* query;
	int* entry;

	query = gm_QueryEntities(*(int*) (arg1 + 0x178), 1, 5);
	while (query != 0) {
		entry = gm_LookupWeaponSpec(*(unsigned short*) query);
		if (entry != 0) {
			if ((*(int*) ((char*) entry + 0x58) == 1 || *(int*) ((char*) entry + 0x58) == 2) &&
				*(int*) ((char*) query + 0x20) <= 0) {
				entry = gm_LookupWeaponSpec(0);
			}
			return entry;
		}
		query = gm_NextEntityQueryMatch();
	}
	return gm_LookupWeaponSpec(0);
}
