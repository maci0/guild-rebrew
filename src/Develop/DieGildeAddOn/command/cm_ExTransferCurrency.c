#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/nt_connection.h"
#pragma pack(push, 1)
typedef struct CM_TRANSFER_CURRENCY_CMD {
	char packet_header[0x10];
	int destination_entity_id;
	int source_entity_id;
	int next_entity_id;
	unsigned char slot_kind;
	int amount;
} CM_TRANSFER_CURRENCY_CMD;
#pragma pack(pop)

int cm_ResolveSpecialEntityId(CM_TRANSFER_CURRENCY_CMD* packet, int entity_id);
void gm_SubObjectNoKill(int entity_id, unsigned int object_type, int amount);
void gm_AddObjekt(int entity_id, unsigned int object_type, int amount);

/* ADDRESS: GOLDTL 0x004c7bb0 */
/* ADDRESS: GOLDDETL 0x004b5390 */
/* ADDRESS: GOLDDE 0x004c7010 */
/* ADDRESS: GOLD 0x004c7010 */
int cm_ExTransferCurrency(CM_TRANSFER_CURRENCY_CMD* packet, char* result)
{
	int entity_id;
	unsigned int object_type;

	if (*&nt_ClientSocket != -1) {
		gm_NextEntityId = packet->next_entity_id;
	}
	entity_id = packet->source_entity_id;
	if (entity_id != -1) {
		entity_id = cm_ResolveSpecialEntityId(packet, entity_id);
		packet->source_entity_id = entity_id;
		object_type = *(unsigned short*) ((int) &gm_TownRegionTable + (unsigned int) packet->slot_kind * 0x2f4);
		gm_SubObjectNoKill(entity_id, object_type, packet->amount);
	}
	entity_id = packet->destination_entity_id;
	if (entity_id != -1) {
		entity_id = cm_ResolveSpecialEntityId(packet, entity_id);
		packet->destination_entity_id = entity_id;
		object_type = *(unsigned short*) ((int) &gm_TownRegionTable + (unsigned int) packet->slot_kind * 0x2f4);
		gm_AddObjekt(entity_id, object_type, packet->amount);
	}
	if (result != 0) {
		*result = 1;
	}
	return 0;
}
