#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_sprites.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_legacy.h"
#include "Develop/Units/d2.v1/d2_window.h"
#include "Develop/Units/d2.v1/shp_shape_header.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/client_types.h"

#include <string.h>

typedef struct D2_DIRTY_RECT {
	int x;
	int y;
	int w;
	int h;
} D2_DIRTY_RECT;
typedef struct VfsEntry {
	char name[0x30];
	int offset;
	void* data;
	int size;
	int kind;
	int refs;
	int flags;
	int stamp;
	int link;
	int pad;
} VfsEntry;
typedef struct {
	char pad0[0x50];
	short w;
	short h;
} D2_FORM_TEX_DEF;
typedef struct {
	void* buf0;
	void* src;
	int x;
	int y;
	int w;
	int h;
	int gui_id;
	int step;
} FadeOverlay;

extern int d2_ScreenSurface;
extern int g_63120c;
extern int g_6ed9a4[];
extern D2_DIRTY_RECT* g_6ed994[];
extern char* d2_GoldUiDrawingSurface;
extern int g_6f045c;
extern int g_6f0458;
extern void* d2_DirtyRects;
extern char d2_ResourceFilePath[];
extern GuiEnt** d2_ZOrderStack;
extern int d2_MaxAllocatedElementId;
extern int d2_ResourceCount;
extern char* d2_BlackTexture;
extern void* g_6ed930;
extern short d2_ScreenHeight;
extern short d2_ViewportWidth;
extern int d2_OpenWindowCount;
extern D2_FORM_RECORD d2_Forms[];
extern int d2_ScreenHalfWidth;
extern int d2_ScreenHalfHeight;
extern int dd_SurfacePitchPixels;

void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);

int d2_MeasureTextWidth(const char*, int);

#if defined(REBREW_GOLD)
extern char* txt_TextEntries[18432];
#endif

int d2_AllocAnimationSlot(int, int, void*, int);
char* d2_GetResourceBankEntry(void*, unsigned short);

void d2_ClearSurfaceClippedRect(int, int, int, int, int);
void d2_BlitSurfaceToSurface(int, int, int, int, int, int, int, int);
void d2_UnlockSurface(int);
char d3_DrawRotatedTextureQuad(char*, int, int, float, float, float, float);
void d2_LockSurface(int);
void d2_BlitClippedRegion(int, int, int, int, int);
void d2_DrawSurfaceRect(int, int, int, int, unsigned char, unsigned char, unsigned char, int);
void d2_SetClipRect(int, int, int, int);
int d2_DrawSpriteFromSet(int, int, int, char*, unsigned char);
int d2_BlitSurface(int, int, int, int, int, int, int, int, int);

void m_FreeTracked(void* p);
void d2_ReleaseSurface(int surf);
void d3_ReleaseSceneResource(int res);
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);

void ReportMessage(const char* msg);
void d2_ReorderControlInWindow(int slot, GuiWin* parent);

void* d3_FindTextureByName(char* name);
int d2_BlitSurfaceClipped(int x, int y, int w, int h, char* s, int sx, int sy, int* dds);
void d2_PositionControl(int, int, int);

void d2_SetBlitParams(void* dst, void* src, void* buffer, short width, short height, short mode);

/* ADDRESS: GOLD 0x00468e20 */
/* ADDRESS: GOLDDE 0x00468e30 */
void d2_FlushDirtyRects(void)
{
	int count;
	int i;
	D2_DIRTY_RECT* r;

	count = g_6ed9a4[g_63120c];
	for (i = 0; i < count; i++) {
		r = &g_6ed994[g_63120c][i];
		d2_BlitSurfaceToSurface(
			r->x,
			r->y,
			r->w,
			r->h,
			(int) d2_GoldUiDrawingSurface,
			r->x,
			r->y,
			(int) d2_ScreenSurface
		);
	}
	g_6ed9a4[g_63120c] = 0;
}

