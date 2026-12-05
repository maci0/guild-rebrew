#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/client_method_result.h"
#include <string.h>

/* ADDRESS: GOLDDE 0x0048d180 */
int ai_StartDunkleEcke(int a1, unsigned short* e, int a3, AM_METHOD_RESULT* o1, AM_METHOD_RESULT* o2)
{
	AM_METHOD_RESULT b1;
	AM_METHOD_RESULT b2;
	int r;

	r = gm_CheckStatLevel(*e, 4);
	if ((a1 == 0x32 || a1 == 0x25 || a1 == 0) && a3 == 0) {
		memset(&b1, 0, sizeof(b1));
		memset(&b2, 0, sizeof(b2));
		if (r != 0 && gm_GetOppositeStatIndex(r) > 2) {
			if (o1->type == 4 && o2->type == 1) {
				return 0x32;
			}
			if (ai_FindDunkleEckeTarget(e, &b1, &b2) != 0) {
				*o1 = b1;
				*o2 = b2;
				return 0x32;
			}
		}
		if (ai_FindDunkleEckeStraftat(e, &b1, &b2) != 0) {
			*o1 = b1;
			*o2 = b2;
			return 0x32;
		}
	}
	return 0;
}
