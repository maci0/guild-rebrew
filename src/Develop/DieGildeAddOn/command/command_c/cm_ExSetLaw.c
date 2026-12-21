#include "../command_internal.h"
#include "Develop/DieGildeAddOn/command/cm_set_law_body.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

/* Inferred name. Writes found ? 1 : 2 to result[0], clears result[1], [6..9]. */

/* ADDRESS: GOLD 0x004cb910 */
/* ADDRESS: GOLDDETL 0x004b9c70 */
/* ADDRESS: GOLDDE 0x004cb910 */
int cm_ExSetLaw(int cmd, char* result)
{
	int found;
	CM_SET_LAW_BODY* body;

	body = (CM_SET_LAW_BODY*) (cmd + 0x10);
	found = gm_ApplyLawChange((char*) body);
	if (result != (char*) 0x0) {
		result[1] = '\0';
		*result = ((found == 0) + 1);
		*(int*) (result + 6) = 0;
	}
	return 0;
}
