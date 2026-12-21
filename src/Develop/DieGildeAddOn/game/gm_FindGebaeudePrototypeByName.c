/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */

int strcmpi(const char*, const char*);

/* ADDRESS: GOLDDETL 0x004f0230 */
/* ADDRESS: GOLDDE 0x00502060 */
int gm_FindGebaeudePrototypeByName(const char* name)
{
	int i;

	for (i = 0; i < 0x58; i++) {
		if (strcmpi(name, (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[i] + 1) == 0) {
			return i;
		}
	}
	return 0;
}
