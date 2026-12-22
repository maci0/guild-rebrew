#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/client_data.h"
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_window.h"
#define DRAW_WINDOW_AT(i) ((char*) &((GOLD_GUI_WINDOW*) d2_Windows)[i])
#else
#define DRAW_WINDOW_AT(i) ((char*) &d2_Windows[i])
#endif
extern int d2_SuppressTextOutput;
extern char* d2_Controls;
extern char* d2_FileObjTable;
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

extern int d2_WinBorderResourceId;
extern int d2_WinBorderPergaResourceId;

void d2_RenderMarkupText(int, int);
void d2_UpdateWindowScroll(int);
void d2_RenderFormRecord(void*, int);
void d2_SetElementEnabledVisibility(int, int);
void d2_SetControlTextByIndex(int, char*);
void d2_SetClipRect(int, int, int, int);
void d2_DrawShapeFrame(int, int, int, int, int);
int d2_GetResourceData(int);
char* itoa(int, char*, int);
/* ADDRESS: GOLD 0x00471a80 */
void d2_DrawWindow(int windowIndex, int destinationSurface)
{
	char* b;
	char* sw;
	int saved;
	int rec;
	int id;
	int i;
	int surf;
	int horiz;
	int h;
	int step;
	int count;
	int cornerHeight;
	char buf[32];

	b = DRAW_WINDOW_AT(windowIndex);
	if (!*(int*) (b + 0x280)) {
		return;
	}
	saved = d2_SuppressTextOutput;
	i = 0;
	d2_SuppressTextOutput = 1;
	if (*(short*) (b + 0x1c) > 0) {
		do {
			id = ((int*) *(int*) (b + 0x18))[i];
			if (*(int*) (d2_Controls + id * 0x2ec + 0x18) == 0x40) {
				rec = *(int*) (d2_Controls + id * 0x2ec + 0x78);
				if (*(int*) (DRAW_WINDOW_AT(rec) + 0xc) & 0x4000) {
					d2_RenderMarkupText(0, rec);
				}
			}
			i++;
		} while (i < *(short*) (b + 0x1c));
	}
	if (*(int*) (b + 0xc) & 0x4000) {
		d2_RenderMarkupText(0, windowIndex);
	}

	rec = *(int*) (b + 0x264);
	d2_SuppressTextOutput = saved;
	if (rec) {
		if (rec % 8 == 0) {
			*(unsigned char*) (b + 0x260) = 8;
		}
		else if (rec % 6 == 0) {
			*(unsigned char*) (b + 0x260) = 6;
		}
		else if (rec % 4 == 0) {
			*(unsigned char*) (b + 0x260) = 4;
		}
		else if (rec % 2 == 0) {
			*(unsigned char*) (b + 0x260) = 2;
		}
	}

	if (*(int*) (b + 0x3a8) != -1 || *(int*) (b + 0x3ac) != -1) {
		rec = *(int*) (b + 0x3ac);
		sw = DRAW_WINDOW_AT(*(int*) (d2_Controls + rec * 0x2ec + 0x1e0));
		if (rec != -1) {
			if (*(int*) (sw + 0x244) < *(int*) (sw + 0x264) + *(short*) (sw + 0xa)) {
				d2_SetElementEnabledVisibility(*(int*) (b + 0x3ac), 0);
			}
			else {
				d2_SetElementEnabledVisibility(*(int*) (b + 0x3ac), 1);
			}
			if (*(int*) (sw + 0x250) + *(int*) (sw + 0x248) + *(short*) (sw + 0xa) < *(int*) (sw + 0x244)) {
				d2_SetElementEnabledVisibility(*(int*) (b + 0x3ac), 1);
			}
			else {
				d2_SetElementEnabledVisibility(*(int*) (b + 0x3ac), 0);
			}
		}
		if (*(int*) (b + 0x3a8) != -1) {
			if (*(int*) (sw + 0x248) == 0) {
				d2_SetElementEnabledVisibility(*(int*) (b + 0x3a8), 0);
			}
			else {
				d2_SetElementEnabledVisibility(*(int*) (b + 0x3a8), 1);
			}
		}
		if (*(int*) (b + 0x3b0) != -1) {
			itoa((int) ((float) *(int*) (sw + 0x244) / (float) *(int*) (sw + 0x264) + 0.5f), buf, 10);
			d2_SetControlTextByIndex(*(int*) (b + 0x3b0), buf);
		}
	}

	d2_UpdateWindowScroll(windowIndex);
	if (!d2_SuppressTextOutput) {
		d2_RenderFormRecord(b, destinationSurface);
	}
	if (*(int*) (b + 0xc) & 0x10) {
		d2_RenderMarkupText(destinationSurface, windowIndex);
	}
	d2_SetClipRect(
		*(short*) (b + 4),
		*(short*) (b + 6),
		*(short*) (b + 4) + *(short*) (b + 8),
		*(short*) (b + 6) + *(short*) (b + 0xa)
	);

	if ((*(int*) (b + 0xc) & 4) && !d2_SuppressTextOutput) {
		surf = d2_GetResourceData(*(int*) (b + 0x278));
		if (*(int*) (b + 0x278) != d2_WinBorderResourceId &&
		    *(int*) (b + 0x278) != d2_WinBorderPergaResourceId) {
			horiz = *(short*) (d2_FileObjTable + 0x50 + *(int*) (b + 0x278) * 0x54);
			cornerHeight = *(short*) (d2_FileObjTable + 0x52 + *(int*) (b + 0x278) * 0x54);

			d2_SetClipRect(
				*(short*) (b + 4),
				*(short*) (b + 6),
				*(short*) (b + 4) + *(short*) (b + 8) - horiz,
				*(short*) (b + 6) + *(short*) (b + 0xa)
			);

			h = *(short*) (d2_FileObjTable + 0x1a2 + *(int*) (b + 0x278) * 0x54);
			step = *(short*) (d2_FileObjTable + 0x1a0 + *(int*) (b + 0x278) * 0x54);
			count = (int) ((float) ((*(short*) (b + 8) - horiz * 2) / step) + 1.5f);
			for (i = 0; i < count; i++) {
				d2_DrawShapeFrame(
					*(short*) (b + 4) + i * step + horiz,
					*(short*) (b + 6),
					destinationSurface,
					surf,
					4
				);
				d2_DrawShapeFrame(
					*(short*) (b + 4) + i * step + horiz,
					*(short*) (b + 6) + *(short*) (b + 0xa) - h,
					destinationSurface,
					surf,
					5
				);
			}

			step = *(short*) (d2_FileObjTable + 0x29c + *(int*) (b + 0x278) * 0x54);
			h = *(short*) (d2_FileObjTable + 0x29e + *(int*) (b + 0x278) * 0x54);
			d2_SetClipRect(
				*(short*) (b + 4),
				*(short*) (b + 6),
				*(short*) (b + 4) + *(short*) (b + 8),
				*(short*) (b + 6) + *(short*) (b + 0xa) - cornerHeight
			);

			count = (int) ((float) ((*(short*) (b + 0xa) - cornerHeight * 2) / h) + 1.5f);
			for (i = 0; i < count; i++) {
				d2_DrawShapeFrame(
					*(short*) (b + 4),
					*(short*) (b + 6) + i * h + cornerHeight,
					destinationSurface,
					surf,
					6
				);
				d2_DrawShapeFrame(
					*(short*) (b + 4) + *(short*) (b + 8) - step,
					*(short*) (b + 6) + i * h + cornerHeight,
					destinationSurface,
					surf,
					7
				);
			}

			d2_SetClipRect(
				*(short*) (b + 4),
				*(short*) (b + 6),
				*(short*) (b + 4) + *(short*) (b + 8),
				*(short*) (b + 6) + *(short*) (b + 0xa)
			);

			if (*(int*) (b + 0x3bc) == -1) {
				d2_DrawShapeFrame(
					*(short*) (b + 4),
					*(short*) (b + 6),
					destinationSurface,
					surf,
					0
				);
			}
			d2_DrawShapeFrame(
				*(short*) (b + 4) + *(short*) (b + 8) - horiz,
				*(short*) (b + 6),
				destinationSurface,
				surf,
				1
			);
			d2_DrawShapeFrame(
				*(short*) (b + 4),
				*(short*) (b + 6) + *(short*) (b + 0xa) - cornerHeight,
				destinationSurface,
				surf,
				2
			);
			d2_DrawShapeFrame(
				*(short*) (b + 4) + *(short*) (b + 8) - horiz,
				*(short*) (b + 6) + *(short*) (b + 0xa) - cornerHeight,
				destinationSurface,
				surf,
				3
			);
		}
		else {
			if (*(int*) (b + 0x3bc) == -1) {
				d2_DrawShapeFrame(
					*(short*) (b + 4),
					*(short*) (b + 6),
					destinationSurface,
					surf,
					0
				);
			}
			d2_DrawShapeFrame(
				*(short*) (b + 4) + *(short*) (b + 8) - 8,
				*(short*) (b + 6),
				destinationSurface,
				surf,
				1
			);
			d2_DrawShapeFrame(
				*(short*) (b + 4),
				*(short*) (b + 6) + *(short*) (b + 0xa) - 8,
				destinationSurface,
				surf,
				2
			);
			d2_DrawShapeFrame(
				*(short*) (b + 4) + *(short*) (b + 8) - 8,
				*(short*) (b + 6) + *(short*) (b + 0xa) - 8,
				destinationSurface,
				surf,
				3
			);

			count = (*(short*) (b + 8) - 0x10) >> 3;
			i = 0;
			if (count > 0) {
				do {
					d2_DrawShapeFrame(
						*(short*) (b + 4) + i * 8 + 8,
						*(short*) (b + 6),
						destinationSurface,
						surf,
						5
					);
					d2_DrawShapeFrame(
						*(short*) (b + 4) + i * 8 + 8,
						*(short*) (b + 6) + *(short*) (b + 0xa) - 8,
						destinationSurface,
						surf,
						8
					);
					i++;
				} while (i < count);
			}
			count = (*(short*) (b + 0xa) - 0x10) >> 3;
			i = 0;
			if (count > 0) {
				do {
					d2_DrawShapeFrame(
						*(short*) (b + 4),
						*(short*) (b + 6) + i * 8 + 8,
						destinationSurface,
						surf,
						0xb
					);
					d2_DrawShapeFrame(
						*(short*) (b + 4) + *(short*) (b + 8) - 8,
						*(short*) (b + 6) + i * 8 + 8,
						destinationSurface,
						surf,
						0xd
					);
					i++;
				} while (i < count);
			}
			if (*(int*) (b + 0xc) & 0x8000) {
				d2_DrawShapeFrame(
					*(short*) (b + 4) - 2,
					*(short*) (b + 6) - 2,
					destinationSurface,
					surf,
					0x10
				);
				d2_DrawShapeFrame(
					*(short*) (b + 4) + *(short*) (b + 8) - 6,
					*(short*) (b + 6) - 2,
					destinationSurface,
					surf,
					0x10
				);
				d2_DrawShapeFrame(
					*(short*) (b + 4) - 2,
					*(short*) (b + 6) + *(short*) (b + 0xa) - 6,
					destinationSurface,
					surf,
					0x10
				);
				d2_DrawShapeFrame(
					*(short*) (b + 4) + *(short*) (b + 8) - 6,
					*(short*) (b + 6) + *(short*) (b + 0xa) - 6,
					destinationSurface,
					surf,
					0x10
				);
			}
		}
	}

	if (*(int*) (b + 0x270)) {
		*(int*) (b + 0x270) = *(int*) (b + 0x270) - 1;
	}
	d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
}
#else
#include "Develop/DieGildeAddOn/game/client_data.h"
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_window.h"
#define DRAW_WINDOW_AT(i) ((char*) &((GOLD_GUI_WINDOW*) d2_Windows)[i])
#define DRAW_WINDOW_COUNT(p) (((GOLD_GUI_WINDOW*) (p))->count)
#define DRAW_WINDOW_ACTIVE 0x280
#define DRAW_WINDOW_HOLD 0x270
#define DRAW_WINDOW_CHILDREN 0x18
#define DRAW_WINDOW_FLAGS(p) (((GOLD_GUI_WINDOW*) (p))->window_flags)
#define DRAW_CONTROL_STRIDE 0x2ec
#define DRAW_CONTROL_KIND 0x18
#define DRAW_CONTROL_WINDOW 0x78
#else
#define DRAW_WINDOW_AT(i) ((char*) &d2_Windows[i])
#define DRAW_WINDOW_COUNT(p) (*(int*) ((p) + 0x2c))
#define DRAW_WINDOW_ACTIVE 0x290
#define DRAW_WINDOW_HOLD 0x280
#define DRAW_WINDOW_CHILDREN 0x28
#define DRAW_WINDOW_FLAGS(p) (*(unsigned int*) ((p) + 0x14))
#define DRAW_CONTROL_STRIDE 0x2f4
#define DRAW_CONTROL_KIND 0x20
#define DRAW_CONTROL_WINDOW 0x88
#endif
#define DRAW_WINDOW_BORDER_RESOURCE 0x288
#define DRAW_WINDOW_SCENE_RESOURCE 0x3a0
#define DRAW_WINDOW_SCROLL_UP_BUTTON 0x3b8
#define DRAW_WINDOW_SCROLL_DOWN_BUTTON 0x3bc
#define DRAW_WINDOW_LABEL_CONTROL 0x3c0
extern int d2_SuppressTextOutput;
extern char* d2_Controls;
extern char* d2_FileObjTable;
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

