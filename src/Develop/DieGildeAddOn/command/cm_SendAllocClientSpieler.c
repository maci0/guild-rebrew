#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/cm_alloc_client_spieler_cmd.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

#include <string.h>
/* ADDRESS: GOLD 0x004c46d0 */
/* ADDRESS: GOLDTL 0x004c5040 */
/* ADDRESS: GOLDDETL 0x004b2a50 */
/* ADDRESS: GOLDDE 0x004c46d0 */
int cm_SendAllocClientSpieler(
	int motherId,
	int fatherId,
	short look,
	char face,
	int seed,
	char hair,
	char body,
	char* name,
	char* familyName
)
{
	char buf[0x9c];
	CM_ALLOC_CLIENT_SPIELER_CMD* buf_record = (CM_ALLOC_CLIENT_SPIELER_CMD*) buf;

	buf_record->command_id = cmdt_ALLOC_CLIENT_SPIELER;
	buf_record->mother_id = motherId;
	buf_record->father_id = fatherId;
	buf_record->look.s16 = look;
	buf_record->face = face;
	buf_record->random_seed = seed;
	buf_record->hair = hair;
	buf_record->body.c = body;
	strncpy(buf_record->name, name, sizeof(buf_record->name));
	strncpy(buf_record->family_name, familyName, sizeof(buf_record->family_name));
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