/* ADDRESS: GOLD 0x00468fa0 */
/* ADDRESS: GOLDDE 0x00468fb0 */
void d2_QueueDirtyRect(int x, int y, int w, int h, char* obj)
{
	int i;

	if (*(int*) (obj + 0x190) == 0 || *(int*) (obj + 0x1a8) == 0) {
		return;
	}
	if (x > d2_ClipRight) {
		x = d2_ClipRight;
	}
	if (x & 1) {
		x--;
		w = (w + 2) & ~1;
	}
	if (y + h > d2_ClipBottom) {
		h = d2_ClipBottom - y;
	}
	if (x + w > d2_ClipRight) {
		w = d2_ClipRight - x;
	}
	if (y < g_6f045c) {
		y = g_6f045c;
	}
	if (x < g_6f0458) {
		x = g_6f0458;
	}
	if (w < 0) {
		w = 1;
	}
	if (h < 0) {
		h = 1;
	}
	i = 0;
	while (*(int*) ((char*) d2_DirtyRects + i * 0x14 + 8) != 0) {
		if (i >= 0x300) {
			return;
		}
		i++;
	}
	if (i >= 0x300) {
		return;
	}
	*(int*) ((char*) d2_DirtyRects + i * 0x14) = x;
	*(int*) ((char*) d2_DirtyRects + i * 0x14 + 4) = y;
	*(int*) ((char*) d2_DirtyRects + i * 0x14 + 0xc) = w;
	*(int*) ((char*) d2_DirtyRects + i * 0x14 + 0x10) = h;
	*(int*) ((char*) d2_DirtyRects + i * 0x14 + 8) = (int) obj;
}

/* ADDRESS: GOLD 0x00469170 */
/* ADDRESS: GOLDDE 0x00469180 */
int d2_ResolveResourceData(int resource_id, void** out_data, int* out_id)
{
	int resolved_id;

	d2_ResourceOffset = 0;
	resolved_id = resource_id;
	if (((VfsEntry*) d2_FileObjTable)[resource_id].flags & 2) {
		resource_id += d2_ResourceResolutionTier;
	}
	if ((((VfsEntry*) d2_FileObjTable)[resource_id].kind == 5 ||
		 ((VfsEntry*) d2_FileObjTable)[resource_id].kind == 8) &&
		((VfsEntry*) d2_FileObjTable)[resource_id].offset == 0) {
		if (((VfsEntry*) d2_FileObjTable)[((VfsEntry*) d2_FileObjTable)[resource_id].link].data == 0) {
			d2_Show(((VfsEntry*) d2_FileObjTable)[resource_id].link, 0);
		}
		resolved_id = ((VfsEntry*) d2_FileObjTable)[resource_id].link;
		d2_ResourceOffset = resource_id - resolved_id;
	}
	else if (((VfsEntry*) d2_FileObjTable)[resource_id].data == 0) {
		d2_Show(resource_id, 0);
	}
	*out_data = ((VfsEntry*) d2_FileObjTable)[resolved_id].data;
	*out_id = resource_id;
	return 1;
}

/* ADDRESS: GOLD 0x00469fd0 */
/* ADDRESS: GOLDDE 0x00469fe0 */
void d2_SetFieldEntryText(int index, int text_index)
{
	char* record;
	char* window;
	char* cursor;
	int length;

	record = (char*) ((char*) d2_ResourceFilePath + 0x100) + index * 0x160;
	window = (char*) d2_Controls[*(int*) (record + 0x134)].parent;
	if (window == 0) {
		return;
	}
	cursor = *(char**) (record + 0x154);
	if (cursor == 0) {
		return;
	}
	if (*(int*) (record + 0x158) != 0) {
		memmove(
			cursor,
			cursor + *(int*) (record + 0x158),
			strlen(*(char**) (window + 0x2c)) - (cursor - *(char**) (window + 0x2c)) + 1
		);
	}
	length = strlen(txt_TextEntries[text_index]);
	*(int*) (record + 0x158) = length;
	memmove(
		*(char**) (record + 0x154) + length,
		*(char**) (record + 0x154),
		strlen(*(char**) (window + 0x2c)) - (*(char**) (record + 0x154) - *(char**) (window + 0x2c)) + 1
	);
	memcpy(*(char**) (record + 0x154), txt_TextEntries[text_index], *(int*) (record + 0x158));
	*(int*) (record + 0x10) = d2_MeasureTextWidth(txt_TextEntries[text_index], *(int*) (record + 0x138));
	d2_Controls[*(int*) (record + 0x134)].w = *(short*) (record + 0x10);
}

