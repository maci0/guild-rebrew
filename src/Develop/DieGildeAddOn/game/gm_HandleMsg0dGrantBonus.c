/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

ENTITY_SLOT* gm_LookupEntityRecordById(int);
unsigned short gm_RandomMod(int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
int gm_HasActiveSpecialObject(void*, int);
void io_FormatTextBuffer(void*, int, int);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void he_PostEntityMessage(int, int, void*, int, int, int);

/* ADDRESS: GOLDDETL 0x004a5560 */
/* ADDRESS: GOLDDE 0x004b7100 */
int gm_HandleMsg0dGrantBonus(void* request)
{
	char buf[0x100];
	double d;
	int v;
	ENTITY_SLOT* entity;
	int n;

	entity = gm_LookupEntityRecordById(*(int*) request);
	if (entity == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) != 0) {
		return 0x400;
	}
	v = gm_RandomMod(3);
	d = (double) v + 2.0;
	n = (((double) gm_CalcPersonWealth(entity->entity_index.u16) * d) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, n);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) request, (*(char*) &gm_ActiveTownIndex), n);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
