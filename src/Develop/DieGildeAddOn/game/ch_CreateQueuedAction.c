/* clang-format off */
#include <stdarg.h>

#include "Develop/DieGildeAddOn/game/ch_action.h"
/* clang-format on */

/* SIZE 0x4c */
typedef struct {
	void (*handler)(CH_ACTION* t);
	unsigned char kind;
	char name[0x43];
	int nargs;
} Entry;

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/ch_queue.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x0040b130 */
/* ADDRESS: GOLDDE 0x0040b400 */
CH_ACTION* ch_CreateQueuedAction(char* e, void (*done)(CH_ACTION* t), unsigned char level, int kind, ...)
{
	CH_ACTION* t;
	va_list ap;
	int i;

	if (e == 0) {
		return 0;
	}
	if (((Entry*) ch_ActionDefinitions)[kind].handler == 0) {
		kind = 0;
	}
	t = ch_NewAction(e);
	if (t == 0) {
		return 0;
	}
	t->ausfuehren = ((Entry*) ch_ActionDefinitions)[kind].handler;
	t->art = kind;
	t->besitzer = e;
	t->zustand = 0;
	va_start(ap, kind);
	for (i = 0; i < ((Entry*) ch_ActionDefinitions)[(unsigned char) t->art].nargs; i++) {
		(&t->parameter)[i] = va_arg(ap, int);
	}
	va_end(ap);
	t->naechste = 0;
	t->merkmale = 0;
	t->abschluss = done;
	t->stufe = level;
	if (t->ausfuehren == ch_ExecFinishAnimation) {
		t->parameter = (unsigned char) t->art;
	}
	return t;
}
