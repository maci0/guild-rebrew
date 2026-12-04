#include <string.h>

#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern pos14_7f4c00 gm_GameTime;
extern char gm_EntityIdField[];
extern unsigned char gm_ActiveTownIndex;
extern char g_67e348[];

unsigned short __cdecl gm_RandomMod(int n);
struct unit;
struct unit* __cdecl he_StartHandlungSearch(int n, ...);
void __cdecl cm_SendLogAction(int a1);
void __cdecl cm_SendCopyEntityData(int a1);
void __cdecl cm_RequestMoveCredits(int a1, int a2, char a3, int a4);
void __cdecl cm_SendTraceEnd(int a1);

/* ADDRESS: GOLD 0x00488730 */
/* ADDRESS: GOLDTL 0x00487c00 */
/* ADDRESS: GOLDDE 0x00476bb0 */
void __cdecl ai_RequestAusbauUpgrade(char* slot, ENTITY_SLOT* entity, int chance)
{
	unsigned char msg[0xf8];

	if (slot == 0) {
		return;
	}
	if ((entity->f_1c8.u32 & 8) != 0) {
		return;
	}
	if ((gm_RandomMod(100) & 0xffff) < chance) {
		return;
	}
	if (he_StartHandlungSearch(2, 0, 0x13, 3, *(int*) (entity->home_building.p + 1)) != 0) {
		return;
	}
	if (*(int*) (slot + 0xe) >= 3) {
		return;
	}
	if (entity->f_1b8 < 0x9600) {
		return;
	}
	memset(msg, 0, 0xf8);
	msg[4] = 0x13;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (gm_EntityIdField + *(unsigned short*) (entity->home_building.p + 0x27) * 0x21c);
	((HE_MESSAGE_HEADER*) msg)->f_c = *(int*) (entity->home_building.p + 1);
	msg[0x36] = 1;
	*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;
	*(int*) (msg + 0x58) = *(int*) (slot + 2);
	*(int*) (msg + 0x5c) = 1;
	*(int*) (msg + 0x64) = 1;
	cm_SendLogAction((int) g_67e348);
	cm_SendCopyEntityData((int) msg);
	cm_RequestMoveCredits(-1, *(int*) (gm_EntityIdField + *(unsigned short*) (entity->home_building.p + 0x27) * 0x21c), gm_ActiveTownIndex, 0x3200);
	entity->f_1b8 += -0x3200;
	cm_SendTraceEnd((int) g_67e348);
	entity->f_1c8.u32 |= 8;
}