/* clang-format on */

/* ADDRESS: GOLDDE 0x0046bd30 */
/* ADDRESS: GOLD 0x0046bd20 */
void d2_DrawWrappedText(int slot, int n, char* out)
{
	char buf[0x400];
	char* p;
	char* q;
	int i;

	i = 0;
	strcpy(buf, (char*) d2_Controls + slot * 0x2ec + 0xdc);
	q = buf;
	p = strchr(buf + 1, '|');
	for (; i < n; i++) {
		if (p == 0) {
			return;
		}
		q = p;
		p = strchr(p + 1, '|');
	}
	if (p != 0) {
		*p = 0;
		strcpy(out, q);
	}
}

/* clang-format on */

/* ADDRESS: GOLD 0x0046c380 */
/* ADDRESS: GOLDDE 0x0046c390 */
int d2_AddWindowRawElement(int a, int b, int c, int d, int e, int i)
{
	int base;
	int r;

	base = i * 964;
	r = d2_CreateBitmapElement(
		a + *(short*) (base + ((int) d2_Windows + 0x4)),
		b + *(short*) (base + ((int) d2_Windows + 0x6)),
		c,
		d,
		(char*) e
	);
	d2_AddWindowChild(r, i);
	return r;
}

/* ADDRESS: GOLD 0x0046c9e0 */
/* ADDRESS: GOLDDE 0x0046c9f0 */
int d2_AllocGuiElement(void)
{
	int index;
	int i;
	GuiEnt* element;

	index = d2_FindFreeElementSlot();
	if (index == -1) {
		return index;
	}
	element = &d2_Controls[index];
	for (i = 0x2ff; i >= 0; i--) {
		if (d2_ZOrderStack[i] != 0) {
			i++;
			break;
		}
	}
	if (i < 0) {
		i = 0;
	}
	d2_ZOrderStack[i] = element;
	if (index > d2_MaxAllocatedElementId) {
		d2_MaxAllocatedElementId = index;
	}
	*(int*) ((char*) &d2_Controls[index] + 4) = 1;
	return index;
}

/* ADDRESS: GOLD 0x0046cb10 */
/* ADDRESS: GOLDDE 0x0046cb20 */
int d2_CreateGuiElement(int x, int y, int type)
{
	void* data;
	GuiEnt* s;
	char* resource;
	char* shape;
	int id;
	int handle;

	handle = type;
	id = d2_ResourceCount;
	data = 0;
	if (handle > id) {
		return -1;
	}
	id = d2_AllocGuiElement();
	s = &d2_Controls[id];
	if (id >= 0x300) {
		return -1;
	}
	d2_ResolveResourceData(handle, &data, &type);
	s->data = data;
	handle = type;
	s->f08 = handle;
	s->kind = *(int*) (d2_FileObjTable + handle * 0x54 + 0x3c);
	s->x = x;
	s->y = y;
	s->f1e = *(short*) &d2_ClipLeft;
	s->f20 = *(short*) &d2_ClipRight;
	s->f22 = *(short*) &d2_ClipTop;
	s->f24 = *(short*) &d2_ClipBottom;
	s->f1c = 2;
	d2_AddRefcount(handle);
	if (s->kind == 8) {
		s->f4c = 1;
	}
	*(int*) ((char*) s + 0x1d4) = -1;
	*(int*) ((char*) s + 0x1d8) = 0;
	*(int*) ((char*) s + 0x1dc) = 0;
	switch (s->kind) {
	case 1:
		resource = d2_Controls[id].data;
		s->w = *(short*) (resource + 0x2c);
		s->f16 = *(short*) (resource + 0x2e);
		return id;
	case 4:
		handle = d2_AllocAnimationSlot(x, y, d2_Controls[id].data, 0);
		d2_Controls[id].bild_offset = handle;
		resource = d2_Controls[id].data;
		d2_Controls[id].w = *(short*) (resource + 0x2c);
		d2_Controls[id].f16 = *(short*) (resource + 0x2e);
		return id;
	case 17:
		resource = d2_Controls[id].data;
		d2_Controls[id].w = *(short*) (resource + 0xc);
		d2_Controls[id].f16 = *(short*) (resource + 0xe);
		d2_Controls[id].bild_offset = 2;
		return id;
	case 5:
	case 8:
		s->bild_offset = d2_ResourceOffset;
		resource = d2_Controls[id].data;
		shape = d2_GetResourceBankEntry(resource, d2_Controls[id].bild_offset);
		s->w = ((SHP_SHAPE_HEADER*) shape)->f_6.s16;
		s->f16 = ((SHP_SHAPE_HEADER*) shape)->f_a.s16;
		*(int*) ((char*) s + 0x1cc) = -1;
		*(int*) ((char*) s + 0x1d0) = -1;
		*(int*) ((char*) s + 0x1c4) = *(unsigned short*) (resource + 0x2c);
		*(int*) ((char*) s + 0x1c8) = *(unsigned short*) (resource + 0x2e);
		*((char*) &d2_Controls[id] + 0x6c) = 8;
		*((char*) &d2_Controls[id] + 0x6d) = 8;
		break;
	}
	return id;
}

