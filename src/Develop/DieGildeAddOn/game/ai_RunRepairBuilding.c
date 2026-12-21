#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"

#include <string.h>
extern char str_renovieren[];

ENTITY_TABLE_ENTRY* gm_GetEntityTableEntry(char* entity);
void cm_SendLogAction(char* s);
void cm_SendTraceEnd(char* s);
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
void cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLD 0x00497ed0 */
/* ADDRESS: GOLDTL 0x004978d0 */
/* ADDRESS: GOLDDETL 0x00486350 */
/* ADDRESS: GOLDDE 0x00497ee0 */
int ai_RunRepairBuilding(char* entity, char* repair_request, char* treasury_request)
{
	char msg[0xf8];
	ENTITY_TABLE_ENTRY* entry;

	memset(msg, 0, sizeof(msg));
	msg[4] = 0x1c;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (entity + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	msg[0x36] = 1;
	*(int*) (msg + 0x58) = *(int*) (repair_request + 4);
	*(int*) (msg + 0x5c) = *(int*) (repair_request + 0x10);
	cm_SendLogAction(str_renovieren);
	cm_RequestMoveCredits(-1, *(int*) (treasury_request + 4), gm_ActiveTownIndex, (*(float*) (repair_request + 0x14)));
	cm_SendCopyEntityData(msg);
	cm_SendTraceEnd(str_renovieren);
	entry = gm_GetEntityTableEntry(entity);
	if (entry != 0) {
		entry->f_44 = entry->f_44 + *(float*) (repair_request + 0x14);
	}
	return 0xf;
}
