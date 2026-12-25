#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/client_types.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

/* The two client generations share one source: the Gold clients keep window and control geometry in words, the
 * T&L clients in ints. */
#if defined(REBREW_GOLD)
/* Third colour of the font palette. */
#define MARKUP_BLUE {0, 0, 0xdc}
#define MARKUP_FONT_HEIGHT(bank) (*(unsigned short*) ((bank) + 0x2e))
#define MARKUP_DEFAULT_FONT d2_DefaultFontId
#define MARKUP_SPECIAL_ICON 0
#define MARKUP_EQUALIZE_BUTTONS d2_EqualizeWindowButtonWidths
/* The definitions take ints; the callers pass words. */
#define MARKUP_ADD_TEXT ((int (*)(short, short, char*, int)) d2_AppendWindowText)
#define MARKUP_RESIZE ((void (*)(short, short, int)) d2_ResizeWindow)
#define MARKUP_SET_FIELD_TEXT d2_SetFieldEntryText
#else
#define MARKUP_BLUE {0x60, 0x60, 0xdc}
#define MARKUP_FONT_HEIGHT(bank) (*(unsigned short*) ((bank) + 8))
#define MARKUP_DEFAULT_FONT d2_DefaultFontId
#define MARKUP_SPECIAL_ICON 2
#define MARKUP_EQUALIZE_BUTTONS d2_NormalizeWindowButtonWidths
#define MARKUP_ADD_TEXT d2_AddWindowText
#define MARKUP_RESIZE d2_ResizeWindow
#define MARKUP_SET_FIELD_TEXT d2_SetFieldTextId
#endif

#define MARKUP_WINDOW_FRAMED 0x4
#define MARKUP_WINDOW_TITLE 0x8
#define MARKUP_WINDOW_SCROLLBAR 0x20
#define MARKUP_WINDOW_FIT_WIDTH 0x2000
#define MARKUP_WINDOW_FIT_HEIGHT 0x4000
#define MARKUP_COLOR_ENABLED 0x40
#define MARKUP_MAX_RUNS 0x20

/* SIZE 0x3 */
typedef struct {
	unsigned char red;
	unsigned char green;
	unsigned char blue;
} D2_MARKUP_COLOR;

/* SIZE 0x3c4 in the Gold clients, 0x3cc in the T&L clients */
typedef struct {
	int index;
	D2_COORD x;
	D2_COORD y;
	D2_COORD width;
	D2_COORD height;
	int flags;
	D2_COORD margin_left;
	D2_COORD margin_right;
	D2_COORD margin_top;
	D2_COORD margin_bottom;
	int* children;
	D2_COORD count;
	char unk_30[0xc];
	char* text;
	int state;
	int unk_44[2];
	int lines[0x7f];
	int line_start;
	int line_end;
	int unk_250;
	int limit;
	int scroll;
	char unk_25c[0x20];
	int control;
	char unk_280[0xc];
	D2_COORD font;
	int active;
	int images[0x42];
	char unk_39c[0x28];
	int button_count;
#if defined(REBREW_GOLD)
	int unk_3c8[3];
#else
	int unk_3c8;
#endif
} D2_MARKUP_WINDOW;

/* SIZE 0x10c */
typedef struct {
	char text[0x100];
	D2_MARKUP_COLOR color;
	int style;
	D2_COORD width;
} D2_MARKUP_TOKEN;

/* SIZE 0x160 */
typedef struct {
	int unk_00[4];
	int width;
	char unk_14[0x18];
	char text[0x108];
	int control;
	int font;
	char unk_13c[0xc];
	int id;
	int label;
	int digit;
	char* cursor;
	char unk_158[0x8];
} D2_MARKUP_FIELD;

