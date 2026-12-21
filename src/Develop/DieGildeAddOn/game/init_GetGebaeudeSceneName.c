/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"


#include <string.h>
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004fbd10 */
/* ADDRESS: GOLDDE 0x0050dba0 */
int init_GetGebaeudeSceneName(int idx, char* out)
{
	unsigned char* t;

	t = ((unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[idx]);
	if (*t == 0x1d) {
		strcpy(out, "FRIEDHOF");
		return 1;
	}
	if (*t == 0x1f) {
		strcpy(out, "ZIGEUNERLAGER");
		return 1;
	}
	strcpy(out, (char*) t + 1);
	return 1;
}
