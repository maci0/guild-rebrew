int gv_CanHireGraveyardWorker(char* e, int* out);
int* gv_LookupWorkerSlot(char* e, int* r);
int gm_GetEntitySlotIndex(int d, int* s);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/command/command.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004df7b0 */
/* ADDRESS: GOLDDE 0x004f15e0 */
int gv_AssignGraveyardField(char* e)
{
	int* r;
	int* s;
	int k;

	if (gv_CanHireGraveyardWorker(e, 0) != 1) {
		return -1;
	}
	r = gv_PickRandomFieldEntry(e);
	if (r == 0) {
		return -1;
	}
	s = gv_LookupWorkerSlot(e, r);
	if (s == 0) {
		return -1;
	}
	k = gm_GetEntitySlotIndex(*(int*) (e + 0x65), s);
	if (k == -1) {
		return k;
	}
	return gv_SendAllocGraveyardWorker(e, *s, k, *r, 0x1c);
}
