/* Owned (both targets) by src/Develop/DieGildeAddOn/game/he_NotifyFeudEnded.c. */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_RandomMod(int);
#include "Develop/DieGildeAddOn/game/spiel.h"
int cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLD 0x004bb150 */
/* ADDRESS: GOLDTL 0x004bb540 */
/* ADDRESS: GOLDDETL 0x004a95b0 */
/* ADDRESS: GOLDDE 0x004bb150 */
int gm_HandleMsgGrantPercentWealth(void* record)
{
	int n;
	double d;
	char buf[0x100];
	ENTITY_SLOT* p;
	int r;
	unsigned int len;

	p = gm_LookupEntityRecordById(*(int*) record);
	if (p == 0) {
		return 1;
	}
	if (p->affliction_flags.s32 == 0) {
		return 0x400;
	}
	n = gm_RandomMod(4) & 0xffff;
	d = (double) n + 1.0;
	n = gm_CalcPersonWealth(p->entity_index.s16);
	r = (((double) n * d) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) record + 4) + 0x12e7, r);
	len = strlen(buf);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, 0x100 < len, 0x603, 0);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) record, gm_ActiveTownIndex, r);
	return 0;
}
