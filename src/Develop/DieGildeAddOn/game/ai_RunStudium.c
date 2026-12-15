#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
ENTITY_SLOT* gm_LookupEntityRecordById(int study_request);
void cm_SendCopyEntityData(int study_request);
void cm_RequestChangeBits(int study_request, int study_details, int a3, int a4, int a5);

/* ADDRESS: GOLD 0x004a1640 */
/* ADDRESS: GOLDTL 0x004a1080 */
/* ADDRESS: GOLDDE 0x0048fab0 */
int ai_RunStudium(char* actor, char* study_request, char* study_details)
{
	char packet[0xf8];
	ENTITY_SLOT* entity;

	if (*(unsigned char*) study_request == 7 && *(unsigned char*) study_details == 0x0e) {
		entity = gm_LookupEntityRecordById(0);
		if (entity != 0) {
			((HE_MESSAGE_HEADER*) packet)->f_36.u8 = 0x12;
			((HE_MESSAGE_HEADER*) packet)->f_4.u8 = 0x5f;
			((HE_MESSAGE_HEADER*) packet)->f_8.s32 = entity->entity_id.s32;
			*(int*) (packet + 0x58) = *(int*) (actor + 4);
			*(unsigned char*) (packet + 0x64) = *(unsigned char*) (study_details + 4);
			((HE_MESSAGE_HEADER*) packet)->f_c.s32 = -1;
			*(unsigned char*) (packet + 0x65) = *(unsigned char*) (study_details + 0x10);
			*(int*) (packet + 0x60) = *(int*) (study_request + 0x10);
			cm_SendCopyEntityData((int) packet);
			cm_RequestChangeBits(entity->entity_id.s32, 0x1c8, 4, 0x10000, 0);
			return 0x3b;
		}
	}
	return 0;
}
