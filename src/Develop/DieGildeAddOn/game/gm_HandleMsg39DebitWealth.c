#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char dbl_1_0_alt[];
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

ENTITY_SLOT* gm_LookupEntityRecordById(int id);
int gm_RandomMod(int a);
int gm_CalcPersonWealth(short);
void io_FormatTextBuffer(char* buf, int fmt, ...);
void he_PostEntityMessage(int a, int b, char* buf, int c, int d, int e);
void cm_RequestTransferCurrencyNoKill(
	int destination_entity_id,
	int source_entity_id,
	unsigned char slot_kind,
	int amount
);

/* Entity command: sends the timed command text built from the entity record and
 * the current frame timing back to the sender slot. Native function spans
 * 0x004bb210..0x004bb312 (259 bytes); rows 0x004bb210 (47) and 0x004bb23f (212)
 * are one function split at the head's branch target. */
/* ADDRESS: GOLDTL 0x004bb210 */
/* ADDRESS: GOLD 0x004bae20 */
/* ADDRESS: GOLDDETL 0x004a9280 */
/* ADDRESS: GOLDDE 0x004bae20 */
int gm_HandleMsg39DebitWealth(int* request)
{
	int v;
	double d;
	char buf[0x800];
	ENTITY_SLOT* ent;

	ent = gm_LookupEntityRecordById(request[0]);
	if (ent == 0) {
		return 1;
	}
	if ((unsigned short) gm_RandomMod(0x100) > (unsigned short) *((unsigned char*) ent + 0x82)) {
		return 0x400;
	}
	v = gm_RandomMod(3) & 0xffff;
	d = (double) v + *(double*) &dbl_1_0_alt;
	v = (((double) gm_CalcPersonWealth(ent->entity_index.s16) * d) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, v);
	he_PostEntityMessage(ent->entity_id.s32, ent->entity_id.s32, buf, 0x100 < strlen(buf), 0x603, 0);
	cm_RequestTransferCurrencyNoKill(request[0], -1, gm_ActiveTownIndex, v);
	return 0;
}
