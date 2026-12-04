#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
typedef struct {
	int who;
	unsigned short op;
} fcn_004bbbd0_msg;

typedef int(__cdecl* fcn_004bbbd0_handler)(fcn_004bbbd0_msg*);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern fcn_004bbbd0_handler gm_EntityTurnEventHandlers[];

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
#include <string.h>
#include "Develop/DieGildeAddOn/game/spiel.h"





extern int gm_LocalPrngState;

__declspec(dllimport) unsigned long __stdcall GetTickCount(void);
void __cdecl cm_SendCopyEntityData(void*);

/* ADDRESS: GOLDTL 0x004bbbd0 */
/* ADDRESS: GOLDDE 0x004a9b20 */
int __cdecl gm_DispatchEntityMessage(fcn_004bbbd0_msg* msg)
{
	ENTITY_SLOT* entity;

	if ((*(int*)&gm_GameTime) < 8)
		return 0;
	if (msg == 0)
		return -1;
	entity = gm_LookupEntityRecordById(msg->who);
	if (entity == 0 || entity->f_1b1.u8 > 0)
		return 0x400;
	if (msg->op < 0x45)
		return gm_EntityTurnEventHandlers[msg->op](msg);
	return -2;
}

/* ADDRESS: GOLD 0x004bb720 */
/* ADDRESS: GOLDTL 0x004bbc30 */
/* ADDRESS: GOLDDE 0x004a9b80 */
int __cdecl gm_SendRandomTurnEvents(int maxExtra, int entityId)
{
	char packet[0xf8];
	int count;
	int i;

	count = gm_NextRandMod(maxExtra + 1);
	gm_LocalPrngState = GetTickCount();
	memset(packet, 0, sizeof(packet));
	packet[4] = 0x42;
	((HE_MESSAGE_HEADER*) packet)->f_8.s32 = entityId;
	((HE_MESSAGE_HEADER*) packet)->f_c.s32 = -1;
	*(pos14_7f4c00*) (packet + 0x28) = (*&gm_GameTime);
	packet[0x36] = 1;
	for (i = 0; i < count; i++) {
		*(short*) (packet + 0x5c) = gm_NextRandMod(0x45);
		*(int*) (packet + 0x58) = entityId;
		cm_SendCopyEntityData(packet);
	}
	return count;
}

/* ADDRESS: GOLDTL 0x004bbce0 */
/* ADDRESS: GOLDDE 0x004a9c30 */
unsigned int __cdecl gm_NextRandMod(unsigned int n)
{
	if (n == 0)
		return 0;
	(*(unsigned int*)&gm_LocalPrngState) = (*(unsigned int*)&gm_LocalPrngState) * 0x41c64e6d + 0x3039;
	return *((unsigned short*) &(*(unsigned int*)&gm_LocalPrngState) + 1) % 0x7fffu % n;
}
