#include "Develop/DieGildeAddOn/command/command.h"
extern char str_empty[];

#include <string.h>
#pragma intrinsic(memset, strcpy)

int cm_RequestSysMessage(int, char*);
void d2_ShowStatusBanner(char*);
void main_RunFrameLoop(int, int);

/* ADDRESS: GOLD 0x0052fd20 */
/* ADDRESS: GOLDTL 0x00535850 */
/* ADDRESS: GOLDDETL 0x0051e0b0 */
/* ADDRESS: GOLDDE 0x0052fcf0 */
void cm_SaveGameAndWait(int flags, char* name)
{
	char buf[0x7c];
	int cmd_slot;

	memset(buf, 0, sizeof(buf));
	strcpy(buf, name);
	cmd_slot = cm_RequestSysMessage(0xe, buf);
	flags |= 0x300000;
	while (cm_GetCommandStatus(cmd_slot) == 0) {
		d2_ShowStatusBanner(name);
		main_RunFrameLoop(0, flags);
	}
	d2_ShowStatusBanner(str_empty);
}
