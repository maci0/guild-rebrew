#include "Develop/DieGildeAddOn/game/object_instance.h"
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);

/* ADDRESS: GOLDDETL 0x004f7230 */
/* ADDRESS: GOLDDE 0x00509060 */
int gm_CollectEntityCarts(char* a, void** out)
{
	int n;
	OBJECT_INSTANCE* r;

	n = 0;
	r = gm_QueryEntities(n, 2, 7, 4, 0x1d);
	while (r != 0 && n < 3) {
		if (r->f_1c.s32 == *(int*) (a + 1)) {
			if (out != 0) {
				out[n] = r;
			}
			n++;
		}
		r = gm_NextEntityQueryMatch();
	}
	return n;
}
