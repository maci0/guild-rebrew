/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
static const double dbl_2_0 = 2.0;
extern char gm_ActiveTownIndex[];

ENTITY_SLOT* gm_LookupEntityRecordById(int);
unsigned short gm_RandomMod(int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
void io_FormatTextBuffer(void*, int, int);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void he_PostEntityMessage(int, int, void*, int, int, int);

/* ADDRESS: GOLDDETL 0x004a5350 */
int gm_HandleMsg0bGrantBonus(void* request)
{
	char buf[0x100];
	double d;
	int v;
	ENTITY_SLOT* p;
	int n;

	p = gm_LookupEntityRecordById(*(int*) request);
	if (p == 0) {
		return 1;
	}
	v = gm_RandomMod(3);
	d = (double) v + *&dbl_2_0;
	n = (((double) gm_CalcPersonWealth(p->entity_index.u16) * d) * (1.0 / 120.0));
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, n);
	cm_RequestTransferCurrencyNoKill(*(int*) request, -1, *(char*) &gm_ActiveTownIndex, n);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
