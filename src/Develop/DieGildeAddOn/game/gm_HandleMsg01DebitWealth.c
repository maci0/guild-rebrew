/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_RandomMod(int);
int gm_CalcPersonWealth(short);
void io_FormatTextBuffer(char*, int, ...);
void cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLDTL 0x004b6740 */
/* ADDRESS: GOLDDETL 0x004a49d0 */
/* ADDRESS: GOLDDE 0x004b6570 */
/* ADDRESS: GOLD 0x004b6570 */
int gm_HandleMsg01DebitWealth(int* noticeRequest)
{
	char buf[0x100];
	ENTITY_SLOT* ent;
	int v;
	int w;
	double d;

	ent = gm_LookupEntityRecordById(*noticeRequest);
	if (ent == 0) {
		return 1;
	}
	if (ent->f_166.u8 == 0xe) {
		return 0x400;
	}
	v = gm_RandomMod(3) & 0xffff;
	d = (double) v + 2.0;
	w = gm_CalcPersonWealth(ent->entity_index.s16);
	v = (((double) w * d) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) noticeRequest + 4) + 0x12e7, v);
	cm_RequestTransferCurrencyNoKill(*noticeRequest, -1, gm_ActiveTownIndex, v);
	he_PostEntityMessage(ent->entity_id.s32, ent->entity_id.s32, buf, 0x100 < strlen(buf), 0x603, 0);
	return 0;
}
