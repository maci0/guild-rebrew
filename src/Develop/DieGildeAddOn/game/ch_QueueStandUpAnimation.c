/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/ch_action.h"

#include "Develop/DieGildeAddOn/game/ch_action_record.h"
/* clang-format on */
void ch_RunStandUpAnimation(void);

/* ADDRESS: GOLDDETL 0x00405810 */
/* ADDRESS: GOLDDE 0x00405ad0 */
int ch_QueueStandUpAnimation(char* p, char* s)
{
	CH_ACTION_RECORD* e;

	if (!(p[0x8c] & 0x10)) {
		return 0;
	}
	e = (CH_ACTION_RECORD*) ch_NewAction(p);
	if (e == 0) {
		return 0;
	}
	e->besitzer = p;
	e->zustand = 0;
	e->ausfuehren.vp = (void*) ch_RunStandUpAnimation;
	e->art.c = 0x30;
	e->naechste = 0;
	e->merkmale.c = 0;
	strcpy(((char*) e) + 0xf0, s);
	return 1;
}
