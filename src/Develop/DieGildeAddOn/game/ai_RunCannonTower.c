#include "Develop/DieGildeAddOn/game/spiel.h"

int ai_FireCannonVolley(char* actor, char* cannon);

/* ADDRESS: GOLD 0x0048f1d0 */
/* ADDRESS: GOLDTL 0x0048e780 */
/* ADDRESS: GOLDDE 0x0047d650 */
int ai_RunCannonTower(int a1, char* firstEntry, char* secondEntry)
{
	int firstEntity;
	int secondEntity;

	if (firstEntry[0] != 4 || secondEntry[0] != 4) {
		return 0;
	}
	gm_ResolveEntityById((void**) (&firstEntity), 0, 0, *(int*) (firstEntry + 4));
	if (!firstEntity) {
		return 0;
	}
	gm_ResolveEntityById((void**) (&secondEntity), 0, 0, *(int*) (secondEntry + 4));
	if (!secondEntity) {
		return 0;
	}
	return ai_FireCannonVolley((char*) a1, (char*) firstEntity) ? 0x42 : 0;
}
