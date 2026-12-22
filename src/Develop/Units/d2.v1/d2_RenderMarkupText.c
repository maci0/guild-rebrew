#include "Develop/client_types.h"

#include <stdio.h>
#include <string.h>
extern char txt_TextRecords[][0x50];
extern char* txt_TextEntries[];
extern int crt_CtypeTablePtr;
extern int crt_MbCurMax;
extern int d2_SuppressTextOutput;
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"

int d2_FindResourceByName(const char* name);
int d2_SelectFont(int font);
int d2_MeasureTextWidth(const char* text, int font);
void d2_PositionControl(short x, short y, int slot);
void d2_SetClipRect(int left, int top, int right, int bottom);
void d2_EqualizeWindowButtonWidths(int a1);
int d2_AddElementToWindow(short x, short y, int image, int window);
void d2_SetControlText(int img, char* text);
int d2_AddWindowTextButton(int x, int y, int image, int table, int win);
int d2_DrawSpriteFromSet(int x, int y, int surf, void* bank, int index);
int _isctype(int c, int type);

/* These native entries have no active Gold source binding. */
#define MARKUP_RESIZE ((void (*)(short, short, int)) d2_ResizeWindow)
#define MARKUP_INPUT_ICON ((int (*)(int, int, int, int, int, int)) d2_AddWindowInputIcon)
#define MARKUP_ITEMS ((D2_CONTROL_GOLD*) d2_Controls)
#define MARKUP_MOVE d2_PositionControl
#define MARKUP_FONT d2_SelectFont
#define MARKUP_MEASURE d2_MeasureTextWidth
#define MARKUP_BUTTON d2_AddWindowTextButton
#define MARKUP_FIELD_TEXT d2_SetFieldEntryText
#define MARKUP_APPEND(x, y, img, win) d2_AppendWindowText((x), (y), (char*) (img), (win))
#define MARKUP_EDIT_TEXT(img, text) d2_SetEditControlText((img), (char*) (text))
#define MARKUP_EQUALIZE d2_EqualizeWindowButtonWidths
#define MARKUP_WINDOW(win) ((win) * 0x3c4 + 0xf8f120)
#define MARKUP_POS(slot, gold, tl) (*(short*) ((slot) + (gold)))
#define MARKUP_COUNT(slot) (*(short*) ((slot) + 0x1c))
#define MARKUP_ITEM_FIELD(id, gold, tl) (MARKUP_ITEMS[id].gold)
#define MARKUP_COORD(p, gold, tl) (*(short*) ((p) + (gold)))
#define MARKUP_RECORD_WIDTH *(short*)
#define MARKUP_DECORATION(y, x, surface)                                                                               \
	d2_DrawSpriteFromSet((y), (x), (surface), d2_GetResourceData(*(int*) 0x5fe734), 5)
#define MARKUP_X d2_SharedTempX
#define MARKUP_Y d2_SharedTempY
#define MARKUP_HEIGHT d2_FontHeight
#define MARKUP_BANK d2_CurrentFontBank
#define MARKUP_SCREEN_HEIGHT d2_ScreenHeight
#define MARKUP_SCREEN_WIDTH d2_ViewportWidth
#define MARKUP_GAP d2_DefaultFontSpaceWidth
#define MARKUP_DEFAULT_FONT d2_DefaultFontId
#define MARKUP_ICON_ID d2_MiscResourceId
#define MARKUP_CTYPE (crt_CtypeTablePtr)
#define MARKUP_MB_CUR_MAX (crt_MbCurMax)
#define MARKUP_FILE_TABLE (*(int*) &d2_FileObjTable)
#define MARKUP_RUNS (*(int*) 0x6ed954)
#define MARKUP_SKIP_DRAW (d2_SuppressTextOutput)
#define MARKUP_COLOR (*(int*) 0x6ed9c0)
#define MARKUP_TEXT 0xf8abe0
#define MARKUP_TEXT_END 0xf8abe2
#define MARKUP_RGB 0xf8ace0
#define MARKUP_BLUE 0xf8ace2
#define MARKUP_STYLE 0xf8ace4
#define MARKUP_WIDTH 0xf8ace8
#define MARKUP_UNKNOWN_COMMAND ((int) "Unknown textparameter: %%%c")
#define MARKUP_CLOSE ((int) "$]")
#define MARKUP_CLOSE_END 0x5fe8e2
#define MARKUP_OPEN 0x5fe8e4
#define MARKUP_OPEN_END 0x5fe8e6
#define MARKUP_TAB 0x5fe8e8
#define MARKUP_TAB_END 0x5fe8ea
#define MARKUP_TAB_TEXT ((int) "M")
#define MARKUP_M 0x5fe8f0
#define MARKUP_M_END 0x5fe8f2
#define MARKUP_MISSING_BRACKET ((int) "Missing ']'")
#define MARKUP_IMAGE_TABLE 0x631090
#define MARKUP_FIELD_WIDTH 0xfa6030
#define MARKUP_FIELD_TEXT_BUFFER 0xfa604c
#define MARKUP_FIELD_CONTROL 0xfa6154
#define MARKUP_FIELD_FONT 0xfa6158
#define MARKUP_FIELD_ID 0xfa6168
#define MARKUP_FIELD_LABEL 0xfa616c
#define MARKUP_FIELD_INDEX 0xfa6170
#define MARKUP_FIELD_CURSOR 0xfa6174
#define MARKUP_TEXT_IDS ((int) txt_TextEntries)
#define MARKUP_FONT_NAME "_FONT"
#define MARKUP_IMAGE_NAME "_BUTTON_RED"
#define MARKUP_FLAGS_OFFSET 0xc
#define MARKUP_SOURCE_OFFSET 0x2c
#define MARKUP_STATE_OFFSET 0x30
#define MARKUP_CHILDREN_OFFSET 0x18
#define MARKUP_SCROLL_OFFSET 0x248
#define MARKUP_LIMIT_OFFSET 0x244
#define MARKUP_LINE_START_OFFSET 0x238
#define MARKUP_LINE_END_OFFSET 0x23c
#define MARKUP_LINES_OFFSET 0x3c
#define MARKUP_IMAGE_OFFSET 0x284
#define MARKUP_NEXT_IMAGE_OFFSET 0x288
#define MARKUP_CONTROL_ID_OFFSET 0x26c
#define MARKUP_SEEN_COUNT_OFFSET 0x3b4
#define MARKUP_SHORT_4 0x4
#define MARKUP_SHORT_8 0x6
#define MARKUP_SHORT_C 0x8
#define MARKUP_SHORT_10 0xa
#define MARKUP_FONT_HEIGHT_OFFSET 0x2e
#define MARKUP_SPECIAL_ICON 0
#define MARKUP_SKIP_ITEM(img) (*(int*) ((char*) &MARKUP_ITEMS[img] + 0x68))
#define MARKUP_ITEM_CURSOR(img) (*(int*) ((char*) &MARKUP_ITEMS[img] + 0x7c))
#define MARKUP_TOKEN_LENGTH wordLen
#define MARKUP_WRAP_X(width) MARKUP_X
#define MARKUP_SKIP_OFFSET 0x68
#define MARKUP_CHILD_INDEX childIndex
#define MARKUP_ADVANCE_TOKEN wordLen
#else
#define d2_Controls d2_gui_legacy_pointer_declaration
#define d2_GetResourceData d2_gui_legacy_resource_declaration
#define d2_FileObjTable d2_gui_legacy_772500_declaration
#include "Develop/Units/d2.v1/d2_gui.h"
#undef d2_Controls
#undef d2_GetResourceData
#undef d2_FileObjTable
extern char* d2_Controls;
extern int d2_SharedTempX;
extern int d2_SharedTempY;
extern int d2_DefaultFontSpaceWidth;
extern int d2_WinIconsResourceId;
extern int d2_MiscResourceId;
extern int d2_HeadlineGoldBigResourceId;
extern int crt_CtypeTablePtr;
extern int crt_MbCurMax;
extern int d2_FileObjTable;
extern char* d2_CurrentFontBank;
extern int d2_MarkupRunCount;
extern int d2_SuppressTextOutput;
extern int d2_MarkupTextColor;

