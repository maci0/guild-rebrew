/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
#include <stdlib.h>
/* clang-format on */
extern unsigned char g_slot_table[];

void* gm_LookupEntityRecordById(int id);
void io_FormatTextBuffer(void* output, int format, ...);
unsigned short gm_RandomMod(int limit);
int gm_CalcPersonWealth(unsigned short slot);

/* Inferred: selects among the five wealthiest eligible script candidates. */
/* ADDRESS: GOLD 0x004af6c0 */
int hst_FormatRandomWealthyPerson(int mode, int* pairs, int index, char* text, void* output)
{
	char buffer[0x200];
	int old;
	int score[5];
	volatile int found;
	int position;
	unsigned short ids[5];
	int remaining, selector, i, k, value;
	unsigned short old_id;
	char* record;
	int (*eligible)(int);

	score[0] = -10000000;
	score[1] = -10000000;
	score[2] = -10000000;
	score[3] = -10000000;
	score[4] = -10000000;
	ids[0] = 0xffff;
	ids[1] = 0xffff;
	ids[2] = 0xffff;
	ids[3] = 0xffff;
	ids[4] = 0xffff;
	found = 0;
	if (mode == 2) {
		return 0;
	}
	old = sizeof(buffer);
	record = buffer + found;
	memset(record, 0, old);
	hst_SplitFormatPrefix(text, buffer, &position, &remaining);
	if (remaining == 1 && (selector = atoi(text + position)) >= 0 && selector <= 2) {
		if (selector == 0) {
			eligible = (int (*)(int)) gm_IsSlotActivePerson;
		}
		else if (selector != 1) {
			eligible = gm_IsSlotPlayerPerson;
		}
		else {
			eligible = gm_IsSlotNpcPerson;
		}
	}
	else {
		eligible = gm_IsSlotNpcPerson;
	}
	if (mode == 1) {
		record = gm_LookupEntityRecordById(pairs[index * 2 + 1]);
		if (record != 0 && *(unsigned char*) (record + 8) > 0) {
		}
		else {
			return 0;
		}
	}
	else {
		record = (char*) g_slot_table;
		for (i = 0; (int) record < (int) (g_slot_table + 768 * 0x21c); record += 0x21c, ++i) {
			if (eligible(i)) {
				value = gm_CalcPersonWealth(i);
				if (value > score[4] && hst_IsCandidateUnlisted(*(int*) (record + 4))) {
					score[4] = value;
					found |= 1;
					ids[4] = *(unsigned short*) record;
					for (k = 3; k >= 0; --k) {
						if (score[k + 1] > score[k]) {
							old_id = ids[k];
							old = score[k];
							score[k] = score[k + 1];
							ids[k] = ids[k + 1];
							score[k + 1] = old;
							ids[k + 1] = old_id;
						}
					}
				}
			}
		}
		if (!found) {
			return 0;
		}
		old_id = gm_RandomMod(5);
		record = (char*) &g_slot_table[ids[old_id] * 0x21c];
		if (mode == 0) {
			pairs[index * 2 + 1] = *(int*) (record + 4);
		}
	}
	io_FormatTextBuffer(output, (int) buffer, *(unsigned short*) record);
	return 1;
}
