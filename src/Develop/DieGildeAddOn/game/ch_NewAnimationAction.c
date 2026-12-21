/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/ch_action.h"

#include "Develop/DieGildeAddOn/game/ch_action_record.h"
/* clang-format on */
void ch_ExecPlayAnimation(void);

/* ADDRESS: GOLDDETL 0x00405550 */
/* ADDRESS: GOLDDE 0x00405810 */
char* ch_NewAnimationAction(int a1, char* s, int a3, float a4)
{
	CH_ACTION_RECORD* e;

	e = (CH_ACTION_RECORD*) ch_NewAction(a1);
	if (e == 0) {
		return (char*) e;
	}
	e->parameter = a3;
	e->ausfuehren.vp = (void*) ch_ExecPlayAnimation;
	e->art.c = 0x2e;
	e->unbekannt_178 = 1.0f;
	e->naechste = 0;
	e->merkmale.c = 0;
	strcpy(((char*) e) + 0xf0, s);
	e->unbekannt_178 = a4;
	return (char*) e;
}
