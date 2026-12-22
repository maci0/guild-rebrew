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
