#include "Develop/DieGildeAddOn/game/spiel.h"

int ai_FireCannonVolley(char* actor, char* cannon);

/* ADDRESS: GOLD 0x0048f1d0 */
/* ADDRESS: GOLDTL 0x0048e780 */
/* ADDRESS: GOLDDETL 0x0047d650 */
/* ADDRESS: GOLDDE 0x0048f1e0 */
int ai_RunCannonTower(int actor, char* cannon_entry, char* secondary_entry)
{
	int cannon;
	int secondary_entity;

	if (cannon_entry[0] != 4 || secondary_entry[0] != 4) {
		return 0;
	}
	gm_ResolveEntityById((void**) (&cannon), 0, 0, *(int*) (cannon_entry + 4));
	if (!cannon) {
		return 0;
	}
	gm_ResolveEntityById((void**) (&secondary_entity), 0, 0, *(int*) (secondary_entry + 4));
	if (!secondary_entity) {
		return 0;
	}
	return ai_FireCannonVolley((char*) actor, (char*) cannon) ? 0x42 : 0;
}