int d2_FindResourceByName(char* name);
void d2_SelectFont(int font);
int d2_MeasureTextWidth(char* text, int font);
void d2_PositionControl(int x, int y, int slot);
void d2_SetClipRect(int left, int top, int right, int bottom);
void d2_DrawSpriteFromSet(int x, int y, int a0, int text);
int d2_SetFieldTextId(int a, int b);
int d2_AddElementToWindow(int x, int y, int img, int a1);
void d2_SetControlText(int img, char* text);
int d2_AddWindowText(int x, int y, int img, int a1);
int d2_AddWindowTextButton(int x, int y, int resourceId, int text, int windowId);
int _isctype(int c, int type);
int d2_GetResourceData(int table, int index);

#define MARKUP_RESIZE d2_ResizeWindow
#define MARKUP_INPUT_ICON d2_AddWindowInputIcon
#define MARKUP_ITEMS ((D2_CONTROL_TL*) d2_Controls)
#define MARKUP_MOVE d2_PositionControl
#define MARKUP_FONT d2_SelectFont
#define MARKUP_MEASURE d2_MeasureTextWidth
#define MARKUP_BUTTON d2_AddWindowTextButton
#define MARKUP_FIELD_TEXT d2_SetFieldTextId
#define MARKUP_APPEND(x, y, img, win) d2_AddWindowText((y), (x), (img), (win))
#define MARKUP_EDIT_TEXT d2_SetEditControlText
#define MARKUP_EQUALIZE d2_NormalizeWindowButtonWidths
#define MARKUP_WINDOW(win) ((win) * 0x3cc + 0x1015f40)
#define MARKUP_POS(slot, gold, tl) (*(int*) ((slot) + (tl)))
#define MARKUP_COUNT(slot) (*(int*) ((slot) + 0x2c))
#define MARKUP_ITEM_FIELD(id, gold, tl) (MARKUP_ITEMS[id].tl)
#define MARKUP_COORD(p, gold, tl) (*(int*) ((p) + (tl)))
#define MARKUP_RECORD_WIDTH *(int*)
#define MARKUP_X d2_SharedTempX
#define MARKUP_Y d2_SharedTempY
#define MARKUP_HEIGHT d2_FontHeight
#define MARKUP_BANK d2_CurrentFontBank
#define MARKUP_SCREEN_HEIGHT d2_ScreenHeight
#define MARKUP_SCREEN_WIDTH d2_ViewportWidth
#define MARKUP_GAP d2_DefaultFontSpaceWidth
#define MARKUP_DEFAULT_FONT d2_DefaultFont
#define MARKUP_ICON_ID d2_MiscResourceId
#define MARKUP_CTYPE crt_CtypeTablePtr
#define MARKUP_MB_CUR_MAX crt_MbCurMax
#define MARKUP_FILE_TABLE d2_FileObjTable
#define MARKUP_RUNS d2_MarkupRunCount
#define MARKUP_SKIP_DRAW d2_SuppressTextOutput
#define MARKUP_COLOR d2_MarkupTextColor
#define MARKUP_TEXT 0x10119e0
#define MARKUP_TEXT_END 0x10119e2
#define MARKUP_RGB ((int) txt_TextRecords + 0x19be0)
#define MARKUP_BLUE 0x1011ae2
#define MARKUP_STYLE 0x1011ae4
#define MARKUP_WIDTH 0x1011ae8
#define MARKUP_UNKNOWN_COMMAND ((int) "Unknown textparameter: %%%c")
#define MARKUP_CLOSE ((int) "$]")
#define MARKUP_CLOSE_END 0x67d522
#define MARKUP_OPEN 0x67d524
#define MARKUP_OPEN_END ADDR_67D526
#define MARKUP_TAB 0x67d528
#define MARKUP_TAB_END 0x67d52a
#define MARKUP_TAB_TEXT ADDR_67D52C
#define MARKUP_M 0x67d530
#define MARKUP_M_END 0x67d532
#define MARKUP_MISSING_BRACKET ((int) "Missing ']'")
#define MARKUP_IMAGE_TABLE 0x6b5c60
#define MARKUP_FIELD_WIDTH 0x102d150
#define MARKUP_FIELD_TEXT_BUFFER ((int) txt_TextRecords + 0x3526c)
#define MARKUP_FIELD_CONTROL 0x102d274
#define MARKUP_FIELD_FONT 0x102d278
#define MARKUP_FIELD_ID 0x102d288
#define MARKUP_FIELD_LABEL 0x102d28c
#define MARKUP_FIELD_INDEX 0x102d290
#define MARKUP_FIELD_CURSOR 0x102d294
#define MARKUP_TEXT_IDS ((int) txt_TextEntries)
#define MARKUP_FONT_NAME "_FONT"
#define MARKUP_IMAGE_NAME "_IMG"
#define MARKUP_FLAGS_OFFSET 0x14
#define MARKUP_SOURCE_OFFSET 0x3c
#define MARKUP_STATE_OFFSET 0x40
#define MARKUP_CHILDREN_OFFSET 0x28
#define MARKUP_SCROLL_OFFSET 0x258
#define MARKUP_LIMIT_OFFSET 0x254
#define MARKUP_LINE_START_OFFSET 0x248
#define MARKUP_LINE_END_OFFSET 0x24c
#define MARKUP_LINES_OFFSET 0x4c
#define MARKUP_IMAGE_OFFSET 0x294
#define MARKUP_NEXT_IMAGE_OFFSET 0x298
#define MARKUP_CONTROL_ID_OFFSET 0x27c
#define MARKUP_SEEN_COUNT_OFFSET 0x3c4
#define MARKUP_SHORT_4 0x4
#define MARKUP_SHORT_8 0x8
#define MARKUP_SHORT_C 0xc
#define MARKUP_SHORT_10 0x10
#define MARKUP_FONT_HEIGHT_OFFSET 8
#define MARKUP_SPECIAL_ICON 2
#define MARKUP_SKIP_ITEM(img) (MARKUP_ITEMS[img].value_078)
#define MARKUP_ITEM_CURSOR(img) (MARKUP_ITEMS[img].payload.fields.value_08c)
#define MARKUP_TOKEN_LENGTH textLen
#define MARKUP_WRAP_X(width) ((width) + MARKUP_X)
#define MARKUP_SKIP_OFFSET 0x78
#define MARKUP_CHILD_INDEX zwischen
#define MARKUP_ADVANCE_TOKEN extra
#endif

