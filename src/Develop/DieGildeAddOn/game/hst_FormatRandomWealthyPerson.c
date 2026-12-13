#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
#include <stdlib.h>
extern unsigned char g_slot_table[];

void* gm_LookupEntityRecordById(int id);
void io_FormatTextBuffer(void* output, int format, ...);
unsigned short gm_RandomMod(int limit);
int gm_CalcPersonWealth(unsigned short slot);

/* Inferred: selects among the five wealthiest eligible script candidates. */
/* ADDRESS: GOLD 0x004af6c0 */
int hst_FormatRandomWealthyPerson(int mode, int* pairs, int index, char* text, void* output)
{
	extern unsigned char g_entity_base[];
	char buffer[0x200];
	volatile int size;
	int score[5];
	int found;
	volatile int position;
	unsigned short ids[5];
	int selector, i, k, value, old;
	unsigned short old_id;
	char* record;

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
	{
		size = sizeof(buffer);
		position = (int) buffer;
		memset((void*) position, 0, size);
		hst_SplitFormatPrefix(text, buffer, &position, (int*) &text);
		if ((int) text == 1) {
			selector = atoi(text + position);
			if (selector < 0 || selector > 2) {
				selector = 1;
			}
		}
		else {
			selector = 1;
		}
		if (selector == 0) {
			text = (char*) gm_IsSlotActivePerson;
		}
		else if (selector == 1) {
			text = (char*) gm_IsSlotNpcPerson;
		}
		else {
			text = (char*) gm_IsSlotPlayerPerson;
		}
		if (mode == 1) {
			record = gm_LookupEntityRecordById(pairs[index * 2 + 1]);
			if (record == 0 || *(unsigned char*) (record + 8) <= 0) {
				return 0;
			}
		}
		else {
			i = 0;
			record = (char*) g_slot_table;
			do {
				if (((int (*)(int)) text)(i)) {
					value = gm_CalcPersonWealth(i);
					if (value > score[4] && hst_IsCandidateUnlisted(*(int*) (record + 4))) {
						score[4] = value;
						found |= 1;
						ids[4] = *(unsigned short*) record;
						for (k = 3; k >= 0; --k) {
							if (score[k + 1] > score[k]) {
								old = score[k];
								old_id = ids[k];
								score[k] = score[k + 1];
								ids[k] = ids[k + 1];
								score[k + 1] = old;
								ids[k + 1] = old_id;
							}
						}
					}
				}
				record += 0x21c;
				++i;
			} while ((int) record < (int) g_entity_base);
			if (!found) {
				return 0;
			}
			{
				unsigned short random_id;
				random_id = gm_RandomMod(5);
				record = g_slot_table + ids[random_id] * 0x21c;
			}
			if (mode == 0) {
				pairs[index * 2 + 1] = *(int*) (record + 4);
			}
		}
		io_FormatTextBuffer(output, (int) buffer, *(unsigned short*) record);
		return 1;
	}
	return 0;
}
