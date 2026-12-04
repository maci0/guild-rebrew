


#include "Develop/DieGildeAddOn/command/command_ids.h"
void __cdecl cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLDDE 0x004b3df0 */
void __cdecl cm_SendKillTransporter(int transporter_id)
{
	char buf[0x9c];

	buf[0] = cmdt_KILL_TRANSPORTER;
	*(int*) (buf + 0x10) = transporter_id;
	cm_EnqueueClientPacket(buf);
}
