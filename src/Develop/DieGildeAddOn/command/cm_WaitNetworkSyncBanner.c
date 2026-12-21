#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

int cm_RequestSysMessage(int, char*);
void d2_ShowStatusBanner(char*);
void main_RunFrameLoop(int, int);

/* ADDRESS: GOLD 0x0052fdb0 */
/* ADDRESS: GOLDTL 0x005358e0 */
/* ADDRESS: GOLDDETL 0x0051e140 */
/* ADDRESS: GOLDDE 0x0052fd80 */
void cm_WaitNetworkSyncBanner(char* name)
{
	char buf[0x7c];
	int s;

	memset(buf, 0, sizeof(buf));
	strcpy(buf, name);
	s = cm_RequestSysMessage(0xe, buf);
	while (cm_GetCommandStatus(s) == 0) {
		d2_ShowStatusBanner(name);
		main_RunFrameLoop(0, cut_EventLoopFlags | 0x210000);
	}
}
