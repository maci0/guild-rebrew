/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

ENTITY_SLOT* gm_LookupEntityRecordById(int id);
unsigned short gm_RandomMod(int n);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
void io_FormatTextBuffer(char*, int, ...);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLD 0x004b6480 */
/* ADDRESS: GOLDTL 0x004b6650 */
/* ADDRESS: GOLDDETL 0x004a48e0 */
/* ADDRESS: GOLDDE 0x004b6480 */
int gm_HandleMsg00DebitWealth(int* a)
{
	char buf[0x100];
	double d;
	ENTITY_SLOT* t;
	int n;

	t = gm_LookupEntityRecordById(a[0]);
	if (t == 0) {
		return 1;
	}
	d = gm_RandomMod(3) + 1.0;
	n = (gm_CalcPersonWealth(t->entity_index.u16) * d * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) (a + 1) + 0x12e7, n);
	cm_RequestTransferCurrencyNoKill(a[0], -1, (*(char*) &gm_ActiveTownIndex), n);
	he_PostEntityMessage(
		t->entity_id.s32,
		t->entity_id.s32,
		buf,
		strlen(buf) > 0x100 ? strlen(buf) > 0x100 : 0,
		0x603,
		0
	);
	return 0;
}