/* clang-format on */

/* Gold counterpart of d2_NormalizeWindowButtonWidths (GOLDTL 0x0046c4e0):
 * widens every button (kind 9) of the window to the widest one plus 8, at least 0x80. */
/* ADDRESS: GOLD 0x0046fac0 */
/* ADDRESS: GOLDDE 0x0046fad0 */
void d2_EqualizeWindowButtonWidths(int win)
{
	GOLD_GUI_WINDOW* w;
	int maxw;
	int i;

	w = &d2_Windows[win];
	maxw = 0;
	for (i = 0; i < w->count; i++) {
		if (d2_Controls[w->list[i]].kind == 9 && d2_Controls[w->list[i]].w > maxw) {
			maxw = d2_Controls[w->list[i]].w;
		}
	}
	maxw += 8;
	if (maxw < 0x80) {
		maxw = 0x80;
	}
	for (i = 0; i < w->count; i++) {
		if (d2_Controls[w->list[i]].kind == 9) {
			*(int*) ((char*) &d2_Controls[w->list[i]] + 0x5c) = 1;
			d2_SetElementWidth(w->list[i], maxw);
		}
	}
}

/* ADDRESS: GOLD 0x004713b0 */
/* ADDRESS: GOLDDE 0x004713c0 */
void d2_RenderFormRecord(unsigned char* rec, int surf)
{
	int flags;
	int a;
	int b;
	int c;
	int d;
	int i;
	int j;
	int w;
	int h;
	int clipLeft;
	int clipTop;
	int clipRight;
	int clipBottom;
	int oy;
	int tileX;
	int tileY;
	int tileW;
	int tileH;
	int rows;
	int cols;
	char* tex;
	int obj;
	char* entry;
	D2_FORM_TEX_DEF* def;
	int* p;

	flags = *(int*) (rec + 0xc);
	if ((flags & 0x400) != 0) {
		d2_ClearSurfaceClippedRect(
			*(short*) (rec + 4),
			*(short*) (rec + 6),
			*(short*) (rec + 8),
			*(short*) (rec + 0xa),
			surf
		);
	}
	flags = *(int*) (rec + 0xc);
	if ((flags & 0x400) == 0 && (flags & 1) == 0 && d2_DirectDrawModeFlag != 1 && *(int*) (rec + 0x270) < 2 &&
		(flags & 0x1000) != 0) {
		d2_BlitSurfaceToSurface(
			0,
			0,
			*(short*) (rec + 8),
			*(short*) (rec + 0xa),
			*(int*) (rec + 0x20),
			*(short*) (rec + 4),
			*(short*) (rec + 6),
			surf
		);
	}
	if (*(int*) (rec + 0x270) == 2 && (*(int*) (rec + 0xc) & 0x1000) != 0 && d2_DirectDrawModeFlag != 1) {
		d2_BlitSurfaceToSurface(
			*(short*) (rec + 4),
			*(short*) (rec + 6),
			*(short*) (rec + 8),
			*(short*) (rec + 0xa),
			surf,
			0,
			0,
			*(int*) (rec + 0x20)
		);
	}

	a = *(int*) (rec + 0x398) + *(short*) (rec + 4);
	b = *(int*) (rec + 0x39c) + *(short*) (rec + 6);
	c = *(short*) (rec + 8) - *(int*) (rec + 0x3a0) - *(int*) (rec + 0x398);
	d = *(short*) (rec + 0xa) - *(int*) (rec + 0x3a4) - *(int*) (rec + 0x39c);

	if ((*(unsigned char*) (rec + 0xc) & 1) != 0 && *(int*) (rec + 0x270) == 2 && d2_DirectDrawModeFlag != 1) {
		if (d2_BlackTexture != 0 && surf == d2_ScreenSurface) {
			d2_UnlockSurface(d2_ScreenSurface);
			d3_DrawRotatedTextureQuad(
				d2_BlackTexture,
				a + c / 2,
				b + d / 2,
				0,
				(float) c / (float) *(unsigned int*) (d2_BlackTexture + 0x74),
				(float) d / (float) *(unsigned int*) (d2_BlackTexture + 0x74),
				*(float*) (rec + 0x394)
			);
			d2_LockSurface(d2_ScreenSurface);
		}
		else {
			d2_BlitClippedRegion(
				*(short*) (rec + 4),
				*(short*) (rec + 6),
				*(short*) (rec + 8),
				*(short*) (rec + 0xa),
				surf
			);
		}
		if ((*(int*) (rec + 0xc) & 0x1000) != 0) {
			d2_BlitSurfaceToSurface(
				*(short*) (rec + 4),
				*(short*) (rec + 6),
				*(short*) (rec + 8),
				*(short*) (rec + 0xa),
				surf,
				0,
				0,
				*(int*) (rec + 0x24)
			);
		}
	}

	if ((*(unsigned char*) (rec + 0xc) & 1) != 0 && d2_DirectDrawModeFlag == 1) {
		if (d2_BlackTexture != 0 && surf == d2_ScreenSurface) {
			d2_UnlockSurface(d2_ScreenSurface);
			d3_DrawRotatedTextureQuad(
				d2_BlackTexture,
				a + c / 2,
				b + d / 2,
				0,
				(float) c / (float) *(unsigned int*) (d2_BlackTexture + 0x74),
				(float) d / (float) *(unsigned int*) (d2_BlackTexture + 0x74),
				*(float*) (rec + 0x394)
			);
			d2_LockSurface(d2_ScreenSurface);
		}
		else {
			d2_BlitClippedRegion(
				*(short*) (rec + 4),
				*(short*) (rec + 6),
				*(short*) (rec + 8),
				*(short*) (rec + 0xa),
				surf
			);
		}
	}

	if (*(char**) (rec + 0x390) != 0 && surf == d2_ScreenSurface) {
		d2_UnlockSurface(d2_ScreenSurface);
		d3_DrawRotatedTextureQuad(
			*(char**) (rec + 0x390),
			a + c / 2,
			b + d / 2,
			0,
			(float) c / (float) *(unsigned int*) (*(char**) (rec + 0x390) + 0x74),
			(float) d / (float) *(unsigned int*) (*(char**) (rec + 0x390) + 0x74),
			*(float*) (rec + 0x394)
		);
		d2_LockSurface(d2_ScreenSurface);
	}

	if ((*(unsigned char*) (rec + 0xc) & 2) != 0) {
		d2_DrawSurfaceRect(
			*(short*) (rec + 4),
			*(short*) (rec + 6),
			*(short*) (rec + 8) - 1,
			*(short*) (rec + 0xa) - 1,
			255,
			255,
			255,
			surf
		);
	}

	{
		if (*(int*) (rec + 0x388) != -1 && (tex = (char*) d2_GetResourceData(*(int*) (rec + 0x388))) != 0) {
			h = 0;
			w = 0;
			clipLeft = d2_ClipLeft;
			clipTop = d2_ClipTop;
			clipRight = d2_ClipRight;
			clipBottom = d2_ClipBottom;
			if ((*(unsigned char*) (rec + 0xc) & 4) != 0) {
				obj = (int) d2_GetResourceData(*(int*) (rec + 0x278));
				entry = (char*) d2_GetResourceBankEntry((void*) obj, 4);
				h = *(unsigned short*) (entry + 0xa);
				entry = (char*) d2_GetResourceBankEntry((void*) obj, 6);
				w = *(unsigned short*) (entry + 6);
			}
			d2_SetClipRect(
				*(short*) (rec + 4) + w,
				*(short*) (rec + 6) + h,
				*(short*) (rec + 8) - w + *(short*) (rec + 4),
				*(short*) (rec + 0xa) - h + *(short*) (rec + 6)
			);
			def = &((D2_FORM_TEX_DEF*) d2_FileObjTable)[*(int*) (rec + 0x388)];
			if (*(int*) (rec + 0x248) >= 0) {
				oy = *(short*) (rec + 6) - *(int*) (rec + 0x248) % def->h;
			}
			else {
				oy = *(short*) (rec + 6) - *(int*) (rec + 0x248) % def->h - def->h;
			}
			for (i = 0; i < *(short*) (rec + 0xa) / def->h + 1.5f; i++) {
				for (j = 0; j < *(short*) (rec + 8) / def->w + 1.5f; j++) {
					d2_DrawSpriteFromSet(def->w * j + w + *(short*) (rec + 4), def->h * i + oy + h, surf, tex, 0);
				}
			}
			d2_SetClipRect(clipLeft, clipTop, clipRight, clipBottom);
		}
	}

	if (((GOLD_GUI_WINDOW*) rec)->map_preview_enabled != 0) {
		tileH = ((int*) g_6ed930)[2];
		tileW = ((int*) g_6ed930)[1];
		d2_SetSurfaceClipRect(
			*(short*) (rec + 4),
			*(short*) (rec + 6),
			*(short*) (rec + 8),
			*(short*) (rec + 0xa),
			(char*) surf
		);
		if (*(int*) (rec + 0x248) >= 0) {
			tileY = *(short*) (rec + 6) - *(int*) (rec + 0x248) % tileH;
		}
		else {
			tileY = *(short*) (rec + 6) - *(int*) (rec + 0x248) % tileH - tileH;
		}
		if (*(int*) (rec + 0x258) >= 0) {
			tileX = *(short*) (rec + 4) - *(int*) (rec + 0x258) % tileW;
		}
		else {
			tileX = *(short*) (rec + 4) - *(int*) (rec + 0x258) % tileW - tileW;
		}
		rows = *(short*) (rec + 0xa) / tileH + 2;
		cols = *(short*) (rec + 8) / tileW + 2;
		for (i = 0; i < rows; i++) {
			for (j = 0; j < cols; j++) {
				d2_BlitSurfaceToSurface(
					0,
					0,
					((int*) g_6ed930)[1],
					((int*) g_6ed930)[2],
					(int) g_6ed930,
					tileX + j * tileW,
					tileY + i * tileH,
					surf
				);
			}
		}
		d2_SetSurfaceClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight, (char*) surf);
	}

	if (*(int*) (rec + 0x28) != 0) {
		p = (int*) (*(int*) (rec + 0x28));
		d2_BlitSurface(
			0,
			0,
			*(int*) ((char*) p + 4),
			*(int*) ((char*) p + 8),
			(int) p,
			*(short*) (rec + 4),
			*(short*) (rec + 6),
			surf,
			1
		);
	}
}

