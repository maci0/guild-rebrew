/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int atoi(char*);
int gm_AccumulateTyped2(char*);
void cm_RequestTransferCurrencyNoKill(int, int, int, int);

/* ADDRESS: GOLD 0x004b0360 */
/* ADDRESS: GOLDTL 0x004b04a0 */
/* ADDRESS: GOLDDETL 0x0049e7c0 */
/* ADDRESS: GOLDDE 0x004b0360 */
int hst_HandleVermoegen(int* entries, int index, char* text)
{
	int sign[2] = {-1, 1};
	char names[2][6] = {"MINUS", "PLUS"};
	ENTITY_SLOT* e;
	float f;
	int amount;
	int i;

	if (entries == 0 || index >= 8) {
		return 0;
	}
	e = gm_LookupEntityRecordById(entries[index * 2 + 1]);
	if (e == 0) {
		return 0;
	}
	if (*text != '-') {
		return 0;
	}
	text++;
	for (i = 0; i < 2; i++) {
		if (memcmp(text, names[i], strlen(names[i])) == 0) {
			break;
		}
	}
	if (i >= 2) {
		return 0;
	}
	text += strlen(names[i]);
	if (*text != '_') {
		return 0;
	}
	text++;
	f = atoi(text) * 0.01f;
	amount = (gm_AccumulateTyped2((char*) e) * f);
	if (sign[i] == -1) {
		cm_RequestTransferCurrencyNoKill(-1, e->entity_id.s32, 0, amount);
	}
	else {
		cm_RequestTransferCurrencyNoKill(e->entity_id.s32, -1, 0, amount);
	}
	return 1;
}
