#include "Develop/DieGildeAddOn/game/he_message_header.h"
int cm_RequestModifyHealth(unsigned int, int);
int cm_SendCopyEntityData(void*);

/* ADDRESS: GOLD 0x00496aa0 */
/* ADDRESS: GOLDTL 0x00496480 */
/* ADDRESS: GOLDDETL 0x00484f20 */
/* ADDRESS: GOLDDE 0x00496ab0 */
int ai_RunBildungBeruf(int* actor, unsigned char* action_request)
{
	char entity_update_message[0xf8];

	cm_RequestModifyHealth(actor[1], -(int) (*(unsigned int*) (action_request + 0x10)));
	((HE_MESSAGE_HEADER*) entity_update_message)->f_8.u32 = actor[1];
	((HE_MESSAGE_HEADER*) entity_update_message)->f_c.u32 = actor[1];
	entity_update_message[0x36] = 1;
	entity_update_message[0x04] = 0x60;
	entity_update_message[0x5a] = action_request[4];
	cm_SendCopyEntityData(entity_update_message);
	return 5;
}
