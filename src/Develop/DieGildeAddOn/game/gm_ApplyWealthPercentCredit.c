

#include "Develop/DieGildeAddOn/game/entity_slot.h"
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
unsigned short __cdecl gm_RandomMod(int);
#include "Develop/DieGildeAddOn/game/spiel.h"
extern double dbl_0_01;
extern double g_6629c8;
extern unsigned char gm_ActiveTownIndex;
int  __cdecl gm_HasActiveSpecialObject(void*, int);
void __cdecl io_FormatTextBuffer(void*, int, int);
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, char, int);
void __cdecl he_PostEntityMessage(int, int, void*, int, int, int);

/* Same constants as gm_ApplyWealthPercentDebit: the two handlers have identical bodies, and the German client folds
   them into one (GOLDDE 0x4a5b10, O14), so the German addresses are those of the Debit twin. */

/* ADDRESS: GOLDDE 0x004a5b10 */
int __cdecl gm_ApplyWealthPercentCredit(void* request)
{
	char buf[0x400];
	double d;
	int roll;
	ENTITY_SLOT* p;
	int n;

	p = gm_LookupEntityRecordById(*(int*) request);
	if (p == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(p, 0x290) != 0) {
		return 0x400;
	}
	roll = gm_RandomMod(2);
	d = (double) roll + g_6629c8;
	n = (((double) gm_CalcPersonWealth(p->entity_index.u16) * d) *
	    dbl_0_01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, n);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) request, *(char*) &gm_ActiveTownIndex, n);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf,
	    strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
