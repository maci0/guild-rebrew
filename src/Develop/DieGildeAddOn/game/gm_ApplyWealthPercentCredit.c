/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
ENTITY_SLOT* gm_LookupEntityRecordById(int);
unsigned short gm_RandomMod(int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
extern double dbl_1_0_alt;
int gm_HasActiveSpecialObject(void*, int);
void io_FormatTextBuffer(void*, int, int);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void he_PostEntityMessage(int, int, void*, int, int, int);

/* Same constants as gm_ApplyWealthPercentDebit: the two handlers have identical bodies, and the German client folds
   them into one (GOLDDETL 0x4a5b10, O14), so the German addresses are those of the Debit twin. */

/* ADDRESS: GOLDDETL 0x004a5b10 */
int gm_ApplyWealthPercentCredit(void* request)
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
	d = (double) roll + dbl_1_0_alt;
	n = (((double) gm_CalcPersonWealth(p->entity_index.u16) * d) * dbl_0_01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, n);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) request, *(char*) &gm_ActiveTownIndex, n);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
