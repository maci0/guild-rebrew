/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/ch_action.h"
/* clang-format on */

void ch_DroppingObject(char* ev);

#if defined(REBREW_GOLD)
#define CH_DROP_LEFT_CALLBACK ((void (*)(CH_ACTION*)) ch_DroppingObject)
#else
#define CH_DROP_LEFT_CALLBACK ch_DroppingObject
#endif

/* ADDRESS: GOLDDETL 0x00405eb0 */
/* ADDRESS: GOLD 0x00406170 */
/* ADDRESS: GOLDDE 0x00406170 */
int ch_QueueDropObjectLeft(char* e, const char* name, const char* name2, int param)
{
	CH_ACTION* t;

	t = ch_NewAction(e);
	if (t == 0) {
		return 0;
	}
	t->besitzer = e;
	t->parameter = param;
	t->zustand = 0;
	t->ausfuehren = CH_DROP_LEFT_CALLBACK;
	t->art = 0x32;
	t->naechste = 0;
	t->merkmale = 0;
	t->unbekannt_034 = 0;
	t->unbekannt_038 = 1;
	if (name != 0) {
		strcpy(t->name, name);
	}
	else {
		t->name[0] = 0;
	}
	if (name2 != 0) {
		strcpy(t->name_2, name2);
	}
	else {
		t->name_2[0] = 0;
	}
	return 1;
}
