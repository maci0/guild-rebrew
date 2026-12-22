/* Draws one minimap/office slot: resolves the slot record from the global
 * table, picks the frame colour, draws the glyph runs and finally the label. */

extern int tp_d2_SelectedControl;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"

typedef struct Glyph {
	unsigned short id;
	unsigned short width;
	unsigned short pad4;
	unsigned short height;
} Glyph;

void d2_SelectFont(int font);
Glyph* d2_GetBankEntry(char* font, int c);
#if !defined(REBREW_GOLD)
void d2_DrawSpriteFromSet(int x, int y, int surf, char* font, int c);
#endif
void d2_SetClipRect(int left, int top, int right, int bottom);
void d2_DrawWordWrappedText(int x, int y, int w, int h, int surf, char* text, int flags);
#if defined(REBREW_GOLD)
typedef struct GlyphGold {
	unsigned short f0;
	unsigned short f2;
	unsigned short f4;
	unsigned short width;
	unsigned short f8;
	unsigned short height;
} GlyphGold;

void d2_SelectFont(int font);
GlyphGold* d2_GetResourceBankEntry(char* font, int c);
void d2_DrawSpriteFromSet(int x, int y, int surf, char* font, unsigned char c);
void d2_DrawWordWrappedText(int x, int y, int w, int h, int surf, char* text, int flags);
#endif

/* ADDRESS: GOLDTL 0x00468e40 */
/* ADDRESS: GOLDDETL 0x0045c7c0 */
/* ADDRESS: GOLD 0x0046bf50 */
/* ADDRESS: GOLDDE 0x0046bf60 */
void d2_DrawTextButton(int slotIndex, int surface)
{
#if defined(REBREW_GOLD)
	char* slot;
	char* font;
	GlyphGold* leftGlyph;
	GlyphGold* rightGlyph;
	GlyphGold* middleGlyph;
	int innerWidth;
	int flags;
	int glyphBase;
	int color;
	int i;

	glyphBase = 0;
	color = 8;
	slot = (char*) &d2_Controls[slotIndex];
	flags = *(int*) (slot + 0x1c0);
	if ((flags & 2) && *(int*) 0x6ed9dc == 0) {
		if (!(((char*) &d2_Controls[*(int*) 0x5fe710] != slot) && *(int*) (slot + 0x28) == 0) &&
			*(int*) (slot + 0x3c) == 0) {
			if (flags & 1) {
				*(int*) (slot + 0x2c) = 1;
			}
		}
		else if (flags & 1) {
			*(int*) (slot + 0x2c) = 0;
		}
	}
	if (!(flags & 2) && *(int*) (slot + 0x48) != 0 && *(int*) (slot + 0x3c) == 0) {
		*(int*) (slot + 0x2c) = *(int*) (slot + 0x28);
	}
	if (*(int*) (slot + 0x2c) != 0) {
		color = 10;
	}
	else if (*(int*) (slot + 0x50) != 0) {
		color = 9;
	}
	d2_SelectFont(*(short*) (slot + 0x74));
	font = *(char**) (slot + 0x0c);
	leftGlyph = d2_GetResourceBankEntry(font, 0);
	rightGlyph = d2_GetResourceBankEntry(font, 1);
	middleGlyph = d2_GetResourceBankEntry(font, 2);
	innerWidth = (*(short*) (slot + 0x14) - rightGlyph->width) - leftGlyph->width;
	if (*(int*) (slot + 0x2c) != 0) {
		glyphBase = 3;
	}
	d2_DrawSpriteFromSet(*(short*) (slot + 0x10), *(short*) (slot + 0x12), surface, font, glyphBase);
	d2_DrawSpriteFromSet(
		(*(short*) (slot + 0x14) - rightGlyph->width) + *(short*) (slot + 0x10),
		*(short*) (slot + 0x12),
		surface,
		font,
		glyphBase + 1
	);

	d2_SetClipRect(
		*(short*) (slot + 0x10) + leftGlyph->width - 1,
		d2_ClipTop,
		*(short*) (slot + 0x10) + leftGlyph->width + innerWidth,
		d2_ClipBottom
	);
	i = 0;
	if (0.0 < (double) (innerWidth / middleGlyph->width) + 0.5) {
		do {
			d2_DrawSpriteFromSet(
				middleGlyph->width * i + leftGlyph->width + *(short*) (slot + 0x10),
				*(short*) (slot + 0x12),
				surface,
				font,
				glyphBase + 2
			);
			i++;
		} while ((double) i < (double) (innerWidth / middleGlyph->width) + 0.5);
	}
	d2_DrawWordWrappedText(
		*(short*) (slot + 0x10),
		((leftGlyph->height >> 1) - d2_FontHeight / 2) + 1 + *(short*) (slot + 0x12),
		*(short*) (slot + 0x14),
		*(short*) (slot + 0x16),
		surface,
		slot + 0x7c,
		color
	);
#else
	D2_CONTROL_TL* slot;
	char* font;
	Glyph* leftGlyph;
	Glyph* rightGlyph;
	Glyph* middleGlyph;
	int innerWidth;
	int flags;
	int glyphBase;
	unsigned char color;
	int i;

	glyphBase = 0;
	color = 8;
	slot = &((D2_CONTROL_TL*) d2_Controls)[slotIndex];
	flags = *&slot->flags_1d0;
	if ((flags & 2) && tp_d2_SelectedControl == 0) {
		if (!(((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId] != ((char*) slot)) &&
			  *&slot->value_038 == 0) &&
			*&slot->disabled == 0) {
			if (flags & 1) {
				*&slot->value_03c = 1;
			}
		}
		else if (flags & 1) {
			*&slot->value_03c = 0;
		}
	}
	if (!(flags & 2) && *&slot->value_058 != 0 && *&slot->disabled == 0) {
		*&slot->value_03c = *&slot->value_038;
	}
	if (*&slot->value_03c != 0) {
		color = 10;
	}
	else if (*&slot->value_060 != 0) {
		color = 9;
	}
	d2_SelectFont(*&slot->font);
	font = *(char**) &slot->data;
	leftGlyph = d2_GetBankEntry(font, 0);
	rightGlyph = d2_GetBankEntry(font, 1);
	middleGlyph = d2_GetBankEntry(font, 2);
	innerWidth = (*&slot->width - rightGlyph->width) - leftGlyph->width;
	if (*&slot->value_03c != 0) {
		glyphBase = 3;
	}
	d2_DrawSpriteFromSet(*&slot->x, *&slot->y, surface, font, glyphBase);
	d2_DrawSpriteFromSet((*&slot->width - rightGlyph->width) + *&slot->x, *&slot->y, surface, font, glyphBase + 1);

	d2_SetClipRect(
		*&slot->x + leftGlyph->width - 1,
		d2_ClipTop,
		*&slot->x + leftGlyph->width + innerWidth,
		d2_ClipBottom
	);
	i = 0;
	if (0.0 < (double) (innerWidth / middleGlyph->width) + 0.5) {
		do {
			d2_DrawSpriteFromSet(
				middleGlyph->width * i + leftGlyph->width + *&slot->x,
				*&slot->y,
				surface,
				font,
				glyphBase + 2
			);
			i++;
		} while ((double) i < (double) (innerWidth / middleGlyph->width) + 0.5);
	}
	d2_DrawWordWrappedText(
		*&slot->x,
		((leftGlyph->height >> 1) - d2_FontHeight / 2) + 1 + *&slot->y,
		*&slot->width,
		*&slot->height,
		surface,
		((char*) slot) + 0x8c,
		color
	);
#endif
}