/* Emits the run accumulated so far with the pen at (px, MARKUP_Y). */
#define DRAW_RUN(last, px) d2_RenderMarkupLine(px, MARKUP_Y, run_arg, fenster, last, color, xr, yr)

/* Renders one element's text record: walks the text string, expands the
 * '%'/'$' markup through the switch below, word-wraps the token into the
 * glyph buffer and emits the runs through the draw helpers. */
#if !defined(REBREW_GOLD)
#pragma optimize("y", off)
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x45fc20: addresses read from its body (D18) */
#define ADDR_67D52C ((int) "M")
#define ADDR_67D526 0x627d2e
#else
#define ADDR_67D52C ((int) "M")
#define ADDR_67D526 0x67d526
#endif
#endif
#if defined(REBREW_GOLDDETL)
#undef MARKUP_WINDOW
#define MARKUP_WINDOW(win) ((win) * 0x3cc + 0xfbb3a0)
#undef MARKUP_TEXT
#define MARKUP_TEXT 0xfb6e60
#undef MARKUP_TEXT_END
#define MARKUP_TEXT_END 0xfb6e62
#undef MARKUP_RGB
#define MARKUP_RGB 0xfb6f60
#undef MARKUP_BLUE
#define MARKUP_BLUE 0xfb6f62
#undef MARKUP_STYLE
#define MARKUP_STYLE 0xfb6f64
#undef MARKUP_WIDTH
#define MARKUP_WIDTH 0xfb6f68
#undef MARKUP_UNKNOWN_COMMAND
#define MARKUP_UNKNOWN_COMMAND ((int) "Unknown textparameter: %%%c")
#undef MARKUP_CLOSE
#define MARKUP_CLOSE ((int) "$]")
#undef MARKUP_CLOSE_END
#define MARKUP_CLOSE_END 0x627d2a
#undef MARKUP_OPEN
#define MARKUP_OPEN ((int) "$[")
#undef MARKUP_TAB
#define MARKUP_TAB ((int) "$T")
#undef MARKUP_TAB_END
#define MARKUP_TAB_END 0x627d32
#undef MARKUP_M
#define MARKUP_M ((int) "$M")
#undef MARKUP_M_END
#define MARKUP_M_END 0x627d3a
#undef MARKUP_MISSING_BRACKET
#define MARKUP_MISSING_BRACKET ((int) "Missing ']'")
#undef MARKUP_IMAGE_TABLE
#define MARKUP_IMAGE_TABLE ((int) "")
#undef MARKUP_FIELD_WIDTH
#define MARKUP_FIELD_WIDTH 0xfd25b0
#undef MARKUP_FIELD_TEXT_BUFFER
#define MARKUP_FIELD_TEXT_BUFFER 0xfd25cc
#undef MARKUP_FIELD_CONTROL
#define MARKUP_FIELD_CONTROL 0xfd26d4
#undef MARKUP_FIELD_FONT
#define MARKUP_FIELD_FONT 0xfd26d8
#undef MARKUP_FIELD_ID
#define MARKUP_FIELD_ID 0xfd26e8
#undef MARKUP_FIELD_LABEL
#define MARKUP_FIELD_LABEL 0xfd26ec
#undef MARKUP_FIELD_INDEX
#define MARKUP_FIELD_INDEX 0xfd26f0
#undef MARKUP_FIELD_CURSOR
#define MARKUP_FIELD_CURSOR 0xfd26f4
#undef MARKUP_TEXT_IDS
#define MARKUP_TEXT_IDS ((int) txt_TextEntries)
#endif

#if defined(REBREW_GOLD)
extern int d2_SharedTempX;
extern int d2_SharedTempY;
extern int d2_FontHeight;
extern char* d2_CurrentFontBank;
extern int d2_DefaultFontSpaceWidth;
extern int d2_DefaultFontId;
extern int d2_MiscResourceId;
#endif

