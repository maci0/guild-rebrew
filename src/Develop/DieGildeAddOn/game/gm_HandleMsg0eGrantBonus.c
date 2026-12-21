/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_HasActiveSpecialObject(void*, int);
unsigned short gm_RandomMod(unsigned short);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
void io_FormatTextBuffer(void*, int, ...);
void cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLD 0x004b7200 */
/* ADDRESS: GOLDTL 0x004b74b0 */
/* ADDRESS: GOLDDETL 0x004a5660 */
/* ADDRESS: GOLDDE 0x004b7200 */
int gm_HandleMsg0eGrantBonus(int* request)
{
	char buf[0x100];
	ENTITY_SLOT* entity;
	int amount;

	entity = gm_LookupEntityRecordById(request[0]);
	if (entity == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) != 0) {
		return 0x400;
	}
	amount = ((gm_RandomMod(2) + 1.0) * gm_CalcPersonWealth(entity->entity_index.u16) * 0.01);
	if (amount > gm_CalcPersonWealth(entity->entity_index.u16)) {
		return 0;
	}
	io_FormatTextBuffer(buf, *(unsigned short*) (request + 1) + 0x12e7, amount);
	cm_RequestTransferCurrencyNoKill(-1, request[0], gm_ActiveTownIndex, amount);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
