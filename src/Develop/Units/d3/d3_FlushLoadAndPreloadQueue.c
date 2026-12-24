#include "Develop/DieGildeAddOn/command/command.h"
extern int* lb_LobbyPlayerList;

int lb_RequestPlayerList(void);
void cm_StepCommandQueue(void);
int* lb_GetPlayerList(void);
int lb_RequestPlayerRecord(int);

/* ADDRESS: GOLDDETL 0x00579180 */
/* ADDRESS: GOLDDE 0x0058ad20 */
void d3_FlushLoadAndPreloadQueue(void)
{
	int h;
	int r;
	int i;

	h = lb_RequestPlayerList();
	while (cm_GetCommandStatus(h) == 0) {
		cm_StepCommandQueue();
	}
	lb_LobbyPlayerList = lb_GetPlayerList();
	r = -1;
	for (i = 1; i < 9; i++) {
		if (lb_LobbyPlayerList[i] != 0) {
			r = lb_RequestPlayerRecord(lb_LobbyPlayerList[i]);
		}
	}
	if (r != -1) {
		while (cm_GetCommandStatus(r) == 0) {
			cm_StepCommandQueue();
		}
	}
}
