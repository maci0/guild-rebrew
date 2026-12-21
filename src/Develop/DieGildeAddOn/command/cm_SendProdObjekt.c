#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/cm_production_order_cmd.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c48e0 */
/* ADDRESS: GOLDTL 0x004c5250 */
/* ADDRESS: GOLDDETL 0x004b2c60 */
/* ADDRESS: GOLDDE 0x004c48e0 */
int cm_SendProdObjekt(int building_id, unsigned short item_id, int amount)
{
	char buf[0x9c];
	CM_PRODUCTION_ORDER_CMD* buf_record = (CM_PRODUCTION_ORDER_CMD*) buf;

	buf[0] = cmdt_PROD_OBJEKT;
	buf_record->building_id = building_id;
	buf_record->item_id = item_id;
	buf_record->amount = amount;
	return cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c4960 */
/* ADDRESS: GOLDTL 0x004c52d0 */
/* ADDRESS: GOLDDETL 0x004b2ce0 */
/* ADDRESS: GOLDDE 0x004c4960 */
void cm_RequestClearLagerslot(int entity_id, unsigned short item_id)
{
	char buf[0x9c];

	buf[0] = cmdt_CLEAR_LAGERSLOT;
	*(int*) (buf + 0x10) = entity_id;
	*(unsigned short*) (buf + 0x14) = item_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