/* clang-format on */

/* ADDRESS: GOLDDE 0x00472a60 */
/* ADDRESS: GOLD 0x00472a50 */
void d2_TickFadeOverlays(void)
{
	char** p;
	char* n;
	int f;

	/* Native comparison treats the cursor addresses as signed 32-bit values. */
	for (p = d2_OverlaySprites; (int) p < (int) (d2_OverlaySprites + 32); p++) {
		n = *p;
		if (n != 0) {
			f = *(int*) n;
			if (f & 8) {
				d2_ReleaseOverlaySprite(n);
				*p = 0;
			}
			else {
				*(int*) n = f | 4;
			}
		}
	}
}

/* ADDRESS: GOLD 0x00472c70 */
/* ADDRESS: GOLDDE 0x00472c80 */
void d2_GetWindowBorderSize(void* context, int* width, int* height)
{
	int font;

	if (*((unsigned char*) context + 0xc) & 4) {
		font = (int) d2_GetResourceData(*(int*) ((char*) context + 0x278));
		*height = *(unsigned short*) (d2_GetResourceBankEntry((void*) font, 4) + 0xa);
		*width = *(unsigned short*) (d2_GetResourceBankEntry((void*) font, 6) + 6);
		return;
	}
	*height = 0;
	*width = 0;
}

