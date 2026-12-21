#include "Develop/DieGildeAddOn/game/client_method_result.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

/* ADDRESS: GOLDDETL 0x0048d180 */
/* ADDRESS: GOLDDE 0x0049ed10 */
int ai_StartDunkleEcke(
	int action,
	unsigned short* actor,
	int busy,
	AM_METHOD_RESULT* firstResult,
	AM_METHOD_RESULT* secondResult
)
{
	AM_METHOD_RESULT candidateFirst;
	AM_METHOD_RESULT candidateSecond;
	int statLevel;

	statLevel = gm_CheckStatLevel(*actor, 4);
	if ((action == 0x32 || action == 0x25 || action == 0) && busy == 0) {
		memset(&candidateFirst, 0, sizeof(candidateFirst));
		memset(&candidateSecond, 0, sizeof(candidateSecond));
		if (statLevel != 0 && gm_GetOppositeStatIndex(statLevel) > 2) {
			if (firstResult->type == 4 && secondResult->type == 1) {
				return 0x32;
			}
			if (ai_FindDunkleEckeTarget(actor, &candidateFirst, &candidateSecond) != 0) {
				*firstResult = candidateFirst;
				*secondResult = candidateSecond;
				return 0x32;
			}
		}
		if (ai_FindDunkleEckeStraftat(actor, &candidateFirst, &candidateSecond) != 0) {
			*firstResult = candidateFirst;
			*secondResult = candidateSecond;
			return 0x32;
		}
	}
	return 0;
}