/* ADDRESS: GOLDTL 0x0046c5a0 */
/* ADDRESS: GOLDDETL 0x0045fc20 */
/* ADDRESS: GOLDDE 0x0046fba0 */
void d2_RenderMarkupText(int run_arg, int fenster)
{
	int i;
	int nImg;
	int img;
	int xr;
	int yr;
	int nLine;
	int color;
	int zwischen;
	int len;
	int extra;
	int span;
	unsigned char tail[3];
	int slot;
	int content_top;
	int textLen;
#if defined(REBREW_GOLD)
	int wordLen;
	int childIndex;
#endif
	unsigned char pal[9][3];
	int maxW;
	int skip_percent_delimiter;
	int inline_text_button_seen;
	int saved_clip_left;
	int content_bottom;
	int saved_clip_bottom;
	int saved_clip_top;
	int saved_clip_right;
	struct {
		char err[0x100];
		char dup[0x200];
		char cmd[0x100];
		char scratch[0x100];
		char buf[0x80];
		char arg[0x100];
	} bufs;
	char* t;
	char* s;
	char* e;
	char* p;
	char tailCh;

	nImg = 0;
	extra = 0;
	inline_text_button_seen = 0;
	nLine = 0;
	color = 0;
	skip_percent_delimiter = 0;
	slot = MARKUP_WINDOW(fenster);
	if (MARKUP_POS(slot, 0x27c, 0x28c)) {
		MARKUP_FONT(MARKUP_POS(slot, 0x27c, 0x28c));
	}
	else {
		MARKUP_FONT(d2_FindResourceByName(MARKUP_FONT_NAME));
	}
	MARKUP_COLOR = 0;
	if (!*(int*) (slot + MARKUP_SOURCE_OFFSET)) {
		return;
	}
#if defined(REBREW_GOLD)
	xr = MARKUP_POS(slot, 0x10, 0x18) + MARKUP_POS(slot, 4, 4);
	yr = MARKUP_POS(slot, 8, 0xc) - MARKUP_POS(slot, 0x12, 0x1c) + MARKUP_POS(slot, 4, 4);
	content_top = MARKUP_POS(slot, 0x14, 0x20) + MARKUP_POS(slot, 6, 8);
	content_bottom = MARKUP_POS(slot, 0xa, 0x10) - MARKUP_POS(slot, 0x16, 0x24) + content_top;
	if (*(int*) (slot + MARKUP_FLAGS_OFFSET) & 4) {
		xr += 3;
		yr -= 3;
		content_top += 3;
		content_bottom -= 3;
	}
	maxW = MARKUP_POS(slot, 8, 0xc);
	if (*(int*) (slot + MARKUP_FLAGS_OFFSET) & 8) {
		content_top = MARKUP_POS(slot, 6, 8) + 0xc;
	}
	saved_clip_left = d2_ClipLeft;
	saved_clip_top = d2_ClipTop;
	saved_clip_right = d2_ClipRight;
	saved_clip_bottom = d2_ClipBottom;
#else
	xr = MARKUP_POS(slot, 0x10, 0x18) + MARKUP_POS(slot, 0x4, 0x4);
	yr = (MARKUP_POS(slot, 0x8, 0xc) - MARKUP_POS(slot, 0x12, 0x1c)) + MARKUP_POS(slot, 0x4, 0x4);
	content_top = MARKUP_POS(slot, 0x14, 0x20) + MARKUP_POS(slot, 0x6, 0x8);
	maxW = MARKUP_POS(slot, 0x8, 0xc);
	content_bottom = (MARKUP_POS(slot, 0xa, 0x10) - MARKUP_POS(slot, 0x16, 0x24)) + content_top;
	if (*(int*) (slot + MARKUP_FLAGS_OFFSET) & 0x20) {
		yr = (MARKUP_POS(slot, 0x8, 0xc) + MARKUP_POS(slot, 0x4, 0x4)) - 0xc;
	}
	if (*(int*) (slot + MARKUP_FLAGS_OFFSET) & 8) {
		content_top = MARKUP_POS(slot, 0x6, 0x8) + 0xc;
	}
	saved_clip_right = d2_ClipRight;
	saved_clip_left = d2_ClipLeft;
	saved_clip_top = d2_ClipTop;
#endif
	MARKUP_Y = content_top - *(int*) (slot + MARKUP_SCROLL_OFFSET);
#if !defined(REBREW_GOLD)
	saved_clip_bottom = d2_ClipBottom;
#endif
	i = 0;
	MARKUP_X = xr;
	MARKUP_HEIGHT = *(unsigned short*) (MARKUP_BANK + MARKUP_FONT_HEIGHT_OFFSET);
	t = *(char**) (slot + MARKUP_SOURCE_OFFSET);
	MARKUP_RUNS = 0;
	textLen = strlen(t);
	while (i < textLen) {
		if (!*(t + i)) {
			break;
		}
		zwischen = MARKUP_RUNS;
		*(int*) (zwischen * 0x10c + MARKUP_STYLE) = 0;
		for (;;) {
			int chk;
			int d;
			char ch;

			t = *(char**) (slot + MARKUP_SOURCE_OFFSET);
			ch = *(t + i);
			if (ch != '%' && ch != '$') {
				break;
			}
			i += 1;
			if (1 < MARKUP_MB_CUR_MAX) {
				chk = _isctype(*(t + i), 4);
			}
			else {
				chk = *(unsigned char*) (MARKUP_CTYPE + *(t + i) * 2) & 4;
			}
			if (chk) {
				d = *(t + i) - '0';
				i += 1;
			}
			else {
				d = -1;
			}
			p = t + i;
			switch (*(p)) {
			case 'A':
				DRAW_RUN(1, MARKUP_X);
				d = (short) (*(p - 1) - '0');
				span = (d > 0 && d < 9) ? MARKUP_HEIGHT * d : MARKUP_HEIGHT;
				if (extra) {
					span = extra;
					extra = 0;
				}
				MARKUP_X = xr;
				MARKUP_Y += span;
				i += 1;
				MARKUP_COLOR = 0;
				nLine += 1;
				continue;
			case 'N':
				if (*(p - 1) != '$') {
					continue;
				}
				DRAW_RUN(1, MARKUP_X);
				span = MARKUP_HEIGHT * 3 / 2;
				if (extra) {
					span = extra;
					extra = 0;
				}
				MARKUP_COLOR = 0;
			next_line:
				MARKUP_X = xr;
				MARKUP_Y += span;
				i += 1;
				nLine += 1;
				continue;
			case 'Y':
				if (*(p - 1) != '$') {
					continue;
				}
				DRAW_RUN(1, MARKUP_X);
				span = MARKUP_HEIGHT / 2;
				if (extra) {
					span = extra;
					extra = 0;
				}
				goto next_line;
			case 'i':
				if ((p[1] == 'a') || (p[1] == 'n')) {
					img = *(int*) (slot + nImg * 4 + MARKUP_IMAGE_OFFSET);
					inline_text_button_seen = 1;
					if (img == -1) {
						img = MARKUP_BUTTON(
							MARKUP_X - MARKUP_POS(slot, 0x4, 0x4),
							MARKUP_Y - MARKUP_POS(slot, 0x6, 0x8),
							d2_FindResourceByName(MARKUP_IMAGE_NAME),
							MARKUP_IMAGE_TABLE,
							fenster
						);
						if (p[2] == '[') {
#if !defined(REBREW_GOLD)
							char* zp;
							int zn;
#endif

							s = p + 3;
#if defined(REBREW_GOLD)
							memset(bufs.dup, 0, 0x200);
#else
							zn = 0x200;
							zp = bufs.dup;
							/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
							{
								char* fill_dst_ = (char*) (zp);
								int fill_len_ = (int) (zn);

								while (fill_len_-- > 0) {
									*fill_dst_++ = 0;
								}
							}
#else
							/* Block fill: zero (or, for the value variant,
							 * fill with the low byte of eax) the ebx bytes at
							 * edi: bytewise up to a 4-byte boundary, then
							 * dwords, then the tail. Inputs: edi destination,
							 * ebx byte count. Clobbers eax, ebx, ecx and edi;
							 * the compiler saves the ebx and edi it sees used.
							 * Asm because the original likely used an inline
							 * asm fill macro, and no MSVC 6 memset spelling
							 * emits this sequence (docs/handwritten-asm.md). */
							/* clang-format off */
							__asm {
								mov edi, zp          ; edi = destination
								mov ebx, zn          ; ebx = byte count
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
#endif
							e = strchr(s, ']');
							if (!e) {
								sprintf(bufs.scratch, (char*) MARKUP_MISSING_BRACKET);
								continue;
							}
							strncpy(bufs.dup, s, (e - s));
							d2_SetControlText(img, bufs.dup);
							if (!e[1]) {
								p[2] = 0;
							}
							else {
								strncpy(t + i + 2, e + 1, (int) strlen(e + 1) + 1);
							}
						}
						if (p[1] == 'n') {
							MARKUP_ITEM_FIELD(img, flags_1c0, flags_1d0) |= 0x10;
						}
						*(int*) (slot + nImg * 4 + MARKUP_IMAGE_OFFSET) = -1;
						zwischen = MARKUP_ITEMS[img].width;
						*(int*) (slot + nImg * 4 + MARKUP_IMAGE_OFFSET) = img;
						MARKUP_X += zwischen;
						len = MARKUP_ITEMS[img].height;
						extra = len + 7;
					}
					else {
						extra = MARKUP_ITEMS[img].height + 7;
					}
					i += 2;
					nImg += 1;
					continue;
				}
				img = *(int*) (slot + nImg * 4 + MARKUP_IMAGE_OFFSET);
				if (img == -1) {
					i += 2;
					nImg += 1;
					continue;
				}
				zwischen = MARKUP_X;
				len = *(int*) (slot + MARKUP_SCROLL_OFFSET) + MARKUP_Y;
				if (img == MARKUP_SPECIAL_ICON || (MARKUP_ICON_ID == img) || (MARKUP_ICON_ID + 1 == img)) {
					len += 2;
				}
				d = *(short*) (MARKUP_FILE_TABLE + img * 84 + 0x50);
				if (d + MARKUP_X <= yr) {
					e = (char*) zwischen;
				}
				else {
					len += MARKUP_HEIGHT;
					e = (char*) xr;
				}
				if (d > MARKUP_POS(slot, 0x8, 0xc)) {
					i += 1;
#if !defined(REBREW_GOLD)
					nImg += 1;
#endif
					continue;
				}
				if (MARKUP_X > xr) {
					e += 6;
				}
#if defined(REBREW_GOLD)
				img = d2_AddElementToWindow(
					((short) e - *(short*) (slot + MARKUP_SHORT_4)),
					(len - *(short*) (slot + MARKUP_SHORT_8)),
					img,
					fenster
				);
#else
				img = d2_AddElementToWindow(
					(short) (len - *(short*) (slot + MARKUP_SHORT_8)),
					(short) ((short) e - *(short*) (slot + MARKUP_SHORT_4)),
					img,
					fenster
				);
#endif
				if (img == -1) {
#if defined(REBREW_GOLD)
					goto image_done;
#else
					*(int*) (slot + nImg * 4 + MARKUP_IMAGE_OFFSET) = -1;
					MARKUP_X += MARKUP_ITEMS[img].width;
					nImg += 1;
					i += 2;
					continue;
#endif
				}
				if (p[1] == 'c') {
					MARKUP_ITEM_FIELD(img, value_04c, value_05c) = 0;
					MARKUP_ITEM_FIELD(img, value_048, value_058) = 1;
				}
				else if (p[1] == 'i') {
					MARKUP_ITEM_FIELD(img, value_04c, value_05c) = 0;
					MARKUP_ITEM_FIELD(img, value_048, value_058) = 0;
				}
				else if (p[1] == 'b') {
					MARKUP_ITEM_FIELD(img, value_04c, value_05c) = 1;
					MARKUP_ITEM_FIELD(img, value_048, value_058) = 0;
				}
				else if ((p[1] == 't') || (p[1] == 'a') || (p[1] == 'n')) {
					if (p[2] == '[') {
#if !defined(REBREW_GOLD)
						char* zp;
						int zn;
#endif

						s = p + 3;
#if defined(REBREW_GOLD)
						memset(bufs.buf, 0, 0x80);
#else
						zn = 0x80;
						zp = bufs.buf;
						/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
						{
							char* fill_dst_ = (char*) (zp);
							int fill_len_ = (int) (zn);

							while (fill_len_-- > 0) {
								*fill_dst_++ = 0;
							}
						}
#else
						/* Block fill: zero (or, for the value variant, fill
						 * with the low byte of eax) the ebx bytes at edi:
						 * bytewise up to a 4-byte boundary, then dwords, then
						 * the tail. Inputs: edi destination, ebx byte count.
						 * Clobbers eax, ebx, ecx and edi; the compiler saves
						 * the ebx and edi it sees used. Asm because the
						 * original likely used an inline asm fill macro, and
						 * no MSVC 6 memset spelling emits this sequence
						 * (docs/handwritten-asm.md). */
						/* clang-format off */
						__asm {
							mov edi, zp          ; edi = destination
							mov ebx, zn          ; ebx = byte count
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
#endif
						MARKUP_ITEM_FIELD(img, value_04c, value_05c) = 1;
						MARKUP_ITEMS[img].font = MARKUP_POS(slot, 0x27c, 0x28c);
						MARKUP_ITEM_FIELD(img, flags_1c0, flags_1d0) = 3;
						e = strchr(s, ']');
						if (!e) {
							sprintf(bufs.scratch, (char*) MARKUP_MISSING_BRACKET);
							continue;
						}
						strncpy(bufs.buf, s, (e - s));
						d2_SetControlText(img, bufs.buf);
						if (!e[1]) {
							p[2] = 0;
						}
						else {
							strncpy(t + i + 2, e + 1, (int) strlen(e + 1) + 1);
						}
					}
				}
#if defined(REBREW_GOLD)
			image_done:;
#endif
				*(int*) (slot + nImg * 4 + MARKUP_IMAGE_OFFSET) = -1;
				i += 2;
				MARKUP_X += MARKUP_ITEMS[img].width;
				nImg += 1;
				continue;
			case 'C':
				strncpy(t, p + 1, (int) strlen(p + 1) + 1);
#if defined(REBREW_GOLD)
				MARKUP_Y = content_top - *(int*) (slot + MARKUP_SCROLL_OFFSET);
#else
				MARKUP_Y = *(int*) (slot + 0x38) - *(int*) (slot + MARKUP_SCROLL_OFFSET);
#endif
				MARKUP_X = xr;
				i = 0;
				*(int*) (slot + MARKUP_STATE_OFFSET) = 0;
				continue;
			case 'm':
				if (p[1] != 't') {
					s = (char*) nImg;
					i += 1;
					nImg = (int) s;
					if (*(int*) (slot + nImg * 4 + MARKUP_IMAGE_OFFSET) != -1) {
						nImg += 1;
						continue;
					}
					if (MARKUP_X > xr) {
						MARKUP_X += 6;
					}
					img = MARKUP_INPUT_ICON(
						MARKUP_X - MARKUP_POS(slot, 0x4, 0x4),
						MARKUP_Y - MARKUP_POS(slot, 0x6, 0x8),
						0x10,
						MARKUP_HEIGHT,
						0x82,
						fenster
					);
					*(int*) (slot + nImg * 4 + MARKUP_IMAGE_OFFSET) = MARKUP_ITEM_FIELD(img, value_078, value_088);
#if defined(REBREW_GOLD)
					MARKUP_X += *(int*) (MARKUP_ITEMS[img].value_078 * 0x160 + MARKUP_FIELD_WIDTH) + 6;
#else
					MARKUP_X += *(int*) (img * 0x160 + MARKUP_FIELD_WIDTH) + 6;
#endif
					nImg += 1;
					continue;
				}
				i += 2;
				if (*(int*) (slot + nImg * 4 + MARKUP_IMAGE_OFFSET) == -1) {
					nImg += 1;
					continue;
				}
				img = MARKUP_INPUT_ICON(
					MARKUP_X - MARKUP_POS(slot, 0x4, 0x4),
					MARKUP_Y - MARKUP_POS(slot, 0x6, 0x8),
					8,
					MARKUP_HEIGHT,
					0x10,
					fenster
				);
				MARKUP_SKIP_ITEM(img) = 1;
				zwischen = MARKUP_ITEM_FIELD(img, value_078, value_088);
				*(int*) (zwischen * 0x160 + MARKUP_FIELD_ID) = *(int*) (slot + nImg * 4 + MARKUP_IMAGE_OFFSET);
				len = *(int*) (slot + nImg * 4 + MARKUP_NEXT_IMAGE_OFFSET);
				*(int*) (zwischen * 0x160 + MARKUP_FIELD_INDEX) = nImg;
				*(int*) (zwischen * 0x160 + MARKUP_FIELD_LABEL) = len;
				*(int*) (zwischen * 0x160 + MARKUP_FIELD_CURSOR) = *(int*) (slot + MARKUP_SOURCE_OFFSET) + i;
				MARKUP_FIELD_TEXT(zwischen, len);
				*(int*) (slot + nImg * 4 + MARKUP_IMAGE_OFFSET) = -1;
				*(int*) (slot + nImg * 4 + MARKUP_NEXT_IMAGE_OFFSET) = zwischen;
				textLen = strlen(*(char**) (slot + MARKUP_SOURCE_OFFSET));
				*(int*) (zwischen * 0x160 + MARKUP_FIELD_CURSOR) = *(int*) (slot + MARKUP_SOURCE_OFFSET) + i;
				MARKUP_MOVE(MARKUP_X, MARKUP_Y, *(int*) (zwischen * 0x160 + MARKUP_FIELD_CONTROL));
				nImg += 2;
				continue;
			case 'l':
				i += 1;
				img = *(int*) (slot + nImg * 4 + MARKUP_IMAGE_OFFSET);
				if (img == -1) {
					nImg += 1;
					continue;
				}
				img = MARKUP_APPEND(
					(short) ((short) MARKUP_X - *(short*) (slot + MARKUP_SHORT_4)),
					(short) ((short) MARKUP_Y - *(short*) (slot + MARKUP_SHORT_8)),
					img,
					fenster
				);
				MARKUP_SKIP_ITEM(img) = 1;
				MARKUP_ITEM_CURSOR(img) = *(int*) (slot + MARKUP_SOURCE_OFFSET) + i;
				MARKUP_EDIT_TEXT(img, *(int*) (slot + nImg * 4 + MARKUP_IMAGE_OFFSET));
				*(int*) (slot + nImg * 4 + MARKUP_IMAGE_OFFSET) = -1;
				textLen = strlen(*(char**) (slot + MARKUP_SOURCE_OFFSET));
#if !defined(REBREW_GOLD)
				MARKUP_X = xr;
#endif
				nImg += 1;
				continue;
			case 'M':
				strncpy(t + i - 1, p + 1, (int) strlen(t) + 1 - i);
				zwischen = MARKUP_RUNS;
				*(unsigned short*) (zwischen * 0x10c + MARKUP_TEXT) = *(unsigned short*) MARKUP_M;
				*(char*) (zwischen * 0x10c + MARKUP_TEXT_END) = *(char*) MARKUP_M_END;
				MARKUP_RUNS = zwischen + 1;
				MARKUP_RECORD_WIDTH(zwischen * 0x10c + MARKUP_WIDTH) = 0;
				continue;
			case 't':
				if (*(int*) (slot + nImg * 4 + MARKUP_IMAGE_OFFSET) == -1) {
					i += 1;
					nImg += 1;
					continue;
				}
				if (!((*(p - 1) == '%' && d == -1) || (*(p - 2) == '%' && d != -1))) {
					i += 1;
					nImg += 1;
					continue;
				}
				if (MARKUP_X > xr) {
					MARKUP_X += 6;
				}
				img = MARKUP_INPUT_ICON(
					MARKUP_X - MARKUP_POS(slot, 0x4, 0x4),
					MARKUP_Y - MARKUP_POS(slot, 0x6, 0x8),
					0,
					MARKUP_HEIGHT,
					1,
					fenster
				);
				zwischen = MARKUP_ITEM_FIELD(img, value_078, value_088);
				len = *(int*) (slot + nImg * 4 + MARKUP_IMAGE_OFFSET);
				s = (char*) (zwischen * 0x160 + MARKUP_FIELD_TEXT_BUFFER);
				if (len > 0x4800) {
					strcpy(s, (char*) len);
				}
				else {
					strcpy(s, (char*) *(int*) (len * 4 + MARKUP_TEXT_IDS));
				}
				*(int*) (zwischen * 0x160 + MARKUP_FIELD_WIDTH) =
					MARKUP_MEASURE(s, *(int*) (zwischen * 0x160 + MARKUP_FIELD_FONT));
				len = *(int*) (zwischen * 0x160 + MARKUP_FIELD_CONTROL);
				MARKUP_ITEMS[len].width = *(int*) (zwischen * 0x160 + MARKUP_FIELD_WIDTH);
				*(int*) (slot + nImg * 4 + MARKUP_IMAGE_OFFSET) = -1;
				i += 1;
				nImg += 1;
				continue;
			case 'T':
				if (d == -1) {
					d = 1;
				}
				span = MARKUP_MEASURE((char*) MARKUP_TAB_TEXT, MARKUP_POS(slot, 0x27c, 0x28c)) * d;
				span = xr + span + span * 2;
				if (span <= MARKUP_X) {
					i += 1;
					continue;
				}
				MARKUP_X = span;
				if (span > yr) {
					DRAW_RUN(1, span);
					MARKUP_X = xr;
					MARKUP_Y += MARKUP_HEIGHT;
				}
				zwischen = MARKUP_RUNS;
				*(unsigned short*) (zwischen * 0x10c + MARKUP_TEXT) = *(unsigned short*) MARKUP_TAB;
				*(char*) (zwischen * 0x10c + MARKUP_TEXT_END) = *(char*) MARKUP_TAB_END;
				MARKUP_RECORD_WIDTH(zwischen * 0x10c + MARKUP_WIDTH) = span;
				MARKUP_RUNS = zwischen + 1;
				i += 1;
				continue;
			case '>':
				if (d == -1) {
					d = 0;
				}
				DRAW_RUN(1, MARKUP_X);
				span = MARKUP_MEASURE((char*) MARKUP_TAB_TEXT, MARKUP_POS(slot, 0x27c, 0x28c)) * d;
				xr = (MARKUP_POS(slot, 0x4, 0x4) + MARKUP_POS(slot, 0x10, 0x18)) + span * 2;
				MARKUP_X = xr;
				i += 1;
				continue;
			case '<':
				if (d == -1) {
					d = 0;
				}
				DRAW_RUN(1, MARKUP_X);
				span = MARKUP_MEASURE((char*) MARKUP_TAB_TEXT, MARKUP_POS(slot, 0x27c, 0x28c)) * d;
				yr = ((MARKUP_POS(slot, 0x4, 0x4) - MARKUP_POS(slot, 0x12, 0x1c)) - span * 2) +
					 MARKUP_POS(slot, 0x8, 0xc);
				i += 1;
				continue;
			case '[':
				zwischen = MARKUP_RUNS;
				span = zwischen * 0x10c;
				*(unsigned short*) (span + MARKUP_TEXT) = *(unsigned short*) MARKUP_OPEN;
				tailCh = *(char*) MARKUP_OPEN_END;
			colon_run:
				*(char*) (span + MARKUP_TEXT_END) = tailCh;
#if defined(REBREW_GOLD)
				zwischen += 1;
				MARKUP_RECORD_WIDTH(span + MARKUP_WIDTH) = 0;
#else
				len = (d2_CurrentFont - MARKUP_DEFAULT_FONT) + d2_HeadlineGoldBigResourceId * 2;
				zwischen += 1;
				len = len * 21;
				MARKUP_RECORD_WIDTH(span + MARKUP_WIDTH) = *(short*) (MARKUP_FILE_TABLE + len * 4 + 0x50);
#endif
				i += 1;
				MARKUP_RUNS = zwischen;
				continue;
			case ']':
				zwischen = MARKUP_RUNS;
				span = zwischen * 0x10c;
				*(unsigned short*) (span + MARKUP_TEXT) = *(unsigned short*) MARKUP_CLOSE;
				tailCh = *(char*) MARKUP_CLOSE_END;
				goto colon_run;
			case 'Z':
				color = 0x100;
				i += 1;
				continue;
			case 'R':
				DRAW_RUN(1, MARKUP_X);
				color = 0x40;
				i += 1;
				continue;
			case 'B':
				color = 0x80;
				i += 1;
				continue;
			case 'L':
				color = 0;
				MARKUP_X = xr;
				i += 1;
				continue;
			case 'F':
				if (p[1] != 'F') {
					MARKUP_FONT(MARKUP_DEFAULT_FONT + d);
					i += 1;
					continue;
				}
				pal[0][0] = 0xdc;
				pal[1][1] = 0xdc;
				pal[2][2] = 0xdc;
				pal[3][0] = 0xff;
				pal[3][1] = 0xff;
				pal[4][0] = 0xff;
				pal[5][0] = 0xff;
				pal[5][1] = 0xff;
				pal[5][2] = 0xff;
				pal[7][1] = 0xff;
				pal[2][0] = 0x60;
				pal[2][1] = 0x60;
				pal[8][1] = 3;
				pal[8][2] = 3;
				pal[0][1] = 0;
				pal[0][2] = 0;
				pal[1][0] = 0;
				pal[1][2] = 0;
				pal[3][2] = 0;
				pal[4][1] = 0;
				pal[4][2] = 0xa8;
				pal[6][0] = 0xa8;
				pal[6][1] = 0xa8;
				pal[6][2] = 0xa8;
				pal[7][0] = 0;
				pal[7][2] = 0xc4;
				pal[8][0] = 0x96;
				if (d == 9) {
					MARKUP_COLOR &= ~0x40;
					i += 2;
					continue;
				}
				MARKUP_COLOR |= 0x40;
				tail[0] = pal[d][0];
				tail[1] = pal[d][1];
				tail[2] = pal[d][2];
#if !defined(REBREW_GOLD)
				*(char*) (&span - 2) = tail[0];
				*(char*) (&span - 3) = tail[1];
				*(char*) (&span - 4) = tail[2];
#endif
				i += 2;
				continue;
			case '%':
				skip_percent_delimiter = 1;
				continue;
			default:
				sprintf(bufs.scratch, (char*) MARKUP_UNKNOWN_COMMAND, *(p - 1));
				continue;
			}
		}
		t = *(char**) (slot + MARKUP_SOURCE_OFFSET);
		if (!*(t + i)) {
			break;
		}
		if (*(t + i) == ' ') {
			while (*(t + i + 1) == ' ') {
				i += 1;
			}
			i += 1;
		}
		s = t + i;
		e = strchr(s, ' ');
		if (!e) {
			e = t + textLen;
		}
		if (!skip_percent_delimiter) {
			p = strchr(s, '%');
			if ((p) && (p <= e) && (p[1] != '%')) {
				e = p;
			}
		}
		skip_percent_delimiter = 0;
		p = strchr(s, '$');
		if ((p) && (p < e)) {
			e = p;
		}
		len = (e - s);
#if defined(REBREW_GOLD)
		wordLen = len;
#endif
		if (len) {
			memset(bufs.arg, 0, 0x100);
			if (len >= 0) {
				memcpy(bufs.arg, s, len);
				bufs.arg[len] = 0;
			}
			span = MARKUP_MEASURE(bufs.arg, MARKUP_POS(slot, 0x27c, 0x28c));
			if (span + MARKUP_X > yr) {
				if (!(*(int*) (slot + MARKUP_FLAGS_OFFSET) & 0x2000)) {
					zwischen = 0;
#if !defined(REBREW_GOLD)
					MARKUP_RUNS = MARKUP_RUNS;
#endif
					strcpy(bufs.err, bufs.arg);
					strcpy(bufs.cmd, bufs.arg);
					len = strlen(bufs.arg);
					if (len >= 0) {
						e = (char*) (bufs.err - len - bufs.arg);
						for (;;) {
							p = &bufs.arg[len];
							if ((*p != '~') && (*p != '-')) {
								len -= 1;
								e += 1;
								if (len >= 0) {
									continue;
								}
								break;
							}
							strcpy(e + (int) p, p);
							zwischen = (*p == '-');
							*p = '-';
							p[1] = 0;
							if (MARKUP_MEASURE(bufs.arg, MARKUP_POS(slot, 0x27c, 0x28c)) + MARKUP_X <= yr) {
								break;
							}
							len -= 1;
							e += 1;
							if (len < 0) {
								break;
							}
						}
					}
					if (len > 0) {
						len += zwischen;
						MARKUP_TOKEN_LENGTH = strlen(bufs.arg);
						strcpy((char*) (MARKUP_RUNS * 0x10c + MARKUP_TEXT), bufs.arg);
						span = MARKUP_MEASURE(bufs.arg, MARKUP_POS(slot, 0x27c, 0x28c));
						MARKUP_RECORD_WIDTH(MARKUP_RUNS * 0x10c + MARKUP_WIDTH) = span;
						i += zwischen + MARKUP_TOKEN_LENGTH - 1;
						MARKUP_RUNS += 1;
					}
					else {
						strcpy(bufs.arg, bufs.cmd);
					}
					DRAW_RUN(0, MARKUP_X);
#if defined(REBREW_GOLD)
					MARKUP_X = xr;
#endif
					MARKUP_Y += MARKUP_HEIGHT;
					*(int*) (slot + MARKUP_LINES_OFFSET + (*(int*) (slot + MARKUP_LINE_START_OFFSET) + nLine) * 4) = i;
					nLine += 1;
					if (len > 0) {
						strcpy(bufs.arg, &bufs.cmd[len]);
						MARKUP_TOKEN_LENGTH = strlen(bufs.arg);
						span = MARKUP_MEASURE(bufs.arg, MARKUP_POS(slot, 0x27c, 0x28c));
					}
				}
				else if (MARKUP_SCREEN_WIDTH > span + MARKUP_X) {
					MARKUP_RESIZE(
						(short) ((short) span + *(short*) (slot + MARKUP_SHORT_C)),
						*(short*) (slot + MARKUP_SHORT_10),
						fenster
					);
				}
				else {
					MARKUP_RESIZE(
						(short) ((short) MARKUP_SCREEN_WIDTH - *(short*) (slot + MARKUP_SHORT_4)),
						*(short*) (slot + MARKUP_SHORT_10),
						fenster
					);
					DRAW_RUN(0, MARKUP_WRAP_X(span));
#if defined(REBREW_GOLD)
					MARKUP_X = xr;
#endif
					MARKUP_Y += MARKUP_HEIGHT;
					*(int*) (slot + MARKUP_LINES_OFFSET + (*(int*) (slot + MARKUP_LINE_START_OFFSET) + nLine) * 4) = i;
					nLine += 1;
				}
			}
			zwischen = (int) (short) *(int*) (slot + MARKUP_FLAGS_OFFSET) & 8;
			*(int*) (slot + MARKUP_LINE_END_OFFSET) = *(int*) (slot + MARKUP_LINE_START_OFFSET) + nLine;
			zwischen >>= 3;
#if !defined(REBREW_GOLD)
			if (*(int*) (slot + MARKUP_FLAGS_OFFSET) & 0x20) {
				zwischen += 2;
			}
#endif
#if defined(REBREW_GOLD)
			childIndex = zwischen;
#endif
			while (MARKUP_CHILD_INDEX < MARKUP_COUNT(slot)) {
				e = (char*) (*(int*) (slot + MARKUP_CHILDREN_OFFSET) + MARKUP_CHILD_INDEX * 4);
				img = *(int*) (e);
				p = (char*) &MARKUP_ITEMS[img];
				while (!*(int*) (p + MARKUP_SKIP_OFFSET)) {
					if (span + MARKUP_X <= MARKUP_COORD(p, 0x10, 0x10)) {
						break;
					}
					if (MARKUP_X >= MARKUP_COORD(p, 0x10, 0x10) + MARKUP_COORD(p, 0x14, 0x18)) {
						break;
					}
					if (MARKUP_Y + MARKUP_HEIGHT <= MARKUP_COORD(p, 0x12, 0x14)) {
						break;
					}
					if (MARKUP_Y >= MARKUP_COORD(p, 0x12, 0x14) + MARKUP_COORD(p, 0x16, 0x1c)) {
						break;
					}
					zwischen = MARKUP_COORD(p, 0x10, 0x10) + MARKUP_COORD(p, 0x14, 0x18);
					MARKUP_X = zwischen + 6;
					if (span + MARKUP_X > yr) {
						DRAW_RUN(0, MARKUP_X);
						MARKUP_Y += MARKUP_HEIGHT;
						*(int*) (slot + MARKUP_LINES_OFFSET + (*(int*) (slot + MARKUP_LINE_START_OFFSET) + nLine) * 4) =
							i;
						nLine += 1;
						MARKUP_X = xr;
					}
				}
				MARKUP_CHILD_INDEX++;
			}
#if !defined(REBREW_GOLD)
			span = MARKUP_HEIGHT;
			len = MARKUP_COUNT(slot);
#endif
			if ((MARKUP_GAP - MARKUP_POS(slot, 0x4, 0x4)) + span + MARKUP_X > maxW) {
				maxW = (MARKUP_GAP - MARKUP_POS(slot, 0x4, 0x4)) + span + MARKUP_X;
			}
			if (MARKUP_ADVANCE_TOKEN) {
				MARKUP_X += MARKUP_GAP + span;
			}
			strcpy((char*) (MARKUP_RUNS * 0x10c + MARKUP_TEXT), bufs.arg);
			MARKUP_RECORD_WIDTH(MARKUP_RUNS * 0x10c + MARKUP_WIDTH) = span;
			*(int*) (MARKUP_RUNS * 0x10c + MARKUP_STYLE) = MARKUP_COLOR;
			*(unsigned short*) (MARKUP_RUNS * 0x10c + MARKUP_RGB) = *(unsigned short*) (tail);
			*(char*) (MARKUP_RUNS * 0x10c + MARKUP_BLUE) = tail[2];
			MARKUP_RUNS += 1;
			i += MARKUP_ADVANCE_TOKEN;
			if (MARKUP_RUNS > 0x20) {
				MARKUP_RUNS = 0;
			}
		}
	}
	DRAW_RUN(1, MARKUP_X);
	MARKUP_Y += MARKUP_HEIGHT;
	if (*(int*) (slot + MARKUP_FLAGS_OFFSET) & 0x4000) {
		if (((MARKUP_HEIGHT - 8) + MARKUP_Y) > MARKUP_SCREEN_HEIGHT) {
			zwischen = *(int*) (slot + MARKUP_CONTROL_ID_OFFSET);
			p = *(char**) &MARKUP_ITEMS[zwischen].parent;
			if (p) {
				zwischen = *(int*) (p + MARKUP_CONTROL_ID_OFFSET);
				len = ((MARKUP_COORD(p, 6, 8) - MARKUP_HEIGHT) - MARKUP_Y) + 8 + MARKUP_SCREEN_HEIGHT;
				span = MARKUP_COORD(p, 4, 4);
			}
			else {
				len = ((MARKUP_SCREEN_HEIGHT - MARKUP_HEIGHT) - MARKUP_Y) + MARKUP_POS(slot, 0x6, 0x8) - 8;
				span = MARKUP_POS(slot, 0x4, 0x4);
			}
			MARKUP_MOVE(span, len, zwischen);
		}
		MARKUP_RESIZE(
			*(short*) (slot + MARKUP_SHORT_C),
			(short) ((MARKUP_HEIGHT - *(short*) (slot + MARKUP_SHORT_8)) + MARKUP_Y),
			fenster
		);
	}
	zwischen = MARKUP_Y - MARKUP_POS(slot, 0x6, 0x8);
	if (*(int*) (slot + MARKUP_FLAGS_OFFSET) & 0x2000) {
		MARKUP_RESIZE((short) maxW, *(short*) (slot + MARKUP_SHORT_10), fenster);
	}
	if (zwischen > *(int*) (slot + MARKUP_LIMIT_OFFSET)) {
		*(int*) (slot + MARKUP_LIMIT_OFFSET) = zwischen;
	}
#if defined(REBREW_GOLD)
	d2_SetClipRect(saved_clip_left, saved_clip_top, saved_clip_right, saved_clip_bottom);
	if (*(char*) (slot + MARKUP_FLAGS_OFFSET) & 0x20) {
		zwischen = ((content_bottom - content_top) - 0x10) / *(int*) (slot + MARKUP_LIMIT_OFFSET) + content_top;
		if (!MARKUP_SKIP_DRAW) {
			MARKUP_DECORATION(yr + 1, zwischen, run_arg);
		}
	}
#else
	d2_SetClipRect(saved_clip_left, saved_clip_top, saved_clip_right, saved_clip_bottom);
	if ((*(char*) (slot + MARKUP_FLAGS_OFFSET) & 0x20) && !MARKUP_SKIP_DRAW) {
		zwischen = ((content_bottom - content_top) - 0x10) / *(int*) (slot + MARKUP_LIMIT_OFFSET) + content_top;
		span = d2_GetResourceData(d2_WinIconsResourceId, 5);
		d2_DrawSpriteFromSet(yr + 1, zwischen, run_arg, span);
	}
#endif
	if ((*(int*) (slot + MARKUP_SEEN_COUNT_OFFSET) != MARKUP_COUNT(slot)) && inline_text_button_seen) {
		MARKUP_EQUALIZE(fenster);
		*(int*) (slot + MARKUP_SEEN_COUNT_OFFSET) = MARKUP_COUNT(slot);
	}
}