/* ADDRESS: GOLD 0x00472df0 */
/* ADDRESS: GOLDDE 0x00472e00 */
int d2_DestroyElementWindow(int win)
{
	GOLD_GUI_WINDOW* w;

	if (win > 0x60) {
		return 0;
	}
	w = &d2_Windows[win];
	if (w->active == 0) {
		return 0;
	}
	while (w->count != 0) {
		d2_DestroyElement(w->list[0]);
	}
	if (w->list != 0) {
		m_FreeTracked(w->list);
		w->list = 0;
	}
	if (w->window_flags & 0x1000) {
		d2_BlitSurfaceToSurface(0, 0, w->width, w->height, w->background_surface, 0, 0, (int) d2_GoldUiDrawingSurface);
	}
	if (w->background_surface != 0) {
		d2_ReleaseSurface(w->background_surface);
	}
	if (w->overlay_surface != 0) {
		d2_ReleaseSurface(w->overlay_surface);
	}
	if (w->surface != 0) {
		d2_ReleaseSurface(w->surface);
	}
	if ((int) w->background_texture != 0) {
		d3_ReleaseSceneResource((int) w->background_texture);
	}
	if (w->text_buffer != 0) {
		m_FreeTracked(w->text_buffer);
		w->text_buffer = 0;
	}
	if (w->control[0] != -1) {
		d2_DestroyElement(w->control[0]);
	}
	if (w->control[1] != -1) {
		d2_DestroyElement(w->control[1]);
	}
	if (w->control[2] != -1) {
		d2_DestroyElement(w->control[2]);
	}
	memset(w, 0, sizeof(GOLD_GUI_WINDOW));
	w->index = win;
	w->child[2] = -1;
	d2_OpenWindowCount--;
	return 1;
}

