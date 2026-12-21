#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/Units/Error/error_message.h"

#include <string.h>

/* ADDRESS: GOLD 0x004c51b0 */
/* ADDRESS: GOLDTL 0x004c5c00 */
/* ADDRESS: GOLDDETL 0x004b3530 */
/* ADDRESS: GOLDDE 0x004c51b0 */
void cm_RequestChrMoveToUniverse(
	int character_id,
	int first_destination_value,
	int second_destination_value,
	char* dummy_name
)
{
	char buf[0x9c];

	buf[0] = 0x30;
	*(int*) (buf + 0x10) = character_id;
	*(int*) (buf + 0x14) = first_destination_value;
	*(int*) (buf + 0x18) = second_destination_value;
	if (strlen(dummy_name) < 0x20) {
		strcpy(buf + 0x1c, dummy_name);
	}
	else {
		ReportClientMessage("cm_RequestChrMoveToUniverse(): dummyname is too long...");
	}
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
