/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/ch_action.h"
/* clang-format on */

void ch_TakingObject(CH_ACTION* t);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_queue.h"
/* clang-format on */

#if defined(REBREW_GOLD)
/* Native Gold loads the source model name at104; TL uses40c. */
#define TAKE_SOURCE_MODEL_NAME 0x104
#else
#define TAKE_SOURCE_MODEL_NAME 0x40c
#endif

/* ADDRESS: GOLDDETL 0x00405c50 */
/* ADDRESS: GOLDDE 0x00405f10 */
int ch_QueueTakeObjectLeft(char* e, const char* name, char* src, int param)
{
	CH_ACTION* t;
	char* s;
	char* d;
	char c;

	t = ch_NewAction(e);
	if (t != 0) {
		t->besitzer = e;
		t->parameter = param;
		t->zustand = 0;
		t->ausfuehren = ch_TakingObject;
		t->art = 0x31;
		t->naechste = 0;
		t->merkmale = 0;
		t->unbekannt_034 = 0;
		t->unbekannt_038 = 1;
		strcpy(t->name, name);
		if (src != 0 && *(char**) (src + 0x1ec) != 0) {
			s = *(char**) (*(char**) (src + 0x1ec) + TAKE_SOURCE_MODEL_NAME);
			if (s != 0) {
				d = t->name_2;
				do {
					c = *s;
					s++;
					*d = c;
					d++;
				} while (c != 0);
				return 1;
			}
		}
		ch_RemoveQueueEntry((char*) (t));
	}
	return 0;
}