extern char d2_InputFields[];
extern char d2_MarkupTokens[];
extern Win_1015f40 d2_Windows[0x60];
extern int d2_MarkupRunCount;
extern int d2_MarkupTextColor;
extern int d2_WinIconsResourceId;
extern int d2_MiscResourceId;
extern int d2_HeadlineGoldBigResourceId;
extern int d2_SuppressTextOutput;
extern int d2_SharedTempX;
extern int d2_SharedTempY;
extern int d2_DefaultFontSpaceWidth;
extern char* d2_CurrentFontBank;
extern char* txt_TextEntries[];

int d2_SelectFont(int font);
int d2_MeasureTextWidth(char* text, int font);
void d2_PositionControl(D2_COORD x, D2_COORD y, int id);
void d2_SetClipRect(int left, int top, int right, int bottom);
int d2_AddElementToWindow(D2_COORD x, D2_COORD y, int image, int window);
void d2_SetControlText(int id, char* text);
int d2_AddWindowText(int x, int y, char* text, int win);
int d2_AddWindowTextButton(int x, int y, int image, char* text, int win);
int d2_DrawSpriteFromSet(int x, int y, int surf, void* bank, int index);
void d2_SetFieldTextId(int field, int text);

#define MARKUP_WINDOWS ((D2_MARKUP_WINDOW*) d2_Windows)
#define MARKUP_CONTROLS ((D2_GUI_CONTROL*) d2_Controls)
#define MARKUP_TOKENS ((D2_MARKUP_TOKEN*) d2_MarkupTokens)
#define MARKUP_FIELDS ((D2_MARKUP_FIELD*) d2_InputFields)
#define MARKUP_IMAGES ((D2_BILD_GROESSE*) d2_FileObjTable)

/* Emits the runs collected so far; last is 0 for a wrapped line. */
#define DRAW_RUNS(last)                                                                                                \
	d2_RenderMarkupLine(d2_SharedTempX, d2_SharedTempY, surface, window, last, align, line_left, line_right)

/* Stands above its caller: MSVC 6 keeps d2_SharedTempX in a register across the call only when it has seen this
 * body. */
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00468880 */
/* ADDRESS: GOLDDE 0x00468890 */
int d2_FindResourceByName(const char* name)
{
	char* row;
	int i;

	row = d2_FileObjTable;
	i = 0;
	while (i < 0x800) {
		if (row[0] != 0 && strcmp(name, row) == 0) {
			return i;
		}
		i++;
		row += 0x54;
	}
	return -1;
}
#else
/* ADDRESS: GOLDTL 0x00465950 */
/* ADDRESS: GOLDDETL 0x00459580 */
int d2_FindResourceByName(const char* name)
{
	int i;

	for (i = 0; i < 0x800; i++) {
		if (d2_FileObjTable[i * 0x54] != 0 && strcmp(name, d2_FileObjTable + i * 0x54) == 0) {
			return i;
		}
	}
	return -1;
}
#endif

/* Lays out a window's text: expands the '%' and '$' markup, wraps the words into the run buffer and draws each
 * line. The block fills are inline assembly because no MSVC 6 memset spelling emits their sequence
 * (docs/handwritten-asm.md). */
