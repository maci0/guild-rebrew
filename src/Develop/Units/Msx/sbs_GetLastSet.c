#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDTL 0x004239b0 */
void* sbs_GetLastSet(void)
{
	char* p;
	void* r;

	r = 0;
	p = (char*) sbs_BankManager;
	if (p != 0) {
		r = *(void**) (p + 0x3c);
		if (r != 0) {
			while (*(void**) ((char*) r + 0x3c) != 0) {
				r = *(void**) ((char*) r + 0x3c);
			}
		}
	}
	return r;
}
