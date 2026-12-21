/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
extern char gm_EntitySlotTable[];

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int atoi(char*);
int gm_IsSlotActivePerson(int);
void cm_RequestCopyEntityData(int, int, int, int);

/* ADDRESS: GOLD 0x004b04a0 */
/* ADDRESS: GOLDTL 0x004b05e0 */
/* ADDRESS: GOLDDETL 0x0049e900 */
/* ADDRESS: GOLDDE 0x004b04a0 */
int hst_HandleAnsehenBeiAmtstraegern(int* record, int index, char* text)
{
	ENTITY_SLOT* e;
	int n;
	int i;

	if (record == 0 || index >= 8) {
		return 0;
	}
	e = gm_LookupEntityRecordById(record[index * 2 + 1]);
	if (e == 0) {
		return 0;
	}
	if (*text != '-') {
		return 0;
	}
	{
		int sign[2] = {-1, 1};
		char names[2][6] = {"MINUS", "PLUS"};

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
		n = atoi(text) * sign[i] * 2;
	}
	for (i = 0; i < 768; i++) {
		if (gm_IsSlotActivePerson(i) != 0 &&
			(gm_EntitySlotTable[i * 540 + 0x166] != 0 || gm_EntitySlotTable[i * 540 + 0x169] != 0)) {
			cm_RequestCopyEntityData(e->entity_id.s32, *(int*) (gm_EntitySlotTable + i * 540 + 4), n, 1);
		}
	}
	return 1;
}
