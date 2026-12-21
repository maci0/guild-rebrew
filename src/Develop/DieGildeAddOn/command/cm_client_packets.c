#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

typedef struct {
	int v[6];
} CM_AHM_COMMAND_BODY;

/* ADDRESS: GOLDDETL 0x004b2850 */
/* ADDRESS: GOLD 0x004c44d0 */
/* ADDRESS: GOLDTL 0x004c4e40 */
/* ADDRESS: GOLDDE 0x004c44d0 */
void cm_RequestSendGameHeader(int totalBytes)
{
	char buf[0x9c];

	buf[0] = 8;
	*(int*) (buf + 0x10) = totalBytes;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c5260 */
/* ADDRESS: GOLDTL 0x004c5d20 */
/* ADDRESS: GOLDDETL 0x004b35e0 */
/* ADDRESS: GOLDDE 0x004c5260 */
void cm_SendCreateAction0x38(int actor_id, int target_id)
{
	char buf[0x9c];

	buf[0] = 0x33;
	*(int*) (buf + 0x10) = actor_id;
	*(int*) (buf + 0x14) = target_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004c54e0 */
/* ADDRESS: GOLDTL 0x004c5fa0 */
/* ADDRESS: GOLDDETL 0x004b3860 */
/* ADDRESS: GOLDDE 0x004c54e0 */
void cm_SendSetGebUpgrade(int building_id)
{
	char buf[0x9c];

	buf[0] = cmdt_SET_GEB_UPGRADE;
	*(int*) (buf + 0x10) = building_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* SIZE 0x18 */

/* ADDRESS: GOLD 0x004c61b0 */
/* ADDRESS: GOLDTL 0x004c6d30 */
/* ADDRESS: GOLDDETL 0x004b4530 */
/* ADDRESS: GOLDDE 0x004c61b0 */
void cm_RequestAhmCommand(CM_AHM_COMMAND_BODY* source)
{
	char buf[0x9c];

	buf[0] = cmdt_SIM_SPECIAL_ACTION;
	*(CM_AHM_COMMAND_BODY*) (buf + 0x10) = *source;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
