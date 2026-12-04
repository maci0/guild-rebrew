#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern double dbl_2_0;
extern char gm_ActiveTownIndex[];


ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
unsigned short __cdecl gm_RandomMod(int);
#include "Develop/DieGildeAddOn/game/spiel.h"
void __cdecl io_FormatTextBuffer(void*, int, int);
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, char, int);
void __cdecl he_PostEntityMessage(int, int, void*, int, int, int);

/* ADDRESS: GOLDDE 0x004a5350 */
int __cdecl gm_HandleMsg0bGrantBonus(void* request)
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
	d = (double) v + *(double*) &dbl_2_0;
	n = (int) (((double) gm_CalcPersonWealth(p->entity_index.u16) * d) *
	    *(double*) ((int) &dbl_2_0 + 0x2410));
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, n);
	cm_RequestTransferCurrencyNoKill(*(int*) request, -1, *(char*) &gm_ActiveTownIndex, n);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf,
	    (unsigned) strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
