/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"


#include <string.h>
/* clang-format on */

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_RandomMod(int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
int cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDDETL 0x004a4e80 */
/* ADDRESS: GOLDDE 0x004b6a20 */
int gm_ApplyEntityPercentDebit(void* request)
{
	int n;
	double pct;
	char buf[0x100];
	ENTITY_SLOT* entity;
	int amount;
	unsigned int len;

	entity = gm_LookupEntityRecordById(*(int*) request);
	if (entity == 0) {
		return 1;
	}
	n = gm_RandomMod(4) & 0xffff;
	pct = (double) n + 2.0;
	n = gm_CalcPersonWealth(entity->entity_index.s16);
	amount = (((double) n * pct) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, (gm_RandomMod(6) & 0xffff) + 3, amount);
	cm_RequestTransferCurrencyNoKill(*(int*) request, -1, gm_ActiveTownIndex, amount);
	len = strlen(buf);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, 0x100 < len, 0x603, 0);
	return 0;
}
