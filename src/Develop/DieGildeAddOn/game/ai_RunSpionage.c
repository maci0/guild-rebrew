#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern char str_spionage[];

void cm_SendLogAction(char* s);
void cm_SendCopyEntityData(char* msg);
void cm_SendTraceEnd(char* s);

/* ADDRESS: GOLDTL 0x0049c130 */
/* ADDRESS: GOLDDETL 0x0048ab70 */
/* ADDRESS: GOLDDE 0x0049c700 */
int ai_RunSpionage(char* entity, char* request)
{
	char msg[0xf8];

	if (request[0] != 7) {
		return 0;
	}
	msg[4] = 0x18;
	msg[0x36] = 2;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (entity + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	if (*(char**) (entity + 0x170)) {
		*(int*) (msg + 0x58) = *(int*) (*(char**) (entity + 0x170) + 1);
	}
	else {
		*(int*) (msg + 0x58) = -1;
	}
	*(int*) (msg + 0x70) = *(int*) (request + 4);
	*(int*) (msg + 0x90) = *(int*) (request + 0x10);
	cm_SendLogAction(str_spionage);
	cm_SendCopyEntityData(msg);
	cm_SendTraceEnd(str_spionage);
	return 0x25;
}
