#include "Develop/DieGildeAddOn/game/evidence_link.h"

/* ADDRESS: GOLDTL 0x004f5910 */
int cm_HasStraftatEntry(int owner, int key)
{
	int found;
	int* p;

	found = 0;
	for (p = (int*) ((char*) cm_CrimeEvidenceLinks + 4); (int) p < (int) ((char*) cm_CrimeEvidenceLinks + 0x4004);
		 p += 2) {
		if (p[-1] == owner && p[0] == key) {
			found = 1;
			break;
		}
	}
	return found;
}
