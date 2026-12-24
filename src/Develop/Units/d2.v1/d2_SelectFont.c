/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* Offset of the line height in a font bank, and the variable that keeps it. */
#ifdef REBREW_GOLD
#define FONT_BANK_HEIGHT 0x2e
#define FONT_HEIGHT g_f8f084
extern int g_f8f084;
#else
#define FONT_BANK_HEIGHT 8
#define FONT_HEIGHT d2_FontHeight
#endif

typedef struct RESOURCE_ENTRY {
	char pad0[0x3c];
	int kind;
	char pad40[0x54 - 0x40];
} RESOURCE_ENTRY;
/* SIZE 0x54 */

extern char* d2_CurrentFontBank;
extern int d2_DefaultFontSpaceWidth;
extern int d2_DefaultFontSpacing;

/* ADDRESS: GOLD 0x00476020 */
/* ADDRESS: GOLDTL 0x00472880 */
/* ADDRESS: GOLDDETL 0x00465a40 */
/* ADDRESS: GOLDDE 0x00476030 */
char* d2_SelectFont(int index)
{
	if (((RESOURCE_ENTRY*) d2_FileObjTable)[index].kind != 7) {
		return 0;
	}
	d2_CurrentFontBank = d2_GetResourceData(index);
	d2_CurrentFont = index;
	FONT_HEIGHT = *(unsigned short*) (d2_CurrentFontBank + FONT_BANK_HEIGHT);
	if (index == d2_DefaultFontId) {
		d2_DefaultFontSpaceWidth = 8;
	}
	else {
		d2_DefaultFontSpaceWidth = 4;
		if (index == d2_DefaultFontId + 2) {
			d2_DefaultFontSpaceWidth = 8;
		}
	}
	d2_DefaultFontSpacing = 2;
	return d2_CurrentFontBank;
}
