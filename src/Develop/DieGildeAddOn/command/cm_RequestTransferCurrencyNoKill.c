


#include "Develop/DieGildeAddOn/command/command_ids.h"
void __cdecl cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLDDE 0x004b2bb0 */
void __cdecl cm_RequestTransferCurrencyNoKill(int destId, int srcId, char slotKind, int amount)
{
	char buf[0x9c];

	buf[0] = cmdt_TRANSFER_CURRENCY_NO_KILL;
	*(int*) (buf + 0x10) = destId;
	*(int*) (buf + 0x14) = srcId;
	buf[0x1c] = slotKind;
	*(int*) (buf + 0x1d) = amount;
	cm_EnqueueClientPacket(buf);
}
