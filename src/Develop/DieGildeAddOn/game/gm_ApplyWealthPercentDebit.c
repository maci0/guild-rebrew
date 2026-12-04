

#include "Develop/DieGildeAddOn/game/entity_slot.h"
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
unsigned short __cdecl gm_RandomMod(int);
#include "Develop/DieGildeAddOn/game/spiel.h"
int  __cdecl gm_HasActiveSpecialObject(void*, int);
void __cdecl io_FormatTextBuffer(void*, int, int);
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, char, int);
void __cdecl he_PostEntityMessage(int, int, void*, int, int, int);

#if defined(REBREW_GOLD)
#define WEALTH_DEBIT_RANDOM_BASE 0x005eb8a8
#define WEALTH_DEBIT_RATE 0x005ece60
#define WEALTH_DEBIT_CURRENCY 0x006f1bc5
#elif defined(REBREW_GOLDDE)
#define WEALTH_DEBIT_RANDOM_BASE 0x006158e8
#define WEALTH_DEBIT_RATE 0x00616fd8
#define WEALTH_DEBIT_CURRENCY 0x0071d095
#else
#define WEALTH_DEBIT_RANDOM_BASE 0x006629c8
#define WEALTH_DEBIT_RATE 0x006640e8
#define WEALTH_DEBIT_CURRENCY 0x00773d75
#endif

/* GOLDDE 0x004a5b10 is the folded German body of both handlers; bound to gm_ApplyWealthPercentCredit (O14, decisions.md D17). */
int __cdecl gm_ApplyWealthPercentDebit(void* noticeRequest)
{
	char buf[0x400];
	double d;
	int v;
	ENTITY_SLOT* entity;
	int n;

	entity = gm_LookupEntityRecordById(*(int*) noticeRequest);
	if (entity == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) != 0) {
		return 0x400;
	}
	v = gm_RandomMod(2);
	d = (double) v + *(double*) WEALTH_DEBIT_RANDOM_BASE;
	n = (int) (((double) gm_CalcPersonWealth(entity->entity_index.u16) * d) *
	    *(double*) WEALTH_DEBIT_RATE);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) noticeRequest + 4) + 0x12e7, n);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) noticeRequest, *(char*) WEALTH_DEBIT_CURRENCY, n);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf,
	    (unsigned) strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
