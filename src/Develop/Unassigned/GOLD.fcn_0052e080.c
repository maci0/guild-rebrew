#include "Develop/Units/d2.v1/d2_gui.h"
void __cdecl d2_SetCurrentFont(int);
void __cdecl d2_RenderWrappedText(int, int, int, int, int, char*, int);
void __cdecl d2_AddDirtyRect(int, int, int, int);

extern int d2_ScreenSurface;
/* ADDRESS: GOLD 0x0052e080 */
void __cdecl d2_DrawHoverTooltip(void)
{
    if (d2_HoverTextBuffer[0] && *(char*) 0x6f361a) {
        d2_SetCurrentFont(0x54);
        d2_RenderWrappedText(*(short*) 0xf8a674 - 0x36,
                             *(short*) 0xf8a676 + 0x34, 0xa0, 0x60,
                             d2_ScreenSurface, d2_HoverTextBuffer, 0xa8);
        d2_AddDirtyRect(*(int*) 0x6ed970, *(int*) 0x6ed974,
                     *(int*) 0x6ed968, *(int*) 0x6ed96c);
    }
}
