/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/ch_action.h"

#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/Units/Error/error_message.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x0040afa0 */
/* ADDRESS: GOLDDE 0x0040b270 */
CH_ACTION* ch_NewAction(char* e)
{
	CH_ACTION* t;
	CH_ACTION* p;

	t = (CH_ACTION*) ch_GetFreeQueueEntry();
	if (t == 0) {
		ReportMessage("ch_InsertAction(): Could not ch_GetFreeQueueEntry()");
		return 0;
	}
	memset(t, 0, sizeof(CH_ACTION));
	if (*(CH_ACTION**) (e + 0x128) == 0) {
		*(CH_ACTION**) (e + 0x128) = t;
	}
	else {
		p = *(CH_ACTION**) (e + 0x128);
		while (p->naechste != 0) {
			p = p->naechste;
		}
		p->naechste = t;
		t->vorherige = p;
	}
	t->besitzer = e;
	t->zustand = 0;
	t->ausfuehren = 0;
	t->naechste = 0;
	t->merkmale = 0;
	ch_ValidateActionLinks(e, t);
	return t;
}
