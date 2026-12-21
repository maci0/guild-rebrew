typedef struct {
	char pad[0x100];
	int id;
	int state;
	char mid[0x1c];
	unsigned char flags;
	char tail[0xb73];
} Obj;
/* SIZE 0xc98 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void evt_RequestScriptExit(Obj*);

/* ADDRESS: GOLDDETL 0x004d1030 */
/* ADDRESS: GOLDDE 0x004e2dc0 */
int cut_ExitPendingEvtScripts(void)
{
	int i;
	Obj* o;

	for (i = 0; i < 128; i++) {
		o = &((Obj*) evt_ScriptSlots)[i];
		if (o->id != -1 && (o->flags & 1) != 0 && o->state == -2) {
			evt_RequestScriptExit(o);
		}
	}
	return 0;
}
