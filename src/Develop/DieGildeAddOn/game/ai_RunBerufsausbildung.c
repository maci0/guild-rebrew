#include "Develop/DieGildeAddOn/game/he_message_header.h"
void cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLD 0x004a1360 */
/* ADDRESS: GOLDTL 0x004a0da0 */
/* ADDRESS: GOLDDETL 0x0048f7d0 */
/* ADDRESS: GOLDDE 0x004a1360 */
int ai_RunBerufsausbildung(char* actor, char* selected_entity_request, char* training_parameters)
{
	char msg[0xf8];

	if (selected_entity_request[0] == 7 && training_parameters[0] == 0x17) {
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (selected_entity_request + 4);
		msg[0x36] = 0x12;
		*(int*) (msg + 0x58) = *(int*) (actor + 4);
		msg[4] = 0x5e;
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
		msg[0x5c] = training_parameters[4];
		*(int*) (msg + 0x60) = *(int*) (training_parameters + 0x10);
		cm_SendCopyEntityData(msg);
		return 0x3a;
	}
	return 0;
}
