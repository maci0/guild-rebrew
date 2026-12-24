/* clang-format off */
#include <string.h>
/* clang-format on */

/* SIZE 0x4c */
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
typedef CH_ACTION_DECLARATION Entry;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/Units/Error/error_message.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004053b0 */
/* ADDRESS: GOLDDE 0x00405670 */
int ch_DeclareAction(int idx, int handler, unsigned char kind, const char* name, int param)
{
	if (idx > 0x3f) {
		return 0;
	}
	if (ch_ActionDefinitions[idx].handler != 0) {
		ReportMessage("ch_DeclareAction:Function already declared!");
		return 0;
	}
	ch_ActionDefinitions[idx].handler = handler;
	ch_ActionDefinitions[idx].kind = kind;
	ch_ActionDefinitions[idx].param = param;
	strcpy(ch_ActionDefinitions[idx].name, name);
	return 1;
}
