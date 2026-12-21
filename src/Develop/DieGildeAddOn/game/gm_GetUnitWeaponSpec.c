unsigned short* gm_QueryEntities(int, int, int);
unsigned short* gm_NextEntityQueryMatch(void);
int gm_LookupWeaponSpec(int);

/* ADDRESS: GOLDDETL 0x004bbd60 */
/* ADDRESS: GOLDDE 0x004cda00 */
int gm_GetUnitWeaponSpec(char* obj)
{
	unsigned short* p;
	int r;

	for (p = gm_QueryEntities(*(int*) (obj + 0x178), 1, 5); p != 0; p = gm_NextEntityQueryMatch()) {
		r = gm_LookupWeaponSpec(*p);
		if (r != 0) {
			return r;
		}
	}
	return gm_LookupWeaponSpec(0);
}
