/* clang-format off */
#include <string.h>
/* clang-format on */

#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char* d2_CurrentFontBank;
extern int d2_DefaultFontSpacing;
extern int d2_DefaultFontSpaceWidth;
extern int d2_LastTextHeight;
extern int d2_LastTextWidth;
extern char str_FONT[];

int d2_FindResourceByName(const char* name);
int d2_GetResourceBankEntry(int obj, unsigned short idx);
int d2_DrawShapeFrame(int x, int y, int surf, void* font, unsigned char c);
int d2_DrawShapeFrameHighlighted(int x, int y, int surf, char* font, unsigned char c);
int shp_ShowShapeFromBankMode2(int x, int y, int surface, void* bank, unsigned char idx);

#define D2_DRAW_DIMMED shp_ShowShapeFromBankMode2
#define DEFAULT_FONT_BANK d2_CurrentFontBank
#define DEFAULT_FONT_DATA ((char*) d2_GetResourceData(d2_FindResourceByName(str_FONT)))
#define DEFAULT_FONT_HEIGHT d2_FontHeight
#define DEFAULT_FONT_GLYPH(c) ((char*) d2_GetResourceBankEntry((int) DEFAULT_FONT_BANK, (c)))
#define DEFAULT_FONT_HEIGHT_OFFSET 0x2e
#define DEFAULT_FONT_BEARING_OFFSET 0x16
#define DEFAULT_FONT_ADVANCE_OFFSET 0x1a
#define DEFAULT_FONT_SPACING d2_DefaultFontSpacing
#define DEFAULT_FONT_SPACE d2_DefaultFontSpaceWidth
#define DEFAULT_FONT_LIMIT d2_ViewportWidth
#define DEFAULT_TEXT_HEIGHT d2_LastTextHeight
#define DEFAULT_TEXT_WIDTH d2_LastTextWidth
#define DEFAULT_TEXT_LENGTH(text) strlen(text)
#else
extern char* d2_CurrentFontBank;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
extern int d2_DefaultFontSpacing;
extern int d2_LastTextHeight;
extern int d2_LastTextWidth;
extern char s_67d474[];

int d2_FindResourceByName(char* name);
char* d2_GetResourceData(int id);
char* d2_GetBankEntry(char* font, int c);
void d2_DrawHighlightSprite(int x, int y, int surf, char* font, int c);
void d2_DrawDimmedSpriteFrame(int x, int y, int surf, char* font, int c);
void d2_DrawSpriteFromSet(int x, int y, int surf, char* font, int c);

#define DEFAULT_FONT_BANK d2_CurrentFontBank
#define DEFAULT_FONT_DATA d2_GetResourceData(d2_FindResourceByName(s_67d474))
#define DEFAULT_FONT_HEIGHT d2_FontHeight
#define DEFAULT_FONT_GLYPH(c) d2_GetBankEntry(d2_CurrentFontBank, (c))
#define DEFAULT_FONT_HEIGHT_OFFSET 8
#define DEFAULT_FONT_BEARING_OFFSET 0x11
#define DEFAULT_FONT_ADVANCE_OFFSET 0x15
#define DEFAULT_FONT_SPACING d2_DefaultFontSpacing
#define DEFAULT_FONT_SPACE d2_DefaultFontSpaceWidth
#define DEFAULT_FONT_LIMIT d2_ViewportWidth
#define DEFAULT_TEXT_HEIGHT d2_LastTextHeight
#define DEFAULT_TEXT_WIDTH d2_LastTextWidth
#define DEFAULT_TEXT_LENGTH(text) ((int) strlen(text))
#endif

/* ADDRESS: GOLDTL 0x0046bbc0 */
/* ADDRESS: GOLDDETL 0x0045f240 */
void d2_DrawDefaultFontText(int x, int y, int surf, char* text, unsigned char flags)
{
	int x0;
#if defined(REBREW_GOLD)
	size_t i;
#else
	int i;
#endif
	unsigned char c;
	char* g;

	x0 = x;
	if (DEFAULT_FONT_BANK == 0) {
		DEFAULT_FONT_BANK = DEFAULT_FONT_DATA;
	}
	DEFAULT_FONT_HEIGHT = *(unsigned short*) (DEFAULT_FONT_BANK + DEFAULT_FONT_HEIGHT_OFFSET);
	for (i = 0; i < DEFAULT_TEXT_LENGTH(text); i++) {
		c = text[i];
		g = DEFAULT_FONT_GLYPH(c);
		x -= *(unsigned short*) (g + DEFAULT_FONT_BEARING_OFFSET);
		if (c != '~') {
			if (c != ' ') {
#if defined(REBREW_GOLD)
				if (flags & 4) {
					D2_DRAW_DIMMED(x + 6, y + 6, surf, DEFAULT_FONT_BANK, c);
				}
				d2_DrawShapeFrame(x, y, surf, DEFAULT_FONT_BANK, c);
				if (flags & 2) {
					d2_DrawShapeFrameHighlighted(x, y, surf, DEFAULT_FONT_BANK, c);
				}
				if (flags & 1) {
					D2_DRAW_DIMMED(x, y, surf, DEFAULT_FONT_BANK, c);
				}
#else
				if (flags & 2) {
					d2_DrawHighlightSprite(x, y, surf, d2_CurrentFontBank, c);
				}
				else if (flags & 1) {
					d2_DrawDimmedSpriteFrame(x, y, surf, d2_CurrentFontBank, c);
				}
				else {
					d2_DrawSpriteFromSet(x, y, surf, d2_CurrentFontBank, c);
				}
#endif
				x += *(unsigned short*) (g + DEFAULT_FONT_ADVANCE_OFFSET) + DEFAULT_FONT_SPACING;
			}
			else {
				x += DEFAULT_FONT_SPACE;
			}
		}
		if (x >= DEFAULT_FONT_LIMIT) {
			break;
		}
	}
	DEFAULT_TEXT_HEIGHT = DEFAULT_FONT_HEIGHT;
	DEFAULT_TEXT_WIDTH = x - x0;
}
