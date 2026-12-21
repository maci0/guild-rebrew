#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

ENTITY_SLOT* gm_LookupEntityRecordById(int);
unsigned short gm_RandomMod(int);
#include "Develop/DieGildeAddOn/game/spiel.h"
int gm_HasActiveSpecialObject(void*, int);

void io_FormatTextBuffer(void*, int, int);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void he_PostEntityMessage(int, int, void*, int, int, int);

/* ADDRESS: GOLDDETL 0x004a5770 */
/* ADDRESS: GOLDDE 0x004b7310 */
int gm_ApplyEntityPercentCredit(void* record)
{
	char buf[0x100];
	double pct;
	int roll;
	ENTITY_SLOT* entity;
	int amount;

	entity = gm_LookupEntityRecordById(*(int*) record);
	if (entity == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) != 0) {
		return 0x400;
	}
	if (gm_MapEntityStatRange(entity->occupation_code.u8) == 7) {
		return 0x400;
	}
	roll = gm_RandomMod(4);
	pct = (double) roll + 1.0;
	amount = (((double) gm_CalcPersonWealth(entity->entity_index.u16) * pct) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) record + 4) + 0x12e7, amount);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) record, (*(char*) &gm_ActiveTownIndex), amount);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
