#include "Develop/DieGildeAddOn/command/command.h"

/* Inferred name. */

/* ADDRESS: GOLDDETL 0x004844a0 */
int cm_TestCommandResult(int cmd, int dummy, char* result)
{
	if (cmd != 0) {
		return 0;
	}
	return result == (char*) 0x0;
}
