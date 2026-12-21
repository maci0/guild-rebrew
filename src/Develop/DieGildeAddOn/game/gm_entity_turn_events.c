/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
/* clang-format on */
typedef struct {
	int who;
	unsigned short op;
} GM_ENTITY_MESSAGE;

typedef int (*GM_ENTITY_MESSAGE_HANDLER)(GM_ENTITY_MESSAGE*);

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
extern GM_ENTITY_MESSAGE_HANDLER gm_EntityTurnEventHandlers[];

ENTITY_SLOT* gm_LookupEntityRecordById(int);
/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

extern int gm_LocalPrngState;

__declspec(dllimport) unsigned long __stdcall GetTickCount(void);
void cm_SendCopyEntityData(void*);

/* ADDRESS: GOLDTL 0x004bbbd0 */
/* ADDRESS: GOLDDETL 0x004a9b20 */
/* ADDRESS: GOLDDE 0x004bb6c0 */
int gm_DispatchEntityMessage(GM_ENTITY_MESSAGE* msg)
{
	ENTITY_SLOT* entity;

	if ((*(int*) &gm_GameTime) < 8) {
		return 0;
	}
	if (msg == 0) {
		return -1;
	}
	entity = gm_LookupEntityRecordById(msg->who);
	if (entity == 0 || entity->f_1b1.u8 > 0) {
		return 0x400;
	}
	if (msg->op < 0x45) {
		return gm_EntityTurnEventHandlers[msg->op](msg);
	}
	return -2;
}

/* ADDRESS: GOLD 0x004bb720 */
/* ADDRESS: GOLDTL 0x004bbc30 */
/* ADDRESS: GOLDDETL 0x004a9b80 */
/* ADDRESS: GOLDDE 0x004bb720 */
int gm_SendRandomTurnEvents(int maxExtra, int entityId)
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
/* ADDRESS: GOLDDETL 0x004a9c30 */
/* ADDRESS: GOLDDE 0x004bb7d0 */
unsigned int gm_NextRandMod(unsigned int n)
{
	if (n == 0) {
		return 0;
	}
	(*(unsigned int*) &gm_LocalPrngState) = (*(unsigned int*) &gm_LocalPrngState) * 0x41c64e6d + 0x3039;
	return *((unsigned short*) &(*(unsigned int*) &gm_LocalPrngState) + 1) % 0x7fffu % n;
}
