/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

#include "Develop/Units/Error/error_message.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004059f0 */
/* ADDRESS: GOLDDE 0x00405cb0 */
CH_ACTION* ch_UseGate(char* e, const char* name, const char* name2, int a, int b, int c)
{
	CH_ACTION* t;

	t = ch_NewAction(e);
	if (t == 0) {
		return 0;
	}
	t->ausfuehren = UsingGate;
	t->art = 0x34;
	strcpy(t->name, name);
	strcpy(t->name_2, name2);
	t->unbekannt_170 = a;
	t->unbekannt_174 = b;
	if (*(int*) &t->unbekannt_178 == -1) {
		ReportMessage("ch_UseGate: room_id == ID_NONE");
	}
	*(int*) &t->unbekannt_178 = c;
	return t;
}