#if !defined(REBREW_GOLD)
#pragma optimize("y", off)
#endif
/* ADDRESS: GOLDTL 0x0046c5a0 */
/* ADDRESS: GOLDDETL 0x0045fc20 */
/* ADDRESS: GOLDDE 0x0046fba0 */
void d2_RenderMarkupText(int surface, int window)
{
	D2_MARKUP_WINDOW* win;
	int pos;
	int image;
	int slot;
	int line_left;
	int line_right;
	int line;
	int align;
	int line_step;
	int text_length;
	int escaped;
	int content_top;
	int content_bottom;
	int max_width;
	int buttons_seen;
	int clip_left;
	int clip_top;
	int clip_right;
	int clip_bottom;
	int width;
	int word_length;
	D2_MARKUP_COLOR color;
	char tail[0x100];
	char whole[0x100];
	char message[0x100];
	char label[0x80];
	char word[0x100];

	image = 0;
	line_step = 0;
	buttons_seen = 0;
	line = 0;
	align = 0;
	escaped = 0;
	win = &MARKUP_WINDOWS[window];
	if (win->font) {
		d2_SelectFont(win->font);
	}
	else {
		d2_SelectFont(d2_FindResourceByName("_FONT"));
	}
	d2_MarkupTextColor = 0;
	if (!win->text) {
		return;
	}
	line_left = win->margin_left + win->x;
	line_right = win->width - win->margin_right + win->x;
	content_top = win->margin_top + win->y;
#if defined(REBREW_GOLD)
	content_bottom = win->height - win->margin_bottom + content_top;
	if (win->flags & MARKUP_WINDOW_FRAMED) {
		line_left += 3;
		line_right -= 3;
		content_top += 3;
		content_bottom -= 3;
	}
	max_width = win->width;
	if (win->flags & MARKUP_WINDOW_TITLE) {
		content_top = win->y + 0xc;
	}
#else
	max_width = win->width;
	content_bottom = win->height - win->margin_bottom + content_top;
	if (win->flags & MARKUP_WINDOW_TITLE) {
		content_top = win->y + 0xc;
	}
	if (win->flags & MARKUP_WINDOW_SCROLLBAR) {
		line_right = win->width + win->x - 0xc;
	}
#endif
	clip_left = d2_ClipLeft;
	clip_top = d2_ClipTop;
	clip_right = d2_ClipRight;
	clip_bottom = d2_ClipBottom;
	d2_SharedTempY = content_top - win->scroll;
	d2_SharedTempX = line_left;
	d2_FontHeight = MARKUP_FONT_HEIGHT(d2_CurrentFontBank);
	d2_MarkupRunCount = 0;
	text_length = strlen(win->text);
	pos = 0;
	while (pos < text_length && win->text[pos]) {
		MARKUP_TOKENS[d2_MarkupRunCount].style = 0;
		while (win->text[pos] == '%' || win->text[pos] == '$') {
			int digit;
			int step;

			pos++;
			if (isdigit(win->text[pos])) {
				digit = win->text[pos] - '0';
				pos++;
			}
			else {
				digit = -1;
			}
			switch (win->text[pos]) {
			case 'A':
				DRAW_RUNS(1);
				digit = win->text[pos - 1] - '0';
				if (digit > 0 && digit < 9) {
					step = d2_FontHeight * digit;
				}
				else {
					step = d2_FontHeight;
				}
				if (line_step) {
					step = line_step;
					line_step = 0;
				}
				d2_SharedTempX = line_left;
				d2_SharedTempY += step;
				d2_MarkupTextColor = 0;
				pos++;
				line++;
				break;
			case 'N':
				if (win->text[pos - 1] == '$') {
					DRAW_RUNS(1);
					d2_SharedTempX = line_left;
					step = d2_FontHeight * 3 / 2;
					if (line_step) {
						step = line_step;
						line_step = 0;
					}
					d2_MarkupTextColor = 0;
					d2_SharedTempY += step;
					pos++;
					line++;
				}
				break;
			case 'Y':
				if (win->text[pos - 1] == '$') {
					DRAW_RUNS(1);
					d2_SharedTempX = line_left;
					step = d2_FontHeight / 2;
					if (line_step) {
						step = line_step;
						line_step = 0;
					}
					d2_SharedTempY += step;
					pos++;
					line++;
				}
				break;
			case 'i':
				if (win->text[pos + 1] != 'a' && win->text[pos + 1] != 'n') {
					slot = win->images[image];
					if (slot != -1) {
						int x;
						int y;

						x = d2_SharedTempX;
						y = win->scroll + d2_SharedTempY;
						if (slot == MARKUP_SPECIAL_ICON || slot == d2_MiscResourceId || slot == d2_MiscResourceId + 1) {
							y += 2;
						}
						if (MARKUP_IMAGES[slot].breite + d2_SharedTempX > line_right) {
							x = line_left;
							y += d2_FontHeight;
						}
						if (MARKUP_IMAGES[slot].breite <= win->width) {
							if (d2_SharedTempX > line_left) {
								x += 6;
							}
							slot = d2_AddElementToWindow((short) (x - win->x), (short) (y - win->y), slot, window);
							if (slot != -1) {
								if (win->text[pos + 1] == 'c') {
									MARKUP_CONTROLS[slot].value_05c = 0;
									MARKUP_CONTROLS[slot].value_058 = 1;
								}
								else if (win->text[pos + 1] == 'i') {
									MARKUP_CONTROLS[slot].value_05c = 0;
									MARKUP_CONTROLS[slot].value_058 = 0;
								}
								else if (win->text[pos + 1] == 'b') {
									MARKUP_CONTROLS[slot].value_05c = 1;
									MARKUP_CONTROLS[slot].value_058 = 0;
								}
								else if (
									win->text[pos + 1] == 't' || win->text[pos + 1] == 'a' || win->text[pos + 1] == 'n'
								) {
									if (win->text[pos + 2] == '[') {
										char* start;
										char* end;

										{
											char* fill;
											int fill_size;

											fill_size = 0x80;
											fill = label;
#ifdef NOASM
											memset(fill, 0, fill_size);
#else
											/* clang-format off */
										__asm {
											mov edi, fill        ; edi = destination
											mov ebx, fill_size   ; ebx = byte count
											xor eax, eax         ; fill value 0
											lea ecx, [edi+edi*2] ; ecx = 3 * destination
											and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
											sub ebx, ecx         ; bytes left after the head
											jle short Lz1        ; too short for the aligned path: do it all bytewise
											rep stosb            ; fill one byte at a time
											mov ecx, ebx         ; ecx = bytes after the head
											and ebx, 3           ; ebx = tail bytes
											shr ecx, 2           ; ecx = whole dwords
											rep stosd            ; fill four bytes at a time
										Lz1:
											add ecx, ebx         ; ecx = remaining bytes
											rep stosb            ; fill one byte at a time
										}
										/* clang-format on */
#endif
										}
										MARKUP_CONTROLS[slot].value_05c = 1;
										MARKUP_CONTROLS[slot].font = win->font;
										MARKUP_CONTROLS[slot].flags_1d0 = 3;
										start = &win->text[pos + 3];
										end = strchr(start, ']');
										if (!end) {
											sprintf(message, "Missing ']'");
											break;
										}
										strncpy(label, start, end - start);
										d2_SetControlText(slot, label);
										if (!end[1]) {
											win->text[pos + 2] = 0;
										}
										else {
											memmove(&win->text[pos + 2], end + 1, strlen(end + 1) + 2);
										}
									}
								}
							}
							win->images[image] = -1;
							d2_SharedTempX += MARKUP_CONTROLS[slot].width;
						}
						else {
							pos++;
							break;
						}
					}
				}
				else {
					buttons_seen = 1;
					slot = win->images[image];
					if (slot == -1) {
						char caption[0x200];

						slot = d2_FindResourceByName("_BUTTON_RED");
						slot =
							d2_AddWindowTextButton(d2_SharedTempX - win->x, d2_SharedTempY - win->y, slot, "", window);
						if (win->text[pos + 2] == '[') {
							char* start;
							char* end;

							{
								char* fill;
								int fill_size;

								fill_size = 0x200;
								fill = caption;
#ifdef NOASM
								memset(fill, 0, fill_size);
#else
								/* clang-format off */
								__asm {
									mov edi, fill        ; edi = destination
									mov ebx, fill_size   ; ebx = byte count
									xor eax, eax         ; fill value 0
									lea ecx, [edi+edi*2] ; ecx = 3 * destination
									and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
									sub ebx, ecx         ; bytes left after the head
									jle short Lz2        ; too short for the aligned path: do it all bytewise
									rep stosb            ; fill one byte at a time
									mov ecx, ebx         ; ecx = bytes after the head
									and ebx, 3           ; ebx = tail bytes
									shr ecx, 2           ; ecx = whole dwords
									rep stosd            ; fill four bytes at a time
								Lz2:
									add ecx, ebx         ; ecx = remaining bytes
									rep stosb            ; fill one byte at a time
								}
								/* clang-format on */
#endif
							}
							start = &win->text[pos + 3];
							end = strchr(start, ']');
							if (!end) {
								sprintf(message, "Missing ']'");
								break;
							}
							strncpy(caption, start, end - start);
							d2_SetControlText(slot, caption);
							if (!end[1]) {
								win->text[pos + 2] = 0;
							}
							else {
								memmove(&win->text[pos + 2], end + 1, strlen(end + 1) + 2);
							}
						}
						if (win->text[pos + 1] == 'n') {
							MARKUP_CONTROLS[slot].flags_1d0 |= 0x10;
						}
						win->images[image] = -1;
						d2_SharedTempX += MARKUP_CONTROLS[slot].width;
						win->images[image] = slot;
						line_step = MARKUP_CONTROLS[slot].height + 7;
					}
					else {
						line_step = MARKUP_CONTROLS[slot].height + 7;
					}
				}
				pos += 2;
				image++;
				break;
			case 'C':
				memmove(win->text, &win->text[pos + 1], strlen(&win->text[pos + 1]) + 1);
				d2_SharedTempY = content_top - win->scroll;
				d2_SharedTempX = line_left;
				pos = 0;
				win->state = 0;
				break;
			case 'm':
				if (win->text[pos + 1] != 't') {
					pos++;
					if (win->images[image] == -1) {
						int x;

						x = d2_SharedTempX;
						if (x > line_left) {
							x += 6;
						}
						slot = d2_AddWindowInputIcon(
							x - win->x,
							d2_SharedTempY - win->y,
							0x10,
							d2_FontHeight,
							0x82,
							window
						);
						win->images[image] = MARKUP_CONTROLS[slot].value_088;
						d2_SharedTempX += MARKUP_FIELDS[win->images[image]].width + 6;
					}
					image++;
				}
				else {
					pos += 2;
					if (win->images[image] != -1) {
						int field;

						slot = d2_AddWindowInputIcon(
							d2_SharedTempX - win->x,
							d2_SharedTempY - win->y,
							8,
							d2_FontHeight,
							0x10,
							window
						);
						MARKUP_CONTROLS[slot].value_078 = 1;
						field = MARKUP_CONTROLS[slot].value_088;
						MARKUP_FIELDS[field].id = win->images[image];
						MARKUP_FIELDS[field].label = win->images[image + 1];
						MARKUP_FIELDS[field].digit = digit;
						MARKUP_FIELDS[field].cursor = &win->text[pos];
						MARKUP_SET_FIELD_TEXT(field, win->images[image + 1]);
						win->images[image] = -1;
						win->images[image + 1] = field;
						text_length = strlen(win->text);
					}
					MARKUP_FIELDS[win->images[image + 1]].cursor = &win->text[pos];
					d2_PositionControl(d2_SharedTempX, d2_SharedTempY, MARKUP_FIELDS[win->images[image + 1]].control);
					image += 2;
				}
				break;
			case 'l':
				pos++;
				if (win->images[image] != -1) {
					slot = MARKUP_ADD_TEXT(
						(short) (d2_SharedTempX - win->x),
						(short) (d2_SharedTempY - win->y),
						(char*) win->images[image],
						window
					);
					MARKUP_CONTROLS[slot].value_078 = 1;
					MARKUP_CONTROLS[slot].payload.fields.value_08c = (int) &win->text[pos];
					d2_SetEditControlText(slot, (char*) win->images[image]);
					win->images[image] = -1;
					text_length = strlen(win->text);
				}
				image++;
				break;
			case 'M':
				memmove(&win->text[pos - 1], &win->text[pos + 1], strlen(win->text) - pos + 1);
				strcpy(MARKUP_TOKENS[d2_MarkupRunCount].text, "$M");
				MARKUP_TOKENS[d2_MarkupRunCount].width = 0;
				d2_MarkupRunCount++;
				break;
			case 't':
				if (win->images[image] != -1) {
					if ((win->text[pos - 1] == '%' && digit == -1) || (win->text[pos - 2] == '%' && digit != -1)) {
						D2_MARKUP_FIELD* field;
						int x;

						x = d2_SharedTempX;
						if (x > line_left) {
							x += 6;
						}
						slot = d2_AddWindowInputIcon(x - win->x, d2_SharedTempY - win->y, 0, d2_FontHeight, 1, window);
						field = &MARKUP_FIELDS[MARKUP_CONTROLS[slot].value_088];
						slot = win->images[image];
						if (slot > 0x4800) {
							strcpy(field->text, (char*) slot);
						}
						else {
							strcpy(field->text, txt_TextEntries[slot]);
						}
						field->width = d2_MeasureTextWidth(field->text, field->font);
						MARKUP_CONTROLS[field->control].width = field->width;
						win->images[image] = -1;
					}
				}
				pos++;
				image++;
				break;
			case 'T':
				if (digit == -1) {
					digit = 1;
				}
				step = d2_MeasureTextWidth("M", win->font) * digit;
				step = step * 2 + line_left + step;
				if (step > d2_SharedTempX) {
					d2_SharedTempX = step;
					if (step > line_right) {
						DRAW_RUNS(1);
						d2_SharedTempX = line_left;
						d2_SharedTempY += d2_FontHeight;
					}
					strcpy(MARKUP_TOKENS[d2_MarkupRunCount].text, "$T");
					MARKUP_TOKENS[d2_MarkupRunCount].width = step;
					d2_MarkupRunCount++;
				}
				pos++;
				break;
			case '>':
				if (digit == -1) {
					digit = 0;
				}
				DRAW_RUNS(1);
				step = d2_MeasureTextWidth("M", win->font) * digit * 2;
				line_left = win->x + win->margin_left + step;
				d2_SharedTempX = line_left;
				pos++;
				break;
			case '<':
				if (digit == -1) {
					digit = 0;
				}
				DRAW_RUNS(1);
				step = d2_MeasureTextWidth("M", win->font) * digit * 2;
				line_right = win->x - win->margin_right - step + win->width;
				pos++;
				break;
			case '[':
				strcpy(MARKUP_TOKENS[d2_MarkupRunCount].text, "$[");
#if defined(REBREW_GOLD)
				MARKUP_TOKENS[d2_MarkupRunCount].width = 0;
#else
				MARKUP_TOKENS[d2_MarkupRunCount].width =
					MARKUP_IMAGES[d2_HeadlineGoldBigResourceId + (d2_CurrentFont - d2_DefaultFontId) * 2].breite;
#endif
				d2_MarkupRunCount++;
				pos++;
				break;
			case ']':
				strcpy(MARKUP_TOKENS[d2_MarkupRunCount].text, "$]");
#if defined(REBREW_GOLD)
				MARKUP_TOKENS[d2_MarkupRunCount].width = 0;
#else
				MARKUP_TOKENS[d2_MarkupRunCount].width =
					MARKUP_IMAGES[d2_HeadlineGoldBigResourceId + (d2_CurrentFont - d2_DefaultFontId) * 2].breite;
#endif
				d2_MarkupRunCount++;
				pos++;
				break;
			case 'Z':
				align = 0x100;
				pos++;
				break;
			case 'R':
				DRAW_RUNS(1);
				align = 0x40;
				pos++;
				break;
			case 'B':
				align = 0x80;
				pos++;
				break;
			case 'L':
				align = 0;
				d2_SharedTempX = line_left;
				pos++;
				break;
			case 'F':
				if (win->text[pos + 1] != 'F') {
					d2_SelectFont(MARKUP_DEFAULT_FONT + digit);
				}
				else {
					unsigned char palette[9][3] = {
						{0xdc, 0, 0},
						{0, 0xdc, 0},
						MARKUP_BLUE,
						{0xff, 0xff, 0},
						{0xff, 0, 0xa8},
						{0xff, 0xff, 0xff},
						{0xa8, 0xa8, 0xa8},
						{0, 0xff, 0xc4},
						{0x96, 3, 3}
					};

					if (digit == 9) {
						d2_MarkupTextColor &= ~MARKUP_COLOR_ENABLED;
					}
					else {
						d2_MarkupTextColor |= MARKUP_COLOR_ENABLED;
						color.red = palette[digit][0];
						color.green = palette[digit][1];
						color.blue = palette[digit][2];
					}
					pos++;
				}
				pos++;
				break;
#if defined(REBREW_GOLD)
			case '$':
				escaped = 1;
				break;
#endif
			case '%':
				escaped = 1;
				break;
			default:
				sprintf(message, "Unknown textparameter: %%%c", win->text[pos - 1]);
				break;
			}
		}
		if (win->text[pos]) {
			char* start;
			char* end;
			char* mark;

			while (win->text[pos] == ' ') {
				pos++;
			}
			start = &win->text[pos];
			end = strchr(start, ' ');
			if (!end) {
				end = &win->text[text_length];
			}
			if (!escaped) {
				mark = strchr(start, '%');
				if (mark && mark <= end && mark[1] != '%') {
					end = mark;
				}
			}
			escaped = 0;
			mark = strchr(start, '$');
			if (mark && mark < end) {
				end = mark;
			}
			word_length = end - start;
			if (word_length) {
				int child;

				memset(word, 0, sizeof(word));
				if (start && word_length >= 0) {
					memcpy(word, start, word_length);
					word[word_length + 1] = 0;
				}
				width = d2_MeasureTextWidth(word, win->font);
				if (width + d2_SharedTempX > line_right) {
					if (win->flags & MARKUP_WINDOW_FIT_WIDTH) {
						if (width + d2_SharedTempX < d2_ViewportWidth) {
							MARKUP_RESIZE((short) (win->width + width), (short) win->height, window);
						}
						else {
							MARKUP_RESIZE((short) (d2_ViewportWidth - win->x), (short) win->height, window);
							DRAW_RUNS(0);
							d2_SharedTempX = line_left;
							d2_SharedTempY += d2_FontHeight;
							win->lines[win->line_start + line] = pos;
							line++;
						}
					}
					else {
						int hyphen;
						int cut;
						int length;

						hyphen = 0;
						length = strlen(word);
						strcpy(tail, word);
						strcpy(whole, word);
						for (cut = length; cut >= 0; cut--) {
							if (word[cut] == '~' || word[cut] == '-') {
								strcpy(tail, &word[cut]);
								hyphen = 0;
								if (word[cut] == '-') {
									hyphen = 1;
								}
								word[cut] = '-';
								word[cut + 1] = 0;
								if (d2_MeasureTextWidth(word, win->font) + d2_SharedTempX <= line_right) {
									break;
								}
							}
						}
						if (cut > 0) {
							cut += hyphen;
							word_length = strlen(word);
							memcpy(MARKUP_TOKENS[d2_MarkupRunCount].text, word, word_length + 1);
							MARKUP_TOKENS[d2_MarkupRunCount].width = d2_MeasureTextWidth(word, win->font);
							d2_MarkupRunCount++;
							pos += hyphen + word_length - 1;
						}
						else {
							strcpy(word, whole);
						}
						DRAW_RUNS(0);
						d2_SharedTempX = line_left;
						d2_SharedTempY += d2_FontHeight;
						win->lines[win->line_start + line] = pos;
						line++;
						if (cut > 0) {
							strcpy(word, &whole[cut]);
							word_length = strlen(word);
							width = d2_MeasureTextWidth(word, win->font);
						}
					}
				}
				win->line_end = win->line_start + line;
				if (win->flags & MARKUP_WINDOW_TITLE) {
					child = 1;
				}
				else {
					child = 0;
				}
#if !defined(REBREW_GOLD)
				if (win->flags & MARKUP_WINDOW_SCROLLBAR) {
					child += 2;
				}
#endif
				for (; child < win->count; child++) {
					D2_GUI_CONTROL* control;

					control = &MARKUP_CONTROLS[win->children[child]];
					while (!control->value_078 && width + d2_SharedTempX > control->x &&
						   d2_SharedTempX < control->x + control->width &&
						   d2_SharedTempY + d2_FontHeight > control->y &&
						   d2_SharedTempY < control->y + control->height) {
						d2_SharedTempX = control->x + control->width + 6;
						if (width + d2_SharedTempX > line_right) {
							DRAW_RUNS(0);
							d2_SharedTempX = line_left;
							d2_SharedTempY += d2_FontHeight;
							win->lines[win->line_start + line] = pos;
							line++;
						}
					}
				}
				if (d2_DefaultFontSpaceWidth - win->x + width + d2_SharedTempX > max_width) {
					max_width = d2_DefaultFontSpaceWidth - win->x + width + d2_SharedTempX;
				}
				if (word_length) {
					d2_SharedTempX += d2_DefaultFontSpaceWidth + width;
				}
				memcpy(MARKUP_TOKENS[d2_MarkupRunCount].text, word, word_length + 1);
				MARKUP_TOKENS[d2_MarkupRunCount].width = width;
				MARKUP_TOKENS[d2_MarkupRunCount].style = d2_MarkupTextColor;
				MARKUP_TOKENS[d2_MarkupRunCount].color = color;
				d2_MarkupRunCount++;
				pos += word_length;
				if (d2_MarkupRunCount > MARKUP_MAX_RUNS) {
					d2_MarkupRunCount = 0;
				}
			}
		}
	}
	DRAW_RUNS(1);
	if (win->flags & MARKUP_WINDOW_FIT_HEIGHT) {
		if (d2_FontHeight + d2_SharedTempY - 8 > d2_ScreenHeight) {
			D2_MARKUP_WINDOW* parent;

			parent = MARKUP_CONTROLS[win->control].parent;
			if (parent) {
				d2_PositionControl(
					parent->x,
					parent->y - d2_FontHeight - d2_SharedTempY + d2_ScreenHeight + 8,
					parent->control
				);
			}
			else {
				d2_PositionControl(win->x, d2_ScreenHeight - d2_FontHeight - d2_SharedTempY + win->y - 8, win->control);
			}
		}
		MARKUP_RESIZE((short) win->width, (short) (d2_FontHeight - win->y + d2_SharedTempY), window);
	}
	d2_SharedTempY += d2_FontHeight;
	if (win->flags & MARKUP_WINDOW_FIT_WIDTH) {
		MARKUP_RESIZE((short) max_width, (short) win->height, window);
	}
	if (d2_SharedTempY - win->y > win->limit) {
		win->limit = d2_SharedTempY - win->y;
	}
	d2_SetClipRect(clip_left, clip_top, clip_right, clip_bottom);
	if (win->flags & MARKUP_WINDOW_SCROLLBAR) {
		int y;

		y = (content_bottom - content_top - 0x10) / win->limit + content_top;
		if (!d2_SuppressTextOutput) {
			d2_DrawSpriteFromSet(line_right + 1, y, surface, d2_GetResourceData(d2_WinIconsResourceId), 5);
		}
	}
	if (win->button_count != win->count && buttons_seen) {
		MARKUP_EQUALIZE_BUTTONS(window);
		win->button_count = win->count;
	}
}
