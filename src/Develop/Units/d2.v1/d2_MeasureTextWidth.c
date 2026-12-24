/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include <string.h>
/* clang-format on */

/* Entry of a character in a font bank: offsets of the overlap with the character before and of the width. */
#ifdef REBREW_GOLD
#define GLYPH_ENTRY(bank, character) ((char*) d2_GetResourceBankEntry((int) (bank), character))
#define GLYPH_OVERLAP 0x16
#define GLYPH_WIDTH 0x1a
int d2_GetResourceBankEntry(int bank, unsigned short character);
#else
#define GLYPH_ENTRY(bank, character) ((char*) d2_GetBankEntry(bank, character))
#define GLYPH_OVERLAP 0x11
#define GLYPH_WIDTH 0x15
#endif

extern int d2_DefaultFontSpaceWidth;
extern int d2_DefaultFontSpacing;

/* ADDRESS: GOLD 0x0046ea00 */
/* ADDRESS: GOLDTL 0x0046b520 */
/* ADDRESS: GOLDDETL 0x0045eba0 */
/* ADDRESS: GOLDDE 0x0046ea10 */
int d2_MeasureTextWidth(char* text, int font)
{
	int length;
	int width;
	int i;
	char character;
	void* bank;
	char* glyph;

	width = 0;
	length = strlen(text);
	bank = d2_GetResourceData(font);
	for (i = 0; i < length; i++) {
		character = text[i];
		if (character != '~') {
			glyph = GLYPH_ENTRY(bank, (unsigned char) character);
			if (i != 0 && text[i - 1] != ' ') {
				width -= *(unsigned short*) (glyph + GLYPH_OVERLAP);
			}
			if (character != ' ') {
				width += *(unsigned short*) (glyph + GLYPH_WIDTH) + d2_DefaultFontSpacing;
			}
			else {
				width += *(unsigned short*) (glyph + GLYPH_WIDTH) + d2_DefaultFontSpaceWidth + d2_DefaultFontSpacing;
			}
		}
	}
	return d2_DefaultFontSpacing + width;
}
