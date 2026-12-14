#include "Develop/DieGildeAddOn/game/ch_character_record.h"
char* ch_FindCharacterByName(char*);

/* ADDRESS: GOLD 0x004cc110 */
/* ADDRESS: GOLDTL 0x004ccc90 */
/* ADDRESS: GOLDDE 0x004ba470 */
int cm_ExUpdateCharacterSubRecord(char* x, char* out)
{
	char* a;
	char* c;
	int i;
	int k;

	a = ch_FindCharacterByName(x + 0x10);
	if (a == 0) {
		return 1;
	}
	c = ((CH_CHARACTER_RECORD*) a)->f_128.p;
	if (c == 0 || c[9] != 0x3a) {
		return 2;
	}
	i = 0;
	if (*(char**) (c + 0xf4) != 0) {
		*(int*) (c + 0xf0) = *(int*) (x + 0x2c);
		for (k = *(int*) (x + 0x28); i < 2 && k < *(int*) (c + 0xf0); i++, k++) {
			(*(char**) (c + 0xf4))[k * 2] = x[0x30 + i * 2];
			(*(char**) (c + 0xf4))[k * 2 + 1] = x[0x31 + i * 2];
		}
	}
	if (out != 0) {
		out[0] = 1;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}
