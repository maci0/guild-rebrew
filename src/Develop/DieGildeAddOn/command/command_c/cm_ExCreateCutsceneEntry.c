#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Error/error_message.h"

#include <string.h>

/* Inferred name. */
/* ADDRESS: GOLDTL 0x004c9ee0 */
/* ADDRESS: GOLDDETL 0x004b76c0 */
/* ADDRESS: GOLDDE 0x004c9340 */
int cm_ExCreateCutsceneEntry(char* command, char* result)
{
	unsigned int payload[69];
	char* entry;

	(void) command;
	memcpy(payload, cm_IncomingPacketData, sizeof(payload));
	entry = cut_AllocCutscene(payload);
	if (entry == 0) {
		ReportClientMessage("cm_ExAllocCutscene(): Cutscene-Queue is full!");
		return 1;
	}
	if (gm_ClientModeFlags & 4) {
		entry[0x26] |= 0x80;
	}
	if (result != 0) {
		result[0] = 1;
		result[1] = 9;
		*(char**) (result + 6) = entry;
	}
	return 0;
}
