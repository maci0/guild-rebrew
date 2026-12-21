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

/* ADDRESS: GOLD 0x004b77b0 */
/* ADDRESS: GOLDTL 0x004b7b60 */
/* ADDRESS: GOLDDETL 0x004a5c10 */
/* ADDRESS: GOLDDE 0x004b77b0 */
int gm_HandleMsg14FineEntity(int* request)
{
	char buf[0x400];
	ENTITY_SLOT* entity;
	int fineAmount;

	entity = gm_LookupEntityRecordById(request[0]);
	if (entity == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) != 0) {
		return 0x400;
	}
	fineAmount = ((gm_RandomMod(3) + 1.0) * gm_CalcPersonWealth(entity->entity_index.u16) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) (request + 1) + 0x12e7, gm_RandomMod(0xf) + 2, fineAmount);
	cm_RequestTransferCurrencyNoKill(-1, request[0], gm_ActiveTownIndex, fineAmount);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
