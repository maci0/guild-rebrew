#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char dbl_1_0_alt[];
extern char gm_ActiveTownIndex[];
#include <string.h>

ENTITY_SLOT* gm_LookupEntityRecordById(int);
unsigned short gm_RandomMod(int);
int gm_CalcPersonWealth(unsigned short);
void io_FormatTextBuffer(char*, int, ...);
void cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLDTL 0x004b6a00 */
/* ADDRESS: GOLDDETL 0x004a4c90 */
/* ADDRESS: GOLDDE 0x004b6830 */
/* ADDRESS: GOLD 0x004b6830 */
int gm_HandleMsg03DebitWealth(int* request)
{
	ENTITY_SLOT* f;
	char buf[0x100];
	double d;
	double t;
	int r;
	int n;

	f = gm_LookupEntityRecordById(request[0]);
	if (f == 0) {
		return 1;
	}
	if (f->f_166.u8 == 0xe) {
		return 0x400;
	}
	r = gm_RandomMod(3);
	d = (double) r + *(double*) &dbl_1_0_alt;
	t = (double) gm_CalcPersonWealth(f->entity_index.u16) * d;
	n = (t * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, n);
	cm_RequestTransferCurrencyNoKill(request[0], -1, *(unsigned char*) &gm_ActiveTownIndex, n);
	he_PostEntityMessage(f->entity_id.s32, f->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
