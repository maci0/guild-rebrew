/* clang-format off */
#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/DieGildeAddOn/command/cm_recv_scene_init_cmd.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* ADDRESS: GOLD 0x004c3630 */
/* ADDRESS: GOLDTL 0x004c3fa0 */
/* ADDRESS: GOLDDETL 0x004b19b0 */
/* ADDRESS: GOLDDE 0x004c3630 */
int cm_RecvSceneInitPacket(void)
{
	CM_RECV_SCENE_INIT_CMD* packet;

	packet = (CM_RECV_SCENE_INIT_CMD*) cm_WaitForQueuedCommand(3, 0x165);
	if (packet == 0) {
		return 1;
	}
	if (packet->magic != 0xa03ef57c) {
		return 1;
	}
	d3_InitSceneState(packet->client_id, packet->session_param);
	cm_RecycleCommandQueueNode((char*) packet);
	return 0;
}
