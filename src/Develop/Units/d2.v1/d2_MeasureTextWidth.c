/* clang-format off */
#include "Develop/Units/d2.v1/d2_shape_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include <string.h>
/* clang-format on */

extern int d2_DefaultFontSpacing;
D2_SHAPE_ENTRY* d2_GetBankEntry(char* p, int i);

/* ADDRESS: GOLDTL 0x0046b520 */
/* ADDRESS: GOLDDETL 0x0045eba0 */
int d2_MeasureTextWidth(char* inputText, int fontId)
{
	int len;
	int total;
	int i;
	char c;
	void* tbl;
	D2_SHAPE_ENTRY* entry;

	total = 0;
	len = strlen(inputText);
	tbl = d2_GetResourceData(fontId);
	for (i = 0; i < len; i++) {
		c = inputText[i];
		if (c != '~') {
			entry = d2_GetBankEntry(tbl, (unsigned char) c);
			if (i != 0 && inputText[i - 1] != ' ') {
				total -= entry->f_11;
			}
			if (c != ' ') {
				total += entry->f_15 + d2_DefaultFontSpacing;
			}
			else {
				total += entry->f_15 + d2_DefaultFontSpaceWidth + d2_DefaultFontSpacing;
			}
		}
	}
	return d2_DefaultFontSpacing + total;
}
