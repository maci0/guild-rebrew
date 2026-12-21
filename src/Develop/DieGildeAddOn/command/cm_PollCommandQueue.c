/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/Units/net/net.h"
/* clang-format on */
extern int cm_PolledCommandCount;

/* ADDRESS: GOLD 0x004c3fd0 */
/* ADDRESS: GOLDTL 0x004c4940 */
/* ADDRESS: GOLDDETL 0x004b2350 */
/* ADDRESS: GOLDDE 0x004c3fd0 */
int cm_PollCommandQueue(void)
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
		if (cm_EnqueueCommand((char*) &cm_RecvCommandSlot) != 0) {
			return 1;
		}
		nt_RecvBuffer = (char*) &cm_RecvCommandSlot;
		nt_Recv();
	} while (nt_RecvBuffer == 0);
	return 0;
}
