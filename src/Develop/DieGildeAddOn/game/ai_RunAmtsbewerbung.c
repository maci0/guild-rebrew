/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
/* clang-format on */

int amt_ApplyForOffice(int, int);

/* ADDRESS: GOLDDETL 0x00485aa0 */
/* ADDRESS: GOLDDE 0x00497630 */
int ai_RunAmtsbewerbung(int entity, char* request)
{
	if (*request != 0xa) {
		return 0;
	}
	return amt_ApplyForOffice(entity, *(int*) (request + 4)) != 0 ? 0xa : 0;
}
