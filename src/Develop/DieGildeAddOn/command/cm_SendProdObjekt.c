#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"
/* ADDRESS: GOLD 0x004c48e0 */
/* ADDRESS: GOLDTL 0x004c5250 */
/* ADDRESS: GOLDDE 0x004b2c60 */
int cm_SendProdObjekt(int building_id, unsigned short item_id, int amount)
{
	char buf[0x9c];

	buf[0] = cmdt_PROD_OBJEKT;
	*(int*) (buf + 0x10) = building_id;
	*(unsigned short*) (buf + 0x14) = item_id;
	*(int*) (buf + 0x16) = amount;
	return cm_EnqueueClientPacket((struct pkt99*) buf);
}