/* ADDRESS: GOLDDE 0x00473980 */
/* ADDRESS: GOLD 0x00473970 */
int d2_AppendWindowText(int x, int y, char* text, int win)
{
	GOLD_GUI_WINDOW* w;
	int id;

	w = &d2_Windows[win];
	if (w->active == 0) {
		return -1;
	}
	if (w->count >= 0x180) {
		ReportMessage("Too many objects on window!");
		return -1;
	}
	id = d2_AllocGuiElement();
	strcpy(d2_Controls[id].u.text, text);
	if (w->font != 0) {
		d2_Controls[id].font = w->font;
	}
	else {
		d2_Controls[id].font = d2_DefaultFontId;
	}
	d2_Controls[id].kind = 0x46;
	d2_Controls[id].x = w->x + x;
	d2_Controls[id].y = w->y - (short) w->scroll + y;
	d2_Controls[id].w = d2_MeasureTextWidth(text, d2_Controls[id].font) + 0x60;
	d2_Controls[id].f16 = d2_FontHeight;
	d2_Controls[id].f1c = 2;
	d2_Controls[id].parent = (void*) w;
	d2_Controls[id].data = (char*) w;
	d2_Controls[id].f22 = 0;
	d2_Controls[id].f24 = d2_ScreenHeight;
	d2_Controls[id].f1e = 0;
	d2_Controls[id].f20 = d2_ViewportWidth;
	d2_Controls[id].f40 = d2_Controls[w->id].f40;
	d2_ReorderControlInWindow(id, (void*) w);
	w->list[w->count] = id;
	w->count++;
	return id;
}

