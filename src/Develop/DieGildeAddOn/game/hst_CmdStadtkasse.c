#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <stdlib.h>
#include <string.h>
char* gm_GetGuildHall(int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
int cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);

/* Native body ends at 0x4b03d6; the stored 448-byte extent adds 10 alignment NOPs. */
/* ADDRESS: GOLDTL 0x004b0220 */
/* ADDRESS: GOLDDETL 0x0049e540 */
/* ADDRESS: GOLDDE 0x004b00e0 */
int hst_CmdStadtkasse(int unused1, int unused2, char* argText)
{
	if (*argText != '-') {
		return 0;
	}
	{
		int sign[2] = {-1, 1};
		char word[2][6] = {"MINUS", "PLUS"};
		float factor;
		int type;
		int i;
		int amount;
		int dir;
		char* cursor;
		char* e;
		OBJECT_INSTANCE* q;
		OBJECT_INSTANCE* item;

		cursor = argText + 1;
		for (i = 0; i < 2; i++) {
			if (memcmp(cursor, word[i], strlen(word[i])) == 0) {
				break;
			}
		}
		if (i >= 2) {
			return 0;
		}
		dir = sign[i];
		cursor += strlen(word[i]);
		if (*cursor != '_') {
			return 0;
		}
		cursor++;
		argText = (char*) atoi(cursor);
		if ((int) argText <= 0) {
			return 1;
		}
		e = gm_GetGuildHall(1);
		if (e == 0) {
			return 0;
		}
		q = gm_QueryEntities(((BUILDING_RECORD*) e)->object_list_head.s32, 2, 6, 0, 0x115);
		if (q == 0) {
			return 0;
		}
		item = gm_QueryEntities(q->children, 1, 5);
		if (item == 0) {
			return 1;
		}
		while (1) {
			type = g_item_def_table[item->type.u16 * 0x41];
			if (type == 9) {
				break;
			}
			item = gm_NextEntityQueryMatch();
			if (item == 0) {
				return 1;
			}
		}
		amount = item->quantity;
		if (amount <= 0) {
			return 1;
		}
		if (dir == -1) {
			factor = (int) argText * 0.01f;
			cm_RequestTransferCurrencyNoKill(-1, q->entity_id.s32, 0, (factor * amount));
		}
		else if (dir == 1) {
			factor = (int) argText * 0.01f;
			cm_RequestTransferCurrencyNoKill(q->entity_id.s32, -1, 0, (factor * amount));
		}
		return 1;
	}
	return 0;
}
