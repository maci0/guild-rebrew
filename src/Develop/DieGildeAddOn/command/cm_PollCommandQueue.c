#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/command/command.h"
extern char* nt_RecvBuffer;
extern int cm_PolledCommandCount;
extern char cm_RecvCommandSlot;

void __cdecl nt_Recv(void);

/* ADDRESS: GOLDDE 0x004b2350 */
int __cdecl cm_PollCommandQueue(void)
{
	if (nt_ClientSocket == -1) {
		return 0;
	}
	if (nt_RecvBuffer != 0) {
		nt_Recv();
		if (nt_RecvBuffer != 0) {
			return 0;
		}
	}
	do {
		cm_PolledCommandCount++;
		if (cm_EnqueueCommand((&cm_RecvCommandSlot)) != 0) {
			return 1;
		}
		nt_RecvBuffer = (&cm_RecvCommandSlot);
		nt_Recv();
	} while (nt_RecvBuffer == 0);
	return 0;
}
