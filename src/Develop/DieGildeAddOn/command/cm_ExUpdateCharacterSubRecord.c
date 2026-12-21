#include "Develop/DieGildeAddOn/game/ch_character_record.h"

/* No subsystem header declares this yet; TU-local prototype kept. */
char* ch_FindCharacterByName(char*);

/* Sub-record at CH_CHARACTER_RECORD.f_128; only +0xf0/+0xf4 evidenced here. */
#pragma pack(push, 1)
typedef struct CH_SUB_RECORD_VIEW {
	unsigned char pad_0[0xf0];
	int count_f0;
	char* entries_f4;
} CH_SUB_RECORD_VIEW;
#pragma pack(pop)

/* ADDRESS: GOLD 0x004cc110 */
/* ADDRESS: GOLDTL 0x004ccc90 */
/* ADDRESS: GOLDDETL 0x004ba470 */
/* ADDRESS: GOLDDE 0x004cc110 */
int cm_ExUpdateCharacterSubRecord(char* x, char* out)
{
	char* a;
	CH_SUB_RECORD_VIEW* c;
	int i;
	int k;

	a = ch_FindCharacterByName(x + 0x10);
	if (a == 0) {
		return 1;
	}
	c = (CH_SUB_RECORD_VIEW*) ((CH_CHARACTER_RECORD*) a)->f_128.p;
	if (c == 0 || ((char*) c)[9] != 0x3a) {
		return 2;
	}
	i = 0;
	if (c->entries_f4 != 0) {
		c->count_f0 = *(int*) (x + 0x2c);
		for (k = *(int*) (x + 0x28); i < 2 && k < c->count_f0; i++, k++) {
			c->entries_f4[k * 2] = x[0x30 + i * 2];
			c->entries_f4[k * 2 + 1] = x[0x31 + i * 2];
		}
	}
	if (out != 0) {
		out[0] = 1;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}