extern int d2_WinBorderResourceId;
extern int d2_WinBorderPergaResourceId;

void d2_RenderMarkupText(int, int);
void d2_UpdateWindowScroll(int);
void d2_DrawWindowBackground(int, int);
void d2_SetElementEnabled(int, int);
void d2_SetLabelText(int, char*);
void d2_FlushQueuedQuads(int, int, int);
void d2_SetClipRect(int, int, int, int);
void d2_DrawSpriteFromSet(int, int, int, int, int);
int d2_GetResourceData(int);
char* itoa(int, char*, int);

/* Draw one window slot: sync the item states, size the frame, then blit the
 * border and the hatch pattern for the selected building. */
/* ADDRESS: GOLDTL 0x0046dff0 */
/* ADDRESS: GOLDDETL 0x00461670 */
/* ADDRESS: GOLDDE 0x00471a90 */
void d2_DrawWindow(int windowIndex, int destinationSurface)
{
	char* b;
	char* sw;
	int saved;
	int n;
	int i;
	int id;
	int rec;
	int h;
	int vert;
	int cornerHeight;
	int horiz;
	int step;
	int off;
	int surf;
	char buf[32];

	b = DRAW_WINDOW_AT(windowIndex);
	if (!*(int*) (b + DRAW_WINDOW_ACTIVE)) {
		return;
	}
	saved = d2_SuppressTextOutput;
	d2_SuppressTextOutput = 1;
	n = DRAW_WINDOW_COUNT(b);
	i = 0;
	if (n > 0) {
		do {
			id = *(int*) (*(int*) (b + DRAW_WINDOW_CHILDREN) + i * 4);
			if (*(int*) (d2_Controls + DRAW_CONTROL_KIND + id * DRAW_CONTROL_STRIDE) == 0x40) {
				rec = *(int*) (d2_Controls + id * DRAW_CONTROL_STRIDE + DRAW_CONTROL_WINDOW);
				if (DRAW_WINDOW_FLAGS(DRAW_WINDOW_AT(rec)) & 0x4000) {
					d2_RenderMarkupText(0, rec);
				}
			}
			i++;
		} while (i < DRAW_WINDOW_COUNT(b));
	}
	if (DRAW_WINDOW_FLAGS(b) & 0x4000) {
		d2_RenderMarkupText(0, windowIndex);
	}
	rec = *(int*) (b + 0x274);
	d2_SuppressTextOutput = saved;
	if (rec) {
		if (rec % 8 == 0) {
			b[0x270] = 8;
		}
		else if (rec % 6 == 0) {
			b[0x270] = 6;
		}
		else if (rec % 4 == 0) {
			b[0x270] = 4;
		}
		else if (rec % 2 == 0) {
			b[0x270] = 2;
		}
	}

	if (*(int*) (b + DRAW_WINDOW_SCROLL_UP_BUTTON) != -1 || *(int*) (b + DRAW_WINDOW_SCROLL_DOWN_BUTTON) != -1) {
		rec = *(int*) (b + DRAW_WINDOW_SCROLL_DOWN_BUTTON);
		sw = DRAW_WINDOW_AT(*(int*) (d2_Controls + 0x1f0 + rec * DRAW_CONTROL_STRIDE));
		if (rec != -1) {
			if (*(int*) (sw + 0x254) < *(int*) (sw + 0x274) + *(int*) (sw + 0x10)) {
				d2_SetElementEnabled(rec, 0);
			}
			else {
				d2_SetElementEnabled(rec, 1);
			}
			if (*(int*) (sw + 0x260) + *(int*) (sw + 0x258) + *(int*) (sw + 0x10) < *(int*) (sw + 0x254)) {
				d2_SetElementEnabled(*(int*) (b + DRAW_WINDOW_SCROLL_DOWN_BUTTON), 1);
			}
			else {
				d2_SetElementEnabled(*(int*) (b + DRAW_WINDOW_SCROLL_DOWN_BUTTON), 0);
			}
		}
		if (*(int*) (b + DRAW_WINDOW_SCROLL_UP_BUTTON) != -1) {
			if (*(int*) (sw + 0x258) == 0) {
				d2_SetElementEnabled(*(int*) (b + DRAW_WINDOW_SCROLL_UP_BUTTON), 0);
			}
			else {
				d2_SetElementEnabled(*(int*) (b + DRAW_WINDOW_SCROLL_UP_BUTTON), 1);
			}
		}
		if (*(int*) (b + DRAW_WINDOW_LABEL_CONTROL) != -1) {
			itoa(((float) *(int*) (sw + 0x254) / (float) *(int*) (sw + 0x274) + 0.5f), buf, 10);
			d2_SetLabelText(*(unsigned int*) (b + DRAW_WINDOW_LABEL_CONTROL), buf);
		}
	}
	d2_UpdateWindowScroll(windowIndex);
	vert = destinationSurface;
	if (!d2_SuppressTextOutput) {
		if ((*(unsigned char*) (b + 0x14) & 1) || *(int*) (b + DRAW_WINDOW_SCENE_RESOURCE)) {
			d2_FlushQueuedQuads(0, 0, 0);
		}
		d2_DrawWindowBackground((int) b, vert);
	}
	if (*(unsigned char*) (b + 0x14) & 0x10) {
		d2_RenderMarkupText(vert, windowIndex);
	}
	d2_SetClipRect(
		*(int*) (b + 4),
		*(int*) (b + 8),
		*(int*) (b + 0xc) + *(int*) (b + 4),
		*(int*) (b + 0x10) + *(int*) (b + 8)
	);
	if ((*(unsigned char*) (b + 0x14) & 4) && !d2_SuppressTextOutput) {
		surf = d2_GetResourceData(*(unsigned int*) (b + DRAW_WINDOW_BORDER_RESOURCE));
		rec = *(int*) (b + DRAW_WINDOW_BORDER_RESOURCE);
		if (rec != d2_WinBorderResourceId && rec != d2_WinBorderPergaResourceId) {
			horiz = *(short*) (d2_FileObjTable + 0x50 + rec * 0x54);
			cornerHeight = *(short*) (d2_FileObjTable + 0x52 + rec * 0x54);
			d2_DrawSpriteFromSet(*(int*) (b + 4), *(int*) (b + 8), destinationSurface, surf, 0);
			d2_DrawSpriteFromSet(
				*(int*) (b + 4) - horiz + *(int*) (b + 0xc),
				*(int*) (b + 8),
				destinationSurface,
				surf,
				1
			);
			d2_DrawSpriteFromSet(
				*(int*) (b + 4),
				*(int*) (b + 8) - cornerHeight + *(int*) (b + 0x10),
				destinationSurface,
				surf,
				2
			);
			d2_DrawSpriteFromSet(
				*(int*) (b + 4) - horiz + *(int*) (b + 0xc),
				*(int*) (b + 8) - cornerHeight + *(int*) (b + 0x10),
				destinationSurface,
				surf,
				3
			);
			step = *(short*) (d2_FileObjTable + 0x1a0 + *(int*) (b + DRAW_WINDOW_BORDER_RESOURCE) * 0x54);
			h = *(short*) (d2_FileObjTable + 0x1a2 + *(int*) (b + DRAW_WINDOW_BORDER_RESOURCE) * 0x54);
			saved = (*(int*) (b + 0xc) - horiz * 2) / step;
			i = 0;
			if (i < saved) {
				off = 0;
				do {
					d2_DrawSpriteFromSet(
						*(int*) (b + 4) + off + horiz,
						*(int*) (b + 8) + 10,
						destinationSurface,
						surf,
						i % 4 + 4
					);
					d2_DrawSpriteFromSet(
						*(int*) (b + 4) + off + horiz,
						(*(int*) (b + 8) - h) - 0xb + *(int*) (b + 0x10),
						destinationSurface,
						surf,
						i % 4 + 4
					);
					off += step;
					i++;
				} while (i < saved);
			}
			step = *(short*) (d2_FileObjTable + 0x398 + *(int*) (b + DRAW_WINDOW_BORDER_RESOURCE) * 0x54);
			vert = *(short*) (d2_FileObjTable + 0x39a + *(int*) (b + DRAW_WINDOW_BORDER_RESOURCE) * 0x54);
			saved = (*(int*) (b + 0x10) - cornerHeight * 2) / vert;
			i = 0;
			if (saved > 0) {
				do {
					if (i == 0) {
						d2_DrawSpriteFromSet(
							*(int*) (b + 4) + 10,
							*(int*) (b + 8) + cornerHeight,
							destinationSurface,
							surf,
							8
						);
						d2_DrawSpriteFromSet(
							(*(int*) (b + 4) - step) - 10 + *(int*) (b + 0xc),
							*(int*) (b + 8) + cornerHeight,
							destinationSurface,
							surf,
							8
						);
					}
					else if (i == saved - 1) {
						d2_DrawSpriteFromSet(
							*(int*) (b + 4) + 10,
							*(int*) (b + 8) + vert * i + cornerHeight,
							destinationSurface,
							surf,
							9
						);
						d2_DrawSpriteFromSet(
							(*(int*) (b + 4) - step) - 10 + *(int*) (b + 0xc),
							*(int*) (b + 8) + vert * i + cornerHeight,
							destinationSurface,
							surf,
							9
						);
					}
					else {
						d2_DrawSpriteFromSet(
							*(int*) (b + 4) + 10,
							*(int*) (b + 8) + vert * i + cornerHeight,
							destinationSurface,
							surf,
							i % 4 + 10
						);
						d2_DrawSpriteFromSet(
							(*(int*) (b + 4) - step) - 10 + *(int*) (b + 0xc),
							*(int*) (b + 8) + vert * i + cornerHeight,
							destinationSurface,
							surf,
							(i - 1) % 4 + 10
						);
					}
					i++;
				} while (i < saved);
			}
		}
		else {
			d2_DrawSpriteFromSet(*(int*) (b + 4), *(int*) (b + 8), destinationSurface, surf, 0);
			d2_DrawSpriteFromSet(*(int*) (b + 4) - 8 + *(int*) (b + 0xc), *(int*) (b + 8), destinationSurface, surf, 1);
			d2_DrawSpriteFromSet(
				*(int*) (b + 4),
				*(int*) (b + 8) - 8 + *(int*) (b + 0x10),
				destinationSurface,
				surf,
				2
			);
			d2_DrawSpriteFromSet(
				*(int*) (b + 4) - 8 + *(int*) (b + 0xc),
				*(int*) (b + 8) - 8 + *(int*) (b + 0x10),
				destinationSurface,
				surf,
				3
			);
			saved = (*(int*) (b + 0xc) - 0x10) >> 3;
			i = 0;
			if (saved > 0) {
				do {
					d2_DrawSpriteFromSet(*(int*) (b + 4) + 8 + i * 8, *(int*) (b + 8), destinationSurface, surf, 5);
					d2_DrawSpriteFromSet(
						*(int*) (b + 4) + 8 + i * 8,
						*(int*) (b + 8) - 8 + *(int*) (b + 0x10),
						destinationSurface,
						surf,
						8
					);
					i++;
				} while (i < saved);
			}
			saved = (*(int*) (b + 0x10) - 0x10) >> 3;
			i = 0;
			if (saved > 0) {
				do {
					d2_DrawSpriteFromSet(*(int*) (b + 4), *(int*) (b + 8) + 8 + i * 8, destinationSurface, surf, 0xb);
					d2_DrawSpriteFromSet(
						*(int*) (b + 4) - 8 + *(int*) (b + 0xc),
						*(int*) (b + 8) + 8 + i * 8,
						destinationSurface,
						surf,
						0xd
					);
					i++;
				} while (i < saved);
			}
			if (*(unsigned int*) (b + 0x14) & 0x8000) {
				d2_DrawSpriteFromSet(*(int*) (b + 4) - 2, *(int*) (b + 8) - 2, destinationSurface, surf, 0x10);
				d2_DrawSpriteFromSet(
					*(int*) (b + 4) - 6 + *(int*) (b + 0xc),
					*(int*) (b + 8) - 2,
					destinationSurface,
					surf,
					0x10
				);
				d2_DrawSpriteFromSet(
					*(int*) (b + 4) - 2,
					*(int*) (b + 8) - 6 + *(int*) (b + 0x10),
					destinationSurface,
					surf,
					0x10
				);
				d2_DrawSpriteFromSet(
					*(int*) (b + 4) - 6 + *(int*) (b + 0xc),
					*(int*) (b + 8) - 6 + *(int*) (b + 0x10),
					destinationSurface,
					surf,
					0x10
				);
			}
		}
	}
	if (*(int*) (b + DRAW_WINDOW_HOLD)) {
		*(int*) (b + DRAW_WINDOW_HOLD) = *(int*) (b + DRAW_WINDOW_HOLD) - 1;
	}
	d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
}
#endif
