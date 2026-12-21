#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/studium_method_records.h"
ENTITY_SLOT* gm_LookupEntityRecordById(int study_request);
void cm_SendCopyEntityData(int study_request);
void cm_RequestChangeBits(int entityId, int offset, int size, int setMask, int clearMask);

/* ADDRESS: GOLD 0x004a1640 */
/* ADDRESS: GOLDTL 0x004a1080 */
/* ADDRESS: GOLDDETL 0x0048fab0 */
/* ADDRESS: GOLDDE 0x004a1640 */
int ai_RunStudium(char* actor, char* study_request, char* study_details)
{
	char packet[0xf8];
	ENTITY_SLOT* entity;
	STUDIUM_REQUEST* request;
	STUDIUM_DETAILS* details;

	request = (STUDIUM_REQUEST*) study_request;
	details = (STUDIUM_DETAILS*) study_details;
	if (request->kind == 7 && details->kind == 0x0e) {
		entity = gm_LookupEntityRecordById(0);
		if (entity != 0) {
			((HE_MESSAGE_HEADER*) packet)->f_36.u8 = 0x12;
			((HE_MESSAGE_HEADER*) packet)->f_4.u8 = 0x5f;
			((HE_MESSAGE_HEADER*) packet)->f_8.s32 = entity->entity_id.s32;
			*(int*) (packet + 0x58) = *(int*) (actor + 4);
			*(unsigned char*) (packet + 0x64) = *(unsigned char*) &details->stat_id;
			((HE_MESSAGE_HEADER*) packet)->f_c.s32 = -1;
			*(unsigned char*) (packet + 0x65) = *(unsigned char*) &details->goal_stat_id;
			*(int*) (packet + 0x60) = request->tuition_cost;
			cm_SendCopyEntityData((int) packet);
			cm_RequestChangeBits(entity->entity_id.s32, 0x1c8, 4, 0x10000, 0);
			return 0x3b;
		}
	}
	return 0;
}
