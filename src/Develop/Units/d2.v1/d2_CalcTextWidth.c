#include <string.h>

#include "Develop/Units/m_alloc/shp_shape_header.h"
int __cdecl d2_GetResourceData(int font);
int __cdecl d2_GetResourceBankEntry(int font_data, unsigned short character);

/* ADDRESS: GOLD 0x0046ea00 */
int __cdecl d2_CalcTextWidth(const char* text, int font)
{
    int length;
    int font_data;
    int width;
    int i;
    char* glyph;
    unsigned char character;

    width = 0;
    length = strlen(text);
    font_data = d2_GetResourceData(font);
    for (i = 0; i < length; i++) {
        character = text[i];
        if (character != '~') {
            glyph = (char*)d2_GetResourceBankEntry(font_data, character);
            if (i != 0 && text[i - 1] != ' ') {
                width -= ((SHP_SHAPE_HEADER*) glyph)->f_16.u16;
            }
            if (character != ' ') {
                width += ((SHP_SHAPE_HEADER*) glyph)->f_1a.u16 + *(int*)0x5fe728;
            } else {
                width += ((SHP_SHAPE_HEADER*) glyph)->f_1a.u16 + *(int*)0x5fe724 + *(int*)0x5fe728;
            }
        }
    }
    return width + *(int*)0x5fe728;
}
