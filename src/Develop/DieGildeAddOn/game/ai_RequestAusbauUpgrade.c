#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/client_types.h"

#include <string.h>
extern pos14_7f4c00 gm_GameTime;
extern char str_AI_kapazitaet[];

unsigned short gm_RandomMod(int n);
struct unit;
struct unit* he_StartHandlungSearch(int n, ...);
void cm_SendCopyEntityData(int packet);
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);

/* ADDRESS: GOLD 0x00488730 */
/* ADDRESS: GOLDTL 0x00487c00 */
/* ADDRESS: GOLDDETL 0x00476bb0 */
/* ADDRESS: GOLDDE 0x00488740 */
void ai_RequestAusbauUpgrade(char* slot, ENTITY_SLOT* entity, int chance)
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
	if (entity->ai_spending_budget < 0x9600) {
		return;
	}
	memset(msg, 0, 0xf8);
	msg[4] = 0x13;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
		*(int*) (gm_EntityIdField + *(unsigned short*) (entity->home_building.p + 0x27) * 0x21c);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (entity->home_building.p + 1);
	msg[0x36] = 1;
	*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;
	*(int*) (msg + 0x58) = *(int*) (slot + 2);
	*(int*) (msg + 0x5c) = 1;
	*(int*) (msg + 0x64) = 1;
	cm_SendLogAction((int) str_AI_kapazitaet);
	cm_SendCopyEntityData((int) msg);
	cm_RequestMoveCredits(
		-1,
		*(int*) (gm_EntityIdField + *(unsigned short*) (entity->home_building.p + 0x27) * 0x21c),
		gm_ActiveTownIndex,
		0x3200
	);
	entity->ai_spending_budget += -0x3200;
	cm_SendTraceEnd((int) str_AI_kapazitaet);
	entity->f_1c8.u32 |= 8;
}