/* ADDRESS: GOLD 0x00474d00 */
/* ADDRESS: GOLDDE 0x00474d10 */
void d2_RestoreFormPageTextures(int slot)
{
	int i;
	char* form;
	char* name;
	char* tex;
	int size;

	form = (char*) d2_Forms + slot * 0x2ac;
	for (i = 0; i < 2; i++) {
		if (i == 0) {
			name = form + 0x1ac;
		}
		else if (i == 1) {
			name = form + 0x1ec;
		}
		else {
			continue;
		}
		if (*name != 0) {
			tex = d3_FindTextureByName(name);
			if (tex != 0) {
				size = *(int*) (tex + 0x74);
				if (i == 0) {
					d2_BlitSurfaceClipped(0, 0, size, size, *(void**) (form + 0x1a8), 0, 0, *(void**) (tex + 0x60));
				}
				else {
					d2_BlitSurfaceClipped(0, size, size, size, *(void**) (form + 0x1a8), 0, 0, *(void**) (tex + 0x60));
				}
			}
		}
	}
	form[0x1ac] = 0;
	form[0x1ec] = 0;
}

/* ADDRESS: GOLD 0x004756a0 */
/* ADDRESS: GOLDDE 0x004756b0 */
void d2_CenterWindowAxes(int index, unsigned char flags)
{
	GOLD_GUI_WINDOW* window;
	int x;
	int y;
	window = &d2_Windows[index];
	if (flags & 1) {
		x = d2_ScreenHalfWidth - window->width / 2;
	}
	else {
		x = window->x;
	}
	if (flags & 2) {
		y = d2_ScreenHalfHeight - window->height / 2;
	}
	else {
		y = window->y;
	}
	d2_PositionControl(x, y, window->id);
}

/* ADDRESS: GOLD 0x004759e0 */
/* ADDRESS: GOLDDE 0x004759f0 */
int d2_QueryElementResourceSize(int id, int* out, int* out2)
{
	char* rec;
	char* font;
	char* sub;
	int kind;
	unsigned short w;

	if (id != -1) {
		rec = (char*) &d2_Controls[id];
		kind = *(int*) (rec + 0x18);
		if (kind == 1 || kind == 8 || kind == 5) {
			font = (char*) d2_GetResourceData(*(int*) (rec + 8));
			if (font != 0) {
				kind = *(int*) (rec + 0x18);
				if (kind == 8 || kind == 5) {
					sub = font + *(int*) (font + *(int*) (rec + 0x78) * 4 + 0x45);
					if (sub != 0) {
						w = *(unsigned short*) (sub + 6);
						*out = w;
						w = *(unsigned short*) (sub + 0xa);
						*out2 = w;
					}
					return 1;
				}
				*out = *(unsigned short*) (font + 0x2c);
				*out2 = *(unsigned short*) (font + 0x2e);
				return 1;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x00476100 */
/* ADDRESS: GOLDDE 0x00476110 */
void d2_StepFadeOverlay(FadeOverlay* s)
{
	int row;

	if (s == 0 || s->buf0 == 0) {
		return;
	}
	s->step += 8;
	if (s->step <= 0xff) {
		d2_SetBlitParams(
			(short*) *(int*) (d2_ScreenSurface + 0x1c) + s->y * *(int*) &dd_SurfacePitchPixels + s->x,
			s->src,
			s->buf0,
			s->w,
			s->h,
			s->step
		);
	}
	else {
		for (row = 0; row < s->h; row++) {
			memcpy(
				(short*) *(int*) (d2_ScreenSurface + 0x1c) + (s->y + row) * *(int*) &dd_SurfacePitchPixels + s->x,
				(short*) s->src + row * s->w,
				s->w * 2
			);
		}
	}
	if (s->step > 0x120) {
		if (s->buf0 != 0) {
			m_FreeTracked(s->buf0);
			s->buf0 = 0;
		}
		if (s->src != 0) {
			m_FreeTracked(s->src);
			s->src = 0;
		}
		d2_DestroyElement(s->gui_id);
		m_FreeTracked(s);
		*(int*) ((char*) d2_DisplayCounters + 0x48) = 0;
	}
}
