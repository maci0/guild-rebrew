#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_set_record.h"

/* ADDRESS: GOLDTL 0x004239b0 */
void* sbs_GetLastSet(void)
{
	char* p;
	void* r;

	r = 0;
	p = (char*) sbs_BankManager;
	if (p != 0) {
		r = ((SBS_SET_RECORD*) p)->next_set.vp;
		if (r != 0) {
			while (((SBS_SET_RECORD*) r)->next_set.vp != 0) {
				r = ((SBS_SET_RECORD*) r)->next_set.vp;
			}
		}
	}
	return r;
}
