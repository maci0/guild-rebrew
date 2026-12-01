#if defined(REBREW_GOLDDE)
#define MEASURE_TRACKING (*(int*) 0x627b8c)
#else
#define MEASURE_TRACKING (*(int*) 0x67d384)
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>

void* __cdecl d2_GetResourceData(int idx);
char* __cdecl d2_GetBankEntry(char* p, int i);

/* ADDRESS: GOLDTL 0x0046b520 */
/* ADDRESS: GOLDDE 0x0045eba0 */
int __cdecl d2_MeasureTextWidth(char* inputText, int fontId)
{
	int len;
	int total;
	int i;
	char c;
	void* tbl;
	char* entry;

	total = 0;
	len = strlen(inputText);
	tbl = d2_GetResourceData(fontId);
	for (i = 0; i < len; i++) {
		c = inputText[i];
		if (c != '~') {
			entry = d2_GetBankEntry((char*) tbl, (unsigned char) c);
			if (i != 0 && inputText[i - 1] != ' ')
				total -= *(unsigned short*) (entry + 0x11);
			if (c != ' ')
				total += *(unsigned short*) (entry + 0x15) + MEASURE_TRACKING;
			else
				total += *(unsigned short*) (entry + 0x15) + g_67d380 + MEASURE_TRACKING;
		}
	}
	return MEASURE_TRACKING + total;
}
