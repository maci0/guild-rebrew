/* clang-format off */
#include <string.h>

#include "Develop/Units/d2.v1/d2_shape_entry.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char* d2_CurrentFontBank;
extern char* d2_BlackTexture;
extern int d2_LastTextWidth;
extern int d2_LastTextHeight;
extern int d2_LastTextMinX;
extern int d2_LastTextMinY;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d2_DefaultFontSpacing;

int d2_FindResourceByName(char* name);
int d2_MeasureTextWidth(char* text, int font);
D2_SHAPE_ENTRY* d2_GetBankEntry(char* font, int c);
int d2_DrawSpriteFromSet(int x, int y, int surface, void* font, int c);
int d2_DrawDimmedSpriteFrame(int x, int y, int surface, void* font, int c);
int d2_DrawHighlightSprite(int x, int y, int surface, void* font, int c);
int d2_DrawBankSpriteColored(int x, int y, int surface, void* font, int c);

#ifdef REBREW_GOLD
/* Gold draws from the older shape bank: other record offsets and draw calls. */
#define WRAP_FONT_HEIGHT 0x2e
#define WRAP_FRAME unsigned char
#define WRAP_LENGTH(s) strlen(s)
#define WRAP_DRAW_COLORED shp_ShowShapeFromBankWithMode
#define WRAP_DRAW_PLAIN ((int (*)(int, int, int, void*, unsigned char)) d2_DrawSpriteFromSet)
#define WRAP_GLYPH_OVERLAP(glyph) (*(unsigned short*) ((char*) (glyph) + 0x16))
#define WRAP_GLYPH_ADVANCE(glyph) (*(unsigned short*) ((char*) (glyph) + 0x1a))
#define WRAP_GET_GLYPH(bank, c) ((D2_SHAPE_ENTRY*) d2_GetResourceBankEntry(bank, c))
char* d2_GetResourceBankEntry(char* bank, unsigned short c);
char d3_DrawRotatedTextureQuad(char* texture, int x, int y, int a4, float sx, float sy, float alpha);
int shp_ShowShapeFromBankMode2(int x, int y, int surface, void* bank, unsigned char c);
int shp_ShowShapeFromBankWithMode(int x, int y, int surface, void* bank, unsigned char c);
int d2_UnlockSurface(int surface);
int d2_LockSurface(int surface);
#else
#define WRAP_FONT_HEIGHT 8
#define WRAP_FRAME int
#define WRAP_LENGTH(s) ((int) strlen(s))
#define WRAP_DRAW_COLORED d2_DrawBankSpriteColored
#define WRAP_DRAW_PLAIN d2_DrawSpriteFromSet
#define WRAP_GLYPH_OVERLAP(glyph) ((glyph)->f_11)
#define WRAP_GLYPH_ADVANCE(glyph) ((glyph)->f_15)
#define WRAP_GET_GLYPH d2_GetBankEntry
#endif
/* ADDRESS: GOLDTL 0x0046bd20 */
/* ADDRESS: GOLDDETL 0x0045f3a0 */
/* ADDRESS: GOLD 0x0046f190 */
/* ADDRESS: GOLDDE 0x0046f1a0 */
int d2_DrawWordWrappedText(int x, int y, int width, int height, int surface, int text_address, int flags)
{
	char words[16][0x60];
	char* text;
	char* word;
	char* end;
	char* last;
	D2_SHAPE_ENTRY* glyph;
	int origin_x;
	int origin_y;
	int offset;
	int word_count;
	int used_width;
	int length;
	int last_width;
	int last_length;
	int split;
	int i;
	int j;
	int draw_x;
	int draw_y;
	int bg_x;
	int bg_y;
	int bg_width;
	int bg_height;
	int visible;
	unsigned char c;
	int (*draw)(int, int, int, void*, WRAP_FRAME);

	origin_x = x;
	origin_y = y;
	used_width = 0;
	d2_LastTextWidth = 0;
	d2_LastTextHeight = 0;
	d2_LastTextMinX = 9999;
	d2_LastTextMinY = y;
	if (!d2_CurrentFontBank) {
		d2_CurrentFontBank = d2_GetResourceData(d2_FindResourceByName("_FONT"));
	}
	d2_FontHeight = *(unsigned short*) (d2_CurrentFontBank + WRAP_FONT_HEIGHT);
	memset(words, 0, sizeof(words));
	if (surface && (flags & 0xa0)) {
		visible = 1;
#ifdef REBREW_GOLD
		if (!(flags & 0x100)) {
#endif
			d2_DrawWordWrappedText(x, y, width, height, 0, text_address, flags);
			bg_x = d2_LastTextWidth - d2_LastTextMinX + x;
			bg_width = d2_LastTextMinX;
			bg_height = d2_LastTextHeight;
			bg_y = d2_LastTextMinY;
#ifdef REBREW_GOLD
		}
		else {
			bg_x = width;
			bg_height = height;
			bg_width = x;
			bg_y = y;
		}
#endif
		if (flags & 0x80) {
			if (bg_width + bg_x > d2_ViewportWidth) {
				bg_width = d2_ViewportWidth - bg_x;
				x = d2_ViewportWidth - d2_LastTextWidth;
				origin_x = x;
				d2_LastTextMinX = x;
			}
			if (bg_y + bg_height > d2_ScreenHeight) {
				bg_y = d2_ScreenHeight - bg_height;
				y = bg_y;
				origin_y = bg_y;
				d2_LastTextMinY = bg_y;
			}
		}
		if (bg_y + bg_height < d2_ClipTop) {
			visible = 0;
		}
		if (bg_y > d2_ClipBottom) {
			visible = 0;
		}
		if (bg_y < d2_ClipTop) {
			bg_height = d2_ClipTop - bg_y;
			bg_y = d2_ClipTop;
		}
		if (bg_y + bg_height > d2_ClipBottom) {
			bg_height = d2_ClipBottom - bg_y;
		}
		if (visible) {
#ifdef REBREW_GOLD
			d2_UnlockSurface(surface);
			d3_DrawRotatedTextureQuad(
				d2_BlackTexture,
				bg_width + bg_x / 2,
				bg_y + bg_height / 2,
				0,
				bg_x / (float) *(unsigned int*) (d2_BlackTexture + 0x74),
				bg_height / (float) *(unsigned int*) (d2_BlackTexture + 0x74),
				0.7f
			);
			d2_LockSurface(surface);
#else
			d2_DrawTexturedQuad(bg_width, bg_y, bg_x, bg_height, *(int*) (d2_BlackTexture + 0x50), 0.7f);
#endif
		}
		d2_LastTextWidth = bg_x;
		d2_LastTextHeight = bg_height;
	}
	offset = 0;
	word_count = 0;
	draw = WRAP_DRAW_COLORED;
	if (!(flags & 0x40)) {
		draw = WRAP_DRAW_PLAIN;
	}
	text = (char*) text_address;
	length = strlen(text);
	if (length > 0) {
		do {
			word = words[word_count];
			strcpy(word, text + offset);
			end = strchr(word, ' ');
			if (end) {
				*end = 0;
			}
			else {
				end = strchr(word, 0);
			}
			offset += end - words[word_count] + 1;
			last_width = d2_MeasureTextWidth(word, d2_CurrentFont);
			x += last_width;
			used_width += last_width;
			if (offset <= length) {
				used_width += d2_DefaultFontSpaceWidth;
				x += d2_DefaultFontSpaceWidth;
			}
			++word_count;
			if (x >= origin_x + width || offset >= length || end[-1] == '~') {
				if (used_width > width) {
					last = words[word_count - 1];
					last_length = strlen(last);
					used_width -= last_width;
					split = last_length;
					while (split >= 0) {
						if (words[word_count - 1][split] == '~' || words[word_count - 1][split] == '-') {
							if (words[word_count - 1][split] == '~') {
								words[word_count - 1][split] = '-';
							}
							words[word_count - 1][split + 1] = 0;
							if (d2_MeasureTextWidth(last, d2_CurrentFont) + used_width <= width) {
								break;
							}
						}
						split--;
					}
					if (split < 0) {
						if (word_count >= 2) {
							offset += -1 - last_length;
							used_width = 0;
							word_count--;
							if (word_count > 0) {
								word = words[0];
								i = word_count;
								do {
									used_width += d2_MeasureTextWidth(word, d2_CurrentFont);
									used_width += d2_DefaultFontSpaceWidth;
									word += 0x60;
								} while (--i != 0);
							}
							used_width -= d2_DefaultFontSpaceWidth;
						}
						else {
							used_width += last_width;
						}
					}
					else {
						offset += split - last_length;
						used_width = 0;
						if (word_count > 0) {
							word = words[0];
							i = word_count;
							do {
								used_width += d2_MeasureTextWidth(word, d2_CurrentFont);
								used_width += d2_DefaultFontSpaceWidth;
								word += 0x60;
							} while (--i != 0);
						}
						used_width -= d2_DefaultFontSpaceWidth;
					}
				}
				else {
					used_width -= d2_DefaultFontSpaceWidth;
				}
				if ((flags & 8) && used_width <= width) {
					draw_x = (width - used_width) / 2;
					draw_x += origin_x;
				}
				else if (flags & 0x10) {
					draw_x = origin_x - used_width + width;
				}
				else {
					draw_x = origin_x;
				}
				draw_y = y;
				if (d2_LastTextMinX >= draw_x) {
					d2_LastTextMinX = draw_x;
				}
				for (i = 0; i < word_count; i++) {
					for (j = 0; j < WRAP_LENGTH(words[i]); j++) {
						c = words[i][j];
						if (c != '~') {
							glyph = WRAP_GET_GLYPH(d2_CurrentFontBank, c);
							if (j) {
								draw_x -= WRAP_GLYPH_OVERLAP(glyph);
							}
							if (c != ' ') {
								if (surface) {
#ifdef REBREW_GOLD
									if (flags & 4) {
										shp_ShowShapeFromBankMode2(
											draw_x + 6,
											draw_y + 6,
											surface,
											d2_CurrentFontBank,
											c
										);
									}
									draw(draw_x, draw_y, surface, d2_CurrentFontBank, c);
									if (flags & 2) {
										d2_DrawShapeFrameHighlighted(draw_x, draw_y, surface, d2_CurrentFontBank, c);
									}
									else if (flags & 1) {
										shp_ShowShapeFromBankMode2(draw_x, draw_y, surface, d2_CurrentFontBank, c);
									}
#else
									if (flags & 2) {
										d2_DrawHighlightSprite(draw_x, draw_y, surface, d2_CurrentFontBank, c);
									}
									else if (flags & 1) {
										d2_DrawDimmedSpriteFrame(draw_x, draw_y, surface, d2_CurrentFontBank, c);
									}
									else if (draw(draw_x, draw_y, surface, d2_CurrentFontBank, c)) {
										d2_DrawDepthIndex--;
									}
#endif
								}
								draw_x += WRAP_GLYPH_ADVANCE(glyph) + d2_DefaultFontSpacing;
							}
						}
						if (draw_x > origin_x + width + d2_DefaultFontSpacing) {
							draw_y += d2_FontHeight;
							draw_x = origin_x;
						}
					}
					if (draw_x - origin_x > d2_LastTextWidth) {
						d2_LastTextWidth = draw_x - origin_x;
					}
					draw_x += d2_DefaultFontSpaceWidth;
				}
				x = origin_x;
				y += d2_FontHeight;
				used_width = 0;
				word_count = 0;
			}
		} while (offset < length);
	}
	if (d2_LastTextHeight <= y - origin_y) {
		d2_LastTextHeight = y - origin_y;
	}
	return y - origin_y;
}
