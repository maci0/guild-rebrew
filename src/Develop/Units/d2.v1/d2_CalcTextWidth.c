#include <string.h>

extern int g_5fe724;
extern int g_5fe728;

int __cdecl d2_GetResourceData(int font);
int __cdecl d2_GetResourceBankEntry(int font_data, unsigned short character);
/* ADDRESS: GOLD 0x0046ea00 */
int __cdecl d2_CalcTextWidth(char *text, int font)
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
                width -= *(unsigned short *)(glyph + 0x16);
            }
            if (character != ' ') {
                width += *(unsigned short *)(glyph + 0x1a) + g_5fe728;
            } else {
                width += *(unsigned short *)(glyph + 0x1a) + g_5fe724 + g_5fe728;
            }
        }
    }
    return width + g_5fe728;
}
