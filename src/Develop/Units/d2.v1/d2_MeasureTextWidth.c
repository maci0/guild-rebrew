#ifdef REBREW_GOLD
#include <string.h>

extern int d2_DefaultFontSpaceWidth;
extern int d2_DefaultFontSpacing;

int d2_GetResourceData(int font);
int d2_GetResourceBankEntry(int font_data, unsigned short character);
/* ADDRESS: GOLD 0x0046ea00 */
/* ADDRESS: GOLDDE 0x0046ea10 */
int d2_MeasureTextWidth(char* text, int font)
{
	int length;
	int font_data;
	int width;
	int i;
	int glyph;
	unsigned char character;

	width = 0;
	length = strlen(text);
	font_data = d2_GetResourceData(font);
	for (i = 0; i < length; i++) {
		character = text[i];
		if (character != '~') {
			glyph = d2_GetResourceBankEntry(font_data, character);
			if (i != 0 && text[i - 1] != ' ') {
				width -= *(unsigned short*) (glyph + 0x16);
			}
			if (character != ' ') {
				width += *(unsigned short*) (glyph + 0x1a) + d2_DefaultFontSpacing;
			}
			else {
				width += *(unsigned short*) (glyph + 0x1a) + d2_DefaultFontSpaceWidth + d2_DefaultFontSpacing;
			}
		}
	}
	return width + d2_DefaultFontSpacing;
}
#else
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
#endif
