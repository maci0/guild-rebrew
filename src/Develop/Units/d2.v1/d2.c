/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <stdio.h>
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/Units/d2.v1/d2_capacity.h"
#include "Develop/Units/d2.v1/d2_surface.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/client_types.h"
#include <ctype.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/gold_client_globals.h"
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/Units/Error/error_message.h"
#include <stdlib.h>
#include "Develop/Units/d2.v1/d2_ui_fields.h"
#include "Develop/Units/d2.v1/d2_file_obj.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#include "Develop/Units/d2.v1/d2_shape_entry.h"
#include "Develop/Units/d2.v1/shp_shape_header.h"
#include "Develop/Units/d2.v1/d2_control_view_gold.h"
#include <stdarg.h>
#include "Develop/Units/d2.v1/control_kinds.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Develop/Units/d3/d3_texture_tl.h"
#include "Develop/Units/d2.v1/d2_plot_radius.h"
#include "Develop/Units/d2.v1/d2_win_view_tl.h"
#include "Develop/Units/d2.v1/client_sprites.h"
#include "Develop/Units/d3/client_scene_resources.h"
/* clang-format on */

char d2_FormsPath[256] = "forms\\";
float d2_UiCenterScale = 1.0f;
#ifdef REBREW_GOLD
unsigned int d2_ResourceCacheLimit = 0x7a1200;
#else
unsigned int d2_ResourceCacheLimit = 0x989680;
#endif
int d2_CurrentElementId = -1;
int d2_HitControlId = -1;
int d2_CurrentFont = -1;
#ifndef REBREW_GOLD
unsigned char d2_ReservedFontFlags[2] = {1, 2};
#endif
int d2_DefaultFontSpaceWidth = 8;
int d2_DefaultFontSpacing = 2;
int d2_HitWindowResult = -1;
int d2_HoverWheelWindow = -1;
int d2_WinIconsResourceId = -1;
int d2_SliderInputResourceId = -1;
int d2_DefaultFontId = -1;
int d2_ButtonPulldownResourceId = -1;
int d2_WinBorderResourceId = -1;
int d2_WinBorderPergaResourceId = -1;
int d2_MiscResourceId = -1;
int d2_MouseCursorResourceId = -1;
int d2_ExtraSymbolsResourceId = -1;
int d2_HeadlineGoldBigResourceId = -1;
#ifndef REBREW_GOLD
float d2_ReservedSpriteScaleHead[2] = {0.5f, 1.0f};
float d2_SpriteQuadScaleTable[3] = {1.0f, 1.0f, 1.5f};
int d2_BackdropResourceId = -1;
#endif
int d2_RadioGroupCursorInit = 1;

/* --- vfs_ShutdownResources.c --- */

/* Include the dialog helpers after the D3 declarations. */

/* Shared 0x54 file-table record; other TUs reach the same fields through
 * their local views, so the member offsets here must not drift. */
typedef struct D2_0_VfsEntry {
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
} D2_0_VfsEntry;
/* SIZE 0x54 */

extern int d2_ResourceCount;
extern int d2_ResourceCacheBytes;
extern volatile int gm_GameTicks;
extern char g_102ce50[];
extern char* d2_CurrentFontBank;
extern char* d2_BlackTexture;
extern void** d2_ZOrderStack;
extern FILE* d2_ResourceFile;
extern char* d2_DirtyRectBuffers;
extern char* d2_RedrawInfo1;
extern char* d2_RedrawInfo2;
extern struct DirtyRect* d2_DirtyRects;
extern char* d2_ExcludedShapeNames;
extern int d3_LastReleaseRefCount;

void d2_FreeAnimTrackList(void* p);

int d2_CloseWindow(int index);
void d2_ReleaseSurface(void* o);

#if defined(REBREW_GOLD)
extern int g_f8f3a0[];
extern int g_fa5d20[];
extern void* g_6ed928;
extern char* d2_GoldUiDrawingSurface;
extern void* g_6ed930;
extern void* g_6ed994;
extern void* g_6ed998;
#endif

/* ADDRESS: GOLD 0x00468790 */
/* ADDRESS: GOLDTL 0x00465850 */
/* ADDRESS: GOLDDETL 0x00459480 */
/* ADDRESS: GOLDDE 0x004687a0 */
int vfs_EvictOldestCacheEntry(void)
{
	int i;
	int best;
#if defined(REBREW_GOLD)
	unsigned int stamp;
	int count;
	char* flags;
	unsigned int entryStamp;
#else
	int stamp;
#endif

#if defined(REBREW_GOLD)
	count = d2_ResourceCount;
	i = 1;
	best = -1;
	stamp = gm_GameTicks;
	if (i < count) {
		flags = d2_FileObjTable + sizeof(D2_0_VfsEntry) + 0x44;
		do {
			entryStamp = *(unsigned int*) (flags + 4);
			if (entryStamp < stamp && *(int*) (flags - 4) <= 0 && !(*flags & 1) && *(void**) (flags - 0x10) != 0 &&
				*(int*) (flags - 0xc) != 0) {
				stamp = entryStamp;
				best = i;
			}
			i++;
			flags += sizeof(D2_0_VfsEntry);
		} while (i < count);
	}
#else
	best = -1;
	stamp = gm_GameTicks;
	for (i = 1; i < d2_ResourceCount; i++) {
		if (((D2_0_VfsEntry*) d2_FileObjTable)[i].stamp < stamp && ((D2_0_VfsEntry*) d2_FileObjTable)[i].refs <= 0 &&
			!(((D2_0_VfsEntry*) d2_FileObjTable)[i].flags & 1) && ((D2_0_VfsEntry*) d2_FileObjTable)[i].data != 0 &&
			((D2_0_VfsEntry*) d2_FileObjTable)[i].size != 0) {
			stamp = ((D2_0_VfsEntry*) d2_FileObjTable)[i].stamp;
			best = i;
		}
	}
#endif
	if (best == -1) {
		return 0;
	}
#if defined(REBREW_GOLD)
	m_FreeTracked(((D2_0_VfsEntry*) d2_FileObjTable)[best].data);
	((D2_0_VfsEntry*) d2_FileObjTable)[best].data = 0;
	((D2_0_VfsEntry*) d2_FileObjTable)[best].data = 0;
	d2_ResourceCacheBytes -= ((D2_0_VfsEntry*) d2_FileObjTable)[best].size;
#else
	if (((D2_0_VfsEntry*) d2_FileObjTable)[best].kind < 0x10) {
		d2_FreeAnimTrackList(((D2_0_VfsEntry*) d2_FileObjTable)[best].data);
	}
	else {
		m_FreeTracked(((D2_0_VfsEntry*) d2_FileObjTable)[best].data);
		((D2_0_VfsEntry*) d2_FileObjTable)[best].data = 0;
	}
	((D2_0_VfsEntry*) d2_FileObjTable)[best].data = 0;
	d2_ResourceCacheBytes -= ((D2_0_VfsEntry*) d2_FileObjTable)[best].size;
#endif
	return 1;
}

/* --- d2_FindFreeElementSlot.c --- */

#if !defined(REBREW_GOLD)
extern char* d2_Controls;
#endif

#if defined(REBREW_GOLD)
/* GOLD twin of GOLDTL d2_FindFreeElementSlot: 0x2ff slots of 0x2ec bytes here,
 * 0x3ff slots of 0x2f4 bytes in GOLDTL. */
/* ADDRESS: GOLD 0x00468850 */
/* ADDRESS: GOLDDE 0x00468860 */
int d2_FindFreeElementSlot(void)
{
	int i;
	char* p;

	for (i = 0, p = (char*) ((*(int*) &d2_Controls) + 4); i < 0x2ff; i++, p += 0x2ec) {
		if (*(int*) p == 0) {
			return i;
		}
	}
	return -1;
}
#else

/* ADDRESS: GOLDTL 0x00465920 */
/* ADDRESS: GOLDDETL 0x00459550 */
int d2_FindFreeElementSlot(void)
{
	int i;
	char* p;

	for (i = 0, p = (char*) (*(int*) &d2_Controls + 4); i < d2_ELEMENT_CAPACITY - 1; i++, p += 0x2f4) {
		if (*(int*) p == 0) {
			return i;
		}
	}
	return -1;
}
#endif

/* --- d2_RenderMarkupText.c --- */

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
#undef MARKUP_FONT_HEIGHT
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
} D2_2_D2_MARKUP_WINDOW;

/* SIZE 0x10c */
typedef struct {
	char text[0x100];
	D2_MARKUP_COLOR color;
	int style;
	D2_COORD width;
} D2_2_D2_MARKUP_TOKEN;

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
#if !defined(REBREW_GOLD)
extern Win_1015f40 d2_Windows[0x60];
#endif
extern int d2_MarkupRunCount;
extern int d2_MarkupTextColor;
extern int d2_WinIconsResourceId;
extern int d2_MiscResourceId;
extern int d2_HeadlineGoldBigResourceId;
extern int d2_SuppressTextOutput;
extern int d2_SharedTempX;
extern int d2_SharedTempY;
extern int d2_DefaultFontSpaceWidth;
extern char* txt_TextEntries[];

char* d2_SelectFont(int font);
int d2_MeasureTextWidth(char* text, int font);
void d2_PositionControl(D2_COORD x, D2_COORD y, int id);
void d2_SetClipRect(int left, int top, int right, int bottom);
int d2_AddElementToWindow(D2_COORD x, D2_COORD y, int image, int window);
void d2_SetControlText(int id, char* text);
int d2_AddWindowText(int x, int y, char* text, int win);
int d2_AddWindowTextButton(int x, int y, int image, char* text, int win);
int d2_DrawSpriteFromSet(int x, int y, int surf, void* bank, int index);
void d2_SetFieldTextId(int field, int text);

#define MARKUP_WINDOWS ((D2_2_D2_MARKUP_WINDOW*) d2_Windows)
#define MARKUP_CONTROLS ((D2_GUI_CONTROL*) d2_Controls)
#define MARKUP_TOKENS ((D2_2_D2_MARKUP_TOKEN*) d2_MarkupTokens)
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

/* --- d2_Show.c --- */

typedef struct {
	char name[0x30];
	int ofs;
	char* data;
	int size;
	int fmt;
	char pad40[0x54 - 0x40];
} D2_FILE_DEF;
/* SIZE 0x54 */

#ifdef REBREW_GOLD
extern unsigned int d2_ResourceCacheLimit;
extern int shp_ShapeBlendMode;
void* d2_ConvertShapeBankTo16(void* bank, int mode, int keepOriginal);
#else
#endif
extern char d2_ResourceFilePath[];
extern int d2_ExcludedShapeCount;
extern int d2_UseDxt5Textures;

/* vfs_EvictOldestCacheEntry and d2_BuildShapeBank: declared in m_alloc.h. */

/* ADDRESS: GOLDTL 0x004659c0 */
/* ADDRESS: GOLD 0x004688f0 */
/* ADDRESS: GOLDDE 0x00468900 */
/* ADDRESS: GOLDDETL 0x004595f0 */
int d2_Show(int idx, char* path)
{
	int i;
	int save;
	char* old;
	char buf[0x80];

	if (((D2_FILE_DEF*) d2_FileObjTable)[idx].data == 0) {
		while (((D2_FILE_DEF*) d2_FileObjTable)[idx].size + d2_ResourceCacheBytes > d2_ResourceCacheLimit) {
			if (vfs_EvictOldestCacheEntry() == 0) {
				break;
			}
		}
		((D2_FILE_DEF*) d2_FileObjTable)[idx].data =
			(char*) m_alloc(((D2_FILE_DEF*) d2_FileObjTable)[idx].size, "d2:d2_LoadObj");
		if (((D2_FILE_DEF*) d2_FileObjTable)[idx].data == 0) {
			sprintf(
				buf,
				"d2_Show: Memory could not be allocated for objectID(%i):%s",
				idx,
				&((D2_FILE_DEF*) d2_FileObjTable)[idx]
			);
			return 0;
		}
		if (path != 0) {
			d2_ResourceFile = fopen(path, "rb");
		}
		else {
			d2_ResourceFile = fopen(d2_ResourceFilePath, "rb");
		}
		if (d2_ResourceFile == 0) {
			return 0;
		}
		fseek(d2_ResourceFile, ((D2_FILE_DEF*) d2_FileObjTable)[idx].ofs, 0);
		fread(
			((D2_FILE_DEF*) d2_FileObjTable)[idx].data,
			((D2_FILE_DEF*) d2_FileObjTable)[idx].size,
			1,
			d2_ResourceFile
		);
		if (((D2_FILE_DEF*) d2_FileObjTable)[idx].fmt < 0x10) {
#ifdef REBREW_GOLD
			old = ((D2_FILE_DEF*) d2_FileObjTable)[idx].data;
			if (shp_ShapeBlendMode != (unsigned char) old[0x34] && old[0x34] != 0) {
				((D2_FILE_DEF*) d2_FileObjTable)[idx].data = d2_ConvertShapeBankTo16(old, shp_ShapeBlendMode, 0);
			}
#else
			save = d2_UseDxt5Textures;
			for (i = 0; i < d2_ExcludedShapeCount; i++) {
				if (strcmpi(d2_ExcludedShapeNames + i * 0x30, ((D2_FILE_DEF*) d2_FileObjTable)[idx].name) == 0) {
					d2_UseDxt5Textures = 0;
					break;
				}
			}
			old = ((D2_FILE_DEF*) d2_FileObjTable)[idx].data;
			((D2_FILE_DEF*) d2_FileObjTable)[idx].data = d2_BuildShapeBank(old);
			m_FreeTracked((void*) old);
			d2_UseDxt5Textures = save;
#endif
		}
		d2_ResourceCacheBytes += ((D2_FILE_DEF*) d2_FileObjTable)[idx].size;
	}
	fclose(d2_ResourceFile);
	return 1;
}

/* --- d2_LoadObj.c --- */
#if !defined(REBREW_GOLD)

typedef struct D2_4_VfsEntry {
	char name[0x30];
	int offset;
	void* data;
	int size;
	int kind;
	int refs;
	unsigned char flags;
	char pad45[3];
	int stamp;
	int parent;
	short w50;
	short w52;
} D2_4_VfsEntry;
/* SIZE 0x54 */

/* ADDRESS: GOLDTL 0x00465ba0 */
/* ADDRESS: GOLDDETL 0x004597d0 */
char* d2_LoadObj(int resourceIndex, const char* path)
{
	char* resourceData;

	if (((D2_4_VfsEntry*) d2_FileObjTable)[resourceIndex].flags & 2) {
		resourceIndex += d2_ResourceResolutionTier;
	}
	resourceData = m_alloc(((D2_4_VfsEntry*) d2_FileObjTable)[resourceIndex].size, "d2:d2_LoadObj");
	if (path) {
		d2_ResourceFile = fopen(path, "rb");
	}
	else {
		d2_ResourceFile = fopen(d2_ResourceFilePath, "rb");
	}
	if (d2_ResourceFile == 0) {
		return 0;
	}
	fseek(d2_ResourceFile, ((D2_4_VfsEntry*) d2_FileObjTable)[resourceIndex].offset, SEEK_SET);
	fread(resourceData, ((D2_4_VfsEntry*) d2_FileObjTable)[resourceIndex].size, 1, d2_ResourceFile);
	fclose(d2_ResourceFile);
	return resourceData;
}
#endif

/* Shuts the resource system down: drops the animation tracks, every entry of
 * the file table, the open archive handles and the tracked allocations. */
/* ADDRESS: GOLD 0x00468a80 */
/* ADDRESS: GOLDTL 0x00465c60 */
/* ADDRESS: GOLDDETL 0x00459890 */
/* ADDRESS: GOLDDE 0x00468a90 */
void vfs_ShutdownResources(void)
{
#if defined(REBREW_GOLD)
	int* track;
	int i;
	int offset;
	int bytes;
	D2_0_VfsEntry* entry;

	d2_ClearOverlaySprites();
	i = 0;
	track = g_f8f3a0;
	do {
		if (*track == 1) {
			d2_CloseWindow(i);
		}
		track += 0xf1;
		++i;
	} while ((int) track < (int) g_fa5d20);

	i = 0;
	do {
		d2_DestroyElement(i);
		++i;
	} while (i < 0x2ff);

	for (offset = 0; offset < 0x800; ++offset) {
		entry = &((D2_0_VfsEntry*) d2_FileObjTable)[offset];
		if (entry->data != 0 && entry->size != 0) {
			m_FreeTracked(entry->data);
			bytes = entry->size;
			entry->data = 0;
			d2_ResourceCacheBytes -= bytes;
		}
	}

	if (d2_GoldUiDrawingSurface != 0) {
		d2_ReleaseSurface(d2_GoldUiDrawingSurface);
		d2_GoldUiDrawingSurface = 0;
	}
	if (d2_ScreenSurface != 0) {
		d2_ReleaseSurface((void*) d2_ScreenSurface);
		d2_ScreenSurface = 0;
	}
	if (g_6ed928 != 0) {
		d2_ReleaseSurface(g_6ed928);
		g_6ed928 = 0;
	}
	if (g_6ed930 != 0) {
		d2_ReleaseSurface(g_6ed930);
		g_6ed930 = 0;
	}
	d2_FreeSpriteRemapLut();
	if (d2_BlackTexture != 0) {
		d3_ReleaseSceneResource((SCENE_RESOURCE*) d2_BlackTexture);
		d2_BlackTexture = 0;
	}
	if (d2_ResourceFile != 0) {
		fclose(d2_ResourceFile);
	}
	d2_CurrentFontBank = 0;
	d2_ResourceFile = 0;
	if (d2_ZOrderStack != 0) {
		m_FreeTracked((void*) d2_ZOrderStack);
		d2_ZOrderStack = 0;
	}
	if (d2_Controls != 0) {
		m_FreeTracked(d2_Controls);
		d2_Controls = 0;
	}
	if (d2_FileObjTable != 0) {
		m_FreeTracked(d2_FileObjTable);
		d2_FileObjTable = 0;
	}
	if (g_6ed994 != 0) {
		m_FreeTracked(g_6ed994);
		g_6ed994 = 0;
	}
	if (g_6ed998 != 0) {
		m_FreeTracked(g_6ed998);
		g_6ed998 = 0;
	}
	if (d2_RedrawInfo2 != 0) {
		m_FreeTracked((void*) d2_RedrawInfo2);
		d2_RedrawInfo2 = 0;
	}
	if (d2_DirtyRects != 0) {
		m_FreeTracked((void*) d2_DirtyRects);
		d2_DirtyRects = 0;
	}
#else
	int* track;

	int i;
	D2_0_VfsEntry* entry;
	void* object;

	d2_FreeAllSprites();
	i = 0;
	track = (int*) &d2_WindowActiveView;
	do {
		if (*track == 1) {
			d2_CloseWindow(i);
		}
		track = (int*) ((char*) track + 0x3cc);
		i++;
	} while ((int) track < (int) &g_102ce50);
	i = 0;
	do {
		d2_DestroyElement(i);
		i++;
	} while (i < d2_ELEMENT_CAPACITY - 1);
	for (i = 0; i < 0x800; i++) {
		entry = (D2_0_VfsEntry*) (d2_FileObjTable + i * 0x54);
		if (entry->data != 0 && entry->size != 0) {
			if (entry->kind < 0x10) {
				d2_FreeAnimTrackList(entry->data);
			}
			else {
				m_FreeTracked(entry->data);
				entry->data = 0;
			}
			d2_ResourceCacheBytes -= entry->size;
			entry->data = 0;
		}
	}
	if (d2_ScreenSurface != 0) {
		object = *(void**) (d2_ScreenSurface + 0x24);
		d3_LastReleaseRefCount = (*(int(__stdcall**)(void*))(*(int*) object + 8))(object);
		*(int*) (d2_ScreenSurface + 0x24) = 0;
		d2_ReleaseSurface((void*) d2_ScreenSurface);
		d2_ScreenSurface = 0;
	}
	if (d2_WhiteSurface != 0) {
		d2_ReleaseSurface(d2_WhiteSurface);
		d2_WhiteSurface = 0;
	}
	vfs_ResourceShutdownNoop();
	if (d2_BlackTexture != 0) {
		d3_SafeReleaseSceneResource((int) d2_BlackTexture);
		d2_BlackTexture = 0;
	}
	if (d2_ResourceFile != 0) {
		fclose(d2_ResourceFile);
	}
	d2_CurrentFontBank = 0;
	d2_ResourceFile = 0;
	if (d2_ZOrderStack != 0) {
		m_FreeTracked((void*) d2_ZOrderStack);
		d2_ZOrderStack = 0;
	}
	if (d2_Controls != 0) {
		m_FreeTracked((void*) d2_Controls);
		d2_Controls = 0;
	}
	if (d2_FileObjTable != 0) {
		m_FreeTracked(d2_FileObjTable);
		d2_FileObjTable = 0;
	}
	if (d2_DirtyRectBuffers != 0) {
		m_FreeTracked((void*) d2_DirtyRectBuffers);
		d2_DirtyRectBuffers = 0;
	}
	if (d2_RedrawInfo1 != 0) {
		m_FreeTracked((void*) d2_RedrawInfo1);
		d2_RedrawInfo1 = 0;
	}
	if (d2_RedrawInfo2 != 0) {
		m_FreeTracked((void*) d2_RedrawInfo2);
		d2_RedrawInfo2 = 0;
	}
	if (d2_DirtyRects != 0) {
		m_FreeTracked((void*) d2_DirtyRects);
		d2_DirtyRects = 0;
	}
	if (d2_ExcludedShapeNames != 0) {
		m_FreeTracked((void*) d2_ExcludedShapeNames);
		d2_ExcludedShapeNames = 0;
	}
	d2_DestroyQuadVertexBuffer();
	d2_ReleaseRenderToSurface();
#endif
}

/* --- d2_ClearOwnerDirtyRects.c --- */
#pragma intrinsic(memset)

struct D2_DIRTY_OWNER {
	char pad0[0x190];
	int f190;
	int pad194;
	int f198;
	char pad19c[8];
	int surface;            /* 0x1a4 */
	int background_surface; /* 0x1a8 */
};

struct D2_DIRTY_SLOT {
	int f0;
	int f4;
	struct D2_DIRTY_OWNER* owner;
	int fc;
	int f10;
};

#if defined(REBREW_GOLDDETL)
#define DIRTY_SLOT_LIMIT 0x3c00
#else
#define DIRTY_SLOT_LIMIT 0x5000
#endif

#if defined(REBREW_GOLD)
void d2_BlitSurfaceToSurface(int x, int y, int w, int h, int src, int dx, int dy, int dst);

/* Inferred name: copies the background back over each queued rectangle of the owner and clears it. */
/* ADDRESS: GOLD 0x00468c60 */
/* ADDRESS: GOLDDE 0x00468c70 */
void d2_RestoreOwnerDirtyRects(struct D2_DIRTY_OWNER* e)
{
	int i;
	struct D2_DIRTY_SLOT* s;

	if (!e->f190) {
		return;
	}
	if (!e->f198) {
		return;
	}
	for (i = 0; i < 0x300; i++) {
		s = &((struct D2_DIRTY_SLOT*) d2_DirtyRects)[i];
		if (s->owner == e) {
			d2_BlitSurfaceToSurface(s->f0, s->f4, s->fc, s->f10, e->background_surface, s->f0, s->f4, e->surface);
			memset(s, 0, 0x14);
		}
	}
}
#else
/* ADDRESS: GOLDTL 0x00465e60 */
/* ADDRESS: GOLDDETL 0x00459a90 */
void d2_ClearOwnerDirtyRects(struct D2_DIRTY_OWNER* e)
{
	int i;
	struct D2_DIRTY_SLOT* s;

	if (!e->f190) {
		return;
	}
	if (!e->f198) {
		return;
	}
	for (i = 0; i < DIRTY_SLOT_LIMIT; i += 0x14) {
		s = (struct D2_DIRTY_SLOT*) (*(unsigned char**) &d2_DirtyRects + i);
		if (s->owner == e) {
			memset(s, 0, 0x14);
		}
	}
}
#endif

/* --- d2_AddWindowChild.c --- */

/* SIZE 0x3cc */

typedef struct {
	int i[0x2f4 / 4];
} d2_AddWindowChild_Ent;
/* SIZE 0x2f4 */

#if defined(REBREW_GOLD)
void d2_ReorderControlInWindow(int slot, void* parent);
#else
extern Win_1015f40 d2_Windows[0x60];
void d2_InsertControlAfterWindow(int slot, void* parent);
#endif

/* ADDRESS: GOLD 0x00468ce0 */
/* ADDRESS: GOLDTL 0x00465eb0 */
/* ADDRESS: GOLDDETL 0x00459ae0 */
/* ADDRESS: GOLDDE 0x00468cf0 */
int d2_AddWindowChild(int id, int win)
{
#if defined(REBREW_GOLD)
	GOLD_GUI_WINDOW* w;
	int bottom;

	if (win < 0 || win > 0x60) {
		return 0;
	}
	w = &d2_Windows[win];
	if (w->active == 0) {
		return 0;
	}
	if (w->count >= 0x180) {
		ReportMessage("Too many objects on window!");
		return 0;
	}
	d2_ReorderControlInWindow(id, (GuiWin*) w);
	d2_Controls[id].parent = (GuiWin*) w;
	d2_Controls[id].f40 = d2_Controls[w->id].f40;
	d2_Controls[id].f22 = w->y;
	d2_Controls[id].f24 = w->height + w->y;
	d2_Controls[id].f1e = w->x;
	d2_Controls[id].f20 = w->width + w->x;
	*(int*) ((char*) &d2_Controls[id] + 0x38) = *(int*) ((char*) &d2_Controls[w->id] + 0x38);
	bottom = d2_Controls[id].f16 + d2_Controls[id].y - w->y;
	if (bottom > w->limit) {
		w->limit = bottom + 4;
	}
	w->list[w->count] = id;
	w->count++;
	return 1;
#else
	D2_WIN* w;
	int bottom;

	if (win < 0 || win > 0x60) {
		return 0;
	}
	w = &((D2_WIN*) d2_Windows)[win];
	if (w->active == 0) {
		return 0;
	}
	if (w->count >= 0x180) {
		ReportMessage("Too many objects on window!");
		return 0;
	}
	d2_InsertControlAfterWindow(id, w);
	(*(int*) &((D2_CONTROL_TL*) d2_Controls)[id].parent) = (int) w;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].value_050) = (*&((D2_CONTROL_TL*) d2_Controls)[w->slot].value_050);
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_top) = w->top;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_bottom) = w->height + w->top;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_left) = w->left;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_right) = w->width + w->left;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].value_048) = (*&((D2_CONTROL_TL*) d2_Controls)[w->slot].value_048);
	bottom = (*&((D2_CONTROL_TL*) d2_Controls)[id].height) + (*&((D2_CONTROL_TL*) d2_Controls)[id].y) - w->top;
	if (bottom > (*(int*) &w->pad3c[0x218])) {
		(*(int*) &w->pad3c[0x218]) = bottom + 4;
	}
	w->children[w->count] = id;
	w->count++;
	return 1;
#endif
}

/* --- main_FrameLoopNoop.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00465fe0 */
void main_FrameLoopNoop(void)
{
}
#endif

/* --- d2_AddDirtyRect.c --- */
#if defined(REBREW_GOLD)
extern int d2_ClipRight;
extern int d2_ClipBottom;
extern int g_63120c;
extern int g_6ed9a4[];
extern int g_6f0458;
extern int g_6f045c;
extern int g_fb9060;
extern int g_fb9064;
extern int g_fb9068;
extern int g_fb906c;
typedef struct DirtyRectGold {
	int x;
	int y;
	int w;
	int h;
} DirtyRectGold;
/* ADDRESS: GOLD 0x00468ea0 */
/* ADDRESS: GOLDDE 0x00468eb0 */
void d2_AddDirtyRect(int x, int y, int w, int h)
{
	int idx;
	int i;
	int hh;
	int bottom;
	int right;

	idx = g_63120c;
	i = g_6ed9a4[idx];
	if (i < 0x300) {
		if (x > d2_ClipRight) {
			x = d2_ClipRight;
		}
		if (x & 1) {
			x--;
			w = (w + 2) & ~1;
		}
		bottom = y + h;
		if (bottom > d2_ClipBottom) {
			hh = d2_ClipBottom - y;
		}
		else {
			hh = h;
		}
		right = x + w;
		if (right > d2_ClipRight) {
			w = d2_ClipRight - x;
		}
		if (y < g_6f045c) {
			y = g_6f045c;
		}
		if (x < g_6f0458) {
			x = g_6f0458;
		}
		if (w > 0 && hh > 0 && (y <= g_fb9064 || y + hh >= g_fb906c || x <= g_fb9060 || x + w >= g_fb9068)) {
			((DirtyRectGold**) &g_6ed994)[idx][i].x = x;
			((DirtyRectGold**) &g_6ed994)[idx][i].y = y;
			((DirtyRectGold**) &g_6ed994)[idx][i].w = w;
			((DirtyRectGold**) &g_6ed994)[idx][i].h = hh;
			g_6ed9a4[idx]++;
		}
	}
}

#else
#include "Develop/Units/d2.v1/d2_capacity.h"
typedef struct DirtyRect {
	int x;
	int y;
	void* owner;
	int w;
	int h;
} DirtyRect;
/* SIZE 0x14 */

#include "Develop/DieGildeAddOn/game/game_data.h"
extern struct DirtyRect* d2_DirtyRects;

/* ADDRESS: GOLDTL 0x00465ff0 */
/* ADDRESS: GOLDDETL 0x00459c10 */
void d2_AddDirtyRect(int x, int y, int w, int h, char* owner)
{
	int i;

	if (*(int*) (owner + 0x190) == 0 || owner + 0x1ac == 0) {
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
	if (y < d2_ClipTop) {
		y = d2_ClipTop;
	}
	if (x < d2_ClipLeft) {
		x = d2_ClipLeft;
	}
	if (w < 0) {
		w = 1;
	}
	if (h < 0) {
		h = 1;
	}
	for (i = 0; d2_DirtyRects[i].owner != 0 && i < d2_ELEMENT_CAPACITY; i++) {
	}
	if (i < d2_ELEMENT_CAPACITY) {
		d2_DirtyRects[i].x = x;
		d2_DirtyRects[i].y = y;
		d2_DirtyRects[i].w = w;
		d2_DirtyRects[i].h = h;
		d2_DirtyRects[i].owner = owner;
	}
}
#endif

/* --- d2_AddClippedDirtyRect.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct ClipRect {
	int x;
	int y;
	int w;
	int h;
} ClipRect;
/* SIZE 0x10 */

extern int d2_DirtyRectCounts[2];

/* ADDRESS: GOLDTL 0x004660f0 */
void d2_AddClippedDirtyRect(int x, int y, int w, int h)
{
	int i;
	int n;

	if (x & 1) {
		x--;
		w = (w + 2) & ~1;
	}
	if (y + h > d2_ClipBottom) {
		h = d2_ClipBottom - y;
	}
	if (y < d2_ClipTop) {
		h += y - d2_ClipTop;
		y = d2_ClipTop;
	}
	for (i = 0; i < 2; i++) {
		n = d2_DirtyRectCounts[i];
		((ClipRect**) &d2_DirtyRectBuffers)[i][n].x = x;
		((ClipRect**) &d2_DirtyRectBuffers)[i][n].y = y;
		((ClipRect**) &d2_DirtyRectBuffers)[i][n].w = w;
		((ClipRect**) &d2_DirtyRectBuffers)[i][n].h = h;
		d2_DirtyRectCounts[i]++;
	}
}
#endif

/* --- d2_GetResourceData.c --- */
typedef struct D2_10_VfsEntry {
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
} D2_10_VfsEntry;
/* SIZE 0x54 */

int d2_Show(int resource_id, char* arg);

/* ADDRESS: GOLD 0x004690a0 */
/* ADDRESS: GOLDTL 0x00466190 */
/* ADDRESS: GOLDDETL 0x00459d10 */
/* ADDRESS: GOLDDE 0x004690b0 */
void* d2_GetResourceData(int resource_id)
{
	int original_resource_id;

	d2_ResourceOffset = 0;
	if (((D2_10_VfsEntry*) d2_FileObjTable)[resource_id].flags & 2) {
		resource_id += d2_ResourceResolutionTier;
	}
	if ((((D2_10_VfsEntry*) d2_FileObjTable)[resource_id].kind == 5 ||
		 ((D2_10_VfsEntry*) d2_FileObjTable)[resource_id].kind == 8) &&
		((D2_10_VfsEntry*) d2_FileObjTable)[resource_id].offset == 0) {
		if (((D2_10_VfsEntry*) d2_FileObjTable)[((D2_10_VfsEntry*) d2_FileObjTable)[resource_id].link].data == 0) {
			d2_Show(((D2_10_VfsEntry*) d2_FileObjTable)[resource_id].link, 0);
		}
		original_resource_id = resource_id;
		resource_id = ((D2_10_VfsEntry*) d2_FileObjTable)[resource_id].link;
		d2_ResourceOffset = original_resource_id - resource_id;
	}
	else if (((D2_10_VfsEntry*) d2_FileObjTable)[resource_id].data == 0) {
		d2_Show(resource_id, 0);
	}
	return ((D2_10_VfsEntry*) d2_FileObjTable)[resource_id].data;
}

/* --- d2_ResolveResourceEntry.c --- */
#if !defined(REBREW_GOLD)
typedef struct D2_11_VfsEntry {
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
} D2_11_VfsEntry;
/* SIZE 0x54 */

int d2_Show(int idx, char* arg);

/* ADDRESS: GOLDTL 0x00466260 */
/* ADDRESS: GOLDDETL 0x00459de0 */
int d2_ResolveResourceEntry(int idx, void** out, int* out_idx)
{
	int j;

	d2_ResourceOffset = 0;
	if (((D2_11_VfsEntry*) d2_FileObjTable)[idx].flags & 2) {
		idx += d2_ResourceResolutionTier;
	}
	j = idx;
	if ((((D2_11_VfsEntry*) d2_FileObjTable)[idx].kind == 5 || ((D2_11_VfsEntry*) d2_FileObjTable)[idx].kind == 8) &&
		((D2_11_VfsEntry*) d2_FileObjTable)[idx].offset == 0) {
		if (((D2_11_VfsEntry*) d2_FileObjTable)[((D2_11_VfsEntry*) d2_FileObjTable)[idx].link].data == 0) {
			d2_Show(((D2_11_VfsEntry*) d2_FileObjTable)[idx].link, 0);
		}
		j = ((D2_11_VfsEntry*) d2_FileObjTable)[idx].link;
		d2_ResourceOffset = idx - j;
	}
	else if (((D2_11_VfsEntry*) d2_FileObjTable)[idx].data == 0) {
		d2_Show(idx, 0);
	}
	*out = ((D2_11_VfsEntry*) d2_FileObjTable)[j].data;
	*out_idx = idx;
	return 1;
}
#endif

/* --- d2_gui.c --- */

/* ADDRESS: GOLDDETL 0x00459eb0 */
/* ADDRESS: GOLDDE 0x00469250 */
void d2_SetElementImage(int element, int bild)
{
	D2_GUI_ITEM* eintrag;

#ifdef REBREW_GOLD
	eintrag = &d2_Controls[element];
	if (eintrag->f08 == bild) {
		return;
	}
#else
	eintrag = &((D2_GUI_ITEM*) d2_Controls)[element];
#endif
	if (eintrag->kind < 0x40) {
		d2_SubRefcount(eintrag->f08);
	}
	eintrag->data = d2_GetResourceData(bild);
	eintrag->bild_offset = d2_ResourceOffset;
	eintrag->f08 = d2_ResourceOffset + bild;
	eintrag->w = ((D2_BILD_GROESSE*) d2_FileObjTable)[bild].breite;
	eintrag->f16 = ((D2_BILD_GROESSE*) d2_FileObjTable)[bild].hoehe;
	eintrag->f22 = 0;
#ifdef REBREW_GOLD
	eintrag->f24 = d2_ScreenHeight;
	eintrag->f1e = 0;
	eintrag->f20 = d2_ViewportWidth;
#else
	eintrag->f24 = d2_ScreenHeight;
	eintrag->f1e = 0;
	eintrag->f20 = d2_ViewportWidth;
#endif
	if (eintrag->kind < 0x40) {
		d2_AddRefcount(eintrag->f08);
	}
}

/* --- d2_DrawFieldSliderPopup.c --- */

typedef struct {
	unsigned short f0;
	unsigned short w;
	unsigned short f4;
	unsigned short h;
} D2_POPUP_GLYPH;
/* SIZE 0x8 */

typedef struct {
	int i[0x2f4 / 4];
} D2_POPUP_ELEMENT;
/* SIZE 0x2f4 */

extern int d2_SliderInputResourceId;
extern int d2_SliderCaptureX;
extern int d2_SliderCaptureY;
extern int d2_DefaultFontId;

void* d2_GetResourceData(int id);
void* d2_GetBankEntry(char* font, int c);
int d2_DrawSpriteFromSet(int x, int y, int surf, void* font, int c);
char* d2_SelectFont(int font);
int d2_DrawWordWrappedText(int x, int y, int w, int h, int surf, void* text, int flags);
#if !defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

#endif
#if defined(REBREW_GOLD)
typedef struct {
	unsigned short f0;
	unsigned short f2;
	unsigned short f4;
	unsigned short w;
	unsigned short f8;
	unsigned short h;
} D2_POPUP_GLYPH_GOLD;

typedef struct {
	char pad0[0x10];
	short x;
	char pad12[0x2ec - 0x12];
} D2_POPUP_ELEMENT_GOLD;

extern struct GuiEnt* d2_Controls;
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

extern short io_CursorYGold;

void* d2_GetResourceBankEntry(void* font, unsigned short c);
int d2_DrawSpriteFromSet(int x, int y, int surf, void* font, int c);
void d2_AddDirtyRect(int x, int y, int w, int h);
char* d2_SelectFont(int font);
int d2_DrawWordWrappedText(int x, int y, int w, int h, int surf, void* text, int flags);
#endif

/* ADDRESS: GOLDTL 0x004663e0 */
/* ADDRESS: GOLDDETL 0x00459f60 */
/* ADDRESS: GOLD 0x00469300 */
/* ADDRESS: GOLDDE 0x00469310 */
void d2_DrawFieldSliderPopup(char* f, int surf)
{
#if defined(REBREW_GOLD)
	D2_POPUP_ELEMENT_GOLD* e;
	char* font;
	D2_POPUP_GLYPH_GOLD* g0;
	D2_POPUP_GLYPH_GOLD* g1;
	D2_POPUP_GLYPH_GOLD* g2;
	D2_POPUP_GLYPH_GOLD* g3;
	int x;
	int y;
	char buf[24];

	e = &((D2_POPUP_ELEMENT_GOLD*) d2_Controls)[*(int*) (f + 0x134)];
	font = d2_GetResourceData(d2_SliderInputResourceId);
	g0 = d2_GetResourceBankEntry(font, 0);
	g1 = d2_GetResourceBankEntry(font, 1);
	g2 = d2_GetResourceBankEntry(font, 2);
	g3 = d2_GetResourceBankEntry(font, 3);
	x = e->x - 0x20;
	y = *(int*) (f + 0x20) - g0->h - 0x64;
	d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	d2_DrawSpriteFromSet(x, y, surf, font, 0);
	d2_DrawSpriteFromSet(x, g0->h + y + 0x64, surf, font, 1);
	d2_DrawSpriteFromSet(x, g0->h + y, surf, font, 2);
	d2_AddDirtyRect(x - 0xc, y, 0x40, g1->h + g0->h + 0x64);
	y = io_CursorYGold - g3->h / 2;
	x += g0->w / 2 - g3->w / 2;
	d2_DrawSpriteFromSet(x, y, surf, font, 3);
	d2_SliderCaptureX = x;
	d2_SliderCaptureY = y;
	if (*(int*) (f + 0x12c) < 100000 && *(int*) (f + 0x12c) > -100000) {
		d2_SelectFont(d2_DefaultFontId + 1);
		itoa(*(int*) (f + 0x12c), buf, 10);
		d2_DrawWordWrappedText(d2_SliderCaptureX, d2_SliderCaptureY, g3->w, g3->h, surf, buf, 8);
	}
#else
	D2_POPUP_ELEMENT* e;
	char* font;
	D2_POPUP_GLYPH* g0;
	D2_POPUP_GLYPH* g1;
	D2_POPUP_GLYPH* g2;
	D2_POPUP_GLYPH* g3;
	int x;
	int y;
	char buf[24];

	e = &((D2_POPUP_ELEMENT*) d2_Controls)[*(int*) (f + 0x134)];
	font = d2_GetResourceData(d2_SliderInputResourceId);
	g0 = d2_GetBankEntry(font, 0);
	g1 = d2_GetBankEntry(font, 1);
	g2 = d2_GetBankEntry(font, 2);
	g3 = d2_GetBankEntry(font, 3);
	x = e->i[0x10 / 4] - 0x20;
	y = *(int*) (f + 0x20) - g0->h - 0x64;
	d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	d2_DrawSpriteFromSet(x, y, surf, font, 0);
	d2_DrawSpriteFromSet(x, g0->h + y + 0x64, surf, font, 1);
	d2_DrawSpriteFromSet(x, g0->h + y, surf, font, 2);
	y = io_ActiveCursorY - g3->h / 2;
	x += g0->w / 2 - g3->w / 2;
	d2_DrawSpriteFromSet(x, y, surf, font, 3);
	d2_SliderCaptureX = x;
	d2_SliderCaptureY = y;
	if (*(int*) (f + 0x12c) < 100000 && *(int*) (f + 0x12c) > -100000) {
		d2_SelectFont(d2_DefaultFontId + 1);
		itoa(*(int*) (f + 0x12c), buf, 10);
		d2_DrawWordWrappedText(x, y, g3->w, g3->h, surf, buf, 8);
	}
#endif
}

/* --- d2_DrawField.c --- */

typedef struct {
	int i[0x2f4 / 4];
} D2_GLYPH_ENT;

typedef struct {
	unsigned short id;
	unsigned short w;
	unsigned short h;
	unsigned short pad6;
} D2_GLYPH;

extern int tp_d2_SelectedControl;
#if defined(REBREW_GOLD)
static const double dbl_1_0_alt = 1.0;
#endif
extern int d2_HitControlId;
extern int d2_ButtonPulldownResourceId;
extern int d2_TooltipTargetElemId;
extern int d2_TooltipTargetElement;

int d2_MeasureTextWidth(char* s, int font);
void d2_DrawDefaultFontText(int x, int y, int surf, char* text, unsigned char flags);
void* d2_GetBankEntry(char* font, int c);
#if defined(REBREW_GOLD)
int d2_DrawSpriteFromSet(int x, int y, int surf, void* font, int c);
void shp_ShowShapeFromBankMode2(int x, int y, int surf, void* bank, unsigned char c);
#else
int d2_DrawSpriteFromSet(int x, int y, int surf, void* font, int c);
#endif
int d2_DrawDimmedSpriteFrame(int x, int y, int surf, void* font, int c);
#if defined(REBREW_GOLD)
typedef struct {
	unsigned short f0;
	unsigned short f2;
	unsigned short f4;
	unsigned short w;
	unsigned short f8;
	unsigned short h;
} D2_FIELD_GLYPH_GOLD;

typedef struct {
	int id;
	char pad04[0xc];
	short x;
	short y;
	int w : 16;
	int h : 16;
	char pad18[0x14];
	int hover;
	int tooltip_id;
	char pad34[0x10];
	int shadow;
	char pad48[8];
	int dimmed;
	char pad54[0x68];
	char tooltip;
	char padbd[0x107];
	int img_w;
	int img_h;
	char pad1cc[0x18];
	float progress;
	char pad1e8[0x104];
} D2_FIELD_ENT_GOLD;

#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

int d2_MeasureTextWidth(char* s, int font);
void* d2_GetResourceBankEntry(void* font, unsigned short c);
#endif

#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x45a0d0: paired native operands (D18) */
#else
#endif
#if defined(REBREW_GOLD)
static const double dbl_1e_6 = 1e-6;
#endif

/* ADDRESS: GOLDTL 0x00466550 */
/* ADDRESS: GOLDDETL 0x0045a0d0 */
/* ADDRESS: GOLD 0x004694b0 */
/* ADDRESS: GOLDDE 0x004694c0 */
void d2_DrawField(int idx, int surf)
{
#if defined(REBREW_GOLD)
	UI_FIELD* f;
	D2_FIELD_ENT_GOLD* e;
	D2_FIELD_GLYPH_GOLD* g0;
	D2_FIELD_GLYPH_GOLD* g1;
	D2_FIELD_GLYPH_GOLD* g2;
	char* font;
	unsigned int flags;
	int w0;
	int v;
	int n;
	int i;
	int y;
	int width;
	int bottom;
	char buf[32];
	char buf2[32];
	char buf3[64];

	f = &d2_UiFields[idx];
	d2_SelectFont(f->font);
	flags = f->flags;
	if (flags & 1) {
		if (f->def == -1 && !(flags & 0x200)) {
			f->w = d2_MeasureTextWidth(((char*) f + 0x2c), f->font);
		}
		else {
			f->w = ((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].w;
		}
		if (f->w < 0x30) {
			f->w = 0x30;
		}
		v = *(int*) ((char*) f + 0x15c);
		if (v > 0) {
			if (f->w < v) {
				v = f->w;
			}
			f->w = v;
		}
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
		((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].w = f->w;
		if (((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].hover == 0 && d2_CurrentElementId != f->ent) {
			d2_DrawDefaultFontText(f->x, f->y, surf, ((char*) f + 0x2c), 0);
		}
		else {
			d2_DrawDefaultFontText(f->x, f->y, surf, ((char*) f + 0x2c), 2);
		}
	}
	else if (flags & 2) {
		v = f->max;
		for (n = 0; n < 10; n++) {
			if (v <= 0) {
				break;
			}
			v /= 10;
		}
		f->digits = n;
		if (flags & 4) {
			i = f->f140 * f->f12c;
			if (i < 1000) {
				sprintf(buf, "%li g", i);
			}
			else if (i < 1000000) {
				sprintf(buf, "%.1f kg", (double) i * 0.001);
			}
			else {
				sprintf(buf, "%.1f t", (double) i * dbl_1e_6);
			}
		}
		else if (flags & 8) {
			sprintf(buf2, "%%0%ii Stk.", f->digits);
			sprintf(buf, buf2, f->f140 * f->f12c);
		}
		else {
			sprintf(buf, "%i", f->f12c);
		}
		if (f->def == -1) {
			e = &((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent];
			font = d2_GetResourceData(d2_ButtonPulldownResourceId);
			g0 = d2_GetResourceBankEntry(font, 0);
			g1 = d2_GetResourceBankEntry(font, 1);
			g2 = d2_GetResourceBankEntry(font, 2);
			f->w = g0->w + f->digits * 14 + g1->w;
			e->w = f->w;
			e->x = f->x;
			w0 = e->w - g0->w - g1->w;
			d2_DrawSpriteFromSet(e->x, e->y, surf, font, 0);
			d2_DrawSpriteFromSet(e->x + e->w - g1->w, e->y, surf, font, 1);
			d2_SetClipRect(e->x + g0->w - 1, d2_ClipTop, e->x + g0->w + w0, d2_ClipBottom);
			for (i = 0; i < w0 / g2->w + 0.5; i++) {
				d2_DrawSpriteFromSet(g2->w * i + g0->w + e->x, e->y, surf, font, 2);
			}
			d2_SelectFont(d2_DefaultFontId);
			d2_DrawWordWrappedText(e->x, e->y + 1, w0, e->h, surf, buf, 0x10);
		}
		else {
			font = d2_GetResourceData(f->def);
			((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].img_w = *(unsigned short*) (font + 0x2c);
			((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].img_h = *(unsigned short*) (font + 0x2e);
			if (((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].shadow != 0) {
				shp_ShowShapeFromBankMode2(f->x + 8, f->y + 8, d2_ScreenSurface, font, d2_ResourceOffset);
			}
			d2_DrawSpriteFromSet(f->x, f->y, surf, font, d2_ResourceOffset);
			if (((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].dimmed != 0 &&
				((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].progress == flt_0_0) {
				shp_ShowShapeFromBankMode2(f->x, f->y, surf, font, d2_ResourceOffset);
			}
			if (((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].progress != flt_0_0) {
				e = &((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent];
				bottom = d2_ClipBottom;
				y = ((dbl_1_0_alt - e->progress) * e->h + f->y);
				if (d2_ClipBottom < y) {
					y = d2_ClipBottom;
				}
				d2_SetClipRect(d2_ClipLeft, d2_ClipTop, d2_ClipRight, y);
				shp_ShowShapeFromBankMode2(f->x, f->y, d2_ScreenSurface, font, d2_ResourceOffset);
				d2_SetClipRect(d2_ClipLeft, d2_ClipTop, d2_ClipRight, bottom);
				if (d2_CurrentElementId != e->id) {
					width =
						(((((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].progress > dbl_1_0_alt)
							  ? dbl_1_0_alt
							  : ((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].progress) *
						 100.0);
					sprintf(buf3, "%i%%", width);
					d2_SelectFont(d2_DefaultFontId + 1);
					d2_DrawWordWrappedText(
						f->x,
						e->y + e->h - 0xf,
						*(unsigned short*) (font + 0x2c),
						f->h,
						surf,
						buf3,
						0x28
					);
				}
			}
		}
		if (f->def != -1 && !(f->flags & 0x100) && f->f12c != 0 && !(f->flags & 0x20)) {
			if (((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].hover != 0) {
				d2_DrawDefaultFontText(f->x, f->y + *(short*) (d2_FileObjTable + f->def * 0x54 + 0x52), surf, buf, 2);
			}
			else {
				d2_DrawDefaultFontText(f->x, f->y + *(short*) (d2_FileObjTable + f->def * 0x54 + 0x52), surf, buf, 0);
			}
		}
		else {
			strcpy(((char*) f + 0x2c), buf);
		}
	}
	if (d2_HitControlId != -1 && ((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].tooltip != 0 &&
		&((D2_FIELD_ENT_GOLD*) d2_Controls)[d2_HitControlId] == &((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent] &&
		tp_d2_SelectedControl == 0) {
		e = &((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent];
		d2_TooltipTargetElement = (int) e;
		d2_TooltipTargetElemId = e->tooltip_id;
	}
#else
	UI_FIELD* f;
	D2_GLYPH_ENT* e;
	D2_GLYPH* g0;
	D2_GLYPH* g1;
	D2_GLYPH* g2;
	char* font;
	unsigned int flags;
	int clip;
	int v;
	int n;
	int i;
	int y;
	int width;
	char buf[32];
	char buf2[32];
	char buf3[64];

	f = &d2_UiFields[idx];
	d2_SelectFont(f->font);
	flags = f->flags;
	if (flags & 1) {
		if (f->def == -1 && !(flags & 0x200)) {
			f->w = d2_MeasureTextWidth(((char*) f + 0x2c), f->font);
		}
		else {
			f->w = ((D2_CONTROL_TL*) (d2_Controls))[f->ent].width;
		}
		if (f->w < 0x30) {
			f->w = 0x30;
		}
		v = *(int*) ((char*) f + 0x15c);
		if (v > 0) {
			if (f->w < v) {
				v = f->w;
			}
			f->w = v;
		}
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
		((D2_CONTROL_TL*) (d2_Controls))[f->ent].width = f->w;
		if (((D2_CONTROL_TL*) (d2_Controls))[f->ent].value_03c != 0 || d2_CurrentElementId == f->ent) {
			d2_DrawDefaultFontText(f->x, f->y, surf, ((char*) f + 0x2c), 2);
		}
		else {
			d2_DrawDefaultFontText(f->x, f->y, surf, ((char*) f + 0x2c), 0);
		}
	}
	else if (flags & 2) {
		v = f->max;
		n = 0;
		while (1) {
			if (v <= 0) {
				break;
			}
			v /= 10;
			n++;
			if (n >= 10) {
				break;
			}
		}
		f->digits = n;
		if (flags & 4) {
			v = f->f140 * f->f12c;
			if (v < 1000) {
				sprintf(buf, "%li g", v);
			}
			else if (v < 1000000) {
				sprintf(buf, "%.1f kg", (double) v * 0.001);
			}
			else {
				sprintf(buf, "%.1f t", (double) v * 0.000001);
			}
		}
		else if (flags & 8) {
			sprintf(buf2, "%%0%ii Stk.", f->digits);
			sprintf(buf, buf2, f->f140 * f->f12c);
		}
		else {
			sprintf(buf, "%i", f->f12c);
		}
		if (f->def == -1) {
			e = (D2_GLYPH_ENT*) &((D2_CONTROL_TL*) d2_Controls)[f->ent];
			font = d2_GetResourceData(d2_ButtonPulldownResourceId);
			g0 = d2_GetBankEntry(font, 0);
			g1 = d2_GetBankEntry(font, 1);
			g2 = d2_GetBankEntry(font, 2);
			f->w = g0->w + f->digits * 14 + g1->w;
			((D2_CONTROL_TL*) e)->width = f->w;
			((D2_CONTROL_TL*) e)->x = f->x;
			v = ((D2_CONTROL_TL*) e)->width - g0->w - g1->w;
			d2_DrawSpriteFromSet(((D2_CONTROL_TL*) e)->x, ((D2_CONTROL_TL*) e)->y, surf, font, 0);
			d2_DrawSpriteFromSet(
				((D2_CONTROL_TL*) e)->width + ((D2_CONTROL_TL*) e)->x - g1->w,
				((D2_CONTROL_TL*) e)->y,
				surf,
				font,
				1
			);
			d2_SetClipRect(
				((D2_CONTROL_TL*) e)->x + g0->w - 1,
				d2_ClipTop,
				((D2_CONTROL_TL*) e)->x + g0->w + v,
				d2_ClipBottom
			);
			for (i = 0; i < v / g2->w + 0.5; i++) {
				d2_DrawSpriteFromSet(
					((D2_CONTROL_TL*) e)->x + g0->w + i * g2->w,
					((D2_CONTROL_TL*) e)->y,
					surf,
					font,
					2
				);
			}
			d2_SelectFont(d2_DefaultFontId);
			d2_DrawWordWrappedText(
				((D2_CONTROL_TL*) e)->x,
				((D2_CONTROL_TL*) e)->y + 1,
				v,
				((D2_CONTROL_TL*) e)->height,
				surf,
				buf,
				0x10
			);
		}
		else {
			font = d2_GetResourceData(f->def);
			((D2_CONTROL_TL*) d2_Controls)[f->ent].value_1d4 = *(unsigned short*) (font + 6);
			((D2_CONTROL_TL*) d2_Controls)[f->ent].value_1d8 = *(unsigned short*) (font + 8);
			if (((D2_CONTROL_TL*) d2_Controls)[f->ent].value_060 != 0 &&
				((D2_CONTROL_TL*) d2_Controls)[f->ent].value_1f4.real == flt_0_0) {
				d2_DrawDimmedSpriteFrame(f->x, f->y, surf, font, d2_ResourceOffset);
			}
			else {
				d2_DrawSpriteFromSet(f->x, f->y, surf, font, d2_ResourceOffset);
			}
			if (((D2_CONTROL_TL*) d2_Controls)[f->ent].value_1f4.real != flt_0_0) {
				e = (D2_GLYPH_ENT*) &((D2_CONTROL_TL*) d2_Controls)[f->ent];
				clip = d2_ClipBottom;
				y = ((1.0 - ((D2_CONTROL_TL*) e)->value_1f4.real) * ((D2_CONTROL_TL*) e)->height + f->y);
				y = (d2_ClipBottom < y) ? d2_ClipBottom : y;
				d2_SetClipRect(d2_ClipLeft, d2_ClipTop, d2_ClipRight, y);
				d2_DrawDimmedSpriteFrame(f->x, f->y, d2_ScreenSurface, font, d2_ResourceOffset);
				d2_SetClipRect(d2_ClipLeft, d2_ClipTop, d2_ClipRight, clip);
				if (d2_CurrentElementId != ((D2_CONTROL_TL*) e)->value_000) {
					width =
						(((((D2_CONTROL_TL*) d2_Controls)[f->ent].value_1f4.real > 1.0)
							  ? 1.0
							  : ((D2_CONTROL_TL*) d2_Controls)[f->ent].value_1f4.real) *
						 100.0);
					sprintf(buf3, "%i%%", width);
					d2_SelectFont(d2_DefaultFontId + 1);
					d2_DrawWordWrappedText(
						f->x,
						((D2_CONTROL_TL*) e)->y + ((D2_CONTROL_TL*) e)->height - 0xf,
						*(unsigned short*) (font + 6),
						f->h,
						surf,
						buf3,
						0x28
					);
				}
			}
		}
		if (f->def != -1 && !(f->flags & 0x100) && f->f12c != 0 && !(f->flags & 0x20)) {
			if (((D2_CONTROL_TL*) d2_Controls)[f->ent].value_03c != 0) {
				d2_DrawDefaultFontText(f->x, f->y + *(short*) (d2_FileObjTable + f->def * 0x54 + 0x52), surf, buf, 2);
			}
			else {
				d2_DrawDefaultFontText(f->x, f->y + *(short*) (d2_FileObjTable + f->def * 0x54 + 0x52), surf, buf, 0);
			}
		}
		else {
			strcpy(((char*) f + 0x2c), buf);
		}
	}
	if (d2_HitControlId != -1 && *((char*) &((D2_CONTROL_TL*) (d2_Controls))[f->ent] + 0xcc) != 0 &&
		(char*) &((D2_CONTROL_TL*) d2_Controls)[d2_HitControlId] == (char*) &((D2_CONTROL_TL*) d2_Controls)[f->ent] &&
		tp_d2_SelectedControl == 0) {
		d2_TooltipTargetElement = (int) ((char*) &((D2_CONTROL_TL*) d2_Controls)[f->ent]);
		d2_TooltipTargetElemId = *(int*) (&((D2_CONTROL_TL*) (d2_Controls))[f->ent].parent);
	}
#endif
}

/* --- d2_CreateField.c --- */

typedef UI_FIELD D2_CREATED_FIELD;
/* SIZE 0x160 */

typedef struct {
	char pad00[0x50];
	short width;
	short height;
} D2_FIELD_RES_DEF;
/* SIZE 0x54 */

typedef struct {
	int i[0x2f4 / 4];
} D2_FIELD_ELEMENT_WORDS;
/* SIZE 0x2f4 */

int d2_FindResourceByName(const char* name);
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

extern int d2_DefaultFontId;
#endif

/* ADDRESS: GOLDTL 0x00466cb0 */
/* ADDRESS: GOLDDETL 0x0045a830 */
/* ADDRESS: GOLD 0x00469c90 */
/* ADDRESS: GOLDDE 0x00469ca0 */
int d2_CreateField(int x, int y, int def, unsigned char flags)
{
#if defined(REBREW_GOLD)
	int i;
	int n;
	int v;
	int id;
	D2_CREATED_FIELD* f;
	D2_FIELD_RES_DEF* resource;

	i = 1;
	if (d2_UiFields[1].used != 0) {
		do {
			i++;
		} while (d2_UiFields[i].used != 0);
		if (i > 0x7f) {
			ReportMessage("d2_OpenInputIcon(): Too many inputs on screen...");
			return -1;
		}
	}
	f = &d2_UiFields[i];
	f->x = x;
	f->y = y;
	f->def = def;
	f->idx = i;
	resource = &((D2_FIELD_RES_DEF*) d2_FileObjTable)[def];
	f->w = resource->width;
	f->h = resource->height;
	f->f1c = 0;
	f->f12c = 0;
	f->max = 999;
	f->digits = 3;
	f->flags = flags | 0x100;
	f->used = 1;
	f->font = d2_FindResourceByName("_FONT");
	d2_AddRefcount(def);
	if (flags & 2) {
		char buf[24];

		v = f->max;
		for (n = 0; n < 10; n++) {
			if (v <= 0) {
				break;
			}
			v /= 10;
		}
		f->digits = n;
		sprintf(buf, "%%0%ii", f->digits);
		sprintf(buf + 8, buf, f->f140 * f->f12c);
	}
	if (flags & 0x80) {
		f->max = f->max > 0x19 ? f->max : 0x19;
	}
	id = d2_AllocGuiElement();
	*(int*) ((char*) &d2_Controls[id] + 0x18) = 0x41;
	*(short*) ((char*) &d2_Controls[id] + 0x10) = f->x;
	*(short*) ((char*) &d2_Controls[id] + 0x12) = f->y;
	*(short*) ((char*) &d2_Controls[id] + 0x14) = f->w;
	*(short*) ((char*) &d2_Controls[id] + 0x16) = f->h;
	*(int*) ((char*) &d2_Controls[id] + 0x08) = def;
	*(int*) ((char*) &d2_Controls[id] + 0x78) = i;
	*(short*) ((char*) &d2_Controls[id] + 0x1c) = 2;
	*(short*) ((char*) &d2_Controls[id] + 0x22) = 0;
	*(short*) ((char*) &d2_Controls[id] + 0x24) = d2_ScreenHeight;
	*(short*) ((char*) &d2_Controls[id] + 0x1e) = 0;
	*(short*) ((char*) &d2_Controls[id] + 0x20) = d2_ViewportWidth;
	*(int*) ((char*) &d2_Controls[id] + 0x0c) = (int) f;
	*(short*) ((char*) &d2_Controls[id] + 0x74) = (short) d2_DefaultFontId;
	f->ent = id;
	return id;
#else
	int i;
	int n;
	int v;
	int id;
	D2_CREATED_FIELD* f;

	i = 1;
	if (d2_UiFields[1].used != 0) {
		while (d2_UiFields[i].used != 0) {
			i++;
		}
		if (i > 0x7f) {
			ReportMessage("d2_OpenInputIcon(): Too many inputs on screen...");
			return -1;
		}
	}
	f = &d2_UiFields[i];
	f->x = x;
	f->y = y;
	f->def = def;
	f->idx = i;
	f->w = ((D2_FIELD_RES_DEF*) d2_FileObjTable)[def].width;
	f->h = ((D2_FIELD_RES_DEF*) d2_FileObjTable)[def].height;
	f->f1c = 0;
	f->f12c = 0;
	f->max = 999;
	f->digits = 3;
	f->flags = flags | 0x100;
	f->used = 1;
	f->font = d2_FindResourceByName("_FONT");
	d2_AddRefcount(def);
	if (flags & 2) {
		char buf[24];

		v = f->max;
		for (n = 0; n < 10; n++) {
			if (v <= 0) {
				break;
			}
			v /= 10;
		}
		f->digits = n;
		sprintf(buf, "%%0%ii", f->digits);
		sprintf(buf + 8, buf, f->f140 * f->f12c);
	}
	if (flags & 0x80) {
		f->max = f->max > 0x19 ? f->max : 0x19;
	}
	id = d2_AllocateElement();
	(*&((D2_CONTROL_TL*) d2_Controls)[id].kind) = 0x41;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].x) = f->x;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].y) = f->y;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].width) = f->w;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].height) = f->h;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].value_008) = def;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].value_088) = i;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].mode) = 2;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_top) = 0;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_bottom) = d2_ScreenHeight;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_left) = 0;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_right) = d2_ViewportWidth;
	(*(int*) &((D2_CONTROL_TL*) d2_Controls)[id].data) = (int) f;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].font) = d2_DefaultFontId;
	f->ent = id;
	return id;
#endif
}

/* --- d2_AddWindowField.c --- */

/* SIZE 0x3cc */

typedef struct {
	int i[0x2f4 / 4];
} D2_WIN_FIELD_ENT;
/* SIZE 0x2f4 */

typedef Tex_102d278 D2_WIN_FIELD_TEX;
/* SIZE 0x160 */

#ifndef REBREW_GOLD
extern Win_1015f40 d2_Windows[0x60];
#endif
extern Tex_102d278 g_102d278[];

#ifdef REBREW_GOLD
extern GOLD_GUI_WINDOW d2_Windows[];
#endif
#if !defined(REBREW_GOLD)
void d2_InsertControlAfterWindow(int slot, void* parent);
#endif
#if defined(REBREW_GOLD)
typedef struct {
	char pad00[4];
	short left;
	short top;
	char pad08[0x10];
	int* children;
	short count;
	char pad1e[0x226];
	int max_y;
	int scroll_y;
	char pad24c[0x20];
	int slot;
	char pad270[0xc];
	short f27c;
	short pad27e;
	int active;
	char pad284[0x3c4 - 0x284];
} D2_16_D2_WIN_GOLD;

extern D2_WIN_FIELD_TEX g_fa6158[];
void d2_ReorderControlInWindow(int slot, void* parent);
#endif
/* ADDRESS: GOLDTL 0x00466ee0 */
/* ADDRESS: GOLDDETL 0x0045aa60 */
/* ADDRESS: GOLD 0x00469ed0 */
/* ADDRESS: GOLDDE 0x00469ee0 */
int d2_AddWindowField(int x, int y, int def, int flags, int win)
{
#if defined(REBREW_GOLD)
	D2_16_D2_WIN_GOLD* w;
	int id;

	w = &((D2_16_D2_WIN_GOLD*) d2_Windows)[win];
	if (w->active == 0) {
		return -1;
	}
	if (w->count >= 0x180) {
		ReportMessage("Too many objects on window!");
		return -1;
	}
	id = d2_CreateField(w->left + x, w->top - w->scroll_y + y, def, flags);
	d2_ReorderControlInWindow(id, w);
	*(int*) ((char*) &d2_Controls[id] + 0x30) = (int) w;
	*(int*) ((char*) &d2_Controls[id] + 0x40) = *(int*) ((char*) &d2_Controls[w->slot] + 0x40);
	g_fa6158[*(int*) ((char*) &d2_Controls[id] + 0x78)].i[0] = w->f27c;
	w->children[w->count] = id;
	w->count++;
	if (y > w->max_y) {
		w->max_y = y + 4;
	}
	return id;
#else
	D2_WIN* w;
	int id;

	w = &((D2_WIN*) d2_Windows)[win];
	if (w->active == 0) {
		return -1;
	}
	if (w->count >= 0x180) {
		ReportMessage("Too many objects on window!");
		return -1;
	}
	id = d2_CreateField(w->left + x, w->top - (*(int*) &w->pad3c[0x21c]) + y, def, flags);
	d2_InsertControlAfterWindow(id, w);
	*(int*) (&((D2_CONTROL_TL*) d2_Controls)[id].parent) = (int) w;
	((D2_CONTROL_TL*) d2_Controls)[id].value_050 = ((D2_CONTROL_TL*) d2_Controls)[w->slot].value_050;
	g_102d278[((D2_CONTROL_TL*) d2_Controls)[id].value_088].i[0] = (*(int*) &w->pad280[12]);
	w->children[w->count] = id;
	w->count++;
	if (y > (*(int*) &w->pad3c[0x218])) {
		(*(int*) &w->pad3c[0x218]) = y + 4;
	}
	return id;
#endif
}

/* --- d2_SetFieldTextId.c --- */
#if !defined(REBREW_GOLD)

typedef struct {
	char pad000[0x10];
	int w;
	char pad014[0x134 - 0x14];
	int ent;
	int font;
	char pad13c[0x154 - 0x13c];
	char* cur;
	int len;
	char pad15c[0x160 - 0x15c];
} D2_TEXTID_FIELD;
/* SIZE 0x160 */

typedef struct {
	int i[0x2f4 / 4];
} D2_TEXTID_FIELD_ENT;
/* SIZE 0x2f4 */

/* ADDRESS: GOLDTL 0x00466fe0 */
/* ADDRESS: GOLDDETL 0x0045ab60 */
void d2_SetFieldTextId(int fld, int str)
{
	D2_TEXTID_FIELD* f;
	char* e;
	char* cur;
	int len;

	f = &((D2_TEXTID_FIELD*) d2_UiFields)[fld];
	e = (char*) (*(int*) &((D2_CONTROL_TL*) d2_Controls)[f->ent].parent);
	if (e == 0) {
		return;
	}
	cur = f->cur;
	if (cur == 0) {
		return;
	}
	if (f->len != 0) {
		memmove(cur, cur + f->len, strlen(*(char**) (e + 0x3c)) - (cur - *(char**) (e + 0x3c)) + 1);
	}
	len = strlen(txt_TextEntries[str]);
	f->len = len;
	memmove(f->cur + len, f->cur, strlen(*(char**) (e + 0x3c)) - (f->cur - *(char**) (e + 0x3c)) + 1);
	memcpy(f->cur, txt_TextEntries[str], f->len);
	f->w = d2_MeasureTextWidth(txt_TextEntries[str], f->font);
	(*&((D2_CONTROL_TL*) d2_Controls)[f->ent].width) = f->w;
}

/* --- d2_SetFieldText.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)

typedef struct {
	char pad000[0x10];
	int w;
	char pad014[0x134 - 0x14];
	int ent;
	int font;
	char pad13c[0x154 - 0x13c];
	char* cur;
	int len;
	int fixed;
} D2_TEXT_FIELD;
/* SIZE 0x160 */

typedef struct {
	int i[0x2f4 / 4];
} D2_TEXT_FIELD_ENT;
/* SIZE 0x2f4 */

/* ADDRESS: GOLDTL 0x00467100 */
void d2_SetFieldText(int fld, char* text)
{
	D2_TEXT_FIELD* f;
	char* e;
	char* cur;
	int len;

	f = &((D2_TEXT_FIELD*) d2_UiFields)[fld];
	e = (char*) *(int*) (&((D2_CONTROL_TL*) d2_Controls)[f->ent].parent);
	if (e == 0) {
		return;
	}
	cur = f->cur;
	if (cur == 0) {
		return;
	}
	if (f->len != 0) {
		memmove(cur, cur + f->len, strlen(*(char**) (e + 0x3c)) - (cur - *(char**) (e + 0x3c)) + 1);
	}
	len = strlen(text);
	f->len = len;
	memmove(f->cur + len, f->cur, strlen(*(char**) (e + 0x3c)) - (f->cur - *(char**) (e + 0x3c)) + 1);
	memcpy(f->cur, text, f->len);
	f->w = d2_MeasureTextWidth(text, f->font);
	if (f->fixed != 0) {
		((D2_CONTROL_TL*) d2_Controls)[f->ent].width = f->w;
	}
	else {
		((D2_CONTROL_TL*) d2_Controls)[f->ent].width = f->w >= 0 ? 0 : f->w;
	}
}
#endif
#endif

/* --- d2_OpenInputIcon.c --- */

typedef struct {
	int idx;
	int x;
	int y;
	int pad0c;
	int w;
	int h;
	int max;
	int f1c;
	int pad20;
	unsigned char digits;
	char pad25[3];
	int flags;
	char pad2c[0x12c - 0x2c];
	int f12c;
	int used;
	int ent;
	int font;
	int def;
	int f140;
	int f144;
	char pad148[0x154 - 0x148];
	int f154;
	char pad158[0x160 - 0x158];
} D2_INPUT_FIELD;
/* SIZE 0x160 */

typedef struct {
	int i[0x2f4 / 4];
} D2_FILE_ENT;
/* SIZE 0x2f4 */

/* ADDRESS: GOLDTL 0x00467240 */
/* ADDRESS: GOLDDETL 0x0045ac80 */
/* ADDRESS: GOLD 0x0046a100 */
/* ADDRESS: GOLDDE 0x0046a110 */
int d2_OpenInputIcon(int x, int y, int w, int h, unsigned char flags)
{
#if defined(REBREW_GOLD)
	int input_field_slot;
	int decimal_digit_count;
	int remaining_max_value;
	int control_id;
	D2_INPUT_FIELD* input_field;
	char buf[24];

	input_field_slot = 1;
	while (((D2_INPUT_FIELD*) d2_InputFields)[input_field_slot].used != 0) {
		input_field_slot++;
	}
	if (input_field_slot > 0x7f) {
		ReportMessage("d2_OpenInputIcon(): Too many inputs on screen...");
		return -1;
	}
	input_field = &((D2_INPUT_FIELD*) d2_InputFields)[input_field_slot];
	input_field->idx = input_field_slot;
	input_field->x = x;
	input_field->y = y;
	input_field->w = w;
	input_field->h = h;
	input_field->max = 999;
	input_field->f1c = 0;
	input_field->f12c = 0;
	input_field->f140 = 1;
	input_field->f144 = 1;
	input_field->digits = 3;
	input_field->flags = flags;
	input_field->used = 1;
	input_field->font = d2_FindResourceByName("_FONT");
	input_field->def = -1;
	input_field->f154 = 0;
	control_id = d2_AllocGuiElement();
	if (flags & 2) {
		remaining_max_value = input_field->max;
		for (decimal_digit_count = 0; decimal_digit_count < 10; decimal_digit_count++) {
			if (remaining_max_value <= 0) {
				break;
			}
			remaining_max_value /= 10;
		}
		input_field->digits = decimal_digit_count;
		sprintf(buf, "%%0%ii", input_field->digits);
		sprintf(buf + 8, buf, input_field->f12c * input_field->f140);
		input_field->w = d2_MeasureTextWidth(buf + 8, input_field->font);
	}
	if (flags & 1) {
		input_field->max = 0x20;
	}
	if (flags & 0x30) {
		*(int*) ((char*) &d2_Controls[control_id] + 0x68) = 1;
	}
	*(int*) ((char*) &d2_Controls[control_id] + 0x18) = 0x41;
	*(short*) ((char*) &d2_Controls[control_id] + 0x10) = input_field->x;
	*(short*) ((char*) &d2_Controls[control_id] + 0x12) = input_field->y;
	*(short*) ((char*) &d2_Controls[control_id] + 0x14) = input_field->w;
	*(short*) ((char*) &d2_Controls[control_id] + 0x16) = input_field->h;
	*(int*) ((char*) &d2_Controls[control_id] + 0x08) = 0;
	*(int*) ((char*) &d2_Controls[control_id] + 0x78) = input_field->idx;
	*(short*) ((char*) &d2_Controls[control_id] + 0x1c) = 2;
	*(short*) ((char*) &d2_Controls[control_id] + 0x22) = input_field->y;
	*(short*) ((char*) &d2_Controls[control_id] + 0x1e) = input_field->x;
	*(short*) ((char*) &d2_Controls[control_id] + 0x20) = (input_field->x + input_field->w);
	*(short*) ((char*) &d2_Controls[control_id] + 0x24) = (input_field->y + input_field->h);
	*(int*) ((char*) &d2_Controls[control_id] + 0x0c) = (int) input_field;
	input_field->ent = control_id;
	return control_id;
#else
	int input_field_slot;
	int decimal_digit_count;
	int remaining_max_value;
	int control_id;
	D2_INPUT_FIELD* input_field;
	char buf[24];

	input_field_slot = 1;
	if (((D2_INPUT_FIELD*) d2_UiFields)[1].used != 0) {
		while (((D2_INPUT_FIELD*) d2_UiFields)[input_field_slot].used != 0) {
			input_field_slot++;
		}
		if (input_field_slot > 0x7f) {
			ReportMessage("d2_OpenInputIcon(): Too many inputs on screen...");
			return -1;
		}
	}
	input_field = &((D2_INPUT_FIELD*) d2_UiFields)[input_field_slot];
	input_field->idx = input_field_slot;
	input_field->x = x;
	input_field->y = y;
	input_field->w = w;
	input_field->h = h;
	input_field->max = 999;
	input_field->f1c = 0;
	input_field->f12c = 0;
	input_field->f140 = 1;
	input_field->f144 = 1;
	input_field->digits = 3;
	input_field->flags = flags;
	input_field->used = 1;
	input_field->font = d2_FindResourceByName("_FONT");
	input_field->def = -1;
	input_field->f154 = 0;
	control_id = d2_AllocateElement();
	if (flags & 2) {
		remaining_max_value = input_field->max;
		for (decimal_digit_count = 0; decimal_digit_count < 10; decimal_digit_count++) {
			if (remaining_max_value <= 0) {
				break;
			}
			remaining_max_value /= 10;
		}
		input_field->digits = decimal_digit_count;
		sprintf(buf, "%%0%ii", input_field->digits);
		sprintf(buf + 8, buf, input_field->f12c * input_field->f140);
		input_field->w = d2_MeasureTextWidth(buf + 8, input_field->font);
	}
	if (flags & 1) {
		input_field->max = 0x20;
	}
	if (flags & 0x30) {
		(*&((D2_CONTROL_TL*) d2_Controls)[control_id].value_078) = 1;
	}
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].kind) = 0x41;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].x) = input_field->x;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].y) = input_field->y;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].width) = input_field->w;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].height) = input_field->h;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].value_008) = 0;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].value_088) = input_field->idx;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].mode) = 2;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].clip_top) = input_field->y;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].clip_left) = input_field->x;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].clip_right) = input_field->x + input_field->w;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].clip_bottom) = input_field->y + input_field->h;
	(*(int*) &((D2_CONTROL_TL*) d2_Controls)[control_id].data) = (int) input_field;
	input_field->ent = control_id;
	return control_id;
#endif
}

/* --- d2_AddWindowInputIcon.c --- */

/* SIZE 0x3cc */

typedef struct {
	int i[0x2f4 / 4];
} D2_INPUT_ICON_ENT;
/* SIZE 0x2f4 */

typedef struct {
	int i[0x160 / 4];
} D2_INPUT_ICON_TEX;
/* SIZE 0x160 */

extern Tex_102d278 g_fa6158[];

#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_window.h"
#endif
#if defined(REBREW_GOLD)
typedef struct {
	char pad00[4];
	short left;
	short top;
	short width;
	short height;
	char pad0c[6];
	short f12;
	char pad14[4];
	int* children;
	short count;
	char pad1e[0x22a];
	int scroll_y;
	char pad24c[0x20];
	int slot;
	char pad270[0xc];
	short f27c;
	short pad27e;
	int active;
	char pad284[0x3c4 - 0x284];
} D2_20_D2_WIN_GOLD;

void d2_ReorderControlInWindow(int slot, void* parent);
#endif
/* ADDRESS: GOLDTL 0x00467480 */
/* ADDRESS: GOLDDETL 0x0045aec0 */
/* ADDRESS: GOLD 0x0046a350 */
/* ADDRESS: GOLDDE 0x0046a360 */
int d2_AddWindowInputIcon(int x, int y, int width, int height, unsigned char flags, int win)
{
#if defined(REBREW_GOLD)
	D2_20_D2_WIN_GOLD* par;
	int id;

	par = &((D2_20_D2_WIN_GOLD*) d2_Windows)[win];
	if (par->active == 0) {
		return -1;
	}
	if (par->count >= 0x180) {
		ReportMessage("Too many objects on window!");
		return -1;
	}
	id = d2_OpenInputIcon(par->left + x, par->top - par->scroll_y + y, width, height, flags);
	d2_ReorderControlInWindow(id, par);
	*(int*) ((char*) &d2_Controls[id] + 0x30) = (int) par;
	*(int*) ((char*) &d2_Controls[id] + 0x40) = *(int*) ((char*) &d2_Controls[par->slot] + 0x40);
	*(short*) ((char*) &d2_Controls[id] + 0x22) = par->top;
	*(short*) ((char*) &d2_Controls[id] + 0x24) = (par->height + par->top);
	*(short*) ((char*) &d2_Controls[id] + 0x1e) = par->left;
	*(short*) ((char*) &d2_Controls[id] + 0x20) = (par->left + par->width);
	g_fa6158[*(int*) ((char*) &d2_Controls[id] + 0x78)].i[0] = par->f27c;
	g_fa6158[*(int*) ((char*) &d2_Controls[id] + 0x78)].i[0x24 / 4] =
		par->left - *(short*) ((char*) &d2_Controls[id] + 0x10) - par->f12 + par->width;
	par->children[par->count] = id;
	par->count++;
	return id;
#else
	D2_WIN* par;
	int id;

	par = &((D2_WIN*) d2_Windows)[win];
	if (par->active == 0) {
		return -1;
	}
	if (par->count >= 0x180) {
		ReportMessage("Too many objects on window!");
		return -1;
	}
	id = d2_OpenInputIcon(par->left + x, par->top - (*(int*) &par->pad3c[0x21c]) + y, width, height, flags);
	d2_InsertControlAfterWindow(id, par);
	*(int*) (&((D2_CONTROL_TL*) d2_Controls)[id].parent) = (int) par;
	((D2_CONTROL_TL*) d2_Controls)[id].value_050 = ((D2_CONTROL_TL*) d2_Controls)[par->slot].value_050;
	((D2_CONTROL_TL*) d2_Controls)[id].clip_top = par->top;
	((D2_CONTROL_TL*) d2_Controls)[id].clip_bottom = par->height + par->top;
	((D2_CONTROL_TL*) d2_Controls)[id].clip_left = par->left;
	((D2_CONTROL_TL*) d2_Controls)[id].clip_right = par->width + par->left;
	((D2_INPUT_ICON_TEX*) g_102d278)[((D2_CONTROL_TL*) d2_Controls)[id].value_088].i[0] = (*(int*) &par->pad280[12]);
	((D2_INPUT_ICON_TEX*) g_102d278)[((D2_CONTROL_TL*) d2_Controls)[id].value_088].i[0x24 / 4] =
		par->width - ((D2_CONTROL_TL*) d2_Controls)[id].x - (*(int*) &par->pad14[8]) + par->left;
	par->children[par->count] = id;
	par->count++;
	return id;
#endif
}

/* --- d2_DestroyInputElement.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)

/* ADDRESS: GOLDTL 0x004675e0 */
void d2_DestroyInputElement(int id)
{
	d2_DestroyElement(id);
}
#endif

/* --- d2_CreateValueGauge.c --- */

#if defined(REBREW_GOLD)
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

void* d2_CreateSurface(int* desc, int mode);
void d2_ClearSurface(void* surf);
int d2_LockSurface(void* surf);
int d2_DrawSpriteFromSet(int x, int y, int surf, void* res, int frame);
int d2_UnlockSurface(void* surf);
#endif

/* ADDRESS: GOLDTL 0x004675f0 */
/* ADDRESS: GOLDDETL 0x0045b020 */
/* ADDRESS: GOLD 0x0046a4b0 */
/* ADDRESS: GOLDDE 0x0046a4c0 */
int d2_CreateValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags)
{
#if defined(REBREW_GOLD)
	int id;
	D2_FILE_OBJ* p0;
	D2_FILE_OBJ* p1;
	D2_FILE_OBJ* p3;
	int segs;
	int surfW;
	int surfH;
	int f1;
	short f2;
	short f3;
	int desc[16];
	void* res;
	int i;

	id = d2_AllocGuiElement();
	p1 = (D2_FILE_OBJ*) (d2_FileObjTable + (resourceId + 1) * 0x54);
	p0 = (D2_FILE_OBJ*) (d2_FileObjTable + resourceId * 0x54);
	p3 = (D2_FILE_OBJ*) (d2_FileObjTable + (resourceId + 3) * 0x54);
	if (flags & 1) {
		segs = barLength / p1->f_52;
		if (barLength % p1->f_52 != 0) {
			segs++;
		}
		surfH = p1->f_52 * segs + p0->f_52 * 2;
		f2 = p1->f_50;
		f3 = p0->f_50;
		surfW = f2 > f3 ? f2 : f3;
		f1 = p3->f_50;
		if (surfW <= f1) {
			surfW = f1;
		}
		*(short*) ((char*) &d2_Controls[id] + 0x14) = surfW;
		*(short*) ((char*) &d2_Controls[id] + 0x16) = (barLength + p0->f_52 * 2);
	}
	else if (flags & 2) {
		segs = barLength / p1->f_50;
		if (barLength % p1->f_50 != 0) {
			segs++;
		}
		surfW = p1->f_50 * segs + p0->f_50 * 2;
		f2 = p1->f_52;
		f3 = p0->f_52;
		surfH = f2 > f3 ? f2 : f3;
		f1 = p3->f_52;
		if (surfH <= f1) {
			surfH = f1;
		}
		*(short*) ((char*) &d2_Controls[id] + 0x14) = (barLength + p0->f_50 * 2);
		*(short*) ((char*) &d2_Controls[id] + 0x16) = surfH;
	}
	*(int*) ((char*) &d2_Controls[id] + 0x18) = 0x45;
	*(int*) ((char*) &d2_Controls[id] + 0x4c) = 1;
	*(short*) ((char*) &d2_Controls[id] + 0x10) = x;
	*(short*) ((char*) &d2_Controls[id] + 0x12) = y;
	*(int*) ((char*) &d2_Controls[id] + 0x08) = 0;
	*(int*) ((char*) &d2_Controls[id] + 0x7c) = value;
	*(int*) ((char*) &d2_Controls[id] + 0x84) = maxValue;
	*(int*) ((char*) &d2_Controls[id] + 0x88) = flags;
	*(int*) ((char*) &d2_Controls[id] + 0x80) = value;
	*(int*) ((char*) &d2_Controls[id] + 0x8c) = barLength;
	*(int*) ((char*) &d2_Controls[id] + 0x90) = maxValue / 2;
	*(int*) ((char*) &d2_Controls[id] + 0x94) = resourceId;
	*(int*) ((char*) &d2_Controls[id] + 0x2e4) = 1;
	*(short*) ((char*) &d2_Controls[id] + 0x22) = 0;
	*(short*) ((char*) &d2_Controls[id] + 0x24) = d2_ScreenHeight;
	*(short*) ((char*) &d2_Controls[id] + 0x1e) = 0;
	*(short*) ((char*) &d2_Controls[id] + 0x20) = d2_ViewportWidth;
	memset(desc, 0, sizeof(desc));
	desc[1] = surfW * 3;
	desc[2] = surfH * 3;
	*(void**) ((char*) &d2_Controls[id] + 0x98) = d2_CreateSurface(desc, 0xb);
	if (*(void**) ((char*) &d2_Controls[id] + 0x98) == 0) {
		ReportMessage("d2_OpenSlider:Could not create surface...");
		return -1;
	}
	res = d2_GetResourceData(resourceId);
	*(void**) ((char*) &d2_Controls[id] + 0x0c) = res;
	d2_ClearSurface(*(void**) ((char*) &d2_Controls[id] + 0x98));
	d2_LockSurface(*(void**) ((char*) &d2_Controls[id] + 0x98));
	for (i = 0; i < segs; i++) {
		if (flags & 2) {
			d2_DrawSpriteFromSet(p1->f_50 * i, 0, (int) *(void**) ((char*) &d2_Controls[id] + 0x98), res, 2);
			d2_DrawSpriteFromSet(p1->f_50 * i, p1->f_52, (int) *(void**) ((char*) &d2_Controls[id] + 0x98), res, 1);
			d2_DrawSpriteFromSet(p1->f_50 * i, p1->f_52 * 2, (int) *(void**) ((char*) &d2_Controls[id] + 0x98), res, 4);
		}
		else if (flags & 1) {
			d2_DrawSpriteFromSet(0, p1->f_52 * i, (int) *(void**) ((char*) &d2_Controls[id] + 0x98), res, 2);
			d2_DrawSpriteFromSet(p1->f_50, p1->f_52 * i, (int) *(void**) ((char*) &d2_Controls[id] + 0x98), res, 1);
			d2_DrawSpriteFromSet(p1->f_50 * 2, p1->f_52 * i, (int) *(void**) ((char*) &d2_Controls[id] + 0x98), res, 4);
		}
	}
	d2_UnlockSurface(*(void**) ((char*) &d2_Controls[id] + 0x98));
	return id;
#else
	int id;
	D2_FILE_OBJ* p0;
	D2_FILE_OBJ* p1;
	D2_FILE_OBJ* p3;
	int f1;
	short f2;
	short f3;
	int m;
	int v;

	id = d2_AllocateElement();
	p1 = (D2_FILE_OBJ*) (d2_FileObjTable + (resourceId + 1) * 0x54);
	p0 = (D2_FILE_OBJ*) (d2_FileObjTable + resourceId * 0x54);
	p3 = (D2_FILE_OBJ*) (d2_FileObjTable + (resourceId + 3) * 0x54);
	if (flags & 1) {
		f2 = p1->f_50;
		f3 = p0->f_50;
		m = f2 > f3 ? f2 : f3;
		f1 = p3->f_50;
		if (m <= f1) {
			m = f1;
		}
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].width)) = m;
		v = barLength + p0->f_52 * 2;
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].height)) = v;
	}
	else if (flags & 2) {
		f2 = p1->f_52;
		f3 = p0->f_52;
		m = f2 > f3 ? f2 : f3;
		f1 = p3->f_52;
		if (m <= f1) {
			m = f1;
		}
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].width)) = barLength + p0->f_50 * 2;
		v = m;
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].height)) = v;
	}
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].kind)) = 0x45;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].value_05c)) = 1;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].x)) = x;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].y)) = y;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].value_008)) = 0;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id] + 0x08c)) = value;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].payload.fields.value_094)) = maxValue;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].payload.fields.value_098)) = flags;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id] + 0x090)) = value;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].payload.fields.value_09c)) = barLength;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].payload.fields.value_0a0)) = maxValue / 2;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].payload.fields.value_0a4)) = resourceId;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].clip_top)) = 0;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].clip_bottom)) = d2_ScreenHeight;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].clip_left)) = 0;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].clip_right)) = d2_ViewportWidth;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].data)) = (int) d2_GetResourceData(resourceId);
	return id;
#endif
}

/* --- d2_AddWindowValueGauge.c --- */

/* Offsets of the scroll position and of the flag of a window in use. */
#ifdef REBREW_GOLD
#define WINDOW_SCROLL 0x248
#define WINDOW_ACTIVE 0x280
#else
#define WINDOW_SCROLL 0x258
#define WINDOW_ACTIVE 0x290
#endif

/* ADDRESS: GOLD 0x0046a950 */
/* ADDRESS: GOLDTL 0x004677e0 */
/* ADDRESS: GOLDDETL 0x0045b210 */
/* ADDRESS: GOLDDE 0x0046a960 */
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win)
{
	D2_GUI_WINDOW* window;
	int id;

	if (win < 0 || win > 0x60) {
		return -1;
	}
	window = (D2_GUI_WINDOW*) &d2_Windows[win];
	if (*(int*) ((char*) window + WINDOW_ACTIVE) == 0) {
		return -1;
	}
	if (window->control_count >= 0x180) {
		ReportMessage("Too many objects on window!");
		return -1;
	}
	id = d2_CreateValueGauge(
		window->x + x,
		window->y - *(int*) ((char*) window + WINDOW_SCROLL) + y,
		barLength,
		value,
		maxValue,
		resourceId,
		flags
	);
	d2_AddWindowChild(id, win);
	return id;
}

/* --- d2_ComputeSliderThumbPos.c --- */
#if !defined(REBREW_GOLD)
void* d2_GetBankEntry(char* font, int c);

typedef struct {
	char pad_00[0xc];
	int f0c;
	int f10;
	int f14;
	char pad_18[0x74];
	int f8c;
	int f90;
	int f94;
	char pad_98[4];
	int f9c;
	char pad_a0[0x254];
} SLIDER_THUMB_DEF;
/* SIZE 0x2f4 */
/* ADDRESS: GOLDTL 0x00467870 */
int d2_ComputeSliderThumbPos(int idx, int* out1, int* out2)
{
	int e;
	D2_SHAPE_ENTRY* lo;
	D2_SHAPE_ENTRY* hi;
	int d;
	int q;
	int v;
	int r;

	e = *(int*) (&((D2_CONTROL_TL*) d2_Controls)[idx].data);
	lo = (D2_SHAPE_ENTRY*) d2_GetBankEntry((char*) e, 0);
	d2_GetBankEntry((char*) e, 1);
	hi = (D2_SHAPE_ENTRY*) d2_GetBankEntry((char*) e, 3);
	d = ((D2_CONTROL_TL*) d2_Controls)[idx].payload.fields.value_094 -
		((D2_CONTROL_TL*) d2_Controls)[idx].payload.fields.value_090;
	q = ((D2_CONTROL_TL*) d2_Controls)[idx].payload.fields.value_08c -
		((D2_CONTROL_TL*) d2_Controls)[idx].payload.fields.value_090;
	v = ((float) ((D2_CONTROL_TL*) d2_Controls)[idx].payload.fields.value_09c / d * q);
	r = v - (((unsigned short) hi->f_2.s16) >> 1) + (unsigned short) lo->f_2.s16 +
		((D2_CONTROL_TL*) d2_Controls)[idx].x;
	*out1 = r;
	*out2 = ((D2_CONTROL_TL*) d2_Controls)[idx].y;
	return 1;
}
#endif

/* --- d2_DrawValueGauge.c --- */
#if defined(REBREW_GOLD)
extern int d2_CurrentElementId;
extern int d2_FontHeight;
extern int d2_LastTextHeight;
extern int d2_LastTextWidth;
extern short d2_ScreenHeight;
extern int d2_SliderCaptureX;
extern int d2_SliderCaptureY;
extern short d2_ViewportWidth;
extern short g_f8a674;
extern short g_f8a676;
extern int d2_CurrentFont;
#endif

/* HUD element value gauge renderer (0x2f4B element record).
 * T&L regions: 0x467920 setup/clamp; 0x467a5c flag 0x02 frame/fill; 0x467bc2 flag 0x400 or
 * gradient/bitmaps/bar/ticks; 0x4681cc body/icons/end marks; 0x468554/0x468700/0x46882f text;
 * 0x4688d7 flag 0x01 gauge ends. */

#if defined(REBREW_GOLD)
void* d2_GetResourceBankEntry(void* bank, unsigned short idx);
int d2_DrawSpriteFromSet(int x, int y, int surf, void* bank, int idx);
int d2_DrawShapeFrameHighlighted(int x, int y, int surf, char* bank, unsigned char idx);
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);
void d2_SetClipRect(int x0, int y0, int x1, int y1);
void d2_DrawDefaultFontText(int x, int y, int surf, char* text, unsigned char flags);
void d2_WritePixel16(int x, int y, unsigned int D2_25_col, int surf);
void d2_SetPixel16(int x, int y, unsigned int D2_25_col, int surf);
void d2_DrawWrappedText(int slot, int val, char* out);
int d2_MeasureTextWidth(char* text, int font);
int sprintf(char* buf, const char* fmt, ...);
char* itoa(int value, char* buf, int radix);

/* ADDRESS: GOLD 0x0046a9f0 */
/* ADDRESS: GOLDDE 0x0046aa00 */
void d2_DrawValueGauge(int slotIndex, int surface)
{
#define SURF ((int*) surface)
	int page;
	int min;
	int max;
	int value;
	int flags;
	int range;
	SHP_SHAPE_HEADER* arrow;
	SHP_SHAPE_HEADER* knob;
	SHP_SHAPE_HEADER* cap;
	SHP_SHAPE_HEADER* tile;
	int bank;
	D2_CONTROL_VIEW_GOLD* e;
	int left;
	int right;
	int i;
	int n;
	int row;
	int x;
	int labelX;
	int labelY;
	int tx;
	int ty;
	int mx;
	int my;
	int width;
	int align;
	int mark;
	unsigned int packed;
	float total;
	float fill;
	float limit;
	float rest;
	double ratio;
	char* text;
	struct {
		unsigned char r;
		unsigned char g;
		unsigned char b;
	} D2_25_col;
	char num[0x20];
	char buf[0x200];

	e = &((D2_CONTROL_VIEW_GOLD*) d2_Controls)[slotIndex];
	left = 0;
	right = 0;
	bank = e->data.s32;
	tile = (SHP_SHAPE_HEADER*) d2_GetResourceBankEntry((void*) bank, 1);
	cap = (SHP_SHAPE_HEADER*) d2_GetResourceBankEntry((void*) bank, 0);
	knob = (SHP_SHAPE_HEADER*) d2_GetResourceBankEntry((void*) bank, 3);
	arrow = (SHP_SHAPE_HEADER*) d2_GetResourceBankEntry((void*) bank, 6);
	value = e->f_7c.s32;
	flags = e->f_88;
	page = e->f_8c;
	min = e->f_80;
	max = e->f_84;
	mark = e->f_90;
	range = max - min;
	if (range < 1) {
		range = 1;
	}
	total = (float) page;
	ratio = total / range;
	fill = (float) ((value - min) * ratio);
	limit = (float) ((mark - min) * ratio);
	if (fill > 0.0f && fill < 1.0f) {
		fill = 1.0f;
	}
	if (limit > 0.0f && limit < 1.0f) {
		limit = 1.0f;
	}

	if (flags & 2) {
		/* 0x46ab3a: rest of the bar behind the fill */
		rest = total - fill;
		if (rest > 0.0f && !(flags & 8)) {
			d2_BlitSurfaceToSurface(
				(int) fill,
				tile->f_a.u16,
				(int) (rest + 1.0f),
				tile->f_a.u16,
				e->f_98,
				(int) (e->x + cap->f_6.u16 + fill),
				e->y + (knob->f_a.u16 - tile->f_a.u16) / 2,
				surface
			);
		}

		if (!(flags & 0x400)) {
			/* 0x46abe3: the limit run */
			if ((flags & 0x10) && limit > 0.0f) {
				d2_BlitSurfaceToSurface(
					0,
					tile->f_a.u16 * 2,
					(int) limit,
					tile->f_a.u16,
					e->f_98,
					e->x + cap->f_6.u16,
					e->y + (knob->f_a.u16 - tile->f_a.u16) / 2,
					surface
				);
			}
			/* 0x46ac4e: filled part */
			if (fill > 0.0f) {
				if (!(flags & 8)) {
					d2_BlitSurfaceToSurface(
						0,
						0,
						(int) fill,
						tile->f_a.u16,
						e->f_98,
						e->x + cap->f_6.u16,
						e->y + (knob->f_a.u16 - tile->f_a.u16) / 2,
						surface
					);
				}
				else {
					d2_BlitSurfaceToSurface(
						0,
						tile->f_a.u16,
						(int) fill,
						tile->f_a.u16,
						e->f_98,
						e->x + cap->f_6.u16,
						e->y + (knob->f_a.u16 - tile->f_a.u16) / 2,
						surface
					);
				}
			}
		}
		else {
			float ratio;
			d2_PackColorForPixelFormat(0xff, 0x80, 0);
			ratio = (float) (fill / total * 2.0);
			if (ratio < 1.0) {
				D2_25_col.r = 0xc4 - (int) (-24.0f * ratio);
				D2_25_col.g = (int) (220.0f * ratio);
				D2_25_col.b = (int) (0.0f * ratio);
			}
			else {
				D2_25_col.r = 0xdc - (int) ((ratio - 1.0) * 194.0);
				D2_25_col.g = 0xdc - (int) ((ratio - 1.0) * 135.0);
				D2_25_col.b = (int) ((ratio - 1.0) * 0.0);
			}

			/* 0x46ada4: colour rows, unclipped when the bar lies inside the surface */
			if (e->y + e->height <= SURF[0xc] && e->y >= SURF[0xa]) {
				for (row = 0; row < e->height; row++) {
					for (x = 0; x < fill; x++) {
						packed = ((unsigned int (*)(unsigned char, unsigned char, unsigned char))
									  d2_PackColorForPixelFormat)(D2_25_col.r, D2_25_col.g, D2_25_col.b);
						d2_WritePixel16(
							e->x + cap->f_6.u16 + x,
							e->y + (knob->f_a.u16 - tile->f_a.u16) / 2 + row,
							packed,
							surface
						);
					}
				}
			}
			else {
				for (row = 0; row < e->height; row++) {
					for (x = 0; x < fill; x++) {
						packed = ((unsigned int (*)(unsigned char, unsigned char, unsigned char))
									  d2_PackColorForPixelFormat)(D2_25_col.r, D2_25_col.g, D2_25_col.b);
						d2_SetPixel16(
							e->x + cap->f_6.u16 + x,
							e->y + (knob->f_a.u16 - tile->f_a.u16) / 2 + row,
							packed,
							surface
						);
					}
				}
			}

			/* 0x46af27: tick marks */
			d2_SetClipRect(e->x, SURF[0xa], e->x + cap->f_6.u16 + page, SURF[0xc]);
			for (i = 0; i < page / tile->f_6.u16 + 0.5; i++) {
				d2_DrawSpriteFromSet(
					e->x + cap->f_6.u16 + tile->f_6.u16 * i,
					e->y + (knob->f_a.u16 - tile->f_a.u16) / 2,
					surface,
					(void*) bank,
					1
				);
			}
			d2_SetClipRect(e->clip_left, e->clip_top, e->clip_right, e->clip_bottom);
		}

		if (!(flags & 0x20)) {
			/* 0x46b035: end mark hit test */
			if (d2_CurrentElementId == e->id) {
				if (e->f_40.s32 && *(int*) (e->f_40.p + 0x198)) {
					mx = d2_SliderCaptureX;
				}
				else {
					mx = g_f8a674;
				}
				if (mx >= e->x && mx < e->x + arrow->f_6.u16) {
					left = 1;
				}
				else if (mx >= e->x + e->width - arrow->f_6.u16 && mx < e->x + e->width) {
					right = 1;
				}
			}
			*((char*) e + 0x2e0) = left;
			*((char*) e + 0x2e1) = right;
			d2_DrawSpriteFromSet(e->x, e->y + (knob->f_a.u16 - cap->f_a.u16) / 2, surface, (void*) bank, 0);
			if (left) {
				d2_DrawShapeFrameHighlighted(e->x, e->y + (knob->f_a.u16 - cap->f_a.u16) / 2, surface, (char*) bank, 6);
			}
			if (!d2_DrawSpriteFromSet(
					e->x + cap->f_6.u16 + page,
					e->y + (knob->f_a.u16 - cap->f_a.u16) / 2,
					surface,
					(void*) bank,
					5
				)) {
				d2_DrawSpriteFromSet(
					e->x + cap->f_6.u16 + page,
					e->y + (knob->f_a.u16 - cap->f_a.u16) / 2,
					surface,
					(void*) bank,
					0
				);
			}
			if (right) {
				d2_DrawShapeFrameHighlighted(
					e->x + e->width - arrow->f_6.u16,
					e->y + (knob->f_a.u16 - cap->f_a.u16) / 2,
					surface,
					(char*) bank,
					7
				);
			}
		}

		/* 0x46b1f9: knob and its label */
		if (!(flags & 0x48)) {
			d2_DrawSpriteFromSet(
				(int) (e->x + fill + cap->f_6.u16 - (knob->f_6.u16 >> 1) + 0.5f),
				e->y,
				surface,
				(void*) bank,
				3
			);
			if (*((char*) e + 0xdc)) {
				d2_DrawWrappedText(slotIndex, value, buf);
				if (e->font) {
					d2_SelectFont(e->font);
				}
				else {
					d2_SelectFont(d2_DefaultFontId + 1);
				}
				labelX = (int) (e->x + fill + cap->f_6.u16 - (knob->f_6.u16 >> 1));
				labelY = e->y + (knob->f_a.u16 >> 1) - d2_FontHeight / 2 + 1;
				d2_DrawWordWrappedText(labelX, labelY, knob->f_6.u16, knob->f_a.u16, surface, buf, 8);
				d2_AddDirtyRect(labelX, labelY, d2_LastTextWidth, d2_LastTextHeight);
			}
			else {
				if (e->font) {
					d2_SelectFont(e->font);
				}
				else {
					d2_SelectFont(d2_DefaultFontId + 1);
				}
				tx = (int) (e->x + fill + cap->f_6.u16 - (knob->f_6.u16 >> 1));
				ty = e->y + (knob->f_a.u16 >> 1) - d2_FontHeight / 2 + 2;
				if (flags & 0x1000) {
					sprintf(buf, "%i%%", e->f_2e4 * value);
				}
				else if (flags & 0x800) {
					sprintf(buf, "%i%%", (int) (value * 100.0f / max + 0.5));
				}
				else {
					sprintf(buf, "%i", e->f_2e4 * value);
				}
				d2_DrawWordWrappedText(tx, ty, knob->f_6.u16, knob->f_a.u16, surface, buf, 8);
				d2_AddDirtyRect(tx, ty, d2_LastTextWidth, d2_LastTextHeight);
			}
		}

		/* 0x46b458: value, minimum and maximum numbers */
		if (flags & 4) {
			if (e->font) {
				d2_SelectFont(e->font);
			}
			else if (e->parent.p) {
				d2_SelectFont(*(short*) (e->parent.p + 0x27c));
			}
			else {
				d2_SelectFont(d2_DefaultFontId + 1);
			}
			if (e->f_64) {
				itoa(e->f_2e4 * value, num, 10);
				d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
				d2_DrawDefaultFontText((int) (e->x + fill), e->y - 0x10, surface, num, 0);
				d2_AddDirtyRect((int) (e->x + fill), e->y - 0x10, d2_LastTextWidth, d2_LastTextHeight);
			}
			sprintf(num, "%i", min);
			n = (d2_FontHeight - cap->f_a.u16) / 2 - 1;
			d2_DrawDefaultFontText(e->x - d2_MeasureTextWidth(num, d2_CurrentFont) - 4, e->y - n, surface, num, 0);
			d2_AddDirtyRect(e->x - 0x16, e->y + n, d2_LastTextWidth, d2_LastTextHeight);
			sprintf(num, "%i", max);
			d2_DrawDefaultFontText(e->x + e->width + 4, e->y - n, surface, num, 0);
			d2_AddDirtyRect(e->x + e->width + 4, e->y - n, d2_LastTextWidth, d2_LastTextHeight);
		}

		/* 0x46b612: trailing text of the element */
		text = (char*) e + 0x9c;
		if (*text) {
			align = 8;
			if (e->font) {
				d2_SelectFont(e->font);
			}
			else {
				d2_SelectFont(d2_DefaultFontId + 1);
			}
			tx = e->x;
			ty = e->y - 0xd;
			width = e->width;
			if (flags & 0x80) {
				width = d2_MeasureTextWidth(text, d2_DefaultFontId);
				tx = e->x - width - 0x18;
				ty = e->y;
				align = 0x10;
			}
			d2_DrawWordWrappedText(tx, ty, width, 0x20, surface, text, align);
			d2_AddDirtyRect(tx, ty, d2_LastTextWidth, d2_LastTextHeight);
		}
	}
	else if (flags & 1) {
		/* 0x46b6cd: vertical gauge, rest of the bar above the fill */
		rest = total - fill;
		if (rest > 0.0f && !(flags & 8)) {
			d2_BlitSurfaceToSurface(
				tile->f_6.u16,
				0,
				tile->f_6.u16,
				(int) (rest + 1.0f + 1.5),
				e->f_98,
				e->x + (knob->f_6.u16 - tile->f_6.u16) / 2,
				e->y + cap->f_a.u16,
				surface
			);
		}
		/* 0x46b755: the limit run */
		if ((flags & 0x10) && limit > 0.0f) {
			d2_BlitSurfaceToSurface(
				tile->f_6.u16 * 2,
				(int) (total - limit + 1.0f + 0.5),
				tile->f_6.u16,
				(int) (limit + 1.5),
				e->f_98,
				e->x + (knob->f_6.u16 - tile->f_6.u16) / 2,
				(int) (e->y + e->height - limit - cap->f_a.u16 + 0.5),
				surface
			);
		}
		/* 0x46b81d: the filled part */
		if (fill > 0.0f) {
			if (!(flags & 8)) {
				d2_BlitSurfaceToSurface(
					0,
					(int) (rest + 1.0f + 0.5),
					tile->f_6.u16,
					(int) (fill + 1.5),
					e->f_98,
					e->x + (knob->f_6.u16 - tile->f_6.u16) / 2,
					(int) (e->y + e->height - fill - cap->f_a.u16 + 0.5),
					surface
				);
			}
			else {
				d2_BlitSurfaceToSurface(
					tile->f_6.u16,
					0,
					tile->f_6.u16,
					(int) (fill + 1.5),
					e->f_98,
					e->x + (knob->f_6.u16 - tile->f_6.u16) / 2,
					(int) (e->y + e->height - fill - cap->f_a.u16 + 0.5),
					surface
				);
			}
		}

		if (!(flags & 0x20)) {
			/* 0x46b93b: end mark hit test */
			if (d2_CurrentElementId == e->id) {
				if (e->f_40.s32 && *(int*) (e->f_40.p + 0x198)) {
					my = d2_SliderCaptureY;
				}
				else {
					my = g_f8a676;
				}
				if (my >= e->y && my < e->y + arrow->f_a.u16) {
					left = 1;
				}
				else if (my >= e->y + e->height - arrow->f_a.u16 && my < e->y + e->height) {
					right = 1;
				}
			}
			*((char*) e + 0x2e0) = left;
			*((char*) e + 0x2e1) = right;
			d2_DrawSpriteFromSet(e->x + (knob->f_6.u16 - cap->f_6.u16) / 2, e->y, surface, (void*) bank, 0);
			if (!d2_DrawSpriteFromSet(
					e->x + (knob->f_6.u16 - cap->f_6.u16) / 2,
					e->y + cap->f_a.u16 + page,
					surface,
					(void*) bank,
					5
				)) {
				d2_DrawSpriteFromSet(
					e->x + (knob->f_6.u16 - cap->f_6.u16) / 2,
					e->y + cap->f_a.u16 + page,
					surface,
					(void*) bank,
					0
				);
			}
			if (left) {
				d2_DrawSpriteFromSet(e->x + (knob->f_6.u16 - cap->f_6.u16) / 2, e->y, surface, (void*) bank, 6);
			}
			if (right) {
				d2_DrawSpriteFromSet(
					e->x + (knob->f_6.u16 - cap->f_6.u16) / 2,
					e->y + cap->f_a.u16 + page,
					surface,
					(void*) bank,
					7
				);
			}
		}

		/* 0x46bb08: knob and its value */
		if (!(flags & 8) && !(flags & 0x40)) {
			d2_DrawSpriteFromSet(
				e->x,
				(int) (e->y + e->height - cap->f_a.u16 - fill - (knob->f_a.u16 >> 1)),
				surface,
				(void*) bank,
				3
			);
		}
		if ((flags & 4) && e->f_64 && !(flags & 8)) {
			itoa(value, num, 10);
			d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
			d2_SelectFont(d2_DefaultFontId + 1);
			d2_DrawDefaultFontText(e->x - 0x18, (int) (e->y + e->height - fill), surface, num, 0);
			d2_AddDirtyRect(e->x - 0x18, (int) (e->y + e->height - fill), d2_LastTextWidth, d2_LastTextHeight);
		}
	}

	e->f_64 = 0;
}
#else
extern int d2_CurrentFont;    /* 0x0067d378 */
extern int d2_DefaultFontId;  /* 0x0067d398 */
extern int d2_SharedTempX;    /* 0x0102d020 */
extern int d2_SharedTempY;    /* 0x0102d024 */
extern int d2_SliderCaptureX; /* 0x0102d028 */
extern int d2_MouseX;         /* 0x0100f1e8 */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h" /* 0x01040490 */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h" /* 0x01040494 */
#include "Develop/Units/d2.v1/d2_surface.h"

void* d2_GetBankEntry(char* p, int i);
void d2_SetClipRect(int, int, int, int);
int d2_DrawSpriteFromSet(int, int, int, void*, int);
int d2_DrawDimmedSpriteFrame(int, int, int, void*, int);
int d2_DrawHighlightSprite(int, int, int, void*, int);
void* d2_QueueTexturedQuad(int, int, int, int, int, void*);
void d2_SetQuadVertexColor(int*, unsigned char, unsigned char, unsigned char);
char* d2_SelectFont(int idx);
void d2_GetValueGaugeStepLabel(int slot, int n, char* out);
int d2_MeasureTextWidth(char* text, int font);
void d2_DrawDefaultFontText(int x, int y, int surf, char* text, unsigned char flags);
int d2_DrawWordWrappedText(int, int, int, int, int, void*, int);
void d2_SetActiveTextColor(unsigned char r, unsigned char g, unsigned char b);
int sprintf(char* buf, const char* fmt, ...);
char* itoa(int value, char* buf, int radix);

#define FLD(base, off) (*(int*) ((char*) (base) + (off)))
#include "Develop/Units/d2.v1/d2_gui.h"
/* ADDRESS: GOLDTL 0x00467920 */
/* ADDRESS: GOLDDETL 0x0045b2a0 */
void d2_DrawValueGauge(int slotIndex, int surface)
{
#if defined(REBREW_GOLDDETL)
/* German operands paired with the native TL body; raw ones have no GOLDDETL
 * owner yet. */
#endif
#define SURF ((int*) surface)
	typedef struct {
		unsigned short unk_00;
		unsigned short w;
		unsigned short unk_04;
		unsigned short h;
	} D2_GAUGE_GLYPH;
	int page;
	int min;
	int max;
	int value;
	int flags;
	D2_GAUGE_GLYPH* arrow;
	D2_GAUGE_GLYPH* knob;
	D2_GAUGE_GLYPH* cap;
	D2_GAUGE_GLYPH* tile;
	char* bank;
	D2_CONTROL_TL* e;
	int left;
	int right;
	int i;
	int n;
	int pos;
	int tx;
	int ty;
	int mx;
	int quad;
	int width;
	float total;
	float fill;
	float limit;
	double ratio;
	char* text;
	unsigned char align;
	struct {
		unsigned char r;
		unsigned char g;
		unsigned char b;
	} D2_25_col;
	char num[0x20];
	char buf[0x200];

	e = &((D2_CONTROL_TL*) d2_Controls)[slotIndex];
	left = 0;
	right = 0;
	bank = (char*) e->data;
	tile = (D2_GAUGE_GLYPH*) d2_GetBankEntry(bank, 1);
	cap = (D2_GAUGE_GLYPH*) d2_GetBankEntry(bank, 0);
	knob = (D2_GAUGE_GLYPH*) d2_GetBankEntry(bank, 3);
	arrow = (D2_GAUGE_GLYPH*) d2_GetBankEntry(bank, 6);
	value = e->payload.fields.value_08c;
	max = e->payload.fields.value_094;
	flags = e->payload.fields.value_098;
	min = e->payload.fields.value_090;
	page = e->payload.fields.value_09c;
	if (max - min == 0) {
		limit = (float) min;
		fill = limit;
	}
	else {
		ratio = (float) page / (max - min);
		fill = (float) ((value - min) * ratio);
		limit = (float) ((e->payload.fields.value_0a0 - min) * ratio);
	}
	if (fill > 0.0f && fill < 1.0f) {
		fill = 1.0f;
	}
	if (limit > 0.0f && limit < 1.0f) {
		limit = 1.0f;
	}

	if (flags & 2) {
		/* 0x467a69: bar frame */
		d2_SetClipRect(e->x, SURF[0xc], e->x + cap->w + page, SURF[0xe]);

		/* 0x467a90: fill run of the value bar */
		total = (float) page;
		if (total - fill > 0.0f && !(flags & 8)) {
			d2_SharedTempX = (int) (total / tile->w + 1.0f);
			if (max == min) {
				d2_SharedTempX = 1;
			}
			if (e->disabled) {
				for (i = 0; i < d2_SharedTempX; i++) {
					d2_DrawDimmedSpriteFrame(
						e->x + cap->w + tile->w * i,
						e->y + (knob->h - tile->h) / 2,
						surface,
						bank,
						1
					);
				}
			}
			else {
				for (i = 0; i < d2_SharedTempX; i++) {
					d2_DrawSpriteFromSet(e->x + cap->w + tile->w * i, e->y + (knob->h - tile->h) / 2, surface, bank, 1);
				}
			}
		}

		if (!(flags & 0x400)) {
			/* 0x467bcf: the limit run */
			if ((flags & 0x10) && limit > 0.0f) {
				d2_SetClipRect(e->x, SURF[0xc], (int) (e->x + cap->w + limit), SURF[0xe]);
				d2_SharedTempX = (int) (limit / tile->w + 1.0f);
				for (i = 0; i < d2_SharedTempX; i++) {
					d2_DrawSpriteFromSet(e->x + cap->w + tile->w * i, e->y + (knob->h - tile->h) / 2, surface, bank, 4);
				}
				d2_SetClipRect(e->x, SURF[0xc], e->x + cap->w + page, SURF[0xe]);
			}

			if (fill > 0.0f) {
				/* 0x467cee: filled part */
				if (!(flags & 8)) {
					d2_SetClipRect(e->x + cap->w, SURF[0xc], (int) (e->x + cap->w + fill), SURF[0xe]);
					d2_SharedTempX = (int) (fill / tile->w + 1.0f);
					if (e->disabled) {
						for (i = 0; i < d2_SharedTempX; i++) {
							d2_DrawDimmedSpriteFrame(
								e->x + cap->w + tile->w * i,
								e->y + (knob->h - tile->h) / 2,
								surface,
								bank,
								2
							);
						}
					}
					else {
						for (i = 0; i < d2_SharedTempX; i++) {
							d2_DrawSpriteFromSet(
								e->x + cap->w + tile->w * i,
								e->y + (knob->h - tile->h) / 2,
								surface,
								bank,
								2
							);
						}
					}
					d2_SetClipRect(e->x, SURF[0xc], e->x + cap->w + page, SURF[0xe]);
				}
				/* 0x467e39: filled part without a rest run */
				else {
					d2_SetClipRect(e->x + cap->w, SURF[0xc], (int) (e->x + cap->w + fill), SURF[0xe]);
					d2_SharedTempX = (int) (fill / tile->w + 1.0f);
					if (e->disabled) {
						for (i = 0; i < d2_SharedTempX; i++) {
							d2_DrawDimmedSpriteFrame(
								e->x + cap->w + tile->w * i,
								e->y + (knob->h - tile->h) / 2,
								surface,
								bank,
								1
							);
						}
					}
					else {
						for (i = 0; i < d2_SharedTempX; i++) {
							d2_DrawSpriteFromSet(
								e->x + cap->w + tile->w * i,
								e->y + (knob->h - tile->h) / 2,
								surface,
								bank,
								1
							);
						}
					}
				}
			}

			/* 0x467f5c: closing rect of the bar frame */
			d2_SetClipRect(e->x, SURF[0xc], e->x + cap->w * 2 + page, SURF[0xe]);
		}
		else {
			float ratio;
			d2_PackColorForPixelFormat(0xff, 0x80, 0);
			ratio = fill / total * 2.0f;
			if (ratio < 1.0) {
				D2_25_col.r = 0xc4 - (int) (-24.0f * ratio);
				D2_25_col.g = (int) (220.0f * ratio);
				D2_25_col.b = (int) (0.0f * ratio);
			}
			else {
				D2_25_col.r = 0xdc - (int) ((ratio - 1.0) * 194.0);
				D2_25_col.g = 0xdc - (int) ((ratio - 1.0) * 135.0);
				D2_25_col.b = (int) ((ratio - 1.0) * 0.0);
			}
			d2_SetActiveTextColor(D2_25_col.r, D2_25_col.g, D2_25_col.b);

			/* 0x46802e: background quad, then the filled part */
			quad = (int) d2_QueueTexturedQuad(
				e->x,
				e->y + (knob->h - tile->h) / 2,
				e->width,
				e->height,
				(int) d2_WhiteSurface->surface,
				0
			);
			if (quad) {
				d2_SetQuadVertexColor((int*) quad, 1, 1, 1);
			}
			d2_SetClipRect(e->x + cap->w, SURF[0xc], (int) (e->x + cap->w + fill), SURF[0xe]);
			quad = (int) d2_QueueTexturedQuad(
				e->x + cap->w,
				e->y + (knob->h - tile->h) / 2,
				(int) fill,
				e->height,
				(int) d2_WhiteSurface->surface,
				0
			);
			if (quad) {
				d2_SetQuadVertexColor((int*) quad, D2_25_col.r, D2_25_col.g, D2_25_col.b);
			}

			/* 0x468119: bar rect and tick marks */
			d2_SetClipRect(e->x, SURF[0xc], e->x + cap->w + page, SURF[0xe]);
			if (!(flags & 8)) {
				n = (int) (total / tile->w + 1.0f);
				for (i = 0; i < n; i++) {
					d2_DrawSpriteFromSet(e->x + cap->w + tile->w * i, e->y + (knob->h - tile->h) / 2, surface, bank, 1);
				}
			}

			/* 0x4681cc: gauge body rect */
			d2_SetClipRect(e->clip_left, e->clip_top, e->clip_right, e->clip_bottom);
		}

		if (!(flags & 0x20)) {
			/* 0x4681f0: end mark hit test */
			if (d2_CurrentElementId == e->value_000 && !(flags & 0x40)) {
				if (e->value_050 && FLD(e->value_050, 0x198)) {
					mx = d2_SliderCaptureX;
				}
				else {
					mx = d2_MouseX;
				}
				if (arrow) {
					if (mx >= e->x && mx < e->x + arrow->w) {
						left = 1;
					}
					else if (mx >= e->x + e->width - arrow->w && mx < e->x + e->width) {
						right = 1;
					}
				}
				else {
					if (mx >= e->x && mx < e->x + knob->w) {
						left = 1;
					}
					else if (mx >= e->x + e->width - knob->w && mx < e->x + e->width) {
						right = 1;
					}
				}
			}
			*((char*) e + 0x2ec) = left;
			*((char*) e + 0x2ed) = right;
			if (e->value_060) {
				d2_DrawDimmedSpriteFrame(e->x, e->y + (knob->h - cap->h) / 2, surface, bank, 0);
				if (!d2_DrawDimmedSpriteFrame(e->x + cap->w + page, e->y + (knob->h - cap->h) / 2, surface, bank, 5)) {
					d2_DrawDimmedSpriteFrame(e->x + cap->w + page, e->y + (knob->h - cap->h) / 2, surface, bank, 0);
				}
			}
			else {
				d2_DrawSpriteFromSet(e->x, e->y + (knob->h - cap->h) / 2, surface, bank, 0);
				if (!d2_DrawSpriteFromSet(e->x + cap->w + page, e->y + (knob->h - cap->h) / 2, surface, bank, 5)) {
					d2_DrawSpriteFromSet(e->x + cap->w + page, e->y + (knob->h - cap->h) / 2, surface, bank, 0);
				}
			}

			/* 0x46843c: highlighted end marks */
			if (left) {
				if (arrow) {
					d2_DrawHighlightSprite(e->x, e->y + (knob->h - cap->h) / 2, surface, bank, 6);
				}
				else {
					d2_DrawHighlightSprite(e->x, e->y + (knob->h - cap->h) / 2, surface, bank, 3);
				}
			}
			else if (right) {
				d2_SetClipRect(e->clip_left, e->clip_top, e->clip_right, e->clip_bottom);
				if (arrow) {
					d2_DrawHighlightSprite(
						e->x + e->width - arrow->w,
						e->y + (arrow->h - cap->h) / 2,
						surface,
						bank,
						7
					);
				}
				else {
					n = cap->h;
					d2_DrawHighlightSprite(e->x + e->width - knob->w, e->y + (knob->h - n) / 2, surface, bank, 3);
				}
			}
		}

		/* 0x468554: knob and label text */
		if (!(flags & 0x48)) {
			pos = (int) fill;
			d2_DrawSpriteFromSet(e->x + (cap->w - knob->w / 2 + pos), e->y, surface, bank, 3);
			if (*((char*) e + 0xe8)) {
				d2_GetValueGaugeStepLabel(slotIndex, value, buf);
				if (e->font) {
					d2_SelectFont(e->font);
				}
				else {
					d2_SelectFont(d2_DefaultFontId + 1);
				}
				d2_DrawWordWrappedText(
					e->x + (cap->w - knob->w / 2 + pos),
					e->y + knob->h / 2 - d2_FontHeight / 2 + 1,
					knob->w,
					knob->h,
					surface,
					buf,
					8
				);
			}
			else {
				if (e->font) {
					d2_SelectFont(e->font);
				}
				else {
					d2_SelectFont(d2_DefaultFontId + 1);
				}
				tx = e->x + (cap->w - knob->w / 2 + pos);
				ty = e->y + knob->h / 2 - d2_FontHeight / 2 + 2;
				if (flags & 0x1000) {
					sprintf(buf, "%i%%", value);
				}
				else if (flags & 0x800) {
					sprintf(buf, "%i%%", (int) (value * 100.0f / max + 0.5));
				}
				else {
					sprintf(buf, "%i", value);
				}
				d2_DrawWordWrappedText(tx, ty, knob->w, knob->h, surface, buf, 8);
			}
		}

		/* 0x468700: value, minimum and maximum numbers */
		if (flags & 4) {
			d2_SetClipRect(0, 0, SURF[1], SURF[2]);
			if (e->font) {
				d2_SelectFont(e->font);
			}
			else if (e->parent) {
				d2_SelectFont(FLD(e->parent, 0x28c));
			}
			else {
				d2_SelectFont(d2_DefaultFontId + 1);
			}
			if (e->value_074) {
				itoa(value, num, 10);
				d2_SetClipRect(0, 0, *(int*) &d2_ViewportWidth, *(int*) &d2_ScreenHeight);
				d2_DrawDefaultFontText(e->x + (int) fill, e->y - 0x10, surface, num, 0);
			}
			sprintf(num, "%i", min);
			n = (d2_FontHeight - cap->h) / 2 - 1;
			d2_DrawDefaultFontText(e->x - d2_MeasureTextWidth(num, d2_CurrentFont) - 4, e->y - n, surface, num, 0);
			sprintf(num, "%i", max);
			d2_DrawDefaultFontText(e->x + e->width + 4, e->y - n, surface, num, 0);
		}

		/* 0x46882f: trailing text of the element */
		text = (char*) e + 0xa8;
		if (*text) {
			align = 8;
			d2_SetClipRect(0, 0, SURF[1], SURF[2]);
			if (e->font) {
				d2_SelectFont(e->font);
			}
			else {
				d2_SelectFont(d2_DefaultFontId + 1);
			}
			tx = e->x;
			ty = e->y - 0xd;
			width = e->width;
			if (flags & 0x80) {
				width = d2_MeasureTextWidth(text, d2_DefaultFontId);
				tx = e->x - width - 0x18;
				ty = e->y;
				align = 0x10;
			}
			d2_DrawWordWrappedText(tx, ty, width, 0x20, surface, text, align);
		}
	}
	else if (flags & 1) {
		/* 0x4688dc: vertical gauge */
		total = (float) page;
		if (total - fill > 0.0f && !(flags & 8)) {
			d2_SharedTempY = (int) (total / tile->h + 1.0f);
			for (i = 0; i < d2_SharedTempY; i++) {
				d2_DrawSpriteFromSet(
					e->x + (knob->w - tile->w) / 2,
					e->y + cap->h + tile->h * (i - 1),
					surface,
					bank,
					1
				);
			}
		}
		/* 0x468997: the limit run */
		if ((flags & 0x10) && limit > 0.0f) {
			d2_SetClipRect(e->x, e->y + cap->h, e->x + e->width, e->y - cap->h + e->height);
			d2_SharedTempY = (int) (limit / tile->h + 1.0f);
			for (i = 0; i < d2_SharedTempY; i++) {
				n = tile->w;
				d2_DrawSpriteFromSet(
					e->x + (knob->w - n) / 2,
					(int) (e->y + tile->h * i + (e->height - limit - cap->h)),
					surface,
					bank,
					4
				);
			}
		}
		/* 0x468a74: the filled part */
		if (fill > 0.0f) {
			d2_SetClipRect(e->x, (int) (e->y + e->height - cap->h - fill), e->x + e->width, e->y + e->height - cap->h);
			d2_SharedTempY = (int) (fill / tile->h + 1.0f);
			for (i = 0; i < d2_SharedTempY; i++) {
				d2_DrawSpriteFromSet(
					e->x + (knob->w - tile->w) / 2,
					(int) (tile->h * i + e->y + (e->height - fill - cap->h)),
					surface,
					bank,
					1
				);
			}
		}
	}

	e->value_074 = 0;
}
#endif

/* --- d2_SetValueGaugeLabel.c --- */

/* Offset of the label of a value gauge. */
#ifdef REBREW_GOLD
#define GAUGE_LABEL 0x9c
#else
#define GAUGE_LABEL 0xa8
#endif

/* ADDRESS: GOLD 0x0046bc60 */
/* ADDRESS: GOLDDETL 0x0045c500 */
/* ADDRESS: GOLDDE 0x0046bc70 */
void d2_SetValueGaugeLabel(int index, char* label)
{
	strncpy((char*) &((D2_GUI_CONTROL*) d2_Controls)[index] + GAUGE_LABEL, label, 0x3f);
}

/* --- d2_SetValueGaugeStepLabels.c --- */

/* Offset of the step labels of a value gauge. */
#ifdef REBREW_GOLD
#define GAUGE_STEP_LABELS 0xdc
#else
#define GAUGE_STEP_LABELS 0xe8
#endif

/* ADDRESS: GOLD 0x0046bc90 */
/* ADDRESS: GOLDTL 0x00468bb0 */
/* ADDRESS: GOLDDETL 0x0045c530 */
/* ADDRESS: GOLDDE 0x0046bca0 */
void d2_SetValueGaugeStepLabels(int index, int labelCount, ...)
{
	char* control;
	int i;
	va_list args;

	control = (char*) &((D2_GUI_CONTROL*) d2_Controls)[index];
	control[GAUGE_STEP_LABELS] = 0;
	va_start(args, labelCount);
	for (i = 0; i < labelCount; i++) {
		strcat(control + GAUGE_STEP_LABELS, va_arg(args, char*));
		strcat(control + GAUGE_STEP_LABELS, "|");
	}
	va_end(args);
}

/* --- d2_GetValueGaugeStepLabel.c --- */
#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDTL 0x00468c30 */
/* ADDRESS: GOLDDETL 0x0045c5b0 */
void d2_GetValueGaugeStepLabel(int slot, int n, char* out)
{
	char buf[0x400];
	char* p;
	char* q;
	int i;

	i = 0;
	strcpy(buf, (char*) &((D2_CONTROL_TL*) d2_Controls)[slot] + 0xe8);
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
#endif

/* --- d2_SetValueGaugeFlags.c --- */

/* ADDRESS: GOLD 0x0046bdc0 */
/* ADDRESS: GOLDTL 0x00468cd0 */
/* ADDRESS: GOLDDETL 0x0045c650 */
/* ADDRESS: GOLDDE 0x0046bdd0 */
void d2_SetValueGaugeFlags(int index, int flags)
{
	((D2_GUI_CONTROL*) d2_Controls)[index].payload.fields.value_098 = flags;
}

/* --- d2_CreateTextButton.c --- */
typedef struct {
	char pad00[0x52];
	short f52;
} D2_RES_DEF;
/* SIZE 0x54 */

typedef struct {
	int i[0x2f4 / 4];
} D2_TEXT_BTN_ENT;
/* SIZE 0x2f4 */

typedef struct {
	char pad00[0x52];
	short f52;
} D2_TEXT_BTN_DEF;
/* SIZE 0x54 */

#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h" /* 0x00fb9070 */
#endif
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h" /* 0x00fb9072 */
#endif

#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif

int d2_AllocGuiElement(void);
int d2_AllocateElement(void);
void* d2_GetResourceData(int);
void d2_SetControlText(int id, char* text);
void d2_AddRefcount(int);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0046bdf0 */
/* ADDRESS: GOLDDE 0x0046be00 */
int d2_CreateTextButton(int x, int y, int resourceId, int text)
{
	int idx;

	idx = d2_AllocGuiElement();
	d2_Controls[idx].kind = d2_CONTROL_TEXT_BUTTON;
	d2_Controls[idx].f4c = 1;
	d2_Controls[idx].flags = 3;
	d2_Controls[idx].x = x;
	d2_Controls[idx].f16 = ((D2_RES_DEF*) d2_FileObjTable)[resourceId].f52;
	d2_Controls[idx].y = y;
	d2_Controls[idx].f08 = resourceId;
	d2_Controls[idx].f22 = 0;
	d2_Controls[idx].f24 = d2_ScreenHeight;
	d2_Controls[idx].f1e = 0;
	d2_Controls[idx].f20 = d2_ViewportWidth;
	d2_Controls[idx].font = d2_DefaultFontId;
	d2_Controls[idx].data = (char*) d2_GetResourceData(resourceId);
	d2_SetControlText(idx, (char*) text);
	d2_AddRefcount(resourceId);
	return idx;
}
#else
/* ADDRESS: GOLDTL 0x00468cf0 */
/* ADDRESS: GOLDDETL 0x0045c670 */
int d2_CreateTextButton(int x, int y, int resourceId, int text)
{
	int idx;

	idx = d2_AllocateElement();
	((D2_TEXT_BTN_ENT*) d2_Controls)[idx].i[0x20 / 4] = 9;
	((D2_TEXT_BTN_ENT*) d2_Controls)[idx].i[0x5c / 4] = 1;
	((D2_TEXT_BTN_ENT*) d2_Controls)[idx].i[0x1d0 / 4] = 3;
	((D2_TEXT_BTN_ENT*) d2_Controls)[idx].i[0x10 / 4] = x;
	((D2_TEXT_BTN_ENT*) d2_Controls)[idx].i[0x1c / 4] = ((D2_TEXT_BTN_DEF*) d2_FileObjTable)[resourceId].f52;
	((D2_TEXT_BTN_ENT*) d2_Controls)[idx].i[0x14 / 4] = y;
	((D2_TEXT_BTN_ENT*) d2_Controls)[idx].i[0x8 / 4] = resourceId;
	((D2_TEXT_BTN_ENT*) d2_Controls)[idx].i[0x30 / 4] = 0;
	((D2_TEXT_BTN_ENT*) d2_Controls)[idx].i[0x34 / 4] = d2_ScreenHeight;
	((D2_TEXT_BTN_ENT*) d2_Controls)[idx].i[0x28 / 4] = 0;
	((D2_TEXT_BTN_ENT*) d2_Controls)[idx].i[0x2c / 4] = d2_ViewportWidth;
	((D2_TEXT_BTN_ENT*) d2_Controls)[idx].i[0x84 / 4] = d2_DefaultFontId;
	((D2_TEXT_BTN_ENT*) d2_Controls)[idx].i[0xc / 4] = (int) d2_GetResourceData(resourceId);
	d2_SetControlText(idx, (char*) text);
	d2_AddRefcount(resourceId);
	return idx;
}
#endif

/* --- d2_AddWindowTextButton.c --- */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0046bf00 */
/* ADDRESS: GOLDDE 0x0046bf10 */
int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, char* text, int windowId)
{
	int windowOffset;
	int buttonId;

	windowOffset = windowId * 964;
	buttonId = d2_CreateTextButton(
		offsetX + *(short*) (windowOffset + ((int) d2_Windows + 0x4)),
		offsetY + *(short*) (windowOffset + ((int) d2_Windows + 0x6)),
		resourceId,
		(int) text
	);
	d2_AddWindowChild(buttonId, windowId);
	return buttonId;
}
#else
#include "Develop/Units/d2.v1/d2_window_view.h"

/* ADDRESS: GOLDTL 0x00468df0 */
/* ADDRESS: GOLDDETL 0x0045c770 */
int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, char* text, int win)
{
	int buttonId;

	buttonId = d2_CreateTextButton(
		((D2_WIN*) d2_Windows)[win].left + offsetX,
		((D2_WIN*) d2_Windows)[win].top + offsetY,
		resourceId,
		(int) text
	);
	d2_AddWindowChild(buttonId, win);
	return buttonId;
}
#endif

/* --- d2_DrawTextButton.c --- */
/* Draws one minimap/office slot: resolves the slot record from the global
 * table, picks the frame colour, draws the glyph runs and finally the label. */

typedef struct Glyph {
	unsigned short id;
	unsigned short width;
	unsigned short pad4;
	unsigned short height;
} Glyph;

void* d2_GetBankEntry(char* font, int c);
#if !defined(REBREW_GOLD)
int d2_DrawSpriteFromSet(int x, int y, int surf, void* font, int c);
#endif
#if defined(REBREW_GOLD)
typedef struct GlyphGold {
	unsigned short f0;
	unsigned short f2;
	unsigned short f4;
	unsigned short width;
	unsigned short f8;
	unsigned short height;
} GlyphGold;

void* d2_GetResourceBankEntry(void* font, unsigned short c);
#endif

/* ADDRESS: GOLDTL 0x00468e40 */
/* ADDRESS: GOLDDETL 0x0045c7c0 */
/* ADDRESS: GOLD 0x0046bf50 */
/* ADDRESS: GOLDDE 0x0046bf60 */
void d2_DrawTextButton(int slotIndex, int surface)
{
#if defined(REBREW_GOLD)
	D2_GUI_CONTROL* slot;
	char* font;
	GlyphGold* leftGlyph;
	GlyphGold* rightGlyph;
	GlyphGold* middleGlyph;
	int innerWidth;
	int flags;
	int glyphBase;
	int textFlags;
	int i;

	glyphBase = 0;
	textFlags = 8;
	slot = &((D2_GUI_CONTROL*) d2_Controls)[slotIndex];
	flags = slot->flags_1d0;
	if ((flags & 2) && tp_d2_SelectedControl == 0) {
		if (!((&((D2_GUI_CONTROL*) d2_Controls)[d2_CurrentElementId] != slot) && slot->value_038 == 0) &&
			slot->disabled == 0) {
			if (flags & 1) {
				slot->value_03c = 1;
			}
		}
		else if (flags & 1) {
			slot->value_03c = 0;
		}
	}
	if (!(flags & 2) && slot->value_058 != 0 && slot->disabled == 0) {
		slot->value_03c = slot->value_038;
	}
	if (slot->value_03c != 0) {
		textFlags |= 2;
	}
	else if (slot->value_060 != 0) {
		textFlags |= 1;
	}
	d2_SelectFont(slot->font);
	font = (char*) slot->data;
	leftGlyph = d2_GetResourceBankEntry(font, 0);
	rightGlyph = d2_GetResourceBankEntry(font, 1);
	middleGlyph = d2_GetResourceBankEntry(font, 2);
	innerWidth = (slot->width - rightGlyph->width) - leftGlyph->width;
	if (slot->value_03c != 0) {
		glyphBase = 3;
	}
	((int (*)(int, int, int, void*, unsigned char))
		 d2_DrawSpriteFromSet)(slot->x, slot->y, surface, font, (unsigned char) glyphBase);
	((int (*)(int, int, int, void*, unsigned char)) d2_DrawSpriteFromSet)(
		(slot->width - rightGlyph->width) + slot->x,
		slot->y,
		surface,
		font,
		(unsigned char) (glyphBase + 1)
	);

	d2_SetClipRect(slot->x + leftGlyph->width - 1, d2_ClipTop, slot->x + leftGlyph->width + innerWidth, d2_ClipBottom);
	i = 0;
	if (0.0 < (double) (innerWidth / middleGlyph->width) + 0.5) {
		do {
			((int (*)(int, int, int, void*, unsigned char)) d2_DrawSpriteFromSet)(
				middleGlyph->width * i + leftGlyph->width + slot->x,
				slot->y,
				surface,
				font,
				(unsigned char) (glyphBase + 2)
			);
			i++;
		} while ((double) i < (double) (innerWidth / middleGlyph->width) + 0.5);
	}
	d2_DrawWordWrappedText(
		slot->x,
		((leftGlyph->height >> 1) - d2_FontHeight / 2) + 1 + slot->y,
		slot->width,
		slot->height,
		surface,
		(char*) &slot->payload,
		textFlags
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

/* --- d2_CenterElement.c --- */
/* y = s->y assigned after x in each arm schedules the load between the two */
/* divisions. */

typedef struct D2_CENTER_PARENT_RECT {
	int pad0;
	int left;
	int pad8;
	int width;
} D2_CENTER_PARENT_RECT;

typedef struct D2_CENTER_ELEMENT_SLOT {
	char pad0[0x14];
	int y;
	int width;
	char pad1c[0x40 - 0x1c];
	D2_CENTER_PARENT_RECT* link;
	char pad44[0x6c - 0x44];
	int used;
	char pad70[0x2f4 - 0x70];
} D2_CENTER_ELEMENT_SLOT;
/* SIZE 0x2f4 */

#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif

void d2_PositionControl(D2_COORD x, D2_COORD y, int slot);
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
/* ADDRESS: GOLDDETL 0x0045ca10 */
/* ADDRESS: GOLD 0x0046c1c0 */
/* ADDRESS: GOLDDE 0x0046c1d0 */
void d2_CenterElement(int slot)
{
#if defined(REBREW_GOLD)
	char* s;
	char* r;
	int x, y;

	s = (char*) &d2_Controls[slot];
	if (*(int*) (s + 0x5c) != 0) {
		r = *(char**) (s + 0x30);
		if (r != 0) {
			x = *(short*) (r + 8) / 2 - *(short*) (s + 0x14) / 2 + *(short*) (r + 4);
			y = *(short*) (s + 0x12);
		}
		else {
			x = d2_ViewportWidth / 2 - *(short*) (s + 0x14) / 2;
			y = *(short*) (s + 0x12);
		}
		d2_PositionControl(x, y, slot);
	}
#else
	D2_CENTER_ELEMENT_SLOT* s;
	D2_CENTER_PARENT_RECT* r;
	int x;
	int y;

	s = (D2_CENTER_ELEMENT_SLOT*) &((D2_CONTROL_TL*) d2_Controls)[slot];
	if (((D2_CONTROL_TL*) s)->value_06c != 0) {
		r = ((D2_CONTROL_TL*) s)->parent;
		if (r != 0) {
			x = r->width / 2 - ((D2_CONTROL_TL*) s)->width / 2 + r->left;
			y = ((D2_CONTROL_TL*) s)->y;
		}
		else {
			x = d2_ViewportWidth / 2 - ((D2_CONTROL_TL*) s)->width / 2;
			y = ((D2_CONTROL_TL*) s)->y;
		}
		d2_PositionControl(x, y, slot);
	}
#endif
}

/* --- d2_SetElementWidth.c --- */
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"

#include <stddef.h>

typedef char GUI_GROESSE_PRUEFUNG[sizeof(GuiEnt) == 0x2ec ? 1 : -1];
typedef char GUI_BREITE_PRUEFUNG[offsetof(GuiEnt, w) == 0x14 ? 1 : -1];

/* ADDRESS: GOLD 0x0046c250 */
/* ADDRESS: GOLDDE 0x0046c260 */
void d2_SetElementWidth(int element, int breite)
{
	d2_Controls[element].w = breite;
	d2_CenterElement(element);
}
#else
#include "Develop/Units/d2.v1/d2_gui.h"
/* ADDRESS: GOLDTL 0x00469110 */
/* ADDRESS: GOLDDETL 0x0045ca90 */
void d2_SetElementWidth(int index, int width)
{
	((D2_CONTROL_TL*) d2_Controls)[index].width = width;
	d2_CenterElement(index);
}
#endif

/* --- d2_CreateBitmapElement.c --- */
#ifdef REBREW_GOLD
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/control_kinds.h"
void* memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* The DirectDraw clients keep the pixels in memory instead of a surface. */
/* ADDRESS: GOLD 0x0046c280 */
/* ADDRESS: GOLDDE 0x0046c290 */
int d2_CreateBitmapElement(int x, int y, int w, int h, char* src)
{
	int idx;
	int size;

	idx = d2_AllocGuiElement();
	((D2_GUI_CONTROL*) d2_Controls)[idx].kind = d2_CONTROL_BITMAP_ELEMENT;
	((D2_GUI_CONTROL*) d2_Controls)[idx].x = x;
	((D2_GUI_CONTROL*) d2_Controls)[idx].y = y;
	((D2_GUI_CONTROL*) d2_Controls)[idx].height = h;
	((D2_GUI_CONTROL*) d2_Controls)[idx].width = w;
	((D2_GUI_CONTROL*) d2_Controls)[idx].value_008 = -1;
	((D2_GUI_CONTROL*) d2_Controls)[idx].clip_top = 0;
	((D2_GUI_CONTROL*) d2_Controls)[idx].clip_bottom = d2_ScreenHeight;
	((D2_GUI_CONTROL*) d2_Controls)[idx].clip_left = 0;
	((D2_GUI_CONTROL*) d2_Controls)[idx].clip_right = d2_ViewportWidth;
	size = w * h * 2;
	((D2_GUI_CONTROL*) d2_Controls)[idx].payload.fields.value_08c = (int) m_alloc(size, "d2:raw");
	if (src != 0) {
		memcpy((char*) ((D2_GUI_CONTROL*) d2_Controls)[idx].payload.fields.value_08c, src, size);
	}
	return idx;
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/control_kinds.h"
void* memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

/* SIZE 0x5c */
typedef struct {
	int x0;
	int w;
	int h;
	char pc[0x1c];
	int x28;
	char p2c[0x30];
} Desc;

/* SIZE 0x20 */
typedef struct {
	char p0[0x10];
	int pitch;
	char p14[8];
	short* bits;
} Surf;

/* SIZE 0x2f4 */
typedef struct {
	char p0[8];
	int x08;
	char pc[4];
	int x10;
	int x14;
	int x18;
	int x1c;
	int x20;
	char p24[4];
	int x28;
	int x2c;
	int x30;
	int x34;
	char p38[0x54];
	Surf* surf;
	char p90[0x264];
} Tile;

#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif

int d2_AllocateElement(void);
void* d2_CreateSurface(int*, int);
int d2_LockSurface(void*);
int d2_UnlockSurface(void*);
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
__inline static void fill0(char* dst, int size)
{
	char* d;
	int n;

	d = dst;
	n = size;
	/*
	 * TODO: replace this inline-asm fill with proper C once a spelling is
	 * found; no msvc6 C memset form emits the prelude
	 * (archived docs/codegen-walls.md section 6b).
	 */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (d);
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	__asm {
		mov edi, d           ; edi = destination
		mov ebx, n           ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L1         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L1:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
#endif
}

/* ADDRESS: GOLDTL 0x00469140 */
/* ADDRESS: GOLDDETL 0x0045cac0 */
int d2_CreateBitmapElement(int x, int y, int w, int h, char* src)
{
	int idx;
	Desc desc;
	Surf* s;
	int i;

	idx = d2_AllocateElement();
	((D2_GUI_CONTROL*) d2_Controls)[idx].kind = d2_CONTROL_BITMAP_ELEMENT;
	((D2_GUI_CONTROL*) d2_Controls)[idx].x = x;
	((D2_GUI_CONTROL*) d2_Controls)[idx].y = y;
	((D2_GUI_CONTROL*) d2_Controls)[idx].height = h;
	((D2_GUI_CONTROL*) d2_Controls)[idx].width = w;
	((D2_GUI_CONTROL*) d2_Controls)[idx].value_008 = -1;
	((D2_GUI_CONTROL*) d2_Controls)[idx].clip_top = 0;
	((D2_GUI_CONTROL*) d2_Controls)[idx].clip_bottom = d2_ScreenHeight;
	((D2_GUI_CONTROL*) d2_Controls)[idx].clip_left = 0;
	((D2_GUI_CONTROL*) d2_Controls)[idx].clip_right = d2_ViewportWidth;
	fill0((char*) &desc, 0x5c);
	desc.h = h;
	desc.w = w;
	desc.x28 = 0x17;
	*(Surf**) &((D2_GUI_CONTROL*) d2_Controls)[idx].payload.fields.value_08c = d2_CreateSurface((int*) &desc, 0);
	s = *(Surf**) &((D2_GUI_CONTROL*) d2_Controls)[idx].payload.fields.value_08c;
	if (d2_LockSurface(s)) {
		for (i = 0; i < h; i++) {
			memcpy(s->bits + s->pitch * i, src + i * w * 2, w * 2);
		}
		d2_UnlockSurface(*(Surf**) &((D2_GUI_CONTROL*) d2_Controls)[idx].payload.fields.value_08c);
	}
	return idx;
}
#endif

/* --- d2_AddWindowBitmapElement.c --- */
#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDTL 0x004692c0 */
/* ADDRESS: GOLDDETL 0x0045cc40 */
int d2_AddWindowBitmapElement(int dx, int dy, int width, int height, int src, int win)
{
	int r;

	r = d2_CreateBitmapElement(
		((D2_WIN*) d2_Windows)[win].left + dx,
		((D2_WIN*) d2_Windows)[win].top + dy,
		width,
		height,
		(char*) src
	);
	d2_AddWindowChild(r, win);
	return r;
}
#endif

/* --- d2_DrawBitmapElement.c --- */
typedef struct D2_37_Slot {
	char pad0[0x10];
	int x;
	int y;
	int w;
	int h;
	char pad20[0x8c - 0x20];
	char* surf;
	char pad90[0x2f4 - 0x90];
} D2_37_Slot;
/* SIZE 0x2f4 */

typedef struct Rect4 {
	int left;
	int top;
	int right;
	int bottom;
} Rect4;
/* SIZE 0x10 */

#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif

void* d2_QueueTexturedQuad(int x, int y, int w, int h, int tex, void* r);
void d2_SetQuadVertexColor(int* p, unsigned char r, unsigned char g, unsigned char b);
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"
#endif

/* ADDRESS: GOLDTL 0x00469320 */
/* ADDRESS: GOLDDETL 0x0045cca0 */
/* ADDRESS: GOLD 0x0046c3e0 */
/* ADDRESS: GOLDDE 0x0046c3f0 */
void d2_DrawBitmapElement(int slot, int surface)
{
#if defined(REBREW_GOLD)
	char* e;
	int y0;
	int y1;
	int i;

	e = (char*) &d2_Controls[slot];
	y0 = 0;
	y1 = *(short*) (e + 0x16);
	if (*(short*) (e + 0x12) + y1 > *(short*) (e + 0x24)) {
		y1 = *(short*) (e + 0x24) - *(short*) (e + 0x12);
	}
	else if (*(short*) (e + 0x12) < *(short*) (e + 0x22)) {
		y0 = *(short*) (e + 0x22) - *(short*) (e + 0x12);
	}
	for (i = y0; i < y1; i++) {
		memcpy(
			*(short**) ((char*) surface + 0x1c) + (*(short*) (e + 0x12) + i) * *(int*) ((char*) surface + 0x10) +
				*(short*) (e + 0x10),
			*(short**) (e + 0x7c) + *(short*) (e + 0x14) * i,
			*(short*) (e + 0x14) * 2
		);
	}
#else
	Rect4 rc;
	void* p;

	rc.left = 0;
	rc.right = *(int*) (((D2_37_Slot*) d2_Controls)[slot].surf + 0x54);
	rc.top = 0;
	rc.bottom = *(int*) (((D2_37_Slot*) d2_Controls)[slot].surf + 0x58);
	p = d2_QueueTexturedQuad(
		((D2_37_Slot*) d2_Controls)[slot].x,
		((D2_37_Slot*) d2_Controls)[slot].y,
		((D2_37_Slot*) d2_Controls)[slot].w,
		((D2_37_Slot*) d2_Controls)[slot].h,
		*(int*) (((D2_37_Slot*) d2_Controls)[slot].surf + 0x20),
		&rc
	);
	if (p) {
		d2_SetQuadVertexColor(p, 0xff, 0xff, 0xff);
	}
#endif
}

/* --- d2_CreateRadioGroup.c --- */
#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

#include <stdarg.h>
typedef D2_RADIO_GROUP Group;
/* SIZE 0x8c */

typedef struct D2_38_Slot {
	char pad0[0x58];
	int dirty;
	char pad5c[0x1d0 - 0x5c];
	int flags;
	char pad1d4[0x2f4 - 0x1d4];
} D2_38_Slot;
/* SIZE 0x2f4 */

extern D2_RADIO_GROUP g_102cbc4[8];

#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* ADDRESS: GOLD 0x0046c480 */
/* ADDRESS: GOLDDE 0x0046c490 */
int d2_CreateRadioGroup(int n, ...)
{
	int i;
	int j;
	va_list ap;

	for (i = 0; i < 8; i++) {
		if (g_102cbc4[i].count == 0) {
			break;
		}
	}
	if (i >= 8) {
		return -1;
	}
	if (n > 0x20) {
		ReportMessage("d2_CreateRadioGroup: Too many objecthandles...");
		return -1;
	}
	g_102cbc4[i].count = n;
	g_102cbc4[i].sel = -1;
	va_start(ap, n);
	for (j = 0; j < n; j++) {
		g_102cbc4[i].ids[j] = va_arg(ap, int);
		((D2_CONTROL_GOLD*) d2_Controls)[g_102cbc4[i].ids[j]].value_048 = 1;
		((D2_CONTROL_GOLD*) d2_Controls)[g_102cbc4[i].ids[j]].flags_1c0 &= ~2;
	}
	va_end(ap);
	return i;
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

#include <stdarg.h>
typedef D2_RADIO_GROUP Group;
/* SIZE 0x8c */

typedef struct D2_38_Slot {
	char pad0[0x58];
	int dirty;
	char pad5c[0x1d0 - 0x5c];
	int flags;
	char pad1d4[0x2f4 - 0x1d4];
} D2_38_Slot;
/* SIZE 0x2f4 */

extern D2_RADIO_GROUP g_102cbc4[8];

#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* ADDRESS: GOLDTL 0x004693b0 */
/* ADDRESS: GOLDDETL 0x0045cd30 */
int d2_CreateRadioGroup(int n, ...)
{
	int i;
	int j;
	va_list ap;

	for (i = 0; i < 8; i++) {
		if (g_102cbc4[i].count == 0) {
			break;
		}
	}
	if (i >= 8) {
		return -1;
	}
	if (n > 0x20) {
		ReportMessage("d2_CreateRadioGroup: Too many objecthandles...");
		return -1;
	}
	g_102cbc4[i].count = n;
	g_102cbc4[i].sel = -1;
	va_start(ap, n);
	for (j = 0; j < n; j++) {
		g_102cbc4[i].ids[j] = va_arg(ap, int);
		((D2_CONTROL_TL*) d2_Controls)[g_102cbc4[i].ids[j]].value_058 = 1;
		((D2_CONTROL_TL*) d2_Controls)[g_102cbc4[i].ids[j]].flags_1d0 &= ~2;
	}
	va_end(ap);
	return i;
}
#endif

/* --- d2_AddToRadioGroup.c --- */

typedef struct RadioGroupGold {
	int count;
	int sel;
	int ids[33];
} RadioGroupGold;
/* SIZE 0x8c */

extern RadioGroupGold g_00fa5aa4[8]; /* 0x00fa5aa4 */
extern D2_RADIO_GROUP g_102cbc4[8];

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0046c550 */
/* ADDRESS: GOLDDE 0x0046c560 */
void d2_AddToRadioGroup(int g, int id)
{
	g_00fa5aa4[g].ids[g_00fa5aa4[g].count] = id;
	d2_Controls[id].dirty = 1;
	d2_Controls[id].flags &= ~2;
	g_00fa5aa4[g].count++;
	if (g_00fa5aa4[g].sel == -1) {
		d2_SelectRadioGroup(g, 0);
	}
}
#else
/* ADDRESS: GOLDTL 0x00469470 */
/* ADDRESS: GOLDDETL 0x0045cdf0 */
void d2_AddToRadioGroup(int g, int id)
{
	g_102cbc4[g].ids[g_102cbc4[g].count] = id;
	((D2_CONTROL_TL*) d2_Controls)[id].value_058 = 1;
	((D2_CONTROL_TL*) d2_Controls)[id].flags_1d0 &= ~2;
	g_102cbc4[g].count++;
	if (g_102cbc4[g].sel == -1) {
		d2_SelectRadioGroup(g, 0);
	}
}
#endif

/* --- d2_ClearRadioGroup.c --- */

#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLDDETL 0x0045ce90 */
/* ADDRESS: GOLDDE 0x0046c600 */
void d2_ClearRadioGroup(int i)
{
	memset((d2_RadioGroups + i * 140), 0, 0x8c);
}

/* --- d2_SetRadioGroupEnabled.c --- */
#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDTL 0x00469540 */
void d2_SetRadioGroupEnabled(int g, int flag)
{
	int j;

	for (j = 0; j < *(int*) (((char*) g_102cbc4) + g * 0x8c); j++) {
		*&((D2_CONTROL_TL*) d2_Controls)[((int*) (((char*) g_102cbc4) + g * 0x8c + 8))[j]].disabled = flag == 0;
	}
}
#endif

/* --- d2_SelectRadioGroup.c --- */

/* ADDRESS: GOLD 0x0046c620 */
/* ADDRESS: GOLDTL 0x004695a0 */
/* ADDRESS: GOLDDETL 0x0045cec0 */
/* ADDRESS: GOLDDE 0x0046c630 */
void d2_SelectRadioGroup(int g, int sel)
{
	int i;

	for (i = 0; i < g_102cbc4[g].count; i++) {
		if (i != sel) {
			d2_SetElementValue(g_102cbc4[g].ids[i], 0);
		}
		else {
			d2_SetElementValue(g_102cbc4[g].ids[i], 1);
		}
	}
	g_102cbc4[g].sel = sel;
}

/* --- d2_GetRadioGroupSelection.c --- */
/* d2_GetRadioGroupSelection: table entry at VA_102CBC8 + arg*140. */

/* ADDRESS: GOLD 0x0046c690 */
/* ADDRESS: GOLDTL 0x00469610 */
/* ADDRESS: GOLDDETL 0x0045cf30 */
/* ADDRESS: GOLDDE 0x0046c6a0 */
int d2_GetRadioGroupSelection(int a)
{
	return *(int*) ((char*) d2_RadioGroupItems + a * 140);
}

/* --- d2_UpdateRadioGroup.c --- */
extern int io_MouseWheelDown, io_MouseWheelUp, d2_CurrentElementId, d2_HoverWheelWindow, io_LeftButtonPressed,
	io_LeftButtonClicked;
#if !defined(REBREW_GOLD)
extern D2_RADIO_GROUP g_102cbc4[8];
#endif
void d2_SelectRadioGroup(int, int);
int io_SetMouseCursorPos(int, int);

#if defined(REBREW_GOLD)
extern char io_LastKeyScancode;
extern int tp_d2_SelectedControl;

/* Gold keeps the groups after a flags word at d2_RadioGroups. */
#define g_102cbc4 ((D2_RADIO_GROUP*) (d2_RadioGroups + 4))

typedef struct RadioCtrlGold {
	int id;
	int pad04;
	int value_008;
	void* data;
	short x;
	short y;
	short width;
	short height;
	int kind;
	char pad1c[0x1c0 - 0x1c];
	int flags_1c0;
	char pad1c4[0x2ec - 0x1c4];
} RadioCtrlGold;

typedef RadioCtrlGold RADIO_CONTROL;
#define RADIO_HALF 0.5f
#else
typedef D2_CONTROL_TL RADIO_CONTROL;
#define RADIO_HALF 0.5
#endif

extern int d2_RadioGroupCursorInit, d2_RadioGroupLastMouseX, d2_RadioGroupLastMouseY;
#define RADIO_MOUSE_STATE ((int) &d2_RadioGroupCursorInit)
#define RADIO_LAST_CURSOR_X ((int) &d2_RadioGroupLastMouseX)
#define RADIO_LAST_CURSOR_Y ((int) &d2_RadioGroupLastMouseY)

/* ADDRESS: GOLD 0x0046c6b0 */
/* ADDRESS: GOLDTL 0x00469630 */
/* ADDRESS: GOLDDETL 0x0045cf50 */
/* ADDRESS: GOLDDE 0x0046c6c0 */
void d2_UpdateRadioGroup(int groupIndex)
{
	int sel;
	int count;
	int i;
	RADIO_CONTROL* alt;
	int id;
	char key;

	count = g_102cbc4[groupIndex].count;
	if (count <= 0) {
		return;
	}
	sel = g_102cbc4[groupIndex].sel;
	if (*(int*) RADIO_MOUSE_STATE) {
		goto scan;
	}
	if (*(int*) RADIO_LAST_CURSOR_X != (int) io_ActiveCursorX ||
		*(int*) RADIO_LAST_CURSOR_Y != (int) io_ActiveCursorY) {
		*(int*) RADIO_MOUSE_STATE = 1;
	scan:
		if (!tp_d2_SelectedControl) {
			for (i = 0; i < count; i++) {
				if (g_102cbc4[groupIndex].ids[i] == d2_CurrentElementId &&
					(!(*(unsigned char*) (groupIndex * 0x8c + (unsigned long) &d2_RadioGroups) & 1) ||
					 io_LeftButtonClicked)) {
					sel = i;
				}
			}
			if (sel == g_102cbc4[groupIndex].sel) {
				*(int*) RADIO_MOUSE_STATE = 0;
			}
		}
	}
	key = io_LastKeyScancode;
	if (key == (char) 0xc8 || (io_MouseWheelDown && d2_HoverWheelWindow == -1)) {
		sel--;
		*(int*) RADIO_MOUSE_STATE = 0;
		*(int*) RADIO_LAST_CURSOR_X = io_ActiveCursorX;
		*(int*) RADIO_LAST_CURSOR_Y = io_ActiveCursorY;
		if (sel < 0) {
			sel = count - 1;
		}
		sel %= count;
		if (io_MouseWheelDown) {
			id = g_102cbc4[groupIndex].ids[sel];
			alt = &((RADIO_CONTROL*) d2_Controls)[id];
			io_SetMouseCursorPos((alt->width * RADIO_HALF + alt->x), (alt->height * RADIO_HALF + alt->y));
		}
	}
	else if (key == (char) 0xd0 || (io_MouseWheelUp && d2_HoverWheelWindow == -1)) {
		sel++;
		*(int*) RADIO_MOUSE_STATE = 0;
		*(int*) RADIO_LAST_CURSOR_X = io_ActiveCursorX;
		*(int*) RADIO_LAST_CURSOR_Y = io_ActiveCursorY;
		if (sel < 0) {
			sel = count - 1;
		}
		sel %= count;
		if (io_MouseWheelUp) {
			id = g_102cbc4[groupIndex].ids[sel];
			alt = &((RADIO_CONTROL*) d2_Controls)[id];
			io_SetMouseCursorPos((alt->width * RADIO_HALF + alt->x), (alt->height * RADIO_HALF + alt->y));
		}
	}
	if (sel != -1) {
		if (sel < 0) {
			sel = g_102cbc4[groupIndex].count - 1;
		}
		sel %= g_102cbc4[groupIndex].count;
		if (sel != g_102cbc4[groupIndex].sel || !*(int*) RADIO_MOUSE_STATE) {
			d2_SelectRadioGroup(groupIndex, sel);
		}
		if (io_LastKeyScancode != 0x1c) {
			return;
		}
		io_LeftButtonPressed = 1;
		io_LastKeyScancode = 0;
		id = g_102cbc4[groupIndex].ids[sel];
		d2_CurrentElementId = id;
		alt = &((RADIO_CONTROL*) d2_Controls)[id];
#if defined(REBREW_GOLD)
		if (alt->kind == 9) {
			if ((char) alt->flags_1c0 & 0x10) {
				d2_DialogButtonAction = 1;
			}
			else {
				d2_DialogButtonAction = 0;
			}
		}
#else
		if (alt->kind == d2_CONTROL_TEXT_BUTTON) {
			d2_DialogButtonAction = (*(unsigned char*) &alt->flags_1d0 & 0x10) ? 1 : 2;
		}
#endif
		else {
			d2_DialogButtonAction = alt->value_008;
		}
		return;
	}
	if (g_102cbc4[groupIndex].sel != -1) {
		d2_SelectRadioGroup(groupIndex, -1);
	}
}

/* --- d2_RemoveElement.c --- */
void d2_DestroyElement(int slot);

/* ADDRESS: GOLD 0x0046c9d0 */
/* ADDRESS: GOLDTL 0x00469880 */
/* ADDRESS: GOLDDETL 0x0045d1a0 */
/* ADDRESS: GOLDDE 0x0046c9e0 */
void d2_RemoveElement(int slot)
{
	d2_DestroyElement(slot);
}

/* --- d2_AllocateElement.c --- */
#if !defined(REBREW_GOLD)
extern int d2_FindFreeElementSlot(void);
extern int d2_MaxAllocatedElementId;
/* ADDRESS: GOLDTL 0x00469890 */
/* ADDRESS: GOLDDETL 0x0045d1b0 */
int d2_AllocateElement(void)
{
	int id;
	int base;
	int* tbl;
	int* rec;
	int i;

	id = d2_FindFreeElementSlot();
	if (id == -1) {
		return -1;
	}
	base = (id << 6) - id;
	tbl = (int*) d2_ZOrderStack;
	rec = (int*) (d2_Controls + base * 12);
	for (i = d2_ELEMENT_CAPACITY - 1; i >= 0; i--) {
		if (tbl[i] != 0) {
			i++;
			break;
		}
	}
	if (i < 0) {
		i = 0;
	}
	tbl[i] = (int) rec;
	if (id > d2_MaxAllocatedElementId) {
		d2_MaxAllocatedElementId = id;
	}
	*(int*) (d2_Controls + base * 12 + 4) = 1;
	return id;
}
#endif

/* --- d2_AddRefcount.c --- */
typedef struct S00469900 {
	char pad0[0x30];
	int f30;
	char pad34[8];
	int f3c;
	int f40;
	int pad44;
	int f48;
	int f4c;
	int pad50;
} S00469900;
/* SIZE 0x54 */

/* ADDRESS: GOLDDETL 0x0045d220 */
/* ADDRESS: GOLDDE 0x0046ca60 */
void d2_AddRefcount(int i)
{
	S00469900* e;
	int kind;

	kind = ((S00469900*) d2_FileObjTable)[i].f3c;
	e = &((S00469900*) d2_FileObjTable)[i];
	if ((kind == 5 || kind == 8) && e->f30 == 0) {
		i = e->f4c;
	}
	((S00469900*) d2_FileObjTable)[i].f40++;
	((S00469900*) d2_FileObjTable)[i].f48 = gm_GameTicks;
}

/* --- d2_SubRefcount.c --- */

/* ADDRESS: GOLD 0x0046cab0 */
/* ADDRESS: GOLDDE 0x0046cac0 */
/* ADDRESS: GOLDDETL 0x0045d280 */
/* ADDRESS: GOLDTL 0x00469960 */
void d2_SubRefcount(int i)
{
	char* e;
	int* p;

	e = d2_FileObjTable + i * 0x54;
	if ((*(int*) (e + 0x3c) == 5 || *(int*) (e + 0x3c) == 8) && *(int*) (e + 0x30) == 0) {
		i = *(int*) (e + 0x4c);
	}
	p = (int*) (d2_FileObjTable + i * 0x54 + 0x40);
	if (*p > 0) {
		*p -= 1;
		return;
	}
	ReportMessage("d2_SubRefcount: invalid refcount!");
}

/* --- d2_CreateElementCore.c --- */
#if !defined(REBREW_GOLD)
extern int d2_ResourceCount, d2_ClipLeft, d2_ClipRight, d2_ClipTop, d2_ClipBottom, d2_DefaultFontId, d2_ResourceOffset;
int d2_ResolveResourceEntry(int, void**, int*);
int d2_AllocAnimationSlot(int, int, int, int);
void* d2_GetBankEntry(char* p, int i);
#if defined(REBREW_GOLDDETL)
#define ELEMENT_SLOT_LIMIT 0x300
#else
#define ELEMENT_SLOT_LIMIT 0x400
#endif
/* ADDRESS: GOLDTL 0x004699c0 */
/* ADDRESS: GOLDDETL 0x0045d2e0 */
int d2_CreateElementCore(unsigned int x, int y, int resourceId)
{
	int resolvedResourceData;
	int resourceKindIndex;
	int idx;

	D2_CONTROL_TL* slot;
	char* tp;
	int kind;
	D2_SHAPE_ENTRY* r;

	resolvedResourceData = 0;
	if (resourceId > d2_ResourceCount) {
		return -1;
	}
	idx = d2_AllocateElement();

	slot = &((D2_CONTROL_TL*) d2_Controls)[idx];
	if (idx >= ELEMENT_SLOT_LIMIT) {
		return -1;
	}
	d2_ResolveResourceEntry(resourceId, (void**) &resolvedResourceData, &resourceKindIndex);
	tp = (char*) resolvedResourceData;
	slot->value_008 = resourceKindIndex;
	slot->data = tp;
	*&slot->kind = *(int*) (d2_FileObjTable + slot->value_008 * 0x54 + 0x3c);
	*&slot->x = x;
	*&slot->y = y;
	*&slot->clip_left = d2_ClipLeft;
	*&slot->clip_right = d2_ClipRight;
	*&slot->clip_top = d2_ClipTop;
	*&slot->clip_bottom = d2_ClipBottom;
	*&slot->mode = 2;
	*&slot->font = d2_DefaultFontId;
	d2_AddRefcount(slot->value_008);
	kind = *&slot->kind;
	if (kind == 8) {
		*&slot->value_05c = 1;
	}
	*&slot->overlay_sprite_resource_id = -1;
	*&slot->overlay_sprite_offset_x = 0;
	*&slot->overlay_sprite_offset_y = 0;
	switch (kind) {
	case 1:
		tp = (char*) *(int*) &((D2_CONTROL_TL*) d2_Controls)[idx].data;
		*&slot->width = *(unsigned short*) (tp + 6);
		*&slot->height = *(unsigned short*) (tp + 8);
		return idx;
	case 4:
		*&((D2_CONTROL_TL*) d2_Controls)[idx].value_088 =
			d2_AllocAnimationSlot(x, y, *(int*) &((D2_CONTROL_TL*) d2_Controls)[idx].data, 0);
		tp = (char*) *(int*) &((D2_CONTROL_TL*) d2_Controls)[idx].data;
		*&((D2_CONTROL_TL*) d2_Controls)[idx].width = *(unsigned short*) (tp + 6);
		*&((D2_CONTROL_TL*) d2_Controls)[idx].height = *(unsigned short*) (tp + 8);
		return idx;
	case 17:
		tp = (char*) *(int*) &((D2_CONTROL_TL*) d2_Controls)[idx].data;
		*&((D2_CONTROL_TL*) d2_Controls)[idx].width = *(short*) (tp + 0xc);
		*&((D2_CONTROL_TL*) d2_Controls)[idx].height = *(short*) (tp + 0xe);
		*&((D2_CONTROL_TL*) d2_Controls)[idx].value_088 = 2;
		return idx;
	case 5:
	case 8:
		*&slot->value_088 = d2_ResourceOffset;
		tp = (char*) *(int*) &((D2_CONTROL_TL*) d2_Controls)[idx].data;
		r = d2_GetBankEntry((char*) tp, *&((D2_CONTROL_TL*) d2_Controls)[idx].value_088);
		*&slot->width = r->f_2.u16;
		*&slot->height = r->f_6.u16;
		*&slot->value_1dc = -1;
		*&slot->value_1e0 = -1;
		*&slot->value_1d4 = *(unsigned short*) (tp + 6);
		*&slot->value_1d8 = *(unsigned short*) (tp + 8);
		*(char*) &((D2_CONTROL_TL*) d2_Controls)[idx].value_07c = 8;
		*(char*) &((D2_CONTROL_TL*) d2_Controls)[idx].value_07d = 8;
		return idx;
	}
	return idx;
}
#endif

/* --- d2_CreateElement.c --- */

#ifdef REBREW_GOLD
#define CREATE_ELEMENT d2_CreateGuiElement
int CREATE_ELEMENT(D2_COORD x, D2_COORD y, int resourceId);
#else
#define CREATE_ELEMENT d2_CreateElementCore
int CREATE_ELEMENT(unsigned int x, int y, int resourceId);
#endif

/* ADDRESS: GOLDTL 0x00469c30 */
/* ADDRESS: GOLDDETL 0x0045d550 */
/* ADDRESS: GOLDDE 0x0046cd80 */
int d2_CreateElement(D2_COORD x, D2_COORD y, int resourceId)
{
	return CREATE_ELEMENT(x, y, resourceId);
}

/* --- d2_PositionControl.c --- */

/* Offsets of the position in an animation slot record, and its size. */
#ifdef REBREW_GOLD
#define ANIMATION_SLOT_X 0xd
#define ANIMATION_SLOT_SIZE 0x11
#else
#define ANIMATION_SLOT_X 0xe
#define ANIMATION_SLOT_SIZE 0x14
#endif
#define ANIMATION_SLOT(index) ((char*) d2_AnimationSlots + (index) * ANIMATION_SLOT_SIZE)

extern Anim_100e7a0 d2_AnimationSlots[0x30];
extern UI_FIELD d2_UiFields[0x10];

/* ADDRESS: GOLD 0x0046cd90 */
/* ADDRESS: GOLDTL 0x00469c40 */
/* ADDRESS: GOLDDETL 0x0045d560 */
/* ADDRESS: GOLDDE 0x0046cda0 */
void d2_PositionControl(D2_COORD x, D2_COORD y, int id)
{
	D2_GUI_CONTROL* control;
	D2_GUI_WINDOW* parent;
	D2_GUI_WINDOW* window;
	int kind;
	int i;
	int child;
	int old_x;
	int old_y;

	control = &((D2_GUI_CONTROL*) d2_Controls)[id];
	kind = control->kind;
	control->x = x;
	control->y = y;
	control->value_07c = 8;
	control->value_07d = 8;
	if (kind != 0x40) {
		control->clip_top = 0;
		control->clip_bottom = d2_ScreenHeight;
		control->clip_left = 0;
		control->clip_right = d2_ViewportWidth;
	}
	else {
		control->clip_top = y;
		control->clip_bottom = control->height + y;
		control->clip_left = x;
		control->clip_right = control->width + x;
	}
	parent = (D2_GUI_WINDOW*) control->parent;
	if (parent != 0) {
		control->clip_top = parent->y > control->clip_top ? parent->y : control->clip_top;
		control->clip_bottom =
			parent->height + parent->y < control->clip_bottom ? parent->height + parent->y : control->clip_bottom;
		control->clip_bottom = control->clip_bottom < d2_ScreenHeight ? control->clip_bottom : d2_ScreenHeight;
		control->clip_left = parent->x > control->clip_left ? parent->x : control->clip_left;
		control->clip_right =
			parent->x + parent->width < control->clip_right ? parent->x + parent->width : control->clip_right;
		control->clip_right = control->clip_right < d2_ViewportWidth ? control->clip_right : d2_ViewportWidth;
	}
	switch (kind) {
	case 4:
		*(short*) (ANIMATION_SLOT(control->value_088) + ANIMATION_SLOT_X) = control->x;
		*(short*) (ANIMATION_SLOT(control->value_088) + ANIMATION_SLOT_X + 2) = control->y;
		break;
	case 0x40:
		window = (D2_GUI_WINDOW*) &d2_Windows[control->value_088];
		old_x = window->x;
		old_y = window->y;
		window->x = x;
		window->y = y;
		if (control->clip_right > d2_ViewportWidth) {
			control->clip_right = d2_ViewportWidth;
		}
		if (control->clip_bottom > d2_ScreenHeight) {
			control->clip_bottom = d2_ScreenHeight;
		}
		for (i = 0; i < window->control_count; i++) {
			child = window->control_ids[i];
			d2_PositionControl(
				((D2_GUI_CONTROL*) d2_Controls)[child].x - old_x + window->x,
				((D2_GUI_CONTROL*) d2_Controls)[child].y - old_y + window->y,
				child
			);
		}
		break;
	case 0x41:
		d2_UiFields[control->value_088].x = x;
		d2_UiFields[control->value_088].y = control->y;
		break;
	}
}

/* --- d2_SetBackdropResource.c --- */
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* d2_GoldUiDrawingSurface;
typedef struct D2_SURF_VIEW D2_SURF_VIEW;
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);
extern void dd_PresentDrawingBuffer(void);
#define FRONT (*(D2_SURF_VIEW**) &d2_ScreenSurface)
#define BACK (*(D2_SURF_VIEW**) &d2_GoldUiDrawingSurface)
/* ADDRESS: GOLD 0x0046cfc0 */
/* ADDRESS: GOLDDE 0x0046cfd0 */
void d2_SetBackdropResource(int arg)
{
	d2_DrawResource(0, 0, arg, d2_ScreenSurface);
	d2_BlitSurfaceToSurface(0, 0, ((int*) FRONT)[1], ((int*) FRONT)[2], (int) FRONT, 0, 0, (int) BACK);
	d2_DrawAllSprites();
	dd_PresentDrawingBuffer();
	d2_BlitSurfaceToSurface(0, 0, ((int*) FRONT)[1], ((int*) FRONT)[2], (int) BACK, 0, 0, (int) FRONT);
}
#else
#include "Develop/Units/d2.v1/d2_gui.h"
extern void* d2_BackdropSurface;
extern int d2_BackdropResourceId;

void d2_ClearBackdropResource(void);
int d2_ResolveResourceEntry(int idx, void** out, int* out_idx);

/* ADDRESS: GOLDTL 0x00469e30 */
/* ADDRESS: GOLDDETL 0x0045d750 */
void d2_SetBackdropResource(int idx)
{
	if (d2_BackdropSurface) {
		d2_ClearBackdropResource();
	}
	d2_ResolveResourceEntry(idx, &d2_BackdropSurface, &d2_BackdropResourceId);
	d2_AddRefcount(d2_BackdropResourceId);
}
#endif

/* --- d2_ClearBackdropResource.c --- */
#if !defined(REBREW_GOLD)
extern int d2_BackdropResourceId;
extern void* d2_BackdropSurface;

/* ADDRESS: GOLDTL 0x00469e70 */
/* ADDRESS: GOLDDETL 0x0045d790 */
void d2_ClearBackdropResource(void)
{
	if (d2_BackdropResourceId != -1) {
		d2_SubRefcount(d2_BackdropResourceId);
	}
	d2_BackdropResourceId = -1;
	d2_BackdropSurface = 0;
}
#endif

/* --- d2_DrawResource.c --- */
#if defined(REBREW_GOLD)
typedef struct {
	char pad0[0x30];
	int x30;
	char* data;
	int pad38;
	int type;
	int pad40;
	int flags;
	int pad48;
	int link;
	short width;
	short height;
} D2_54_Rec;

typedef struct {
	int x;
	int y;
} DrawPosition;

extern int g_6ed91c;
extern signed char g_6ed934;

extern void* d2_GetResourceData(int);
extern int d2_LockSurface(void*);
extern int d2_UnlockSurface(void*);
extern int d2_DrawSpriteFromSet(int, int, int, void*, int);
extern void d2_AddDirtyRect(int, int, int, int);
extern void d2_NoOp(int, int, int, char*);

typedef int DrawResourceResult;
#else
extern int d2_ResourceCount;
extern signed char d2_ResourceResolutionTier;

typedef struct {
	char p0[0x30];
	int x30;
	int x34;
	int p38;
	int type;
	int p40;
	int flags;
	int p48;
	int link;
	short w;
	short h;
} D2_54_Rec;

void* d2_GetResourceData(int);
int d2_DrawSpriteFromSet(int, int, int, void*, int);
typedef int DrawResourceResult;
#endif

/* ADDRESS: GOLDTL 0x00469ea0 */
/* ADDRESS: GOLD 0x0046d030 */
/* ADDRESS: GOLDDE 0x0046d040 */
int d2_DrawResource(int x, int y, int idx, int surface)
{
#if defined(REBREW_GOLD)
	DrawPosition pos;
	char* data;
	int base;
	int type;

	pos.x = x;
	pos.y = y;
	data = 0;
	if (idx <= g_6ed91c) {
		base = -1;
		if ((((D2_54_Rec*) d2_FileObjTable)[idx].type == 5 || ((D2_54_Rec*) d2_FileObjTable)[idx].type == 8) &&
			((D2_54_Rec*) d2_FileObjTable)[idx].x30 == 0) {
			if (((D2_54_Rec*) d2_FileObjTable)[((D2_54_Rec*) d2_FileObjTable)[idx].link].data == 0) {
				data = d2_GetResourceData(idx);
			}
			base = idx;
			idx = ((D2_54_Rec*) d2_FileObjTable)[idx].link;
		}
		else if (((D2_54_Rec*) d2_FileObjTable)[idx].data == 0) {
			data = d2_GetResourceData(idx);
		}
		if (((D2_54_Rec*) d2_FileObjTable)[idx].flags & 2) {
			idx += g_6ed934;
		}
		if (data == 0) {
			data = ((D2_54_Rec*) d2_FileObjTable)[idx].data;
		}
		type = (base == -1) ? ((D2_54_Rec*) d2_FileObjTable)[idx].type : ((D2_54_Rec*) d2_FileObjTable)[base].type;
		if (d2_LockSurface((char*) surface)) {
			switch (type) {
			case 1:
			case 4:
				d2_DrawSpriteFromSet((short) pos.x, (short) pos.y, surface, data, 0);
				break;
			case 17:
				d2_NoOp(pos.x, pos.y, surface, data);
				break;
			case 5:
			case 8:
				if (base != -1) {
					d2_DrawSpriteFromSet((short) pos.x, (short) pos.y, surface, data, base - idx);
				}
				else {
					d2_DrawSpriteFromSet((short) pos.x, (short) pos.y, surface, data, 0);
				}
				break;
			}
			d2_AddDirtyRect(
				(short) pos.x,
				(short) pos.y,
				((D2_54_Rec*) d2_FileObjTable)[idx].width,
				((D2_54_Rec*) d2_FileObjTable)[idx].height
			);
			d2_UnlockSurface((void*) surface);
		}
	}
#else
	int result;
	int base;
	result = 0;
	if (idx <= d2_ResourceCount) {
		base = -1;
		if ((((D2_54_Rec*) d2_FileObjTable)[idx].type == 5 || ((D2_54_Rec*) d2_FileObjTable)[idx].type == 8) &&
			((D2_54_Rec*) d2_FileObjTable)[idx].x30 == 0) {
			if (((D2_54_Rec*) d2_FileObjTable)[((D2_54_Rec*) d2_FileObjTable)[idx].link].x34 == 0) {
				result = (int) d2_GetResourceData(idx);
			}
			base = idx;
			idx = ((D2_54_Rec*) d2_FileObjTable)[idx].link;
		}
		else if (((D2_54_Rec*) d2_FileObjTable)[idx].x34 == 0) {
			result = (int) d2_GetResourceData(idx);
		}
		if (((D2_54_Rec*) d2_FileObjTable)[idx].flags & 2) {
			idx += d2_ResourceResolutionTier;
		}
		if (result == 0) {
			result = ((D2_54_Rec*) d2_FileObjTable)[idx].x34;
		}
		switch ((base == -1) ? ((D2_54_Rec*) d2_FileObjTable)[idx].type : ((D2_54_Rec*) d2_FileObjTable)[base].type) {
		case 5:
		case 8:
			if (base != -1) {
				result = d2_DrawSpriteFromSet(x, y, surface, (void*) result, base - idx);
				break;
			}
		case 1:
		case 4:
			result = d2_DrawSpriteFromSet(x, y, surface, (void*) result, 0);
			break;
		case 2:
		case 3:
		case 6:
		case 7:
			return result;
		}
	}
	return result;
#endif
}

/* --- d2_DrawElementTooltip.c --- */
#if defined(REBREW_GOLD)
extern char* d2_BlackTexture;
char* d2_SelectFont(int font);
int d2_LockSurface(void* s);
int d2_UnlockSurface(void* obj);
int d2_DrawWordWrappedText(int x, int y, int w, int h, int surf, void* text, int flags);
char d3_DrawRotatedTextureQuad(char* tex, int x, int y, int a4, float sx, float sy, float alpha);
#else
extern char* d2_BlackTexture;

char* d2_SelectFont(int font);
void d2_FlushQueuedQuads(int a, int b, int c);
void d2_DrawTexturedQuad(int x, int y, int w, int h, int color, float alpha);
int d2_DrawWordWrappedText(int x, int y, int w, int h, int surf, void* text, int flags);
#endif

/* ADDRESS: GOLD 0x0046d210 */
/* ADDRESS: GOLDTL 0x00469fd0 */
/* ADDRESS: GOLDDETL 0x0045d7c0 */
/* ADDRESS: GOLDDE 0x0046d220 */
void d2_DrawElementTooltip(char* e)
{
#if defined(REBREW_GOLD)
	char* name;
	volatile int fl;
	int backdrop;
	int x;
	int y;
	int fnt;

	name = e + 0xbc;
	if (*name != 0 && !(*(int*) (e + 0x1c0) & 0x40)) {
		fl = 8;
		if (*(int*) (e + 0x50) != 0) {
			fl = 9;
		}
		if (*(int*) (e + 0x60) != 0) {
			*(int*) &fl |= 0x10;
		}
		if (*(int*) (e + 0x44) != 0) {
			*(int*) &fl |= 4;
		}
		backdrop = 0x20;
		if (*(int*) (e + 0x1c0) & 8) {
			*(int*) &fl |= backdrop;
		}
		if (*(int*) (e + 0x1cc) != -1) {
			x = *(short*) (e + 0x10) + *(int*) (e + 0x1cc);
		}
		else {
			x = *(short*) (e + 0x10);
		}
		if (*(int*) (e + 0x1d0) != -1) {
			y = *(short*) (e + 0x12) + *(int*) (e + 0x1d0);
		}
		else {
			y = *(short*) (e + 0x12) - 0x10;
		}
		fnt = *(int*) (e + 0x1bc);
		d2_SelectFont(fnt != 0 ? fnt : d2_DefaultFontId + 1);
		if (*(int*) (e + 0x1c0) & backdrop) {
			d2_UnlockSurface(*(void**) &d2_ScreenSurface);
			d3_DrawRotatedTextureQuad(
				d2_BlackTexture,
				*(short*) (e + 0x10) + *(int*) (e + 0x1c4) / 2,
				*(short*) (e + 0x12) + *(int*) (e + 0x1c8) / 2,
				0,
				(float) *(int*) (e + 0x1c4) / (float) *(unsigned int*) (d2_BlackTexture + 0x74),
				(float) *(int*) (e + 0x1c8) / (float) *(unsigned int*) (d2_BlackTexture + 0x74),
				0.5f
			);
			d2_LockSurface(*(char**) &d2_ScreenSurface);
		}
		if (*(int*) (e + 0x1c0) & 4) {
			d2_DrawWordWrappedText(
				*(short*) (e + 0x10) - 0x30,
				*(short*) (e + 0x12) + *(short*) (e + 0x16),
				*(int*) (e + 0x1c4) + 0x60,
				*(short*) (e + 0x16),
				d2_ScreenSurface,
				name,
				fl
			);
		}
		else {
			d2_DrawWordWrappedText(
				x - 0x30,
				y,
				*(int*) (e + 0x1c4) + 0x60,
				*(short*) (e + 0x16),
				d2_ScreenSurface,
				name,
				fl
			);
		}
	}
#else
	char* name;
	unsigned char fl;
	int x;
	int y;

	name = e + 0xcc;
	if (*name != 0 && !(*(int*) (e + 0x1d0) & 0x40)) {
		fl = 8;
		if (*(int*) (e + 0x60) != 0) {
			fl = 9;
		}
		if (*(int*) (e + 0x70) != 0) {
			fl |= 0x10;
		}
		if (*(int*) (e + 0x54) != 0) {
			fl |= 4;
		}
		if (*(int*) (e + 0x1d0) & 8) {
			fl |= 0x20;
		}
		x = *(int*) (e + 0x10);
		if (*(int*) (e + 0x1dc) != -1) {
			x += *(int*) (e + 0x1dc);
		}
		y = *(int*) (e + 0x14);
		if (*(int*) (e + 0x1e0) != -1) {
			y += *(int*) (e + 0x1e0);
		}
		else {
			y -= 0x10;
		}
		d2_SelectFont(*(int*) (e + 0x1cc) != 0 ? *(int*) (e + 0x1cc) : d2_DefaultFontId + 1);
		if (*(int*) (e + 0x1d0) & 0x20) {
			d2_FlushQueuedQuads(0, 0, 0);
			d2_DrawTexturedQuad(
				*(int*) (e + 0x10),
				*(int*) (e + 0x14),
				*(int*) (e + 0x1d4),
				*(int*) (e + 0x1d8),
				*(int*) (d2_BlackTexture + 0x50),
				0.5f
			);
		}
		if (*(int*) (e + 0x1d0) & 4) {
			d2_DrawWordWrappedText(
				*(int*) (e + 0x10) - 0x30,
				*(int*) (e + 0x14) + *(int*) (e + 0x1c),
				*(int*) (e + 0x1d4) + 0x60,
				*(int*) (e + 0x1c),
				d2_ScreenSurface,
				name,
				fl
			);
		}
		else {
			d2_DrawWordWrappedText(
				x - 0x30,
				y,
				*(int*) (e + 0x1d4) + 0x60,
				*(int*) (e + 0x1c),
				d2_ScreenSurface,
				name,
				fl
			);
		}
	}
#endif
}

/* --- d2_RenderAllElements.c --- */
#if defined(REBREW_GOLD)
/* Gold's function has no parameter. The prototype in d2_gui.h stays: other files' register choice depends on it. */
#define d2_RenderAllElements d2_RenderAllElementsTl
/* Gold passes the frame index of the shape helpers as a byte. */
#define d2_DrawShapeFrameDispatch d2_DrawShapeFrameDispatchInt
#endif
#if defined(REBREW_GOLD)
#undef d2_RenderAllElements
#undef d2_DrawShapeFrameDispatch
void d2_RenderAllElements(void);
int d2_DrawShapeFrameDispatch(int x, int y, void* surf, void* bank, unsigned int frameIdx);
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
#endif

typedef struct {
	int left;
	int top;
	int right;
	int bottom;
} D2_RENDER_CLIP_RECT;
/* SIZE 0x10 */

#if !defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_capacity.h"
#include "Develop/Units/d2.v1/d2_win_view_tl.h"

/* Layout of D3DVIEWPORT8. */
typedef struct {
	int x;
	int y;
	int width;
	int height;
	float min_z;
	float max_z;
} D2_CLIENT_VIEWPORT;
/* SIZE 0x18 */
#endif

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

extern int d2_RenderedFrameCounter;
extern int d2_TooltipTargetElemId;
extern int d2_TooltipTargetElement;
extern void** d2_ZOrderStack;
extern char* d2_GoldUiDrawingSurface;
extern short d2_LastDrawnShapeWidth;
extern short d2_LastDrawnShapeHeight;

void d2_SetClipRect(int left, int top, int right, int bottom);
void shp_ShowShapeFromBankMode2(int x, int y, int surface, void* bank, unsigned char idx);
void* d2_GetResourceBankEntry(void* obj, unsigned short idx);
int d2_FindResourceByName(const char* name);
void d2_SetTextColor(unsigned char r, unsigned char g, unsigned char b);
void d2_AddDirtyRect();
void d2_DrawWindow(int a0, int a1);
void d2_StepFadeOverlay(void* s);
#else
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

/* Top edge and height of the 3D view. */
#define VIEW_TOP (((unsigned*) d3_D3DViewport)[1])
#define VIEW_HEIGHT (((unsigned*) d3_D3DViewport)[3])
extern int d2_RenderedFrameCounter;
extern char* d2_CurrentFontBank;
extern int d2_LastTextHeight;
extern int d2_CursorHotspotOffsetX;
extern int d2_CursorHotspotOffsetY;
extern int d2_TooltipTargetElemId;
extern int d2_TooltipTargetElement;
extern void* d2_BackdropSurface;
extern float d2_SpriteQuadScaleTable[];

void d2_SetClipRect(int left, int top, int right, int bottom);
int d2_DrawDimmedSpriteFrame(int x, int y, int surf, void* font, int c);
int d2_DrawHighlightSprite(int x, int y, int surf, void* font, int c);
int d2_FindResourceByName(const char* name);
void d2_DrawWindow(int a0, int a1);
int d2_GetElementResourceSize(int a, int* w, int* h);
#endif

extern void d2_NoOp();
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0046d3c0 */
/* ADDRESS: GOLDDE 0x0046d3d0 */
void d2_RenderAllElements(void)
{
	char buf[64];
	D2_CONTROL_VIEW_GOLD* e;
	D2_CONTROL_VIEW_GOLD* frame;
	GOLD_GUI_WINDOW* win;
	char* bank;
	char* data;
	int i;
	int x;
	int y;
	int left;
	int right;
	int top;
	int bottom;
	int bx;
	int width;
	int by;
	int tx;
	int ty;
	int flags;
	int font;
	int split;
	int w2;
	int h2;

	i = 0;
	d2_TooltipTargetElemId = 0;
	d2_TooltipTargetElement = 0;
	d2_UpdateAnimations();
	for (; d2_ZOrderStack[i] && i < 0x2fe; i++) {
		e = (D2_CONTROL_VIEW_GOLD*) d2_ZOrderStack[i];
		x = e->x;
		y = e->y;
		if ((!e->f_40.s32 || !*(int*) (e->f_40.p + 0x198)) && e->used && !e->f_38) {
			left = e->clip_left;
			right = e->clip_right;
			top = e->clip_top;
			bottom = e->clip_bottom;
			for (win = (GOLD_GUI_WINDOW*) e->parent.p; win; win = (GOLD_GUI_WINDOW*) frame->parent.p) {
				bx = 0;
				by = 0;
				if ((win->window_flags & 4) && !e->f_6e) {
					SHP_SHAPE_HEADER* shape;

					bank = d2_GetResourceData(*(int*) &win->unk_270[8]);
					shape = (SHP_SHAPE_HEADER*) d2_GetResourceBankEntry(bank, 4);
					by = shape->f_a.u16;
					shape = (SHP_SHAPE_HEADER*) d2_GetResourceBankEntry(bank, 6);
					bx = shape->f_6.u16;
				}
				/* Stays unset for an element without a parent; the text clip below tests it. */
				frame = &((D2_CONTROL_VIEW_GOLD*) d2_Controls)[win->id];
				if (left <= frame->clip_left + bx) {
					left = frame->clip_left + bx;
				}
				if (right >= frame->clip_right - bx) {
					right = frame->clip_right - bx;
				}
				if (top <= frame->clip_top + by) {
					top = frame->clip_top + by;
				}
				if (bottom >= frame->clip_bottom - by) {
					bottom = frame->clip_bottom - by;
				}
			}
			if (d2_TooltipTargetElement &&
				(e->parent.s32 != d2_TooltipTargetElemId || !*(int*) (((char*) d2_TooltipTargetElement) + 0x30))) {
				d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
				d2_DrawElementTooltip((char*) d2_TooltipTargetElement);
				d2_TooltipTargetElemId = e->parent.s32;
				d2_TooltipTargetElement = 0;
			}
			d2_SetClipRect(left, top, right, bottom);
			switch (e->kind) {
			case 1:
				if (e->overlay_sprite_resource_id != -1) {
					data = d2_GetResourceData(e->overlay_sprite_resource_id);
					((int (*)(int, int, int, void*, unsigned char)) d2_DrawSpriteFromSet)(
						e->x + e->overlay_sprite_offset_x,
						e->y + e->overlay_sprite_offset_y,
						d2_ScreenSurface,
						data,
						*(unsigned char*) &d2_ResourceOffset
					);
				}
				if (e->flags & 2) {
					if ((&((D2_CONTROL_VIEW_GOLD*) d2_Controls)[d2_CurrentElementId] == e || e->f_28) && !e->hidden) {
						if (e->flags & 1) {
							e->f_2c = 1;
						}
					}
					else if (e->flags & 1) {
						e->f_2c = 0;
					}
				}
				if (e->scale != 0 && e->scale != 1 && e->scale != -1) {
					if (e->f_2c) {
						d2_DrawOrMeasureSpriteFrame(x, y, (char*) d2_ScreenSurface, e->data.p, 0, e->scale, 1);
					}
					else {
						d2_DrawOrMeasureSpriteFrame(x, y, (char*) d2_ScreenSurface, e->data.p, 0, e->scale, 0);
					}
				}
				else {
					if (e->f_44) {
						shp_ShowShapeFromBankMode2(x + e->pad_6c[0], y + e->pad_6c[1], d2_ScreenSurface, e->data.vp, 0);
					}
					if (!e->f_58) {
						d2_DrawSpriteFromSet(x, y, d2_ScreenSurface, e->data.p, 0);
					}
					if (e->f_2c) {
						d2_DrawShapeFrameHighlighted(x, y, d2_ScreenSurface, e->data.p, 0);
					}
					else if (e->f_58) {
						d2_DrawShapeFrameDispatch(x, y, (void*) d2_ScreenSurface, e->data.vp, 0);
					}
					else if (e->f_50) {
						shp_ShowShapeFromBankMode2(x, y, d2_ScreenSurface, e->data.vp, 0);
					}
				}
				if (!e->parent.s32) {
					d2_AddDirtyRect(x, y, d2_LastDrawnShapeWidth, d2_LastDrawnShapeHeight);
				}
				break;
			case 0x11:
				if (e->mode > 0) {
					d2_NoOp(x, y, d2_ScreenSurface, (char*) e->data.s32);
					if (e->mode == 2 && d2_DirectDrawModeFlag != 1) {
						d2_NoOp(x, y, (int) d2_GoldUiDrawingSurface, (char*) e->data.s32);
					}
					if (d2_DirectDrawModeFlag != 1) {
						e->mode--;
					}
				}
				break;
			case 4:
				d2_DrawAnimSlotFrame(e->f_78.s32, d2_ScreenSurface);
				if (!e->parent.s32) {
					if (*(int*) ((char*) d2_AnimationSlots + e->f_78.s32 * 0x11 + 8)) {
						d2_AddDirtyRect(x, y, e->width + 8, e->height + 8);
					}
					else {
						d2_AddDirtyRect(x, y, e->width, e->height);
					}
				}
				break;
			case 5:
			case 8:
				if (e->overlay_sprite_resource_id != -1) {
					data = d2_GetResourceData(e->overlay_sprite_resource_id);
					((int (*)(int, int, int, void*, unsigned char)) d2_DrawSpriteFromSet)(
						e->x + e->overlay_sprite_offset_x,
						e->y + e->overlay_sprite_offset_y,
						d2_ScreenSurface,
						data,
						*(unsigned char*) &d2_ResourceOffset
					);
				}
				if (&((D2_CONTROL_VIEW_GOLD*) d2_Controls)[d2_CurrentElementId] != e && !e->f_28) {
					if (e->flags & 1) {
						e->f_2c = 0;
					}
				}
				else if (e->flags & 1) {
					e->f_2c = 1;
				}
				if (e->scale != 0 && e->scale != 1 && e->scale != -1) {
					if (e->f_2c) {
						d2_DrawOrMeasureSpriteFrame(
							x,
							y,
							(char*) d2_ScreenSurface,
							e->data.p,
							e->f_78.s32,
							e->scale,
							1
						);
					}
					else {
						d2_DrawOrMeasureSpriteFrame(
							x,
							y,
							(char*) d2_ScreenSurface,
							e->data.p,
							e->f_78.s32,
							e->scale,
							0
						);
					}
				}
				else {
					if (e->f_44) {
						shp_ShowShapeFromBankMode2(
							x + e->pad_6c[0],
							y + e->pad_6c[1],
							d2_ScreenSurface,
							e->data.vp,
							e->f_78.s32
						);
					}
					if (!e->f_58) {
						((int (*)(int, int, int, void*, unsigned char))
							 d2_DrawSpriteFromSet)(x, y, d2_ScreenSurface, e->data.p, (unsigned char) e->f_78.s32);
					}
					if (e->f_2c) {
						if (e->flags & 0x80) {
							((int (*)(int, int, int, void*, unsigned char)) d2_DrawSpriteFromSet)(
								x,
								y,
								d2_ScreenSurface,
								e->data.p,
								(unsigned char) (e->f_78.s32 + 1)
							);
						}
						else {
							d2_DrawShapeFrameHighlighted(x, y, d2_ScreenSurface, e->data.p, e->f_78.s32);
						}
					}
					else if (e->f_58) {
						d2_DrawShapeFrameDispatch(x, y, (void*) d2_ScreenSurface, e->data.vp, e->f_78.s32);
					}
					else if (e->f_50 && e->f_1e4 == 0.0f) {
						shp_ShowShapeFromBankMode2(x, y, d2_ScreenSurface, e->data.vp, e->f_78.s32);
					}
					if (e->f_1e4 != 0.0f) {
						data = e->data.p;
						split = (int) ((1.0f - e->f_1e4) * e->height + y);
						if (bottom < split) {
							split = bottom;
						}
						d2_SetClipRect(left, top, right, split);
						shp_ShowShapeFromBankMode2(x, y, d2_ScreenSurface, data, e->f_78.s32);
						d2_SetClipRect(left, top, right, bottom);
						if (d2_CurrentElementId != e->id) {
							sprintf(buf, "%i%%", (int) ((e->f_1e4 > 1.0 ? 1.0 : e->f_1e4) * 100.0));
							d2_SelectFont(d2_DefaultFontId + 1);
							d2_DrawWordWrappedText(
								e->x,
								e->y + e->height - 0xf,
								*(unsigned short*) (data + 0x2c),
								e->height,
								d2_ScreenSurface,
								buf,
								0x28
							);
						}
					}
				}
				if (e->f_7c.c) {
					if (e->font) {
						d2_SelectFont(e->font);
					}
					if (frame) {
						d2_SetClipRect(left, top, right, bottom);
					}
					else {
						d2_SetClipRect(0, 0, 800, 600);
					}
					flags = 0;
					if (e->f_2c) {
						flags = 2;
					}
					else if (e->f_50) {
						flags = 1;
					}
					if (e->f_5c) {
						flags |= 8;
					}
					if (e->f_60) {
						flags |= 0x10;
					}
					d2_QueryElementResourceSize(e->id, &w2, &h2);
					if (e->f_1cc != -1) {
						tx = e->x + e->f_1cc;
						width = e->width;
					}
					else {
						tx = e->x + w2 + 6;
						width = e->width;
					}
					if (e->f_1d0 != -1) {
						ty = e->y + e->f_1d0;
					}
					else {
						ty = e->y - 1;
					}
					d2_DrawWordWrappedText(tx, ty, width, e->height, d2_ScreenSurface, &e->f_7c.c, flags);
				}
				if (e->f_bc) {
					if (&((D2_CONTROL_VIEW_GOLD*) d2_Controls)[d2_CurrentElementId] == e && !tp_d2_SelectedControl &&
						!(e->flags & 0x40)) {
						d2_TooltipTargetElement = (int) e;
						d2_TooltipTargetElemId = e->parent.s32;
					}
				}
				if (!e->parent.s32) {
					if (e->f_44) {
						d2_AddDirtyRect(x, y, d2_LastDrawnShapeWidth + 8, d2_LastDrawnShapeHeight + 8);
					}
					else {
						d2_AddDirtyRect(x, y, d2_LastDrawnShapeWidth, d2_LastDrawnShapeHeight);
					}
				}
				break;
			case 0x40:
				if (e->mode > 0) {
					d2_SetSurfaceClipRect(left, top, right - left, bottom - top, (char*) d2_ScreenSurface);
					d2_DrawWindow(e->f_78.s32, d2_ScreenSurface);
					if ((d2_Windows[e->f_78.s32].window_flags & 0x1000) &&
						*(short*) d2_Windows[e->f_78.s32].unk_268 == 1) {
						d2_DrawWindow(e->f_78.s32, (int) d2_GoldUiDrawingSurface);
					}
					if (!e->parent.s32) {
						if (d2_Windows[e->f_78.s32].window_flags & 0x8000) {
							d2_AddDirtyRect(e->x - 2, e->y - 2, e->width + 4, e->height + 4);
						}
						else {
							d2_AddDirtyRect(e->x, e->y, e->width, e->height);
						}
					}
					d2_SetSurfaceClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight, (char*) d2_ScreenSurface);
				}
				break;
			case 0x41:
				d2_DrawField(e->f_78.s32, d2_ScreenSurface);
				break;
			case 0x43:
				if (e->mode > 0 && !e->f_68) {
					if (e->flags & 2) {
						if (&((D2_CONTROL_VIEW_GOLD*) d2_Controls)[d2_CurrentElementId] != e && !e->f_28) {
							if (e->flags & 1) {
								e->f_2c = 0;
							}
						}
						else if (e->flags & 1) {
							e->f_2c = 1;
						}
					}
					if (e->mode == 2) {
						e->mode = 1;
					}
					font = d2_CurrentFont;
					d2_SelectFont(e->font);
					flags = 0;
					if (e->f_2c) {
						flags = 2;
					}
					else if (e->f_50) {
						flags = 1;
					}
					if (e->f_5c) {
						flags |= 8;
					}
					if (e->f_60) {
						flags |= 0x10;
					}
					if (e->f_44) {
						flags |= 4;
					}
					if (e->f_7c.c) {
						d2_SetTextColor(
							((unsigned char*) e)[0x7d],
							((unsigned char*) e)[0x7e],
							((unsigned char*) e)[0x7f]
						);
						d2_DrawWordWrappedText(
							e->x,
							e->y,
							e->width,
							e->height,
							d2_ScreenSurface,
							e->f_78.p,
							flags | 0x40
						);
					}
					else {
						d2_DrawWordWrappedText(e->x, e->y, e->width, e->height, d2_ScreenSurface, e->f_78.p, flags);
					}
					e->height = d2_LastTextHeight;
					if (!e->parent.s32) {
						d2_AddDirtyRect(e->x, e->y, e->width, e->height);
					}
					d2_SelectFont(font);
				}
				break;
			case 0x44:
				d2_StepFadeOverlay(e->data.vp);
				break;
			case 0x45:
				if (e->parent.s32) {
					d2_SetSurfaceClipRect(
						e->clip_left,
						e->clip_top,
						((GOLD_GUI_WINDOW*) e->parent.p)->width,
						((GOLD_GUI_WINDOW*) e->parent.p)->height,
						(char*) d2_ScreenSurface
					);
				}
				d2_DrawValueGauge(e->id, d2_ScreenSurface);
				if (!e->parent.s32) {
					d2_AddDirtyRect(e->x, e->y - 4, e->width, e->height + 8);
				}
				d2_SetSurfaceClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight, (char*) d2_ScreenSurface);
				break;
			case 9:
				d2_DrawTextButton(e->id, d2_ScreenSurface);
				if (!e->parent.s32) {
					d2_AddDirtyRect(e->x, e->y, e->width, e->height);
				}
				break;
			case 0x47:
				e->clip_top = top;
				e->clip_bottom = bottom;
				d2_DrawBitmapElement(e->id, d2_ScreenSurface);
				if (!e->parent.s32) {
					d2_AddDirtyRect(e->x, e->y, e->width, e->height);
				}
				break;
			}
		}
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	}
	if (d2_TooltipTargetElement) {
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
		d2_DrawElementTooltip((char*) d2_TooltipTargetElement);
		d2_TooltipTargetElemId = 0;
		d2_TooltipTargetElement = 0;
	}
	if (tp_d2_SelectedControl && (*(unsigned char*) (tp_d2_SelectedControl + 0x28) & 0x80) &&
		*(int*) (tp_d2_SelectedControl + 0x12c) != -1 &&
		*(int*) (tp_d2_SelectedControl + 0x18) > *(int*) (tp_d2_SelectedControl + 0x1c) && io_LeftButtonDoubleClicked) {
		d2_DrawFieldSliderPopup((char*) tp_d2_SelectedControl, d2_ScreenSurface);
	}
	d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	d2_CurrentFontBank = d2_GetResourceData(d2_FindResourceByName("_FONT"));
	d2_FontHeight = 0x18;
	d2_RenderedFrameCounter++;
}
#else
/* ADDRESS: GOLDTL 0x0046a110 */
/* ADDRESS: GOLDDETL 0x0045d900 */
void d2_RenderAllElements(int clearAll)
{
	D2_CLIENT_VIEWPORT viewport;
	D2_CONTROL_TL* e;
	D2_CONTROL_TL* frame;
	D2_WIN_VIEW_TL* win;
	char* data;
	int i;
	int n;
	int x;
	int y;
	int left;
	int right;
	int top;
	int bottom;
	int tx;
	int ty;
	int width;
	int flags;
	int font;
	int split;
	int w2;
	int h2;

	i = 0;
	d2_TooltipTargetElemId = 0;
	d2_TooltipTargetElement = 0;
	d2_UpdateAnimations();
	viewport.x = 0;
	viewport.y = 0;
	viewport.width = d2_ViewportWidth;
	viewport.height = d2_ScreenHeight;
	viewport.min_z = 0.0f;
	viewport.max_z = 1.0f;
	(*(void(__stdcall**)(void*, void*))((int) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0xa0))(
		d3_Direct3DDevice8,
		&viewport
	);
	if (clearAll) {
		(*(void(__stdcall**)(void*, int, void*, int, int, float, int))((int) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0x90))(
			d3_Direct3DDevice8,
			0,
			0,
			1,
			0,
			1.0f,
			0
		);
	}
	else {
		D2_RENDER_CLIP_RECT borders[2];

		n = 0;
		if (VIEW_TOP > 0) {
			borders[0].left = 0;
			borders[0].right = d2_ViewportWidth;
			borders[0].top = 0;
			borders[0].bottom = VIEW_TOP;
			n = 1;
		}
		if (VIEW_HEIGHT < d2_ScreenHeight - VIEW_TOP) {
			borders[n].left = 0;
			borders[n].right = d2_ViewportWidth;
			borders[n].top = VIEW_HEIGHT + VIEW_TOP;
			borders[n].bottom = d2_ScreenHeight;
			n++;
		}
		if (n) {
			(*(void(__stdcall**)(void*, int, void*, int, int, float, int))((int) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0x90))(
				d3_Direct3DDevice8,
				n,
				borders,
				1,
				0,
				1.0f,
				0
			);
		}
	}
	if (d2_BackdropSurface) {
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
		d2_DrawSpriteFromSet(0, 0, d2_ScreenSurface, (char*) d2_BackdropSurface, 0);
	}
	for (; ((D2_CONTROL_TL**) d2_ZOrderStack)[i] && i < d2_ELEMENT_CAPACITY - 2; i++) {
		e = ((D2_CONTROL_TL**) d2_ZOrderStack)[i];
		x = e->x;
		y = e->y;
		if ((!e->value_050 || !*(int*) (e->value_050 + 0x198)) && e->value_004 && !e->value_048) {
			left = e->clip_left;
			right = e->clip_right;
			top = e->clip_top;
			bottom = e->clip_bottom;
			/* Stays unset for an element without a parent; the text clip below tests it. */
			for (win = (D2_WIN_VIEW_TL*) e->parent; win; win = (D2_WIN_VIEW_TL*) frame->parent) {
				frame = &((D2_CONTROL_TL*) d2_Controls)[win->slot];
				if (frame->clip_left > left) {
					left = frame->clip_left;
				}
				if (frame->clip_right < right) {
					right = frame->clip_right;
				}
				if (frame->clip_top > top) {
					top = frame->clip_top;
				}
				if (frame->clip_bottom < bottom) {
					bottom = frame->clip_bottom;
				}
			}
			if (d2_TooltipTargetElement &&
				((int) e->parent != d2_TooltipTargetElemId || !*(int*) (d2_TooltipTargetElement + 0x40))) {
				d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
				d2_DrawElementTooltip((char*) d2_TooltipTargetElement);
				d2_TooltipTargetElemId = (int) e->parent;
				d2_TooltipTargetElement = 0;
			}
			d2_SetClipRect(left, top, right, bottom);
			switch (e->kind) {
			case 1:
				if (e->overlay_sprite_resource_id != -1) {
					data = d2_GetResourceData(e->overlay_sprite_resource_id);
					d2_DrawSpriteFromSet(
						e->x + e->overlay_sprite_offset_x,
						e->y + e->overlay_sprite_offset_y,
						d2_ScreenSurface,
						data,
						d2_ResourceOffset
					);
				}
				if (e->flags_1d0 & 2) {
					if ((&((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId] == e || e->value_038) && !e->disabled) {
						if (e->flags_1d0 & 1) {
							e->value_03c = 1;
						}
					}
					else if (e->flags_1d0 & 1) {
						e->value_03c = 0;
					}
				}
				if (e->value_080 != 0 && e->value_080 != 1 && e->value_080 != -1) {
					float scale = d2_SpriteQuadScaleTable[e->value_080];

					if (e->value_03c) {
						d2_DrawScaledSpriteQuad(x, y, d2_ScreenSurface, e->data, 0, scale, 1);
					}
					else {
						d2_DrawScaledSpriteQuad(x, y, d2_ScreenSurface, e->data, 0, scale, 0);
					}
				}
				else {
					if (!e->value_068) {
						d2_DrawSpriteFromSet(x, y, d2_ScreenSurface, e->data, 0);
					}
					if (e->value_03c) {
						d2_DrawHighlightSprite(x, y, d2_ScreenSurface, e->data, 0);
					}
					else if (e->value_068) {
						d2_DrawSpriteFromSet(x, y, d2_ScreenSurface, e->data, 0);
					}
					else if (e->value_060) {
						d2_DrawDimmedSpriteFrame(x, y, d2_ScreenSurface, e->data, 0);
					}
				}
				break;
			case 4:
				d2_DrawAnimationSlot(e->value_088, d2_ScreenSurface);
				break;
			case 5:
			case 8:
				if (e->overlay_sprite_resource_id != -1) {
					data = d2_GetResourceData(e->overlay_sprite_resource_id);
					d2_DrawSpriteFromSet(
						e->x + e->overlay_sprite_offset_x,
						e->y + e->overlay_sprite_offset_y,
						d2_ScreenSurface,
						data,
						d2_ResourceOffset
					);
				}
				if (&((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId] != e && !e->value_038) {
					if (e->flags_1d0 & 1) {
						e->value_03c = 0;
					}
				}
				else if (e->flags_1d0 & 1) {
					e->value_03c = 1;
				}
				if (e->value_080 != 0 && e->value_080 != 1 && e->value_080 != -1) {
					float scale = d2_SpriteQuadScaleTable[e->value_080];

					if (e->value_03c) {
						d2_DrawScaledSpriteQuad(x, y, d2_ScreenSurface, e->data, e->value_088, scale, 1);
					}
					else {
						d2_DrawScaledSpriteQuad(x, y, d2_ScreenSurface, e->data, e->value_088, scale, 0);
					}
				}
				else {
					if (e->value_03c) {
						d2_DrawHighlightSprite(x, y, d2_ScreenSurface, e->data, e->value_088);
					}
					else if (e->value_060 && e->value_1f4.real == 0.0f) {
						d2_DrawDimmedSpriteFrame(x, y, d2_ScreenSurface, e->data, e->value_088);
					}
					else {
						d2_DrawSpriteFromSet(x, y, d2_ScreenSurface, e->data, e->value_088);
					}
					if (e->value_1f4.real != 0.0f) {
						data = e->data;
						split = (int) ((1.0f - e->value_1f4.real) * e->height) + y;
						if (bottom < split) {
							split = bottom;
						}
						d2_SetClipRect(left, top, right, split);
						d2_DrawDimmedSpriteFrame(x, y, d2_ScreenSurface, data, e->value_088);
						d2_SetClipRect(left, top, right, bottom);
						if (d2_CurrentElementId != e->value_000) {
							char buf[64];

							sprintf(buf, "%i%%", (int) ((e->value_1f4.real > 1.0 ? 1.0 : e->value_1f4.real) * 100.0));
							d2_SelectFont(d2_DefaultFontId + 1);
							d2_DrawWordWrappedText(
								e->x,
								e->y + e->height - 0xf,
								*(unsigned short*) (data + 6),
								e->height,
								d2_ScreenSurface,
								buf,
								0x28
							);
						}
					}
				}
				if (e->payload.bytes[0]) {
					if (e->font) {
						d2_SelectFont(e->font);
					}
					if (frame) {
						d2_SetClipRect(left, top, right, bottom);
					}
					else {
						d2_SetClipRect(0, 0, 800, 600);
					}
					flags = 0;
					if (e->value_03c) {
						flags = 2;
					}
					else if (e->value_060) {
						flags = 1;
					}
					if (e->value_06c) {
						flags |= 8;
					}
					if (e->value_070) {
						flags |= 0x10;
					}
					d2_GetElementResourceSize(e->value_000, &w2, &h2);
					if (e->value_1dc != -1) {
						tx = e->x + e->value_1dc;
						width = e->width;
					}
					else {
						tx = e->x + w2 + 6;
						width = e->width;
					}
					if (e->value_1e0 != -1) {
						ty = e->y + e->value_1e0;
					}
					else {
						ty = e->y - 1;
					}
					d2_DrawWordWrappedText(tx, ty, width, e->height, d2_ScreenSurface, (char*) e->payload.bytes, flags);
				}
				if (e->payload.fields.value_0cc) {
					if (&((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId] == e && !tp_d2_SelectedControl &&
						!(e->flags_1d0 & 0x40) && !e->disabled) {
						d2_TooltipTargetElement = (int) e;
						d2_TooltipTargetElemId = (int) e->parent;
					}
				}
				break;
			case 0x40:
				if (e->mode > 0) {
					d2_DrawWindow(e->value_088, d2_ScreenSurface);
				}
				break;
			case 0x41:
				d2_DrawField(e->value_088, d2_ScreenSurface);
				break;
			case 0x43:
				if (e->mode > 0 && !e->value_078) {
					if (e->flags_1d0 & 2) {
						if (&((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId] != e && !e->value_038) {
							if (e->flags_1d0 & 1) {
								e->value_03c = 0;
							}
						}
						else if (e->flags_1d0 & 1) {
							e->value_03c = 1;
						}
					}
					if (e->mode == 2) {
						e->mode = 1;
					}
					font = d2_CurrentFont;
					d2_SelectFont(e->font);
					flags = 0;
					if (e->value_03c) {
						flags = 2;
					}
					else if (e->value_060) {
						flags = 1;
					}
					if (e->value_06c) {
						flags |= 8;
					}
					if (e->value_070) {
						flags |= 0x10;
					}
					if (e->value_054) {
						flags |= 4;
					}
					d2_DrawWordWrappedText(
						e->x,
						e->y,
						e->width,
						e->height,
						d2_ScreenSurface,
						(char*) e->value_088,
						flags
					);
					e->height = d2_LastTextHeight;
					d2_SelectFont(font);
				}
				break;
			case 0x45:
				if (e->parent) {
					d2_SetSurfaceClipRect(
						e->clip_left,
						e->clip_top,
						((D2_WIN_VIEW_TL*) e->parent)->width,
						((D2_WIN_VIEW_TL*) e->parent)->height,
						(char*) d2_ScreenSurface
					);
				}
				d2_DrawValueGauge(e->value_000, d2_ScreenSurface);
				d2_SetSurfaceClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight, (char*) d2_ScreenSurface);
				break;
			case 9:
				d2_DrawTextButton(e->value_000, d2_ScreenSurface);
				break;
			case 0x47:
				e->clip_top = top;
				e->clip_bottom = bottom;
				d2_DrawBitmapElement(e->value_000, d2_ScreenSurface);
				break;
			}
		}
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	}
	if (d2_TooltipTargetElement) {
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
		d2_DrawElementTooltip((char*) d2_TooltipTargetElement);
		d2_TooltipTargetElemId = 0;
		d2_TooltipTargetElement = 0;
	}
	if (tp_d2_SelectedControl && (*(signed char*) (tp_d2_SelectedControl + 0x28) & 0x80) &&
		*(int*) (tp_d2_SelectedControl + 0x12c) != -1 &&
		*(int*) (tp_d2_SelectedControl + 0x18) > *(int*) (tp_d2_SelectedControl + 0x1c) && io_LeftButtonDoubleClicked) {
		d2_DrawFieldSliderPopup((char*) tp_d2_SelectedControl, d2_ScreenSurface);
	}
	d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	d2_DrawMouseCursor(d2_CursorHotspotOffsetX, d2_CursorHotspotOffsetY);
	d2_FlushQueuedQuads(0, 0, 0);
	d2_UpdateAllScreenFades();
	d2_CurrentFontBank = (char*) d2_GetResourceData(d2_FindResourceByName("_FONT"));
	d2_FontHeight = 0x18;
	d2_RenderedFrameCounter++;
}
#endif

/* --- d2_RenderAndPresentFrame.c --- */
#ifdef REBREW_GOLD
#include "Develop/Units/d3/d3_object.h"
void d2_FlushDirtyRects(void);
int d2_LockSurface(void*);
void d2_RenderAllElements(void);

/* ADDRESS: GOLD 0x0046e140 */
/* ADDRESS: GOLDDE 0x0046e150 */
void d2_RenderAndPresentFrame(void)
{
	d2_FlushDirtyRects();
	if (d2_LockSurface((void*) d2_ScreenSurface) != 0) {
		d2_RenderAllElements();
		d2_UnlockSurface(*(void**) &d2_ScreenSurface);
		dd_PresentDrawingBuffer();
	}
}
#else
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"

/* ADDRESS: GOLDTL 0x0046ac30 */
/* ADDRESS: GOLDDETL 0x0045e420 */
void d2_RenderAndPresentFrame(void)
{
	d2_RenderAllElements(1);
	d3_PresentFrame();
}
#endif

/* --- d2_HitTestWindow.c --- */

#if defined(REBREW_GOLD)
typedef D2_CONTROL_GOLD HitObj;
typedef short HIT_ARG_T;
extern int d2_HitWindowResult;
#define HIT_STACK d2_ZOrderStack
#define HIT_RESULT d2_HitWindowResult
#define HIT_CAPACITY 0x300
#define HIT_COORD(v) (v)
#define HIT_OWNER(o) ((char*) (o)->value_040)
#define HIT_X(o) ((o)->x)
#define HIT_Y(o) ((o)->y)
#define HIT_WIDTH(o) ((o)->width)
#define HIT_HEIGHT(o) ((o)->height)
#define HIT_TOP(o) ((o)->clip_top)
#define HIT_BOTTOM(o) ((o)->clip_bottom)
#define HIT_HIDDEN(o) ((o)->hidden || (o)->value_038)
#define HIT_KIND(o) (((HitObj*) d2_Controls)[(o)->value_000].kind)
#define HIT_VALUE(o) ((o)->value_078)
#else
typedef struct HitObj {
	int f0;
	char pad4[0xc];
	int f10;
	int f14;
	int f18;
	int f1c;
	char pad20[0x10];
	int f30;
	int f34;
	char pad38[0x10];
	int f48;
	int f4c;
	char* f50;
	char pad54[0x34];
	int f88;
} HitObj;
/* SIZE 0x8c */
typedef int HIT_ARG_T;

extern int d2_HitWindowResult;
#undef HIT_STACK
#define HIT_STACK d2_ZOrderStack
#undef HIT_RESULT
#define HIT_RESULT d2_HitWindowResult
#undef HIT_CAPACITY
#define HIT_CAPACITY d2_ELEMENT_CAPACITY
#undef HIT_COORD
#define HIT_COORD(v) (v)
#undef HIT_OWNER
#define HIT_OWNER(o) ((o)->f50)
#define HIT_X(o) ((o)->f10)
#define HIT_Y(o) ((o)->f14)
#define HIT_WIDTH(o) ((o)->f18)
#define HIT_HEIGHT(o) ((o)->f1c)
#define HIT_TOP(o) ((o)->f30)
#define HIT_BOTTOM(o) ((o)->f34)
#define HIT_HIDDEN(o) ((o)->f4c != 0 || (o)->f48 != 0)
#define HIT_KIND(o) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(o)->f0].kind)))
#define HIT_VALUE(o) ((o)->f88)
#endif

/* ADDRESS: GOLDTL 0x0046ac40 */
/* ADDRESS: GOLDDETL 0x0045e430 */
/* ADDRESS: GOLDDE 0x0046e190 */
int d2_HitTestWindow(HIT_ARG_T x, HIT_ARG_T y)
{
	HitObj* o;
	int n;
	int hit;

	HIT_RESULT = -1;
	for (n = HIT_CAPACITY - 1; n >= 0; n--) {
		hit = 0;
		o = HIT_STACK[n];
		if (o == 0) {
			continue;
		}
		if (HIT_OWNER(o) != 0) {
			hit = *(int*) (HIT_OWNER(o) + 0x198);
		}
		if (HIT_COORD(x) < HIT_X(o) || HIT_COORD(x) > HIT_X(o) + HIT_WIDTH(o)) {
			continue;
		}
		if (HIT_COORD(y) < HIT_Y(o) || HIT_COORD(y) > HIT_Y(o) + HIT_HEIGHT(o)) {
			continue;
		}
		if (hit != 0) {
			continue;
		}
		if (HIT_COORD(y) < HIT_TOP(o) || HIT_COORD(y) > HIT_BOTTOM(o)) {
			continue;
		}
		if (HIT_HIDDEN(o)) {
			continue;
		}
		if (HIT_KIND(o) != 0x40) {
			continue;
		}
		HIT_RESULT = HIT_VALUE(o);
		break;
	}
	return HIT_RESULT;
}

/* --- d2_HitTestRenderableForm.c --- */
#ifndef REBREW_GOLD
extern int d2_SliderCaptureX, d2_SliderCaptureY, d2_HitWindowResult, d2_CurrentElementId;
#endif
char* d3_FindTextureByName(char*);
#if defined(REBREW_GOLD)
extern GuiObj d2_Forms[];
#else
extern D2_FORM_RECORD d2_Forms[];
#endif
extern char d2_HitTextureName[128];
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#else
#include "Develop/client_types.h"
#endif
#if defined(REBREW_GOLD)
#define HIT_FORM_BEGIN ((int) d2_Forms + 0x198)
#define HIT_FORM_END ((int) &d2_Forms + 0x81d8)
#define HIT_FORM_STRIDE 0x2ac
#define HIT_FORM_COUNT 48
#define HIT_NAME_OFFSET 0x1ac
#define HIT_WINDOW_STRIDE 0x3c4
#define HIT_WINDOW_COUNT(t) (*(short*) ((t) + 0x1c))
#define HIT_WINDOW_LIST(t) (*(int**) ((t) + 0x18))
#define HIT_ITEM(id) ((char*) &d2_Controls[id])
#undef HIT_COORD
#define HIT_COORD(o, old_offset, gold_offset) (*(short*) ((o) + (gold_offset)))
#define HIT_KIND_OFFSET 0x18
#define HIT_RESULT_OFFSET 0x78
#define HIT_LINK_OFFSET 0x30
#define HIT_TEXTURE_SIZE_OFFSET 0x74
#define HIT_PICK_Y(y) ((float) (y) + 5.0f)
#define HIT_PX (d2_SliderCaptureX)
#define HIT_PY (d2_SliderCaptureY)
#undef HIT_RESULT
#define HIT_RESULT d2_HitWindowResult
#else
#define HIT_FORM_STRIDE 0x2bc
#define HIT_FORM_COUNT 48
#define HIT_NAME_OFFSET 0x1b4
#define HIT_WINDOW_STRIDE 0x3cc
#define HIT_WINDOW_COUNT(t) (*(int*) ((t) + 0x2c))
#define HIT_WINDOW_LIST(t) (*(int**) ((t) + 0x28))
#define HIT_ITEM(id) ((char*) &((D2_CONTROL_TL*) d2_Controls)[id])
#undef HIT_COORD
#define HIT_COORD(o, old_offset, gold_offset) (*(int*) ((o) + (old_offset)))
#define HIT_KIND_OFFSET 0x20
#define HIT_RESULT_OFFSET 0x88
#define HIT_LINK_OFFSET 0x40
#define HIT_TEXTURE_SIZE_OFFSET 0x64
#define HIT_PICK_Y(y) ((float) (y))
#define HIT_PX d2_SliderCaptureX
#define HIT_PY d2_SliderCaptureY
#undef HIT_RESULT
#define HIT_RESULT d2_HitWindowResult
#if defined(REBREW_GOLDDETL)
#define HIT_FORM_BEGIN ((int) d2_Forms + 0x198)
#define HIT_FORM_END ((int) &d2_Forms + 0x84d8)
#else
#define HIT_FORM_BEGIN ((int) &d2_Forms + 0x198)
#define HIT_FORM_END ((int) &d2_Forms + 0x84d8)
#endif
#endif

/* ADDRESS: GOLDTL 0x0046acf0 */
/* ADDRESS: GOLDDETL 0x0045e4e0 */
/* ADDRESS: GOLDDE 0x0046e260 */
int d2_HitTestRenderableForm(int screenX, int screenY)
{
	char* q;
	char* name;
	char* p;
	char* obj;
	char* t;

	int* list;
	int i;
	int j;
	int cnt;
	int px;
	int windowIndex;
	int form;
	float f1;
	float f2;

	HIT_PX = 0;
	HIT_PY = 0;
	d2_HitTextureName[0] = 0;
	for (form = 0; form < HIT_FORM_COUNT; form++) {
		q = (char*) d2_Forms + form * HIT_FORM_STRIDE;
		if (!*(int*) (q + 0x190)) {
			continue;
		}
		if (!*(int*) (q + 0x198)) {
			continue;
		}
		if (!*(int*) (q + 0x19c)) {
			continue;
		}
		for (i = 0; i < 2; i++) {
			if (i == 0) {
				name = q + HIT_NAME_OFFSET;
			}
			else if (i == 1) {
				name = q + HIT_NAME_OFFSET + 0x40;
			}
			else {
				continue;
			}
			if (!*name) {
				continue;
			}
			obj = d3_FindTextureByName(name);
			if (!obj) {
				continue;
			}
			if (!d3_PickObjectSurfaceUV((float) screenX, HIT_PICK_Y(screenY), 0, (int) obj, &f1, &f2)) {
				continue;
			}
			goto found;
		}
	}
	return -1;
found:
	px = (*(unsigned int*) (obj + HIT_TEXTURE_SIZE_OFFSET) * f1);
	screenY = (*(unsigned int*) (obj + HIT_TEXTURE_SIZE_OFFSET) * f2);
	if (i == 1) {
		screenY += 0x100;
	}
	HIT_PX = px;
	HIT_PY = screenY;
	strcpy(d2_HitTextureName, obj);

	windowIndex = *(int*) (q + 0x184) - 1;
	if (windowIndex >= 0) {
		p = q + 0x4 + windowIndex * 4;
		do {
			t = (char*) d2_Windows + *(int*) p * HIT_WINDOW_STRIDE;
			cnt = HIT_WINDOW_COUNT(t);
			j = 0;
			if (cnt > 0) {
				list = HIT_WINDOW_LIST(t);
				do {
					obj = HIT_ITEM(*list);
					if (px < HIT_COORD(obj, 0x10, 0x10)) {
						goto next_j;
					}
					if (px > HIT_COORD(obj, 0x10, 0x10) + HIT_COORD(obj, 0x18, 0x14)) {
						goto next_j;
					}
					if (screenY < HIT_COORD(obj, 0x14, 0x12)) {
						goto next_j;
					}
					if (screenY > HIT_COORD(obj, 0x14, 0x12) + HIT_COORD(obj, 0x1c, 0x16)) {
						goto next_j;
					}
					if (*(int*) (obj + HIT_KIND_OFFSET) == 0x40) {
						HIT_RESULT = *(int*) (obj + HIT_RESULT_OFFSET);
						goto next_j;
					}
					d2_CurrentElementId = HIT_WINDOW_LIST(t)[j];
					if (*(int*) (obj + HIT_LINK_OFFSET)) {
						HIT_RESULT = **(int**) (obj + HIT_LINK_OFFSET);
					}
					return *(int*) (obj + 8);
				next_j:
					j++;
					list++;
				} while (j < cnt);
			}
			windowIndex--;
			p -= 4;
		} while (windowIndex >= 0);
	}
	d2_CurrentElementId = -1;
	return -1;
}

/* --- d2_HitTestGui.c --- */
#if defined(REBREW_GOLD)
typedef struct Owner {
	char pad[0x198];
	int hidden;
} Owner;

typedef struct D2_60_Parent {
	int result;
	short x, y, width, height;
	char pad[0x26c - 0xc];
	int id;
} D2_60_Parent;

typedef struct D2_60_Slot {
	int id;
	int pad04;
	int resource;
	int pad0c;
	short x, y, width, height;
	int kind;
	short pad1c;
	short left, right, top, bottom;
	char pad26[0x30 - 0x26];
	D2_60_Parent* parent;
	int pad34;
	int inactive;
	int hidden;
	Owner* owner;
	int pad44;
	int action1;
	int action2;
	int pad50;
	int action3;
	char pad58[0x78 - 0x58];
	int window;
	char pad7c[0x1c0 - 0x7c];
	signed char flags;
	char pad1c1[0x2ec - 0x1c1];
} D2_60_Slot;

typedef struct WindowEnable {
	int enabled;
	char pad[0x3c4 - 4];
} WindowEnable;

extern int g_f8f384[];
extern int d2_HoverWheelWindow, d2_HitControlId, d2_CurrentElementId, d2_HitWindowResult;

extern int d2_HitTestWindow(short x, short y);
extern int d2_HitTestRenderableForm(int x, int y);
#else
#include "Develop/Units/d2.v1/d2_capacity.h"
#include "Develop/Units/d2.v1/d2_gui.h"

typedef int HitParent;
typedef struct D2_60_Slot {
	int id;
	int used;
	int value;
	int pad0c;
	int x;
	int y;
	int w;
	int h;
	int type;
	char pad24[0x28 - 0x24];
	int left;
	int right;
	int top;
	int bottom;
	char pad38[0x40 - 0x38];
	int* link;
	int pad44;
	int hidden48;
	int hidden4c;
	char* owner;
	char pad54[0x58 - 0x54];
	int f58;
	int f5c;
	int pad60;
	int f64;
	char pad68[0x88 - 0x68];
	int result;
	char pad8c[0x1d0 - 0x8c];
	unsigned char flags1d0;
	char pad1d1[0x2f4 - 0x1d1];
} D2_60_Slot;
/* SIZE 0x2f4 */

#include "Develop/Units/d2.v1/d2_win.h"

/* SIZE 0x3cc */

#include "Develop/client_types.h"
extern void** d2_ZOrderStack;
extern int d2_HoverWheelWindow;
extern int d2_HitControlId;
#define HIT_FIELD(s, gold, tl) ((s)->tl)
#define HIT_POS(v) (v)
#undef HIT_OWNER
#define HIT_OWNER(s) ((s)->owner)
#define HIT_AUX(s) ((s)->f64)
#define HIT_PARENT(s) ((s)->link)
#define HIT_PARENT_ID(p) ((p)[0x27c / 4])
#define HIT_PARENT_X(p) ((p)[1])
#define HIT_PARENT_Y(p) ((p)[2])
#define HIT_PARENT_W(p) ((p)[3])
#define HIT_PARENT_H(p) ((p)[4])
#define HIT_PARENT_RESULT(p) (*(p))
#undef HIT_STACK
#define HIT_STACK ((D2_60_Slot**) d2_ZOrderStack)
#undef HIT_CAPACITY
#define HIT_CAPACITY d2_ELEMENT_CAPACITY
#define HIT_ITEMS ((D2_60_Slot*) d2_Controls)
#define HIT_WINDOW_ENABLED(id) (*(int*) &((D2_WIN*) d2_Windows)[id].pad3c[0x238])
#define HIT_WINDOW d2_HoverWheelWindow
#define HIT_CONTROL d2_HitControlId
#undef HIT_RESULT
#define HIT_RESULT d2_HitWindowResult
#define HIT_INPUT_RESULT(s) (((s)->flags1d0 & 0x10) ? 1 : 2)
#include "Develop/DieGildeAddOn/game/game_data.h"

int d2_HitTestRenderableForm(int x, int y);
#endif

/* ADDRESS: GOLDTL 0x0046aee0 */
/* ADDRESS: GOLDDETL 0x0045e6d0 */
/* ADDRESS: GOLD 0x0046e450 */
/* ADDRESS: GOLDDE 0x0046e460 */
int d2_HitTestGui(int x, int y)
{
#if defined(REBREW_GOLD)
	int i, hidden, left, right, top, bottom, r;
	D2_60_Slot *s, *w;
	D2_60_Parent* p;

	d2_HitTestWindow(x, y);
	d2_HoverWheelWindow = -1;
	d2_HitControlId = -1;
	for (i = 0x2ff; i >= 0; i--) {
		hidden = 0;
		s = ((D2_60_Slot**) d2_ZOrderStack)[i];
		if (s) {
			if (s->owner) {
				hidden = s->owner->hidden;
			}
			if ((short) x >= s->x && (short) x <= s->x + s->width && (short) y >= s->y &&
				(short) y <= s->y + s->height && !hidden && (short) y >= s->top && (short) y <= s->bottom &&
				!s->hidden && !s->inactive && ((D2_60_Slot*) d2_Controls)[s->id].kind == 0x40 &&
				((WindowEnable*) g_f8f384)[s->window].enabled) {
				d2_HoverWheelWindow = s->window;
				break;
			}
		}
	}
	for (i = 0x2ff; i >= 0; i--) {
		s = i[((D2_60_Slot**) d2_ZOrderStack)];
		hidden = 0;
		if (s) {
			if (s->owner) {
				hidden = s->owner->hidden;
			}
			if ((short) x >= s->x && (short) x <= s->x + s->width && (short) y >= s->y &&
				(short) y <= s->y + s->height && !hidden) {
				p = s->parent;
				if (p) {
					w = &((D2_60_Slot*) d2_Controls)[p->id];
					left = p->x > w->left ? p->x : w->left;
					right = p->x + p->width < w->right ? p->x + p->width : w->right;
					top = p->y > w->top ? p->y : w->top;
					bottom = p->y + p->height < w->bottom ? p->y + p->height : w->bottom;
				}
				else {
					left = s->left;
					right = s->right;
					top = s->top;
					bottom = s->bottom;
				}
				if ((short) y >= top && (short) y <= bottom && (short) x >= left && (short) x <= right &&
					!s->inactive && (s->action2 || s->action1 || s->kind == 0x41 || s->action3)) {
					if (!s->hidden) {
						d2_HitControlId = d2_CurrentElementId = s->id;
						if (s->parent) {
							d2_HitWindowResult = s->parent->result;
						}
						if (s->kind == 9) {
							int flags;
							flags = s->flags;
							/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
							if (flags < 0) {
								flags &= 0x10;
							}
							else {
								flags &= 0x10;
							}
							return (unsigned int) flags >> 4;
						}
						return s->resource;
					}
					if (d2_HitControlId == -1) {
						d2_HitControlId = s->id;
					}
					d2_CurrentElementId = -1;
				}
			}
		}
	}
	r = d2_HitTestRenderableForm((short) x, (short) y);
	if (r == -1) {
		d2_CurrentElementId = -1;
		r = -1;
	}
	return r;
#else
	int i;
	int hidden;
	D2_60_Slot* s;
	D2_60_Slot* w;
	HitParent* lk;
	int left;
	int right;
	int top;
	int bottom;
	int r;

	d2_HitTestWindow(x, y);
	HIT_WINDOW = -1;
	HIT_CONTROL = -1;
	for (i = HIT_CAPACITY - 1; i >= 0; i--) {
		hidden = 0;
		s = HIT_STACK[i];
		if (s) {
			if (HIT_OWNER(s)) {
				hidden = *(int*) (HIT_OWNER(s) + 0x198);
			}
			if (HIT_POS(x) >= s->x && HIT_POS(x) <= s->x + HIT_FIELD(s, width, w) && HIT_POS(y) >= s->y &&
				HIT_POS(y) <= s->y + HIT_FIELD(s, height, h) && !hidden && HIT_POS(y) >= HIT_FIELD(s, clip_top, top) &&
				HIT_POS(y) <= HIT_FIELD(s, clip_bottom, bottom) && !HIT_FIELD(s, hidden, hidden4c) &&
				!HIT_FIELD(s, value_038, hidden48) &&
				HIT_FIELD(&HIT_ITEMS[HIT_FIELD(s, value_000, id)], kind, type) == 0x40 &&
				HIT_WINDOW_ENABLED(HIT_FIELD(s, value_078, result))) {
				HIT_WINDOW = HIT_FIELD(s, value_078, result);
				break;
			}
		}
	}
	for (i = HIT_CAPACITY - 1; i >= 0; i--) {
		hidden = 0;
		s = HIT_STACK[i];
		if (s) {
			if (HIT_OWNER(s)) {
				hidden = *(int*) (HIT_OWNER(s) + 0x198);
			}
			if (HIT_POS(x) >= s->x && HIT_POS(x) <= s->x + HIT_FIELD(s, width, w) && HIT_POS(y) >= s->y &&
				HIT_POS(y) <= s->y + HIT_FIELD(s, height, h) && !hidden) {
				lk = HIT_PARENT(s);
				if (lk) {
					w = &HIT_ITEMS[HIT_PARENT_ID(lk)];
					left = HIT_PARENT_X(lk) > HIT_FIELD(w, clip_left, left) ? HIT_PARENT_X(lk)
																			: HIT_FIELD(w, clip_left, left);
					right = HIT_PARENT_X(lk) + HIT_PARENT_W(lk) < HIT_FIELD(w, clip_right, right)
								? HIT_PARENT_X(lk) + HIT_PARENT_W(lk)
								: HIT_FIELD(w, clip_right, right);
					top =
						HIT_PARENT_Y(lk) > HIT_FIELD(w, clip_top, top) ? HIT_PARENT_Y(lk) : HIT_FIELD(w, clip_top, top);
					bottom = HIT_PARENT_Y(lk) + HIT_PARENT_H(lk) < HIT_FIELD(w, clip_bottom, bottom)
								 ? HIT_PARENT_Y(lk) + HIT_PARENT_H(lk)
								 : HIT_FIELD(w, clip_bottom, bottom);
				}
				else {
					left = HIT_FIELD(s, clip_left, left);
					right = HIT_FIELD(s, clip_right, right);
					top = HIT_FIELD(s, clip_top, top);
					bottom = HIT_FIELD(s, clip_bottom, bottom);
				}
				if (HIT_POS(y) >= top && HIT_POS(y) <= bottom && HIT_POS(x) >= left && HIT_POS(x) <= right &&
					!HIT_FIELD(s, value_038, hidden48) &&
					(HIT_FIELD(s, value_04c, f5c) || HIT_FIELD(s, value_048, f58) || HIT_FIELD(s, kind, type) == 0x41 ||
					 HIT_AUX(s))) {
					if (!HIT_FIELD(s, hidden, hidden4c)) {
						HIT_CONTROL = d2_CurrentElementId = HIT_FIELD(s, value_000, id);
						if (HIT_PARENT(s)) {
							HIT_RESULT = HIT_PARENT_RESULT(HIT_PARENT(s));
						}
						if (HIT_FIELD(s, kind, type) == 9) {
							return HIT_INPUT_RESULT(s);
						}
						return HIT_FIELD(s, resource_id, value);
					}
					if (HIT_CONTROL == -1) {
						HIT_CONTROL = HIT_FIELD(s, value_000, id);
					}
					d2_CurrentElementId = -1;
				}
			}
		}
	}
	r = d2_HitTestRenderableForm(HIT_POS(x), HIT_POS(y));
	if (r == -1) {
		d2_CurrentElementId = -1;
		r = -1;
	}
	return r;
#endif
}

/* --- d2_FindTopElementAt.c --- */
#if !defined(REBREW_GOLD)
typedef struct D2_61_Slot {
	int id;
	int used;
	int value;
	int pad0c;
	int x;
	int y;
	int w;
	int h;
	int type;
	char pad24[0x30 - 0x24];
	int top;
	int bottom;
	char pad38[0x40 - 0x38];
	char* link;
	int pad44;
	int hidden48;
	int hidden4c;
	char* owner;
	char pad54[0x88 - 0x54];
	int result;
	char pad8c[0x2f4 - 0x8c];
} D2_61_Slot;
/* SIZE 0x2f4 */

extern int d2_HitWindowResult;
/* ADDRESS: GOLDTL 0x0046b140 */
int d2_FindTopElementAt(int x, int y)
{
	int i;
	int hidden;
	D2_61_Slot* s;
	int id;

	d2_HitWindowResult = -1;
	for (i = 0x3ff; i >= 0; i--) {
		hidden = 0;
		s = ((D2_61_Slot**) d2_ZOrderStack)[i];
		if (s) {
			if (s->owner) {
				hidden = *(int*) (s->owner + 0x198);
			}
			if (x >= s->x && x <= s->x + s->w && y >= s->y && y <= s->y + s->h && !hidden && y >= s->top &&
				y <= s->bottom && !s->hidden4c && !s->hidden48) {
				id = s->id;
				d2_CurrentElementId = id;
				if (((D2_CONTROL_TL*) d2_Controls)[id].kind == d2_CONTROL_WINDOW) {
					d2_HitWindowResult = s->result;
					return d2_HitWindowResult;
				}
				if (s->link) {
					d2_HitWindowResult = *(int*) (s->link + 0x27c);
				}
				return s->value;
			}
		}
	}
	d2_CurrentElementId = -1;
	return -1;
}

/* --- d2_FindWindowAt.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct D2_62_Slot {
	int id;
	int used;
	int value;
	int pad0c;
	int x;
	int y;
	int w;
	int h;
	int type;
	char pad24[0x30 - 0x24];
	int top;
	int bottom;
	char pad38[0x40 - 0x38];
	char* link;
	int pad44;
	int hidden48;
	int hidden4c;
	char* owner;
	char pad54[0x88 - 0x54];
	int result;
	char pad8c[0x2f4 - 0x8c];
} D2_62_Slot;
/* SIZE 0x2f4 */

extern int d2_MaxAllocatedElementId;

/* ADDRESS: GOLDTL 0x0046b210 */
int d2_FindWindowAt(int x, int y)
{
	int i;
	D2_62_Slot* s;

	for (i = d2_MaxAllocatedElementId; i >= 0; i--) {
		s = &((D2_62_Slot*) d2_Controls)[i];
		if (x >= s->x && x <= s->x + s->w && y >= s->y && y <= s->y + s->h && s->type == 0x40) {
			if (s->used == 0) {
				break;
			}
			if (y >= s->top && y <= s->bottom && s->hidden4c == 0) {
				d2_CurrentElementId = i;
				return s->value;
			}
		}
	}
	d2_CurrentElementId = -1;
	return -1;
}
#endif
#endif

/* --- d2_FinalizeElementLookupNoop.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0046b2a0 */
void d2_FinalizeElementLookupNoop(void)
{
}
#endif

/* --- d2_DestroyElement.c --- */
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_ui_fields.h"

#include <string.h>

typedef struct D2_64_Parent {
	char pad00[0x18];
	int* list;
	short count;
	char pad1e[0x396];
	int control;
} D2_64_Parent;

typedef struct Window {
	char pad00[0x198];
	int active;
} Window;

typedef struct Control {
	int id;
	int used;
	int resource;
	char pad0c[4];
	short x, y, w, h;
	int kind;
	char pad1c[0x14];
	D2_64_Parent* parent;
	char pad34[0xc];
	Window* window;
	char pad44[0x34];
	int data;
	void* buffer;
	char pad80[0x18];
	char* surface;
	char pad9c[0x250];
} Control;

extern Control* d2_GoldControlTable;
extern int d2_MaxAllocatedElementId;
extern UI_FIELD* tp_d2_GoldSelectedControl;
void d2_ClearAnimationSlot(int);
void d2_DestroyElementWindow(int);
void d2_SubRefcount(int);
void d2_ReleaseSurface(void*);
void d2_QueueDirtyRect(int, int, int, int, Window*);
void d2_AddDirtyRect(int, int, int, int);
void m_FreeTracked(void*);

/* ADDRESS: GOLD 0x0046e700 */
/* ADDRESS: GOLDDE 0x0046e710 */
void d2_DestroyElement(int slot)
{
	Control* element;
	D2_64_Parent* parent;
	Window* window;
	int field_index;
	UI_FIELD* field;
	Control** z_order;
	int i;
	int child_count;

	element = &d2_GoldControlTable[slot];
	if (!element->used) {
		return;
	}
	switch (element->kind) {
	case 0x43:
		if (element->data) {
			m_FreeTracked((void*) element->data);
		}
		break;
	case 4:
		d2_ClearAnimationSlot(element->data);
		break;
	case 0x40:
		d2_DestroyElementWindow(element->data);
		break;
	case 0x41:
		field_index = element->data;
		field = &d2_UiFields[field_index];
		if (tp_d2_GoldSelectedControl == field) {
			tp_d2_GoldSelectedControl = 0;
		}
		if (field->def != -1) {
			d2_SubRefcount(field->def);
		}
		memset(&d2_UiFields[field_index], 0, sizeof(UI_FIELD));
		break;
	case 0x45:
		d2_ReleaseSurface(element->surface);
		break;
	case 9:
		if (element->parent) {
			element->parent->control = 0;
		}
		break;
	case 0x47:
		if (element->buffer) {
			m_FreeTracked(element->buffer);
			element->buffer = 0;
		}
		break;
	}
	if (element->kind < 0x40) {
		d2_SubRefcount(element->resource);
	}
	parent = element->parent;
	if (parent) {
		child_count = parent->count;
		i = 0;
		while (i < child_count && parent->list[i++] != slot) {
		}
		--i;
		if (i != child_count) {
			memmove(parent->list + i, parent->list + i + 1, (child_count - i) * 4);
		}
		--parent->count;
	}
	window = element->window;
	if (window) {
		if (window->active) {
			d2_QueueDirtyRect(element->x, element->y, element->w, element->h, window);
		}
		else {
			d2_AddDirtyRect(element->x, element->y, element->w, element->h);
		}
	}
	else {
		d2_AddDirtyRect(element->x, element->y, element->w, element->h);
	}
	z_order = (Control**) d2_ZOrderStack;
	i = 0;
	do {
		if (z_order[i] == element) {
			if (i == 0x2ff) {
				z_order[0x2ff] = 0;
			}
			else {
				memmove(z_order + i, z_order + i + 1, 0xbf8 - i * 4);
			}
			break;
		}
		++i;
	} while (i < 0x2ff);
	if (slot == d2_MaxAllocatedElementId) {
		d2_MaxAllocatedElementId = slot - 1;
	}
	memset(&d2_GoldControlTable[slot], 0, sizeof(*element));
	d2_GoldControlTable[slot].id = slot;
}
#else
#include "Develop/Units/d2.v1/control_kinds.h"
#include "Develop/Units/d2.v1/d2_capacity.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/client_types.h"

#include <string.h>
extern void** d2_ZOrderStack;
extern int d2_MaxAllocatedElementId;
extern int tp_d2_SelectedControl;

void d2_ReleaseSurface(void* surf);
void d2_AddDirtyRect(int x, int y, int w, int h, char* owner);

#include "Develop/Units/d2.v1/d2_gui.h"
/* Releases one entity slot: runs the state-specific teardown, detaches it from
 * its window list and panel, then clears the slot record. */
/* ADDRESS: GOLDTL 0x0046b2b0 */
/* ADDRESS: GOLDDETL 0x0045e930 */
void d2_DestroyElement(int id)
{
	char* e;
	char* list;
	UI_FIELD* f;
	int n;
	int i;
	int state;

	e = (char*) &((D2_CONTROL_TL*) d2_Controls)[id];
	if ((*(D2_CONTROL_TL*) e).value_004 == 0) {
		return;
	}
	state = (*(D2_CONTROL_TL*) e).kind;
	switch (state) {
	case 0x43:
		if ((*(D2_CONTROL_TL*) e).value_088 != 0) {
			m_FreeTracked((void*) (*(D2_CONTROL_TL*) e).value_088);
		}
		break;
	case 4:
		d2_ClearAnimationSlot((*(D2_CONTROL_TL*) e).value_088);
		break;
	case 0x40:
		d2_DestroyWindow((*(D2_CONTROL_TL*) e).value_088);
		break;
	case 0x41:
		n = (*(D2_CONTROL_TL*) e).value_088;
		if ((UI_FIELD*) tp_d2_SelectedControl == &d2_UiFields[n]) {
			tp_d2_SelectedControl = 0;
		}
		f = &d2_UiFields[n];
		if (f->def != -1) {
			d2_SubRefcount(f->def);
		}
		memset(f, 0, sizeof(UI_FIELD));
		break;
	case 9:
		list = *(char**) (&(*(D2_CONTROL_TL*) e).parent);
		if (list != 0) {
			*(int*) (list + 0x3c4) = 0;
		}
		break;
	case 0x47:
		if ((*(D2_CONTROL_TL*) e).payload.fields.value_08c != 0) {
			d2_ReleaseSurface((void*) (*(D2_CONTROL_TL*) e).payload.fields.value_08c);
		}
		break;
	default:
		break;
	}
	if ((*(D2_CONTROL_TL*) e).kind < d2_CONTROL_WINDOW) {
		d2_SubRefcount((*(D2_CONTROL_TL*) e).value_008);
	}
	list = *(char**) (&(*(D2_CONTROL_TL*) e).parent);
	if (list != 0) {
		n = *(int*) (list + 0x2c);
		i = 0;
		while (i < n && *(int*) (*(int*) (list + 0x28) + i++ * 4) != id) {
		}
		i--;
		if (i != n) {
			memmove((char*) *(int*) (list + 0x28) + i * 4, (char*) *(int*) (list + 0x28) + i * 4 + 4, (n - i) * 4);
		}
		(*(int*) (list + 0x2c))--;
	}
	list = *(char**) (&(*(D2_CONTROL_TL*) e).value_050);
	if (list != 0 && *(int*) (list + 0x198) != 0) {
		d2_AddDirtyRect(
			(*(D2_CONTROL_TL*) e).x,
			(*(D2_CONTROL_TL*) e).y,
			(*(D2_CONTROL_TL*) e).width,
			(*(D2_CONTROL_TL*) e).height,
			list
		);
	}
	for (i = 0; i < d2_ELEMENT_CAPACITY - 1; i++) {
		if (d2_ZOrderStack[i] == (void*) e) {
			if (i == d2_ELEMENT_CAPACITY - 1) {
				d2_ZOrderStack[d2_ELEMENT_CAPACITY - 1] = 0;
			}
			else {
				memmove(&d2_ZOrderStack[i], &d2_ZOrderStack[i + 1], (d2_ELEMENT_CAPACITY - 2 - i) * 4);
			}
			break;
		}
	}
	if (id == d2_MaxAllocatedElementId) {
		d2_MaxAllocatedElementId = id - 1;
	}
	memset((char*) &((D2_CONTROL_TL*) d2_Controls)[id], 0, 0x2f4);
	*(int*) ((char*) &((D2_CONTROL_TL*) d2_Controls)[id]) = id;
}
#endif

/* --- d2_ClearScreen.c --- */
#ifdef REBREW_GOLD
int d2_LockSurface(void* surface);
void d2_ClearSurface(void* surface);
int d2_UnlockSurface(void* obj);
void d2_DrawAllSprites(void);

/* ADDRESS: GOLD 0x0046e980 */
/* ADDRESS: GOLDDE 0x0046e990 */
void d2_ClearScreen(void)
{
	int surface_locked;

	surface_locked = d2_LockSurface((char*) d2_ScreenSurface);
	if (surface_locked != 0) {
		d2_ClearSurface((char*) d2_ScreenSurface);
		d2_UnlockSurface((char*) d2_ScreenSurface);
	}
	d2_DrawAllSprites();
	dd_PresentDrawingBuffer();
	surface_locked = d2_LockSurface((char*) d2_ScreenSurface);
	if (surface_locked != 0) {
		d2_ClearSurface((char*) d2_ScreenSurface);
		d2_UnlockSurface((char*) d2_ScreenSurface);
	}
	d2_ClearSurface(d2_GoldUiDrawingSurface);
}
#else
extern void* d3_Direct3DDevice8;

typedef void(__stdcall* D2_CLEAR_SCREEN_FN)(void*, int, int, int, int, float, int);

/* ADDRESS: GOLDDETL 0x0045eb70 */
void d2_ClearScreen(void)
{
	void* obj;

	obj = *(void**) &d3_Direct3DDevice8;
	((D2_CLEAR_SCREEN_FN) ((int*) *(int*) obj)[0x90 / 4])(obj, 0, 0, 1, 0, 1.0f, 0);
	if (d2_BackdropSurface != 0) {
		d2_ClearBackdropResource();
	}
}
#endif

/* --- d2_MeasureTextWidth.c --- */

/* Entry of a character in a font bank: offsets of the overlap with the character before and of the width. */
#ifdef REBREW_GOLD
#define GLYPH_ENTRY(bank, character) ((char*) d2_GetResourceBankEntry((void*) (bank), character))
#define GLYPH_OVERLAP 0x16
#define GLYPH_WIDTH 0x1a
void* d2_GetResourceBankEntry(void* bank, unsigned short character);
#else
#define GLYPH_ENTRY(bank, character) ((char*) d2_GetBankEntry(bank, character))
#define GLYPH_OVERLAP 0x11
#define GLYPH_WIDTH 0x15
#endif

extern int d2_DefaultFontSpacing;

/* ADDRESS: GOLD 0x0046ea00 */
/* ADDRESS: GOLDTL 0x0046b520 */
/* ADDRESS: GOLDDETL 0x0045eba0 */
/* ADDRESS: GOLDDE 0x0046ea10 */
int d2_MeasureTextWidth(char* text, int font)
{
	int length;
	int width;
	int i;
	char character;
	void* bank;
	char* glyph;

	width = 0;
	length = strlen(text);
	bank = d2_GetResourceData(font);
	for (i = 0; i < length; i++) {
		character = text[i];
		if (character != '~') {
			glyph = GLYPH_ENTRY(bank, (unsigned char) character);
			if (i != 0 && text[i - 1] != ' ') {
				width -= *(unsigned short*) (glyph + GLYPH_OVERLAP);
			}
			if (character != ' ') {
				width += *(unsigned short*) (glyph + GLYPH_WIDTH) + d2_DefaultFontSpacing;
			}
			else {
				width += *(unsigned short*) (glyph + GLYPH_WIDTH) + d2_DefaultFontSpaceWidth + d2_DefaultFontSpacing;
			}
		}
	}
	return d2_DefaultFontSpacing + width;
}

/* --- d2_RenderMarkupLine.c --- */

#define MARKUP_TOKEN_COLOR_ENABLED 0x40
#define MARKUP_WINDOW_ALIGN_RIGHT 0x40
#define MARKUP_WINDOW_JUSTIFY 0x80
#define MARKUP_WINDOW_ALIGN_CENTER 0x100

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"
typedef D2_CONTROL_GOLD D2_MARKUP_TILE;
typedef struct {
	char pad0[0xc];
	int flags;
	char pad10[8];
	int* children;
	short count;
} D2_67_D2_MARKUP_WINDOW;
#else
/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x10];
	int x;
	int y;
	int width;
	int height;
	char pad20[0x58];
	int skip_draw;
	char pad7c[0x2f4 - 0x7c];
} D2_MARKUP_TILE;
#endif

/* SIZE 0x10c */
typedef struct {
	char text[0x100];
	unsigned char red;
	unsigned char green;
	unsigned char blue;
	char pad103;
	unsigned char color_flags;
	char pad105[3];
#if defined(REBREW_GOLD)
	short x_position;
	short pad10a;
#else
	int x_position;
#endif
} D2_67_D2_MARKUP_TOKEN;

/* SIZE 0x3cc */

#pragma pack(push, 1)
typedef struct {
#if defined(REBREW_GOLD)
	char pad0[0x16];
#else
	char pad0[0x11];
#endif
	unsigned short width;
	char pad13[2];
	unsigned short advance;
} D2_MARKUP_GLYPH;
#pragma pack(pop)

#if defined(REBREW_GOLD)
void* d2_GetResourceBankEntry(void*, unsigned short);
void d2_SetTextColor(unsigned char, unsigned char, unsigned char);
int d2_DrawSpriteFromSet(int, int, int, void*, int);
int shp_ShowShapeFromBankWithMode(int, int, int, void*, unsigned char);
int d2_DrawShapeFrameHighlighted(int, int, int, char*, unsigned char);
typedef int (*D2_MARKUP_DRAW)(int, int, int, void*, unsigned char);

#define MARKUP_WINDOW(n) ((D2_67_D2_MARKUP_WINDOW*) (((int) d2_Windows) + (n) * 0x3c4))
#define MARKUP_FLAGS(w) ((w)->flags)
#define MARKUP_TILES ((D2_MARKUP_TILE*) d2_Controls)
#define MARKUP_SKIP(t) (*(int*) ((char*) (t) + 0x68))
#define MARKUP_X(t) ((t)->x)
#define MARKUP_Y(t) ((t)->y)
#define MARKUP_WIDTH(t) ((t)->width)
#define MARKUP_HEIGHT(t) ((t)->height)
#define MARKUP_LENGTH(text) strlen(text)
#define MARKUP_COUNT d2_MarkupRunCount
#define MARKUP_TOKEN(i) (&((D2_67_D2_MARKUP_TOKEN*) d2_MarkupTokens)[i])
#define MARKUP_TOKEN_X_POSITION(i) (MARKUP_TOKEN(i)->x_position)
#define MARKUP_GAP (d2_DefaultFontSpaceWidth)
#define MARKUP_SPACING d2_DefaultFontSpacing
#undef MARKUP_FONT_HEIGHT
#define MARKUP_FONT_HEIGHT d2_FontHeight
#define MARKUP_SKIP_DRAW (d2_SuppressTextOutput)
#define MARKUP_FONT_BANK d2_CurrentFontBank
#define MARKUP_GLYPH(bank, index) ((D2_MARKUP_GLYPH*) d2_GetResourceBankEntry((void*) (bank), (index)))
#define MARKUP_DRAW_PLAIN ((int (*)(int, int, int, void*, unsigned char)) d2_DrawSpriteFromSet)
#define MARKUP_DRAW_COLORED shp_ShowShapeFromBankWithMode
#define MARKUP_DRAW_HIGHLIGHT ((int (*)(int, int, int, void*, unsigned char)) d2_DrawSpriteFromSet)
#else
typedef D2_WIN D2_67_D2_MARKUP_WINDOW;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_DefaultFontSpacing;
extern int d2_SuppressTextOutput;
#include "Develop/Units/d2.v1/d2_window_view.h"

extern int d2_HeadlineGoldBigResourceId;

void d2_SetTextColor(unsigned char, unsigned char, unsigned char);
char* d2_SelectFont(int);
void* d2_GetBankEntry(char* font, int c);
int d2_DrawBankSpriteColored(int, int, int, void*, int);

#define ADDR_10119E0 ((int) d2_MarkupTokens)
#define ADDR_1011AE8 ((int) d2_MarkupTokens + 0x108)
typedef int (*D2_MARKUP_DRAW)(int, int, int, void*, int);

#define MARKUP_WINDOW(n) ((D2_67_D2_MARKUP_WINDOW*) &d2_Windows[n])
#define MARKUP_FLAGS(w) (*(int*) &(w)->pad14[0])
#define MARKUP_TILES ((D2_MARKUP_TILE*) d2_Controls)
#define MARKUP_SKIP(t) ((t)->skip_draw)
#define MARKUP_X(t) ((t)->x)
#define MARKUP_Y(t) ((t)->y)
#define MARKUP_WIDTH(t) ((t)->width)
#define MARKUP_HEIGHT(t) ((t)->height)
#define MARKUP_LENGTH(text) ((int) strlen(text))
#define MARKUP_COUNT d2_MarkupRunCount
#define MARKUP_TOKEN(i) ((D2_67_D2_MARKUP_TOKEN*) (ADDR_10119E0 + (i) * 0x10c))
#define MARKUP_TOKEN_X_POSITION(i) (*(int*) (ADDR_1011AE8 + (i) * 0x10c))
#define MARKUP_GAP d2_DefaultFontSpaceWidth
#define MARKUP_SPACING d2_DefaultFontSpacing
#undef MARKUP_FONT_HEIGHT
#define MARKUP_FONT_HEIGHT d2_FontHeight
#define MARKUP_SKIP_DRAW d2_SuppressTextOutput
#define MARKUP_FONT_BANK d2_CurrentFontBank
#define MARKUP_GLYPH(bank, index) ((D2_MARKUP_GLYPH*) d2_GetBankEntry((bank), (index)))
#define MARKUP_DRAW_PLAIN d2_DrawSpriteFromSet
#define MARKUP_DRAW_COLORED d2_DrawBankSpriteColored
#define MARKUP_DRAW_HIGHLIGHT d2_DrawHighlightSprite
#endif

/* ADDRESS: GOLD 0x0046eac0 */
/* ADDRESS: GOLDTL 0x0046b5f0 */
/* ADDRESS: GOLDDETL 0x0045ec70 */
/* ADDRESS: GOLDDE 0x0046ead0 */
void d2_RenderMarkupLine(int unused, int y, int surf, int win, char flag, int newflags, int xstart, int xlimit)
{
	D2_67_D2_MARKUP_WINDOW* w;
	D2_MARKUP_TILE* tile;
	D2_MARKUP_GLYPH* glyph;
	char* tex;
	int savedFlags;
#if !defined(REBREW_GOLD)
	int back;
#endif
	int n;
	int i;
	int j;
	int base;
	int step;
	int rem;
	int special;
	int hflag;
	int cnt;
	D2_MARKUP_DRAW draw;
	int x;
	int sum;
	char lastc;
	int lim;
	int tval;
	int right;

	w = MARKUP_WINDOW(win);
	rem = 0;
	sum = 0;
	step = d2_DefaultFontSpaceWidth;
	hflag = 0;
#if !defined(REBREW_GOLD)
	back = -1;
#endif
	savedFlags = MARKUP_FLAGS(w);
	special = -1;
	if (newflags != 0) {
		MARKUP_FLAGS(w) = newflags;
	}
	if (MARKUP_SKIP_DRAW == 1) {
		goto out;
	}
	for (i = 0; i < MARKUP_COUNT; i++) {
		sum += MARKUP_TOKEN(i)->x_position;
	}
	if (MARKUP_FLAGS(w) & 8) {
		base = 1;
	}
	else {
		base = 0;
	}
#if !defined(REBREW_GOLD)
	if (MARKUP_FLAGS(w) & 0x20) {
		base += 2;
	}
#endif
	for (; base < w->count; base++) {
		tile = &MARKUP_TILES[w->children[base]];
		if (MARKUP_SKIP(tile) == 0 && y + MARKUP_FONT_HEIGHT > MARKUP_Y(tile) &&
			y < MARKUP_Y(tile) + MARKUP_HEIGHT(tile) && newflags != 0x40) {
			sum += 6 + MARKUP_WIDTH(tile) + MARKUP_SPACING;
		}
	}
	x = xstart;
	if ((MARKUP_FLAGS(w) & 0x80) && MARKUP_COUNT > 1 && flag == 0) {
		n = (xlimit - sum) - xstart;
		cnt = MARKUP_COUNT - 1;
		rem = n % cnt;
		step = n / cnt;
	}
	else if (MARKUP_FLAGS(w) & MARKUP_WINDOW_ALIGN_RIGHT) {
		x = (xlimit - (MARKUP_COUNT - 1) * step) - sum;
	}
	else if (MARKUP_FLAGS(w) & MARKUP_WINDOW_ALIGN_CENTER) {
		x = xstart + (((xlimit - (MARKUP_COUNT - 1) * step) - sum) - xstart) / 2;
	}
	for (i = 0; i < MARKUP_COUNT; i++) {
		if (MARKUP_FLAGS(w) & 8) {
			base = 1;
		}
		else {
			base = 0;
		}
#if !defined(REBREW_GOLD)
		if (MARKUP_FLAGS(w) & 0x20) {
			base += 2;
		}
#endif
		flag = 0;
		special = -1;
		if (MARKUP_TOKEN(i)->text[0] == '$') {
			switch (MARKUP_TOKEN(i)->text[1]) {
			case 'T':
				x = MARKUP_TOKEN(i)->x_position;
				flag = 1;
				break;
			case 'H':
				hflag = 1;
				/* fall through */
			case 'M':
				flag = 1;
				break;
			case '[': /* NOLINT(bugprone-branch-clone) */
#if defined(REBREW_GOLD)
				tex = MARKUP_FONT_BANK;
				special = 0;
#else
				tex =
					(char*) d2_GetResourceData(d2_HeadlineGoldBigResourceId + (d2_CurrentFont - d2_DefaultFontId) * 2);
				special = 0;
#endif
				break;
			case ']':
#if defined(REBREW_GOLD)
				tex = MARKUP_FONT_BANK;
				special = 0;
#else
				tex =
					(char*) d2_GetResourceData(d2_HeadlineGoldBigResourceId + (d2_CurrentFont - d2_DefaultFontId) * 2);
				special = 1;
#endif
				break;
			}
		}
		if (MARKUP_TOKEN(i)->color_flags & MARKUP_TOKEN_COLOR_ENABLED) {
			d2_SetTextColor(MARKUP_TOKEN(i)->red, MARKUP_TOKEN(i)->green, MARKUP_TOKEN(i)->blue);
			draw = MARKUP_DRAW_COLORED;
#if !defined(REBREW_GOLD)
			back = d2_CurrentFont;
			if (d2_CurrentFont == 0x55) {
				d2_SelectFont(0x53);
			}
			else if (d2_CurrentFont == 0x56) {
				d2_SelectFont(0x54);
			}
#endif
		}
		else {
			draw = (D2_MARKUP_DRAW) MARKUP_DRAW_PLAIN;
		}
		if (flag == 0) {
			for (; base < w->count; base++) {
				tile = &MARKUP_TILES[w->children[base]];
				if (MARKUP_SKIP(tile) == 0) {
					tval = MARKUP_TOKEN(i)->x_position;
					lim = MARKUP_X(tile);
					do {
						if (tval + x <= lim) {
							break;
						}
						right = MARKUP_X(tile) + MARKUP_WIDTH(tile) + 6;
						if (x >= right) {
							break;
						}
						if (MARKUP_FONT_HEIGHT + y <= MARKUP_Y(tile)) {
							break;
						}
						if (y >= MARKUP_Y(tile) + MARKUP_HEIGHT(tile)) {
							break;
						}
						if (newflags == 0x40) {
							break;
						}
						x = right;
					} while (1);
				}
			}
			if (special != -1) {
				glyph = MARKUP_GLYPH(tex, special);
				if (MARKUP_DRAW_PLAIN(x, y, surf, tex, special)) {
					x += glyph->advance + MARKUP_SPACING;
				}
			}
			else {
				if (hflag != 0) {
					for (j = 0; j < MARKUP_LENGTH(MARKUP_TOKEN(i)->text); j++) {
						lastc = MARKUP_TOKEN(i)->text[j];
						if (lastc != '~') {
							glyph = MARKUP_GLYPH(MARKUP_FONT_BANK, (unsigned char) lastc);
							if (j != 0) {
								x -= glyph->width;
							}
							if (MARKUP_DRAW_HIGHLIGHT(x, y, surf, MARKUP_FONT_BANK, (unsigned char) lastc)) {
#if defined(REBREW_GOLD)
								d2_DrawShapeFrameHighlighted(x, y, surf, MARKUP_FONT_BANK, lastc);
#endif
								x += glyph->advance + MARKUP_SPACING;
							}
						}
						if (x > xlimit) {
							break;
						}
					}
				}
				else {
					for (j = 0; j < MARKUP_LENGTH(MARKUP_TOKEN(i)->text); j++) {
						lastc = MARKUP_TOKEN(i)->text[j];
						if (lastc != '~') {
							glyph = MARKUP_GLYPH(MARKUP_FONT_BANK, (unsigned char) lastc);
							if (j != 0) {
								x -= glyph->width;
							}
							if (draw(x, y, surf, MARKUP_FONT_BANK, (unsigned char) lastc)) {
								x += glyph->advance + MARKUP_SPACING;
#if !defined(REBREW_GOLD)
								d2_DrawDepthIndex--;
#endif
							}
						}
						if (x > xlimit) {
							break;
						}
					}
				}
				hflag = 0;
			}
		}
		if (lastc != '~' && flag == 0) {
			x += step;
			if (rem != 0) {
				x++;
				rem--;
			}
		}
#if !defined(REBREW_GOLD)
		if ((MARKUP_TOKEN(i)->color_flags & MARKUP_TOKEN_COLOR_ENABLED) && d2_CurrentFont != back) {
			d2_SelectFont(back);
		}
#endif
	}
	MARKUP_COUNT = 0;
out:
	MARKUP_FLAGS(w) = savedFlags;
}

/* --- d2_DrawDefaultFontText.c --- */

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* d2_CurrentFontBank;
extern int d2_DefaultFontSpacing;
extern int d2_DefaultFontSpaceWidth;

void* d2_GetResourceBankEntry(void* obj, unsigned short idx);
int d2_DrawSpriteFromSet(int x, int y, int surf, void* font, int c);

#define D2_DRAW_DIMMED shp_ShowShapeFromBankMode2
#define DEFAULT_FONT_BANK d2_CurrentFontBank
#define DEFAULT_FONT_DATA ((char*) d2_GetResourceData(d2_FindResourceByName("_FONT")))
#define DEFAULT_FONT_HEIGHT d2_FontHeight
#define DEFAULT_FONT_GLYPH(c) ((char*) d2_GetResourceBankEntry((void*) DEFAULT_FONT_BANK, (c)))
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
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
extern int d2_LastTextWidth;

int d2_FindResourceByName(const char* name);
void* d2_GetResourceData(int id);
void* d2_GetBankEntry(char* font, int c);

#define DEFAULT_FONT_BANK d2_CurrentFontBank
#define DEFAULT_FONT_DATA d2_GetResourceData(d2_FindResourceByName("_FONT"))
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
/* ADDRESS: GOLDDE 0x0046f000 */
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
				((int (*)(int, int, int, void*, unsigned char)) d2_DrawSpriteFromSet)(x, y, surf, DEFAULT_FONT_BANK, c);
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

/* --- d2_SetTextColor.c --- */

/* ADDRESS: GOLD 0x0046f170 */
/* ADDRESS: GOLDTL 0x0046bd00 */
/* ADDRESS: GOLDDETL 0x0045f380 */
/* ADDRESS: GOLDDE 0x0046f180 */
void d2_SetTextColor(unsigned char r, unsigned char g, unsigned char b)
{
	d2_SetActiveTextColor(r, g, b);
}

/* --- d2_DrawWordWrappedText.c --- */

extern int d2_LastTextWidth;
extern int d2_LastTextHeight;
extern int d2_LastTextMinX;
extern int d2_LastTextMinY;

void* d2_GetBankEntry(char* font, int c);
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
void* d2_GetResourceBankEntry(void* bank, unsigned short c);
char d3_DrawRotatedTextureQuad(char* texture, int x, int y, int a4, float sx, float sy, float alpha);
void shp_ShowShapeFromBankMode2(int x, int y, int surface, void* bank, unsigned char c);
int shp_ShowShapeFromBankWithMode(int x, int y, int surface, void* bank, unsigned char c);
int d2_UnlockSurface(void* surface);
int d2_LockSurface(void* surface);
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
int d2_DrawWordWrappedText(int x, int y, int width, int height, int surface, void* text_address, int flags)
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
			d2_UnlockSurface((void*) surface);
			d3_DrawRotatedTextureQuad(
				d2_BlackTexture,
				bg_width + bg_x / 2,
				bg_y + bg_height / 2,
				0,
				bg_x / (float) *(unsigned int*) (d2_BlackTexture + 0x74),
				bg_height / (float) *(unsigned int*) (d2_BlackTexture + 0x74),
				0.7f
			);
			d2_LockSurface((void*) surface);
#else
			d2_DrawTexturedQuad(bg_width, bg_y, bg_x, bg_height, *(int*) (d2_BlackTexture + 0x50), 0.7f);
#endif
		}
		d2_LastTextWidth = bg_x;
		d2_LastTextHeight = bg_height;
	}
	offset = 0;
	word_count = 0;
	draw = (int (*)(int, int, int, void*, WRAP_FRAME)) WRAP_DRAW_COLORED;
	if (!(flags & 0x40)) {
		draw = (int (*)(int, int, int, void*, WRAP_FRAME)) WRAP_DRAW_PLAIN;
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

/* --- d2_UpdateWindowScroll.c --- */

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
extern GOLD_GUI_WINDOW d2_Windows[];

typedef GOLD_GUI_WINDOW D2_SCROLL_STEP_WIN;
typedef D2_CONTROL_GOLD D2_SCROLL_STEP_ENT;

int d2_GetControlValue(int slot);
void d2_SetSlotVisibility(int id, int flag);
void d2_PositionControl(short x, short y, int id);

#define SCROLL_WINDOW(win) (&((D2_SCROLL_STEP_WIN*) d2_Windows)[win])
#define SCROLL_ELEMENTS ((D2_SCROLL_STEP_ENT*) d2_Controls)
#define SCROLL_X(w) ((w)->scroll)
#define SCROLL_PREVIOUS_X(w) (*(int*) ((char*) (w) + 0x24c))
#define SCROLL_VX(w) (*(int*) ((char*) (w) + 0x250))
#define SCROLL_VY(w) (*(int*) ((char*) (w) + 0x254))
#define SCROLL_Y(w) (*(int*) ((char*) (w) + 0x258))
#define SCROLL_PREVIOUS_Y(w) (*(int*) ((char*) (w) + 0x25c))
/* Native Gold reads the step byte at +0x260, before the header's +0x264 field. */
#define SCROLL_STEP(w) ((unsigned char) (w)->scroll_state[0x14])
#define SCROLL_FLAGS(w) (*(int*) ((char*) (w) + 0xc))
#define SCROLL_SLOT(w, i) ((w)->list[i])
#define SCROLL_MOVE d2_PositionControl
#define SCROLL_KIND(e) ((e)->kind)
#define SCROLL_ANIM(e) ((e)->value_078)
#else
typedef struct {
	char pad0[0x14];
	int type; /* 0x14 */
	char pad18[0x28 - 0x18];
	int* ids;  /* 0x28 */
	int count; /* 0x2c */
	char pad30[0x254 - 0x30];
	int limit;          /* 0x254 */
	int x;              /* 0x258 */
	int prevx;          /* 0x25c */
	int vx;             /* 0x260 */
	int vy;             /* 0x264 */
	int y;              /* 0x268 */
	int prevy;          /* 0x26c */
	unsigned char step; /* 0x270 */
	char pad271[0x3cc - 0x271];
} D2_SCROLL_STEP_WIN;

typedef struct {
	char pad0[0x10];
	int x; /* 0x10 */
	int y; /* 0x14 */
	char pad18[0x20 - 0x18];
	int kind; /* 0x20 */
	char pad24[0x88 - 0x24];
	int anim; /* 0x88 */
	char pad8c[0x2f4 - 0x8c];
} D2_SCROLL_STEP_ENT;

#include "Develop/client_types.h"

void d2_PositionControl(D2_COORD x, D2_COORD y, int slot);

#define SCROLL_WINDOW(win) (&((D2_SCROLL_STEP_WIN*) d2_Windows)[win])
#define SCROLL_ELEMENTS ((D2_SCROLL_STEP_ENT*) d2_Controls)
#define SCROLL_X(w) ((w)->x)
#define SCROLL_PREVIOUS_X(w) ((w)->prevx)
#define SCROLL_VX(w) ((w)->vx)
#define SCROLL_VY(w) ((w)->vy)
#define SCROLL_Y(w) ((w)->y)
#define SCROLL_PREVIOUS_Y(w) ((w)->prevy)
#define SCROLL_STEP(w) ((w)->step)
#define SCROLL_FLAGS(w) ((w)->type)
#define SCROLL_SLOT(w, i) ((w)->ids[i])
#define SCROLL_MOVE d2_PositionControl
#define SCROLL_KIND(e) ((e)->kind)
#define SCROLL_ANIM(e) ((e)->anim)
#endif
/* ADDRESS: GOLD 0x0046f830 */
/* ADDRESS: GOLDTL 0x0046c310 */
/* ADDRESS: GOLDDETL 0x0045f990 */
/* ADDRESS: GOLDDE 0x0046f840 */
void d2_UpdateWindowScroll(int win)
{
	D2_SCROLL_STEP_WIN* w;
	D2_SCROLL_STEP_ENT* ent;
	int v;
#if defined(REBREW_GOLD)
	int pos;
	D2_SCROLL_STEP_ENT* ctl;
#endif
	int slot;
	int i;

	w = SCROLL_WINDOW(win);
	v = SCROLL_VX(w);
	if (v < 0) {
		SCROLL_X(w) -= SCROLL_STEP(w);
		v = SCROLL_VX(w) += SCROLL_STEP(w);
		if (v > 0) {
			SCROLL_X(w) += SCROLL_VX(w);
			SCROLL_VX(w) = 0;
		}
		if (SCROLL_X(w) >= 0) {
			goto y_axis;
		}
		SCROLL_X(w) = 0;
	}
	else {
		if (v <= 0) {
			goto y_axis;
		}
		SCROLL_X(w) += SCROLL_STEP(w);
		v = SCROLL_VX(w) -= SCROLL_STEP(w);
		if (v < 0) {
			SCROLL_X(w) += SCROLL_VX(w);
			SCROLL_VX(w) = 0;
		}
		if (SCROLL_X(w) <= w->limit) {
			goto y_axis;
		}
		SCROLL_X(w) = w->limit;
	}
	SCROLL_VX(w) = 0;
y_axis:
	v = SCROLL_VY(w);
	if (v < 0) {
		SCROLL_Y(w) -= SCROLL_STEP(w);
		v = SCROLL_VY(w) += SCROLL_STEP(w);
		if (v > 0) {
			SCROLL_Y(w) += SCROLL_VY(w);
			SCROLL_VY(w) = 0;
		}
	}
	else if (v > 0) {
		SCROLL_Y(w) = SCROLL_Y(w) + SCROLL_STEP(w);
		SCROLL_VY(w) = v - SCROLL_STEP(w);
	}
#if defined(REBREW_GOLD)
	if (w->control[0] != -1) {
		pos = d2_GetControlValue(w->control[0]);
		slot = w->control[0];
		ctl = SCROLL_ELEMENTS;
		if (*((unsigned char*) &ctl[slot] + 0x88) & 1) {
			SCROLL_X(w) = (float) (w->limit - w->height) * (100 - pos) * 0.01f;
		}
		if (w->limit < w->height) {
			d2_SetSlotVisibility(slot, 0);
		}
		else if (ctl[w->id].value_038 == 0) {
			d2_SetSlotVisibility(slot, 1);
		}
		SCROLL_X(w) = SCROLL_X(w) < 0 ? 0 : SCROLL_X(w);
	}
#endif
	if (SCROLL_X(w) != SCROLL_PREVIOUS_X(w) || SCROLL_Y(w) != SCROLL_PREVIOUS_Y(w)) {
		if (SCROLL_FLAGS(w) & 8) {
			i = 1;
		}
		else {
			i = 0;
		}
		if (SCROLL_FLAGS(w) & 0x20) {
			i += 2;
		}
		while (i < w->count) {
			slot = SCROLL_SLOT(w, i);
			ent = &SCROLL_ELEMENTS[slot];
			SCROLL_MOVE(
				(ent->x - SCROLL_Y(w)) + SCROLL_PREVIOUS_Y(w),
				(ent->y - SCROLL_X(w)) + SCROLL_PREVIOUS_X(w),
				slot
			);
			if (SCROLL_KIND(ent) == 0x11) {
				SCROLL_ANIM(ent) = 2;
			}
			i++;
		}
	}
	SCROLL_PREVIOUS_X(w) = SCROLL_X(w);
	SCROLL_PREVIOUS_Y(w) = SCROLL_Y(w);
}

/* --- d2_NormalizeWindowButtonWidths.c --- */
#if !defined(REBREW_GOLD)
typedef struct D2_72_Win {
	char pad0[0x28];
	int* children;
	int count;
	char pad30[0x3cc - 0x30];
} D2_72_Win;
/* SIZE 0x3cc */

typedef struct D2_72_Slot {
	char pad0[0x18];
	int w;
	char pad1c[0x20 - 0x1c];
	int type;
	char pad24[0x6c - 0x24];
	int visible;
	char pad70[0x2f4 - 0x70];
} D2_72_Slot;
/* SIZE 0x2f4 */

void d2_SetElementWidth(int slot, int w);
/* ADDRESS: GOLDTL 0x0046c4e0 */
/* ADDRESS: GOLDDETL 0x0045fb60 */
void d2_NormalizeWindowButtonWidths(int win)
{
	D2_72_Win* w;
	int maxw;
	int i;

	w = &((D2_72_Win*) d2_Windows)[win];
	maxw = 0;
	for (i = 0; i < w->count; i++) {
		if (((D2_CONTROL_TL*) d2_Controls)[w->children[i]].kind == d2_CONTROL_TEXT_BUTTON &&
			((D2_CONTROL_TL*) d2_Controls)[w->children[i]].width > maxw) {
			maxw = ((D2_CONTROL_TL*) d2_Controls)[w->children[i]].width;
		}
	}
	maxw += 8;
	if (maxw < 0x80) {
		maxw = 0x80;
	}
	for (i = 0; i < w->count; i++) {
		if (((D2_CONTROL_TL*) d2_Controls)[w->children[i]].kind == d2_CONTROL_TEXT_BUTTON) {
			((D2_CONTROL_TL*) d2_Controls)[w->children[i]].value_06c = 1;
			d2_SetElementWidth(w->children[i], maxw);
		}
	}
}
#endif

/* Lays out a window's text: expands the '%' and '$' markup, wraps the words into the run buffer and draws each
 * line. The block fills are inline assembly because no MSVC 6 memset spelling emits their sequence
 * (docs/handwritten-asm.md). */
#undef MARKUP_FONT_HEIGHT
#if defined(REBREW_GOLD)
#define MARKUP_FONT_HEIGHT(bank) (*(unsigned short*) ((bank) + 0x2e))
#else
#define MARKUP_FONT_HEIGHT(bank) (*(unsigned short*) ((bank) + 8))
#endif
#if !defined(REBREW_GOLD)
#pragma optimize("y", off)
#endif
/* ADDRESS: GOLDTL 0x0046c5a0 */
/* ADDRESS: GOLDDETL 0x0045fc20 */
/* ADDRESS: GOLDDE 0x0046fba0 */
void d2_RenderMarkupText(int surface, int window)
{
	D2_2_D2_MARKUP_WINDOW* win;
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
			case '[': /* NOLINT(bugprone-branch-clone) */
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
			case '$': /* NOLINT(bugprone-branch-clone) */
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
			D2_2_D2_MARKUP_WINDOW* parent;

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
#if !defined(REBREW_GOLD)
#pragma optimize("y", on)
#endif

#if !defined(REBREW_GOLD)
/* --- d2_DrawWindowBackground.c --- */
#if !defined(REBREW_GOLD)

typedef struct {
	char pad0[0x50];
	int color;
} D2_BG_PALETTE;

typedef struct {
	char pad0[0x50];
	short w;
	short h;
} D2_BG_TEX_DEF;
/* SIZE 0x54 */

/* SIZE 0x3cc */
typedef struct {
	int pad0;
	int x;
	int y;
	int w;
	int h;
	int flags;
	char pad18[0x38 - 0x18];
	D2_SURFACE* surf;
	char pad3c[0x258 - 0x3c];
	int sy;
	char pad25c[0x268 - 0x25c];
	int sx;
	char pad26c[0x398 - 0x26c];
	int tex;
	char pad39c[4];
	D2_BG_PALETTE* pal;
	float alpha;
	int ml;
	int mt;
	int mr;
	int mb;
	char pad3b8[0x3c8 - 0x3b8];
	int img;
} D2_BG_WINDOW;

void* d2_QueueTexturedQuad(int x, int y, int w, int h, int texture, void* r);
void d2_DrawTexturedQuad(int x, int y, int w, int h, int color, float alpha);
void d2_DrawSprite(int x, int y, int unused, int img);
void* d2_GetResourceData(int id);
int d2_DrawSpriteFromSet(int x, int y, int surf, void* tex, int c);
void d2_DrawSurfaceQuad(int x, int y, int w, int h, int bits, float alpha);

/* ADDRESS: GOLDTL 0x0046dd60 */
/* ADDRESS: GOLDDETL 0x004613e0 */
void d2_DrawWindowBackground(D2_BG_WINDOW* w, int dst)
{
	void* p;
	D2_BG_TEX_DEF* d;
	int tex;
	int x0;
	int y0;
	int cw;
	int ch;
	int clipLeft;
	int clipTop;
	int clipRight;
	int clipBottom;
	int oy;
	int i;
	int rows;

	if (w->flags & 0x400) {
		p = d2_QueueTexturedQuad(w->x, w->y, w->w, w->h, (int) d2_WhiteSurface->surface, 0);
		if (p != 0) {
			d2_SetQuadVertexColor(p, 0, 0, 0);
		}
	}
	x0 = w->ml + w->x;
	y0 = w->mt + w->y;
	cw = w->w - w->mr - w->ml;
	ch = w->h - w->mb - w->mt;
	if (w->flags & 1) {
		d2_DrawTexturedQuad(x0, y0, cw, ch, ((D2_BG_PALETTE*) d2_BlackTexture)->color, w->alpha);
	}
	else if (w->pal != 0) {
		d2_DrawTexturedQuad(x0, y0, cw, ch, w->pal->color, w->alpha);
	}
	else if (w->img != 0) {
		d2_DrawSprite(w->x - w->sx, w->y - w->sy, dst, w->img);
	}
	if (w->tex != -1 && (tex = (int) d2_GetResourceData(w->tex)) != 0) {
		clipLeft = d2_ClipLeft;
		clipTop = d2_ClipTop;
		clipRight = d2_ClipRight;
		clipBottom = d2_ClipBottom;
		d2_SetClipRect(w->x, w->y, w->w + w->x, w->h + w->y);
		d = &((D2_BG_TEX_DEF*) d2_FileObjTable)[w->tex];
		if (w->sy >= 0) {
			oy = w->y - w->sy % d->h;
		}
		else {
			oy = w->y - w->sy % d->h - d->h;
		}
		for (rows = 0; rows < w->h / d->h + 1.5; rows++) {
			for (i = 0; i < w->w / d->w; i++) {
				d2_DrawSpriteFromSet(w->x + d->w * i, d->h * rows + oy, dst, (void*) tex, 0);
			}
		}
		d2_SetClipRect(clipLeft, clipTop, clipRight, clipBottom);
	}
	if (w->surf != 0) {
		d2_DrawSurfaceQuad(w->x, w->y, w->surf->width, w->surf->height, (int) w->surf->surface, 1.0f);
	}
}
#endif
#endif

/* --- d2_DrawWindow.c --- */
#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/client_data.h"
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_window.h"
#define DRAW_WINDOW_AT(i) ((char*) &((GOLD_GUI_WINDOW*) d2_Windows)[i])
#else
#define DRAW_WINDOW_AT(i) ((char*) &d2_Windows[i])
#endif
extern int d2_SuppressTextOutput;
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

extern int d2_WinBorderResourceId;
extern int d2_WinBorderPergaResourceId;

void d2_RenderMarkupText(int, int);
void d2_UpdateWindowScroll(int);
void d2_RenderFormRecord(void*, int);
void d2_SetElementEnabled(int, int);
void d2_SetLabelText(int, char*);
void d2_SetClipRect(int, int, int, int);
int d2_DrawSpriteFromSet(int, int, int, void*, int);
void* d2_GetResourceData(int);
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
	void* surf;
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
			if (*(int*) ((char*) d2_Controls + id * 0x2ec + 0x18) == 0x40) {
				rec = *(int*) ((char*) d2_Controls + id * 0x2ec + 0x78);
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
		sw = DRAW_WINDOW_AT(*(int*) ((char*) d2_Controls + rec * 0x2ec + 0x1e0));
		if (rec != -1) {
			if (*(int*) (sw + 0x244) < *(int*) (sw + 0x264) + *(short*) (sw + 0xa)) {
				d2_SetElementEnabled(*(int*) (b + 0x3ac), 0);
			}
			else {
				d2_SetElementEnabled(*(int*) (b + 0x3ac), 1);
			}
			if (*(int*) (sw + 0x250) + *(int*) (sw + 0x248) + *(short*) (sw + 0xa) < *(int*) (sw + 0x244)) {
				d2_SetElementEnabled(*(int*) (b + 0x3ac), 1);
			}
			else {
				d2_SetElementEnabled(*(int*) (b + 0x3ac), 0);
			}
		}
		if (*(int*) (b + 0x3a8) != -1) {
			if (*(int*) (sw + 0x248) == 0) {
				d2_SetElementEnabled(*(int*) (b + 0x3a8), 0);
			}
			else {
				d2_SetElementEnabled(*(int*) (b + 0x3a8), 1);
			}
		}
		if (*(int*) (b + 0x3b0) != -1) {
			itoa((int) ((float) *(int*) (sw + 0x244) / (float) *(int*) (sw + 0x264) + 0.5f), buf, 10);
			d2_SetLabelText(*(int*) (b + 0x3b0), buf);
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
		if (*(int*) (b + 0x278) != d2_WinBorderResourceId && *(int*) (b + 0x278) != d2_WinBorderPergaResourceId) {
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
				d2_DrawSpriteFromSet(
					*(short*) (b + 4) + i * step + horiz,
					*(short*) (b + 6),
					destinationSurface,
					surf,
					4
				);
				d2_DrawSpriteFromSet(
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
				d2_DrawSpriteFromSet(
					*(short*) (b + 4),
					*(short*) (b + 6) + i * h + cornerHeight,
					destinationSurface,
					surf,
					6
				);
				d2_DrawSpriteFromSet(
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
				d2_DrawSpriteFromSet(*(short*) (b + 4), *(short*) (b + 6), destinationSurface, surf, 0);
			}
			d2_DrawSpriteFromSet(
				*(short*) (b + 4) + *(short*) (b + 8) - horiz,
				*(short*) (b + 6),
				destinationSurface,
				surf,
				1
			);
			d2_DrawSpriteFromSet(
				*(short*) (b + 4),
				*(short*) (b + 6) + *(short*) (b + 0xa) - cornerHeight,
				destinationSurface,
				surf,
				2
			);
			d2_DrawSpriteFromSet(
				*(short*) (b + 4) + *(short*) (b + 8) - horiz,
				*(short*) (b + 6) + *(short*) (b + 0xa) - cornerHeight,
				destinationSurface,
				surf,
				3
			);
		}
		else {
			if (*(int*) (b + 0x3bc) == -1) {
				d2_DrawSpriteFromSet(*(short*) (b + 4), *(short*) (b + 6), destinationSurface, surf, 0);
			}
			d2_DrawSpriteFromSet(
				*(short*) (b + 4) + *(short*) (b + 8) - 8,
				*(short*) (b + 6),
				destinationSurface,
				surf,
				1
			);
			d2_DrawSpriteFromSet(
				*(short*) (b + 4),
				*(short*) (b + 6) + *(short*) (b + 0xa) - 8,
				destinationSurface,
				surf,
				2
			);
			d2_DrawSpriteFromSet(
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
					d2_DrawSpriteFromSet(*(short*) (b + 4) + i * 8 + 8, *(short*) (b + 6), destinationSurface, surf, 5);
					d2_DrawSpriteFromSet(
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
					d2_DrawSpriteFromSet(
						*(short*) (b + 4),
						*(short*) (b + 6) + i * 8 + 8,
						destinationSurface,
						surf,
						0xb
					);
					d2_DrawSpriteFromSet(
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
				d2_DrawSpriteFromSet(*(short*) (b + 4) - 2, *(short*) (b + 6) - 2, destinationSurface, surf, 0x10);
				d2_DrawSpriteFromSet(
					*(short*) (b + 4) + *(short*) (b + 8) - 6,
					*(short*) (b + 6) - 2,
					destinationSurface,
					surf,
					0x10
				);
				d2_DrawSpriteFromSet(
					*(short*) (b + 4) - 2,
					*(short*) (b + 6) + *(short*) (b + 0xa) - 6,
					destinationSurface,
					surf,
					0x10
				);
				d2_DrawSpriteFromSet(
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
extern char* d2_Controls;
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

extern int d2_WinBorderResourceId;
extern int d2_WinBorderPergaResourceId;

void d2_RenderMarkupText(int, int);
void d2_UpdateWindowScroll(int);
void d2_DrawWindowBackground(D2_BG_WINDOW*, int);
void d2_SetElementEnabled(int, int);
void d2_SetLabelText(int, char*);
void d2_FlushQueuedQuads(int, int, int);
int d2_DrawSpriteFromSet(int, int, int, void*, int);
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
	void* surf;
	int cnt;
	int j;
	char buf[32];
#define CNT windowIndex
#define CNT2 windowIndex
#define IDX saved
#define VH h
#define YV (*(int*) (b + 8) + VH * IDX + cornerHeight)
#define YC (*(int*) (b + 8) - cornerHeight + *(int*) (b + 0x10))
/* NOLINTBEGIN(bugprone-macro-parentheses): the uses need the bare precedence to match */
#define FA (float) *(int*) (sw + 0x254)
#define FB (float) *(int*) (sw + 0x274)
	/* NOLINTEND(bugprone-macro-parentheses) */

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
			itoa((int) (((FA)) / FB + 0.5f), buf, 10);
			d2_SetLabelText(*(unsigned int*) (b + DRAW_WINDOW_LABEL_CONTROL), buf);
		}
	}
	d2_UpdateWindowScroll(windowIndex);
	vert = destinationSurface;
	if (!d2_SuppressTextOutput) {
		if ((*(unsigned char*) (b + 0x14) & 1) || *(int*) (b + DRAW_WINDOW_SCENE_RESOURCE)) {
			d2_FlushQueuedQuads(0, 0, 0);
		}
		d2_DrawWindowBackground((D2_BG_WINDOW*) b, vert);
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
			d2_DrawSpriteFromSet(*(int*) (b + 4), YC, destinationSurface, surf, 2);
			d2_DrawSpriteFromSet(*(int*) (b + 4) - horiz + *(int*) (b + 0xc), YC, destinationSurface, surf, 3);
			step = *(short*) (d2_FileObjTable + 0x1a0 + *(int*) (b + DRAW_WINDOW_BORDER_RESOURCE) * 0x54);
			h = *(short*) (d2_FileObjTable + 0x1a2 + *(int*) (b + DRAW_WINDOW_BORDER_RESOURCE) * 0x54);
			CNT = (*(int*) (b + 0xc) - horiz * 2) / step;
			IDX = 0;
			if (IDX < CNT) {
				off = 0;
				do {
					d2_DrawSpriteFromSet(
						*(int*) (b + 4) + off + horiz,
						*(int*) (b + 8) + 10,
						destinationSurface,
						surf,
						IDX % 4 + 4
					);
					d2_DrawSpriteFromSet(
						*(int*) (b + 4) + off + horiz,
						(*(int*) (b + 8) - h) - 0xb + *(int*) (b + 0x10),
						destinationSurface,
						surf,
						IDX % 4 + 4
					);
					IDX++;
					off += step;
				} while (IDX < CNT);
			}
			step = *(short*) (d2_FileObjTable + 0x398 + *(int*) (b + DRAW_WINDOW_BORDER_RESOURCE) * 0x54);
			VH = *(short*) (d2_FileObjTable + 0x39a + *(int*) (b + DRAW_WINDOW_BORDER_RESOURCE) * 0x54);
			CNT = (*(int*) (b + 0x10) - cornerHeight * 2) / VH;
			IDX = 0;
			if (CNT > 0) {
				do {
					if (IDX == 0) {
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
					else if (IDX == CNT - 1) {
						d2_DrawSpriteFromSet(*(int*) (b + 4) + 10, YV, destinationSurface, surf, 9);
						d2_DrawSpriteFromSet(
							(*(int*) (b + 4) - step) - 10 + *(int*) (b + 0xc),
							YV,
							destinationSurface,
							surf,
							9
						);
					}
					else {
						d2_DrawSpriteFromSet(*(int*) (b + 4) + 10, YV, destinationSurface, surf, IDX % 4 + 10);
						d2_DrawSpriteFromSet(
							(*(int*) (b + 4) - step) - 10 + *(int*) (b + 0xc),
							YV,
							destinationSurface,
							surf,
							(IDX - 1) % 4 + 10
						);
					}
					IDX++;
				} while (IDX < CNT);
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
			CNT2 = (*(int*) (b + 0xc) - 0x10) >> 3;
			i = 0;
			if (CNT2 > 0) {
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
				} while (i < CNT2);
			}
			CNT2 = (*(int*) (b + 0x10) - 0x10) >> 3;
			i = 0;
			if (CNT2 > 0) {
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
				} while (i < CNT2);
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

/* --- d2_PointInRect.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0046e750 */
int d2_PointInRect(int pointX, int pointY, int left, int top, int width, int height)
{
	if (pointX >= left && pointX <= left + width && pointY >= top && pointY <= top + height) {
		return 1;
	}
	return 0;
}
#endif

/* --- d2_WindowScrollChangedNoop.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0046e790 */
void d2_WindowScrollChangedNoop(void)
{
}
#endif

/* --- d2_SetBackgroundTexture.c --- */

#ifdef REBREW_GOLD
/* Offset of the texture and the opacity of the window background. */
#define WINDOW_BACKGROUND 0x390
void* d3_CreateSceneResource(const char* name, int flag);
#define RELEASE_TEXTURE d3_ReleaseSceneResource
#define LOAD_TEXTURE d3_CreateSceneResource
#else
#define WINDOW_BACKGROUND 0x3a0
void* d3_LoadTextureWithDefaultTint(const char* name, int force_full_resolution);
#define RELEASE_TEXTURE d3_SafeReleaseSceneResource
#define LOAD_TEXTURE d3_LoadTextureWithDefaultTint
#endif

typedef struct WINDOW_BACKGROUND_VIEW {
	char pad0[WINDOW_BACKGROUND];
	void* texture;
	float opacity;
	char pad1[sizeof(d2_Windows[0]) - WINDOW_BACKGROUND - 8];
} WINDOW_BACKGROUND_VIEW;

/* ADDRESS: GOLD 0x004721d0 */
/* ADDRESS: GOLDTL 0x0046e7a0 */
/* ADDRESS: GOLDDETL 0x00461dd0 */
/* ADDRESS: GOLDDE 0x004721e0 */
void d2_SetBackgroundTexture(char* name, int index)
{
	char message[0x400];
	WINDOW_BACKGROUND_VIEW* window;

	window = &((WINDOW_BACKGROUND_VIEW*) d2_Windows)[index];
	if (window->texture) {
#ifdef REBREW_GOLD
		RELEASE_TEXTURE((SCENE_RESOURCE*) window->texture);
#else
		RELEASE_TEXTURE((int) window->texture);
#endif
		window->texture = 0;
	}
	if (name && *name) {
		window->texture = LOAD_TEXTURE(name, 1);
		if (!window->texture) {
			sprintf(message, "d2_SetBackgroundTexture(): Could not open %s.BMP name");
			ReportMessage(message);
		}
		window->opacity = 0.5f;
	}
}

/* --- d2_AddWindowScrollButtons.c --- */

/* SIZE 0x3cc */

typedef struct {
	int i[0x2f4 / 4];
} D2_SCROLL_BTN_ENT;
/* SIZE 0x2f4 */

int d2_AddElementToWindow(D2_COORD x, D2_COORD y, int id, int win);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00472260 */
/* ADDRESS: GOLDDE 0x00472270 */
void d2_AddWindowScrollButtons(int x, int y, int win, int target, int id)
{
	int wo;

	wo = win * sizeof(GOLD_GUI_WINDOW);
	if (x == -1 && y == -1) {
		x = *(short*) ((char*) d2_Windows + wo + 0x8) - 0x20;
		y = *(short*) ((char*) d2_Windows + wo + 0xa) - 0x20;
	}
	*(int*) ((char*) d2_Windows + wo + 0x3ac) = d2_AddElementToWindow(x, y, id, win);
	d2_Controls[*(int*) ((char*) d2_Windows + wo + 0x3ac)].target = target;
	d2_Controls[*(int*) ((char*) d2_Windows + wo + 0x3ac)].flags = 3;
	x -= 0x20;
	*(int*) ((char*) d2_Windows + wo + 0x3a8) = d2_AddElementToWindow(x, y, id + 1, win);
	d2_Controls[*(int*) ((char*) d2_Windows + wo + 0x3a8)].target = target;
	d2_Controls[*(int*) ((char*) d2_Windows + wo + 0x3a8)].flags = 3;
	*(int*) ((char*) d2_Windows + wo + 0x248) = 0;
	d2_Windows[target].step = 0x30;
}
#else
/* ADDRESS: GOLDTL 0x0046e830 */
/* ADDRESS: GOLDDETL 0x00461e60 */
void d2_AddWindowScrollButtons(int x, int y, int win, int target, int id)
{
	int wo;
	short sy;

	wo = win * sizeof(D2_WIN);
	if (x == -1 && y == -1) {
		x = ((D2_WIN*) ((char*) d2_Windows + wo))->width - 0x20;
		y = ((D2_WIN*) ((char*) d2_Windows + wo))->height - 0x20;
	}
	sy = y;
	*(int*) &((D2_WIN*) ((char*) d2_Windows + wo))->pad3a8[0x14] = d2_AddElementToWindow((short) x, sy, id, win);
	(*&((D2_CONTROL_TL*) d2_Controls)[*(int*) &((D2_WIN*) ((char*) d2_Windows + wo))->pad3a8[0x14]].value_1f0) = target;
	(*&((D2_CONTROL_TL*) d2_Controls)[*(int*) &((D2_WIN*) ((char*) d2_Windows + wo))->pad3a8[0x14]].flags_1d0) = 3;
	x -= 0x20;
	*(int*) &((D2_WIN*) ((char*) d2_Windows + wo))->pad3a8[0x10] = d2_AddElementToWindow((short) x, sy, id + 1, win);
	(*&((D2_CONTROL_TL*) d2_Controls)[*(int*) &((D2_WIN*) ((char*) d2_Windows + wo))->pad3a8[0x10]].value_1f0) = target;
	(*&((D2_CONTROL_TL*) d2_Controls)[*(int*) &((D2_WIN*) ((char*) d2_Windows + wo))->pad3a8[0x10]].flags_1d0) = 3;
	*(int*) &((D2_WIN*) ((char*) d2_Windows + wo))->pad3c[0x21c] = 0;
	*(int*) &((D2_WIN*) d2_Windows)[target].pad3c[0x238] = 0x30;
}
#endif

/* --- d2_CreateWindow.c --- */
#ifdef REBREW_GOLD
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
void* d2_CreateSurface(int*, int);
void d2_ClearSurface(void*);
int d2_AddElementToWindow(short, short, int, int);
#define I32(p) (*(int*) (p))
#define U16(p) (*(unsigned short*) (p))
#define U8(p) (*(unsigned char*) (p))

extern int d2_OpenWindowCount;
extern char* d2_CurrentWindow;
/* ADDRESS: GOLD 0x00472380 */
/* ADDRESS: GOLDDE 0x00472390 */
int d2_CreateWindow(short x, short y, short width, int height, unsigned int flags)
{
	int index;
	char* window;
	int element;
	int descriptor[16];

	d2_OpenWindowCount++;
	if (d2_OpenWindowCount > 0x60) {
		d2_OpenWindowCount = 1;
	}
	for (element = 0; element < 0x60; element++) {
		if (d2_Windows[element].active == 0) {
			index = element;
			goto found;
		}
	}
	element = -1;
found:
	if (element == -1) {
		return element;
	}
	window = (char*) d2_Windows + index * sizeof(d2_Windows[0]);
	U16(window + 4) = x;
	U16(window + 6) = y;
	U16(window + 8) = width;
	U16(window + 0xa) = height;
	I32(window + 0xc) = flags;
	U16(window + 0x10) = 4;
	U16(window + 0x12) = 4;
	U16(window + 0x14) = 4;
	U16(window + 0x16) = 4;
	((GOLD_GUI_WINDOW*) window)->background_texture = 0;
	U8(window + 0x260) = 4;
	I32(window + 0x264) = 0;
	if (flags & 4) {
		I32(window + 0x278) = d2_WinBorderResourceId;
	}
	if (flags & 0x200) {
		element = (short) height;
		I32(window + 0x248) = -element;
		I32(window + 0x244) = element;
		I32(window + 0x24c) = -element;
	}
	if (flags & 1) {
		I32(window + 0x394) = 0x3f266666;
	}
	if (flags & 0x1000) {
		memset(descriptor, 0, sizeof(descriptor));
		descriptor[1] = width;
		descriptor[2] = (short) height;
		I32(window + 0x20) = (int) d2_CreateSurface(descriptor, 0xb);
		if (I32(window + 0x20) == 0) {
			return 0;
		}
	}
	if ((I32(window + 0xc) & 1) && (I32(window + 0xc) & 0x1000)) {
		memset(descriptor, 0, sizeof(descriptor));
		descriptor[1] = *(short*) (window + 8);
		descriptor[2] = *(short*) (window + 0xa);
		I32(window + 0x24) = (int) d2_CreateSurface(descriptor, 0xb);
		if (I32(window + 0x24) == 0) {
			return 0;
		}
	}
	if (I32(window + 0xc) & 0x10000) {
		memset(descriptor, 0, sizeof(descriptor));
		descriptor[1] = *(short*) (window + 8);
		descriptor[2] = *(short*) (window + 0xa);
		I32(window + 0x28) = (int) d2_CreateSurface(descriptor, 0xb);
		d2_ClearSurface((void*) I32(window + 0x28));
		if (I32(window + 0x28) == 0) {
			return 0;
		}
	}
	element = d2_AllocGuiElement();
	d2_Controls[element].kind = 0x40;
	d2_Controls[element].x = *(short*) (window + 4);
	d2_Controls[element].y = *(short*) (window + 6);
	d2_Controls[element].w = *(short*) (window + 8);
	d2_Controls[element].f16 = *(short*) (window + 0xa);
	d2_Controls[element].f08 = index + 0x400;
	d2_Controls[element].bild_offset = index;
	d2_Controls[element].f22 = *(short*) (window + 6);
	d2_Controls[element].f20 = *(short*) (window + 8) + *(short*) (window + 4);
	d2_Controls[element].f1e = *(short*) (window + 4);
	d2_Controls[element].f24 = *(short*) (window + 0xa) + *(short*) (window + 6);
	d2_Controls[element].f1c = 2;
	d2_Controls[element].data = window;
	d2_Controls[element].parent = 0;
	I32(window + 0x26c) = element;
	I32(window + 0x270) = 1;
	U16(window + 0x268) = 2;
	I32(window + 0x388) = -1;
	{
		U16(window + 0x27c) = d2_DefaultFontId;
		I32(window + 0x3b8) = -1;
	}
	I32(window + 0x3bc) = -1;
	I32(window + 0x3c0) = -1;
	I32(window + 0x274) = -1;
	I32(window + 0x280) = 1;
	I32(window + 0x3ac) = -1;
	I32(window + 0x3a8) = -1;
	I32(window + 0x3b0) = -1;
	I32(window + 0x18) = (int) m_alloc(0x600, "d2:win_obj");
	I32(window + 0x398) = 0;
	I32(window + 0x39c) = 0;
	I32(window + 0x3a0) = 0;
	I32(window + 0x3a4) = 0;
	if (flags & 8) {
		d2_AddElementToWindow(3, 3, d2_WinIconsResourceId, index);
	}
	if (flags & 0x20) {
		d2_AddElementToWindow(*(short*) (window + 8) - 0xc, 3, d2_WinIconsResourceId + 1, index);
		d2_AddElementToWindow(
			*(short*) (window + 8) - 0xc,
			*(short*) (window + 0xa) - 10,
			d2_WinIconsResourceId + 2,
			index
		);
	}
	if (flags & 0x10) {
		((GOLD_GUI_WINDOW*) window)->text_buffer = m_alloc(0x17d0, "d2_t:w->txt");
	}
	d2_CurrentWindow = window;
	d2_CurrentWindowId = index;
	return index;
}
#else
#include <string.h>

/* Window record: 0x3cc bytes, 96 slots after the 0x1015f40 base. */
#include "Develop/Units/d2.v1/control_kinds.h"
typedef struct WinRec {
	char pad0[4];
	int left;           /* 0x004 */
	int top;            /* 0x008 */
	int width;          /* 0x00c */
	int height;         /* 0x010 */
	unsigned int flags; /* 0x014 */
	int x18;            /* 0x018 */
	int x1c;            /* 0x01c */
	int x20;            /* 0x020 */
	int x24;            /* 0x024 */
	int childStorage;   /* 0x028 */
	char pad2c[4];
	int backgroundSurface;        /* 0x030 */
	int overlaySurface;           /* 0x034 */
	int effectSurface;            /* 0x038 */
	int textStorage;              /* 0x03c */
	char pad40[0x214];            /* 0x040..0x253 */
	int scroll_content_extent;    /* 0x254 */
	int scroll_position;          /* 0x258 */
	int previous_scroll_position; /* 0x25c */
	char pad260[0x10];            /* 0x260..0x26f */
	unsigned char x270;           /* 0x270 */
	char pad271[3];
	int scroll_seitenhoehe; /* 0x274 */
	int x278;               /* 0x278 */
	int x27c;               /* 0x27c */
	int x280;               /* 0x280 */
	int x284;               /* 0x284 */
	int borderResourceId;   /* 0x288 */
	int defaultFontId;      /* 0x28c */
	int used;               /* 0x290 */
	char pad294[0x104];     /* 0x294..0x397 */
	int refcountResourceId; /* 0x398 */
	char pad39c[4];
	int sceneResourceId;    /* 0x3a0 */
	float alpha;            /* 0x3a4 */
	int x3a8;               /* 0x3a8 */
	int x3ac;               /* 0x3ac */
	int x3b0;               /* 0x3b0 */
	int x3b4;               /* 0x3b4 */
	int scrollUpButtonId;   /* 0x3b8 */
	int scrollDownButtonId; /* 0x3bc */
	int labelControlId;     /* 0x3c0 */
	int x3c4;               /* 0x3c4 */
	int x3c8;               /* 0x3c8 */
} WinRec;
/* SIZE 0x3cc */

/* Draw entity: 0x2f4 bytes in the g_1015ea0 table. */
typedef struct Ent {
	char pad0[8];
	int x8;      /* 0x008 */
	WinRec* rec; /* 0x00c */
	int x10;     /* 0x010 */
	int x14;     /* 0x014 */
	int x18;     /* 0x018 */
	int x1c;     /* 0x01c */
	int x20;     /* 0x020 */
	int x24;     /* 0x024 */
	int x28;     /* 0x028 */
	int x2c;     /* 0x02c */
	int x30;     /* 0x030 */
	int x34;     /* 0x034 */
	char pad38[8];
	int x40; /* 0x040 */
	char pad44[0x44];
	int x88; /* 0x088 */
	char pad8c[0x268];
} Ent;
/* SIZE 0x2f4 */

#include "Develop/Units/d2.v1/d2_gui.h"
extern char* d2_CurrentWindow;
extern int d2_OpenWindowCount;
extern int d2_WinIconsResourceId;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_WinBorderResourceId;

void* d2_CreateSurface(int* p, int kind);
void d2_ClearSurface(void* h);
int d2_AddElementToWindow(int x, int y, int id, int layer);

/* ADDRESS: GOLDTL 0x0046e940 */
/* ADDRESS: GOLDDETL 0x00461f70 */
int d2_CreateWindow(unsigned int x, unsigned int y, unsigned int width, int height, unsigned int flags)
{
	WinRec* rec;
	int i;
	int ei;
	int h;
	int desc_buf[24];
	int* q;

	d2_OpenWindowCount++;
	if (d2_OpenWindowCount > 0x60) {
		d2_OpenWindowCount = 1;
	}
	for (i = 0; i < 0x60; i++) {
		if (((WinRec*) d2_Windows)[i].used == 0) {
			desc_buf[0] = i;
			goto found;
		}
	}
	i = -1;
found:
	if (i == -1) {
		return -1;
	}
	rec = &((WinRec*) d2_Windows)[i];
	rec->left = x;
	rec->top = y;
	rec->width = width;
	rec->height = height;
	rec->flags = flags;
	rec->x18 = 4;
	rec->x1c = 4;
	rec->x20 = 4;
	rec->x24 = 4;
	rec->sceneResourceId = 0;
	rec->x270 = 4;
	rec->scroll_seitenhoehe = 0;
	if (flags & 4) {
		h = d2_WinBorderResourceId;
		rec->borderResourceId = h;
	}
	if (flags & 0x200) {
		rec->scroll_content_extent = height;
		rec->scroll_position = -height;
		rec->previous_scroll_position = -height;
	}
	if (flags & 1) {
		rec->alpha = 0.65f;
	}
	if (flags & 0x1000) {
		q = &desc_buf[1];
		memset(q, 0, 0x5c);
		q[2] = height;
		q[1] = width;
		h = (int) d2_CreateSurface(q, 0xb);
		rec->backgroundSurface = h;
		if (h == 0) {
			return 0;
		}
	}
	if ((rec->flags & 1) && (rec->flags & 0x1000)) {
		q = &desc_buf[1];
		memset(q, 0, 0x5c);
		q[1] = rec->width;
		q[2] = rec->height;
		h = (int) d2_CreateSurface(q, 0xb);
		rec->overlaySurface = h;
		if (h == 0) {
			return 0;
		}
	}
	if (rec->flags & 0x10000) {
		q = &desc_buf[1];
		memset(q, 0, 0x5c);
		q[1] = rec->width;
		q[2] = rec->height;
		q[10] = 0x15;
		h = (int) d2_CreateSurface(q, 10);
		rec->effectSurface = h;
		d2_ClearSurface((void*) h);
		if (rec->effectSurface == 0) {
			return 0;
		}
	}
	ei = d2_AllocateElement();
	((D2_CONTROL_TL*) d2_Controls)[ei].kind = d2_CONTROL_WINDOW;
	((D2_CONTROL_TL*) d2_Controls)[ei].x = rec->left;
	((D2_CONTROL_TL*) d2_Controls)[ei].y = rec->top;
	((D2_CONTROL_TL*) d2_Controls)[ei].width = rec->width;
	((D2_CONTROL_TL*) d2_Controls)[ei].height = rec->height;
	((D2_CONTROL_TL*) d2_Controls)[ei].value_008 = desc_buf[0] + 0x400;
	((D2_CONTROL_TL*) d2_Controls)[ei].value_088 = desc_buf[0];
	((D2_CONTROL_TL*) d2_Controls)[ei].clip_top = rec->top;
	((D2_CONTROL_TL*) d2_Controls)[ei].clip_right = rec->width + rec->left;
	((D2_CONTROL_TL*) d2_Controls)[ei].clip_left = rec->left;
	((D2_CONTROL_TL*) d2_Controls)[ei].clip_bottom = rec->height + rec->top;
	((D2_CONTROL_TL*) d2_Controls)[ei].mode = 2;
	((D2_CONTROL_TL*) d2_Controls)[ei].data = &((WinRec*) d2_Windows)[i];
	((D2_CONTROL_TL*) d2_Controls)[ei].parent = 0;
	rec->x278 = 2;
	rec->x27c = ei;
	rec->x280 = 1;
	rec->refcountResourceId = -1;
	rec->defaultFontId = d2_DefaultFontId;
	rec->x284 = -1;
	rec->used = 1;
	rec->scrollDownButtonId = -1;
	rec->scrollUpButtonId = -1;
	rec->labelControlId = -1;
	h = (int) m_alloc(0x600, "d2:win_obj");
	rec->childStorage = h;
	rec->x3a8 = 0;
	rec->x3ac = 0;
	rec->x3b0 = 0;
	rec->x3b4 = 0;
	ei = desc_buf[0];
	if (flags & 8) {
		d2_AddElementToWindow(3, 3, d2_WinIconsResourceId, ei);
	}
	if (flags & 0x20) {
		d2_AddElementToWindow((short) (rec->width - 0xc), 3, d2_WinIconsResourceId + 1, ei);
		d2_AddElementToWindow((short) (rec->width - 0xc), (short) (rec->height - 10), d2_WinIconsResourceId + 2, ei);
	}
	if (flags & 0x10) {
		rec->textStorage = (int) m_alloc(0x17d0, "d2_t:w->txt");
	}
	d2_CurrentWindowId = ei;
	d2_CurrentWindow = (char*) &((WinRec*) d2_Windows)[i];
	return ei;
}
#endif

/* --- d2_ScrollWindow.c --- */
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"

typedef struct D2_80_D2_SCROLL_WINDOW {
	char pad0[0xa];
	short height;
	char padc[0x244 - 0xc];
	int limit;
	int base;
	int pad24c;
	int scroll;
	int total;
	char pad258[0x3c4 - 0x258];
} D2_80_D2_SCROLL_WINDOW;

#define SCROLL_WINDOWS ((D2_80_D2_SCROLL_WINDOW*) d2_Windows)
/* ADDRESS: GOLD 0x00472750 */
/* ADDRESS: GOLDDE 0x00472760 */
void d2_ScrollWindow(int delta, int step, int k)
{
	int scroll;
	int base;
	int sum;
	int height;
	int v;
	int* sp;

	scroll = SCROLL_WINDOWS[k].scroll;
	base = SCROLL_WINDOWS[k].base;
	sum = base + scroll;
	if (sum > 0 && step < 0) {
		v = -sum;
		if (step > v) {
			v = step;
		}
		SCROLL_WINDOWS[k].scroll = v;
	}
	else {
		height = SCROLL_WINDOWS[k].height;
		if (height + base + scroll < SCROLL_WINDOWS[k].limit && step > 0) {
			v = SCROLL_WINDOWS[k].limit - height - base - scroll;
			if (step < v) {
				v = step;
			}
			sp = &SCROLL_WINDOWS[k].scroll;
			*sp += v;
		}
	}
	SCROLL_WINDOWS[k].total += delta;
}
#else
#if defined(REBREW_GOLD)
typedef struct D2_80_D2_SCROLL_WINDOW {
	char pad0[0xa];
	short height;
	char padc[0x244 - 0xc];
	int limit;
	int base;
	int pad24c;
	int scroll;
	int total;
	char pad258[0x3c4 - 0x258];
} D2_80_D2_SCROLL_WINDOW;

#define SCROLL_WINDOWS ((D2_80_D2_SCROLL_WINDOW*) d2_Windows)
#else
typedef struct D2_80_D2_SCROLL_WINDOW {
	char pad0[0x10];
	int height;
	char pad14[0x254 - 0x14];
	int limit;
	int base;
	int pad25c;
	int scroll;
	int total;
	char pad268[0x3cc - 0x268];
} D2_80_D2_SCROLL_WINDOW;
/* SIZE 0x3cc */

#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];

#define SCROLL_WINDOWS ((D2_80_D2_SCROLL_WINDOW*) d2_Windows)
#endif

/* ADDRESS: GOLDDETL 0x00462330 */
void d2_ScrollWindow(int delta, int step, int k)
{
	int scroll;
	int base;
	int sum;
	int v;
	int* sp;

	scroll = *&SCROLL_WINDOWS[k].scroll;
	base = SCROLL_WINDOWS[k].base;
	sum = base + scroll;
	if (sum > 0 && step < 0) {
		v = -sum;
		if (step > v) {
			v = step;
		}
		SCROLL_WINDOWS[k].scroll = v;
	}
	else if (sum + SCROLL_WINDOWS[k].height < SCROLL_WINDOWS[k].limit && step > 0) {
		v = SCROLL_WINDOWS[k].limit - *(int*) ((char*) &SCROLL_WINDOWS[k].height) - base - scroll;
		if (step < v) {
			v = step;
		}
		sp = &SCROLL_WINDOWS[k].scroll;
		*sp += v;
	}
	SCROLL_WINDOWS[k].total += delta;
}
#endif

/* --- d2_ResizeWindow.c --- */
#if defined(REBREW_GOLD)
#include <string.h>
#else
void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)
#endif

typedef struct {
	int x0;
	int w;
	int h;
#if defined(REBREW_GOLD)
	char pc[0x34];
#else
	char pc[0x50];
#endif
} D2_SURFACE_DESC;

typedef struct D2_SURF_VIEW {
	int x0;
	int w;
	int h;
} D2_SURF_VIEW;

#if defined(REBREW_GOLD)
typedef struct {
	char pad0[4];
	short x;
	short y;
	short w;
	short h;
	char padc[0x18 - 0xc];
	int* children;
	short count;
	char pad1e[2];
	void* buf30;
	void* buf34;
	D2_SURF_VIEW* surf;
	char pad2c[0x26c - 0x2c];
	int ent;
	char pad270[0x280 - 0x270];
	int used;
	char pad284[0x3c4 - 0x284];
} D2_81_D2_WIN_VIEW;

#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
typedef D2_CONTROL_GOLD ResizeControl;
void* d2_CreateSurface(int* descriptor, int flags);
void d2_ReleaseSurface(void* surface);

/* The Gold dirty-rectangle entry takes four arguments. */
#define RESIZE_DIRTY d2_AddDirtyRect
#define RESIZE_BLIT d2_BlitSurfaceToSurface
#define RESIZE_CREATE(d) ((D2_SURF_VIEW*) d2_CreateSurface((int*) (d), 0xb))
#define RESIZE_RELEASE(surface) d2_ReleaseSurface((void*) (surface))
#define RESIZE_WINDOWS ((D2_81_D2_WIN_VIEW*) d2_Windows)
#define RESIZE_CONTROLS ((ResizeControl*) d2_Controls)
#define RESIZE_SIZE(v) ((short) (v))
#define RESIZE_SCREEN_HEIGHT d2_ScreenHeight
#define RESIZE_SCREEN_WIDTH d2_ViewportWidth
#else
/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x14];
	int y;
	int w;
	int h;
	char pad20[0x2c - 0x20];
	int right;
	char pad30[4];
	int bottom;
	char pad38[0x2f4 - 0x38];
} D2_WINDOW_ENT;

typedef struct {
	char pad0[0x50];
	short ox;
	short oy;
	char pad54[0x1a0 - 0x54];
	short gx;
	char pad1a2[0x39a - 0x1a2];
	short gy;
} D2_GRID_VIEW;

typedef struct {
	char pad0[0x54];
} D2_FILE_DEF_VIEW;

/* SIZE 0x3cc */
typedef struct {
	int pad0;
	int x;
	int y;
	int w;
	int h;
	unsigned char flags;
	char pad15[0x28 - 0x15];
	int* children;
	int count;
	void* buf30;
	void* buf34;
	D2_SURF_VIEW* surf;
	char pad3c[0x27c - 0x3c];
	int ent;
	char pad280[0x288 - 0x280];
	int def;
	char pad28c[0x290 - 0x28c];
	int used;
	char pad294[0x3cc - 0x294];
} D2_81_D2_WIN_VIEW;

#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/client_types.h"

void* d2_CreateSurface(int* d, int kind);
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);
void d2_ReleaseSurface(void* s);
#include "Develop/Units/d2.v1/d2_gui.h"
typedef D2_CONTROL_TL ResizeControl;

#define RESIZE_BLIT d2_BlitSurfaceToSurface
#define RESIZE_CREATE(d) d2_CreateSurface((d), 0xb)
#define RESIZE_RELEASE d2_ReleaseSurface
#define RESIZE_WINDOWS ((D2_81_D2_WIN_VIEW*) d2_Windows)
#define RESIZE_CONTROLS ((ResizeControl*) d2_Controls)
#define RESIZE_SIZE(v) (v)
#define RESIZE_SCREEN_HEIGHT d2_ScreenHeight
#define RESIZE_SCREEN_WIDTH d2_ViewportWidth
#endif

/* ADDRESS: GOLDTL 0x0046eda0 */
/* ADDRESS: GOLDDETL 0x004623d0 */
/* ADDRESS: GOLDDE 0x00472800 */
void d2_ResizeWindow(int w, int h, int win)
{
	D2_SURFACE_DESC d;
	D2_81_D2_WIN_VIEW* p;
	ResizeControl* e;
	D2_SURF_VIEW* s;
	int dw;
	int dh;
	int i;
#if !defined(REBREW_GOLD)
	D2_GRID_VIEW* g;
	int ox;
	int oy;
	int gx;
	int gy;
#endif

	p = &RESIZE_WINDOWS[win];
	if (p->used == 0) {
		return;
	}
	dw = RESIZE_SIZE(w) - p->w;
	dh = RESIZE_SIZE(h) - p->h;
	for (i = 0; i < p->count; i++) {
		e = &RESIZE_CONTROLS[p->children[i]];
		if (p->y + p->h + dh < e->y + e->height) {
			dh = e->y - p->y - p->h + e->height + 8;
		}
	}
	if (p->buf30 != 0) {
		m_FreeTracked(p->buf30);
		p->buf30 = 0;
	}
	if (p->buf34 != 0) {
		m_FreeTracked(p->buf34);
		p->buf34 = 0;
	}
	if (p->surf != 0) {
		memset(&d, 0, sizeof(d));
		d.w = RESIZE_SIZE(w);
		d.h = RESIZE_SIZE(h);
		s = RESIZE_CREATE((int*) &d);
		RESIZE_BLIT(0, 0, p->surf->w, p->surf->h, (int) p->surf, 0, 0, (int) s);
		RESIZE_RELEASE(p->surf);
		p->surf = s;
	}
#if defined(REBREW_GOLD)
	RESIZE_DIRTY(p->x, p->y, p->w, p->h);
#endif
	p->w += dw;
	p->h += dh;
#if !defined(REBREW_GOLD)
	if (p->flags & 4) {
		g = (D2_GRID_VIEW*) &((D2_FILE_DEF_VIEW*) d2_FileObjTable)[p->def];
		ox = g->ox;
		oy = g->oy;
		gx = g->gx;
		gy = g->gy;
		p->w = (p->w - ox * 2) / gx * gx + ox * 2;
		p->h = (p->h - oy * 2) / gy * gy + oy * 2;
	}
#endif
	e = &RESIZE_CONTROLS[p->ent];
	e->clip_bottom = p->y + p->h;
	e->clip_right = p->w + p->x;
	if (p->y + p->h > RESIZE_SCREEN_HEIGHT) {
		p->h = RESIZE_SCREEN_HEIGHT - p->y;
	}
	if (p->x + p->w > RESIZE_SCREEN_WIDTH) {
		p->w = RESIZE_SCREEN_WIDTH - p->x;
	}
#if !defined(REBREW_GOLD)
	if (p->flags & 4) {
		g = (D2_GRID_VIEW*) &((D2_FILE_DEF_VIEW*) d2_FileObjTable)[p->def];
		ox = g->ox;
		oy = g->oy;
		gx = g->gx;
		gy = g->gy;
		p->w = (p->w - ox * 2) / gx * gx + ox * 2;
		p->h = (p->h - oy * 2) / gy * gy + oy * 2;
	}
#endif
	for (i = 0; i < p->count; i++) {
		e = &RESIZE_CONTROLS[p->children[i]];
		e->clip_bottom = p->y + p->h;
		e->clip_right = p->w + p->x;
	}
	e = &RESIZE_CONTROLS[p->ent];
	e->width = p->w;
	e->height = p->h;
}

/* --- d2_FitWindowHeightToContents.c --- */
#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDTL 0x0046f060 */
void d2_FitWindowHeightToContents(int win)
{
	unsigned char _mk_28 = 8;
	D2_WIN* p;
	char* e;
	int v;
	int n;
	int y;

	p = &((D2_WIN*) d2_Windows)[win];
	if (p->active == 0) {
		return;
	}
	if (*(unsigned char*) &p->pad14[0] & 0x10) {
		v = *(int*) &p->pad3c[0x218];
	}
	n = (p)->count;
	if (n > 0) {
		e = d2_Controls + 0x14;
		y = p->top;
		while (n > 0) {
			if (*(int*) (e + _mk_28) + *(int*) e > y + v) {
				v = (*(int*) (e + 8) - y) + *(int*) e + 8;
			}
			e = e + 0x2f4;
			--n;
		}
	}
	d2_ResizeWindow(*(short*) &p->width, (short) v, win);
}
#endif

/* --- d2_CreateChildWindow.c --- */

typedef struct {
	int i[0x3cc / 4];
} D2_CHILD_WIN;
/* SIZE 0x3cc */

typedef struct {
	int i[0x2f4 / 4];
} D2_CHILD_WIN_ENT;
/* SIZE 0x2f4 */

#if defined(REBREW_GOLD)
int d2_CreateWindow(short x, short y, short width, int height, unsigned int flags);
#endif
void d2_ReorderControlInWindow(int, void*);
void d2_GetWindowBorderSize(void* context, int* out_v, int* out_h);
#if !defined(REBREW_GOLD)
int d2_CreateWindow(unsigned int x, unsigned int y, unsigned int w, int h, unsigned int flags);
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00472a90 */
/* ADDRESS: GOLDDE 0x00472aa0 */
int d2_CreateChildWindow(short x, short y, short width, short height, unsigned int flags, int parent)
{
	GOLD_GUI_WINDOW* p;
	int idx;

	p = &d2_Windows[parent];
	if (p->active == 0) {
		return -1;
	}
	idx = ((int (*)(int, int, int, int, unsigned int)) d2_CreateWindow)(
		p->x - *(int*) ((char*) p + 0x258) + x,
		p->y - *(int*) ((char*) p + 0x248) + y,
		width,
		height,
		flags
	);
	d2_ReorderControlInWindow(d2_Windows[idx].id, (void*) p);
	p->list[p->count] = d2_Windows[idx].id;
	d2_Controls[d2_Windows[idx].id].parent = (void*) p;
	d2_Controls[d2_Windows[idx].id].f22 = p->y + y;
	d2_Controls[d2_Windows[idx].id].f24 = y + height + p->y;
	d2_Controls[d2_Windows[idx].id].f1e = p->x + x;
	d2_Controls[d2_Windows[idx].id].f20 = p->x + x + width;
	d2_Controls[d2_Windows[idx].id].f40 = d2_Controls[*(int*) ((char*) p + 0x26c)].f40;
	p->count++;
	d2_GetWindowBorderSize(p, &parent, (int*) &flags);
	if (d2_Windows[idx].height + y > *(int*) ((char*) p + 0x244)) {
		*(int*) ((char*) p + 0x244) = d2_Windows[idx].height + parent * 2 + y;
	}
	return idx;
}
#else
/* ADDRESS: GOLDTL 0x0046f100 */
/* ADDRESS: GOLDDETL 0x00462690 */
int d2_CreateChildWindow(int x, int y, int cx, int cy, int flags, int win)
{
	D2_CHILD_WIN* w;
	int id;

	w = &((D2_CHILD_WIN*) d2_Windows)[win];
	if (w->i[0x290 / 4] == 0) {
		return -1;
	}
	id = d2_CreateWindow(w->i[0x4 / 4] - w->i[0x268 / 4] + x, w->i[0x8 / 4] - w->i[0x258 / 4] + y, cx, cy, flags);
	((int*) w->i[0x28 / 4])[w->i[0x2c / 4]] = ((D2_CHILD_WIN*) d2_Windows)[id].i[0x27c / 4];
	(*(int*) &((D2_CONTROL_TL*) d2_Controls)[((D2_CHILD_WIN*) d2_Windows)[id].i[0x27c / 4]].parent) = (int) w;
	(*&((D2_CONTROL_TL*) d2_Controls)[((D2_CHILD_WIN*) d2_Windows)[id].i[0x27c / 4]].clip_top) = w->i[0x8 / 4] + y;
	(*&((D2_CONTROL_TL*) d2_Controls)[((D2_CHILD_WIN*) d2_Windows)[id].i[0x27c / 4]].clip_bottom) =
		w->i[0x8 / 4] + y + cy;
	(*&((D2_CONTROL_TL*) d2_Controls)[((D2_CHILD_WIN*) d2_Windows)[id].i[0x27c / 4]].clip_left) = w->i[0x4 / 4] + x;
	(*&((D2_CONTROL_TL*) d2_Controls)[((D2_CHILD_WIN*) d2_Windows)[id].i[0x27c / 4]].clip_right) =
		w->i[0x4 / 4] + x + cx;
	(*&((D2_CONTROL_TL*) d2_Controls)[((D2_CHILD_WIN*) d2_Windows)[id].i[0x27c / 4]].value_050) =
		(*&((D2_CONTROL_TL*) d2_Controls)[w->i[0x27c / 4]].value_050);
	w->i[0x2c / 4]++;
	if (y + ((D2_CHILD_WIN*) d2_Windows)[id].i[0x10 / 4] > w->i[0x254 / 4]) {
		w->i[0x254 / 4] = y + ((D2_CHILD_WIN*) d2_Windows)[id].i[0x10 / 4];
	}
	return id;
}
#endif

/* --- d2_CloseWindow.c --- */
#if defined(REBREW_GOLD)
extern char d2_GoldWindowActiveView[];    /* 0x00f8f3a0 */
extern char d2_GoldWindowElementIdView[]; /* 0x00f8f38c */

void d2_DestroyElement(int);

/* ADDRESS: GOLD 0x00472cd0 */
/* ADDRESS: GOLDDE 0x00472ce0 */
int d2_CloseWindow(int index)
{
	char* entry;

	entry = d2_GoldWindowActiveView + index * 0x3c4;
	if (*(int*) entry != 0) {
		d2_DestroyElement(*(int*) (d2_GoldWindowElementIdView + index * 0x3c4));
		return 1;
	}
	return 0;
}
#else
extern char d2_WindowActiveView[];
extern char d2_WindowElementIdView[];

void d2_DestroyElement(int);

/* ADDRESS: GOLDTL 0x0046f280 */
/* ADDRESS: GOLDDETL 0x00462810 */
int d2_CloseWindow(int index)
{
	char* p;

	p = d2_WindowActiveView + index * 0x3cc;
	if (*(int*) p != 0) {
		d2_DestroyElement(*(int*) (d2_WindowElementIdView + index * 0x3cc));
		return 1;
	}
	return 0;
}
#endif

/* --- d2_ClearWindowChildren.c --- */
/* SIZE 0x3cc */

typedef struct D2_85_Slot {
	char pad0[0x20];
	int type;
	char pad24[0x2f4 - 0x24];
} D2_85_Slot;
/* SIZE 0x2f4 */

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#endif

/* ADDRESS: GOLDTL 0x0046f2c0 */
/* ADDRESS: GOLDDETL 0x00462850 */
/* ADDRESS: GOLDDE 0x00472d20 */
int d2_ClearWindowChildren(int win, int keep)
{
	int i;

#if defined(REBREW_GOLD)
	if (win > 0x60) {
		return 0;
	}
	if (!((GOLD_GUI_WINDOW*) d2_Windows)[win].active) {
		return 0;
	}
	for (i = ((GOLD_GUI_WINDOW*) d2_Windows)[win].count - 1; i >= 0; i--) {
		if (((GOLD_GUI_WINDOW*) d2_Windows)[win].list[i] == ((GOLD_GUI_WINDOW*) d2_Windows)[win].child[0]) {
			((GOLD_GUI_WINDOW*) d2_Windows)[win].child[0] = -1;
		}
		else if (((GOLD_GUI_WINDOW*) d2_Windows)[win].list[i] == ((GOLD_GUI_WINDOW*) d2_Windows)[win].child[1]) {
			((GOLD_GUI_WINDOW*) d2_Windows)[win].child[1] = -1;
		}
		else if (((GOLD_GUI_WINDOW*) d2_Windows)[win].list[i] == ((GOLD_GUI_WINDOW*) d2_Windows)[win].child[2]) {
			((GOLD_GUI_WINDOW*) d2_Windows)[win].child[2] = -1;
		}
		if (d2_Controls[((GOLD_GUI_WINDOW*) d2_Windows)[win].list[i]].kind != d2_CONTROL_WINDOW || keep) {
			d2_DestroyElement(((GOLD_GUI_WINDOW*) d2_Windows)[win].list[i]);
		}
	}
	if (((GOLD_GUI_WINDOW*) d2_Windows)[win].text_buffer) {
		(((GOLD_GUI_WINDOW*) d2_Windows)[win].text_buffer)[0] = 0;
	}
	((GOLD_GUI_WINDOW*) d2_Windows)[win].scroll = 0;
	((GOLD_GUI_WINDOW*) d2_Windows)[win].limit = 0;
	*(int*) &((GOLD_GUI_WINDOW*) d2_Windows)[win].scroll_state[4] = 0;
	*(int*) &((GOLD_GUI_WINDOW*) d2_Windows)[win].scroll_state[0] = 0;
	return 1;
#else
	if (win > 0x60) {
		return 0;
	}
	if (!((D2_WIN*) d2_Windows)[win].active) {
		return 0;
	}
	for (i = ((D2_WIN*) d2_Windows)[win].count - 1; i >= 0; i--) {
		if (((D2_WIN*) d2_Windows)[win].children[i] == ((int*) ((D2_WIN*) d2_Windows)[win].pad3a8)[4 + 0]) {
			((int*) ((D2_WIN*) d2_Windows)[win].pad3a8)[4 + 0] = -1;
		}
		else if (((D2_WIN*) d2_Windows)[win].children[i] == ((int*) ((D2_WIN*) d2_Windows)[win].pad3a8)[4 + 1]) {
			((int*) ((D2_WIN*) d2_Windows)[win].pad3a8)[4 + 1] = -1;
		}
		else if (((D2_WIN*) d2_Windows)[win].children[i] == ((int*) ((D2_WIN*) d2_Windows)[win].pad3a8)[4 + 2]) {
			((int*) ((D2_WIN*) d2_Windows)[win].pad3a8)[4 + 2] = -1;
		}
		if (((D2_CONTROL_TL*) d2_Controls)[((D2_WIN*) d2_Windows)[win].children[i]].kind != d2_CONTROL_WINDOW || keep) {
			d2_DestroyElement(((D2_WIN*) d2_Windows)[win].children[i]);
		}
	}
	if ((*(char**) &((D2_WIN*) d2_Windows)[win].pad3c[0])) {
		(*(char**) &((D2_WIN*) d2_Windows)[win].pad3c[0])[0] = 0;
	}
	*(int*) &((D2_WIN*) d2_Windows)[win].pad3c[0x220] = -1;
	*(int*) &((D2_WIN*) d2_Windows)[win].pad3c[0x21c] = 0;
	*(int*) &((D2_WIN*) d2_Windows)[win].pad3c[0x218] = 0;
	return 1;
#endif
}

/* --- d2_DestroyWindow.c --- */
#if !defined(REBREW_GOLD)

typedef struct {
	int i[0x3cc / 4];
} D2_WINDOW_REC;
/* SIZE 0x3cc */

extern int d2_OpenWindowCount;

void d2_DestroyElement(int id);
void d2_ReleaseSurface(void* surf);

/* ADDRESS: GOLDTL 0x0046f390 */
/* ADDRESS: GOLDDETL 0x00462920 */
int d2_DestroyWindow(int win)
{
	D2_WINDOW_REC* w;

	if (win > 0x60) {
		return 0;
	}
	w = &((D2_WINDOW_REC*) d2_Windows)[win];
	if (w->i[0x290 / 4] == 0) {
		return 0;
	}
	while (w->i[0x2c / 4] != 0) {
		d2_DestroyElement(*(int*) w->i[0x28 / 4]);
	}
	if (w->i[0x28 / 4] != 0) {
		m_FreeTracked((void*) w->i[0x28 / 4]);
		w->i[0x28 / 4] = 0;
	}
	if (w->i[0x30 / 4] != 0) {
		d2_ReleaseSurface((void*) w->i[0x30 / 4]);
	}
	if (w->i[0x34 / 4] != 0) {
		d2_ReleaseSurface((void*) w->i[0x34 / 4]);
	}
	if (w->i[0x38 / 4] != 0) {
		d2_ReleaseSurface((void*) w->i[0x38 / 4]);
	}
	if (w->i[0x3a0 / 4] != 0) {
		d3_SafeReleaseSceneResource(w->i[0x3a0 / 4]);
	}
	if (w->i[0x398 / 4] != -1) {
		d2_SubRefcount(w->i[0x398 / 4]);
	}
	if (w->i[0x3c / 4] != 0) {
		m_FreeTracked((void*) w->i[0x3c / 4]);
		w->i[0x3c / 4] = 0;
	}
	memset(w, 0, sizeof(D2_WINDOW_REC));
	w->i[0] = win;
	w->i[0x3c0 / 4] = -1;
	d2_OpenWindowCount--;
	return 1;
}
#endif

/* --- d2_CloseAllWindows.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)

int d2_CloseWindow(int);

void d2_CloseAllWindows(void)
{
	int i;
	int a;

	i = 0;
	for (a = (int) d2_WindowActiveView; a < ((int) d2_WindowActiveView + 0x16c80); a += 0x3cc, i++) {
		if (*(int*) a != 0) {
			d2_CloseWindow(i);
		}
	}
}
#endif

/* --- d2_ReorderControlStack.c --- */

typedef struct D2_STACK_ELEMENT_SLOT {
	char pad0[0x2f4];
} D2_STACK_ELEMENT_SLOT;

#ifndef REBREW_GOLD
extern void** d2_ZOrderStack;
#endif

#if defined(REBREW_GOLD)

/* ADDRESS: GOLD 0x00472f40 */
/* ADDRESS: GOLDDE 0x00472f50 */
void d2_ReorderControlStack(int slot)
{
	GuiEnt* s;
	int i;
	int free;

	free = -1;
	i = 0x2ff;
	s = &d2_Controls[slot];
	do {
		if (((GuiEnt**) d2_ZOrderStack)[i] == s) {
			if (free != -1) {
				d2_ZOrderStack[free] = d2_ZOrderStack[i];
				memmove(&d2_ZOrderStack[i], &d2_ZOrderStack[i + 1], 0xbf8 - i * 4);
			}
			return;
		}
		if (d2_ZOrderStack[i] != 0 && free == -1) {
			free = i + 1;
		}
		i--;
	} while (i > 0);
}

#else

/* A do-while (not a for loop) gives the reference's register roles. */
/* ADDRESS: GOLDTL 0x0046f4c0 */
/* ADDRESS: GOLDDETL 0x00462a20 */
void d2_ReorderControlStack(int slot)
{
	D2_STACK_ELEMENT_SLOT* s;
	int i;
	int free;

	free = -1;
	i = d2_ELEMENT_CAPACITY - 1;
	s = (D2_STACK_ELEMENT_SLOT*) &((D2_CONTROL_TL*) d2_Controls)[slot];
	do {
		if (((D2_STACK_ELEMENT_SLOT**) d2_ZOrderStack)[i] == s) {
			if (free != -1) {
				((D2_STACK_ELEMENT_SLOT**) d2_ZOrderStack)[free] = ((D2_STACK_ELEMENT_SLOT**) d2_ZOrderStack)[i];
				memmove(
					&((D2_STACK_ELEMENT_SLOT**) d2_ZOrderStack)[i],
					&((D2_STACK_ELEMENT_SLOT**) d2_ZOrderStack)[i + 1],
					(d2_ELEMENT_CAPACITY - 2) * 4 - i * 4
				);
			}
			return;
		}
		if (((D2_STACK_ELEMENT_SLOT**) d2_ZOrderStack)[i] != 0 && free == -1) {
			free = i + 1;
		}
		i--;
	} while (i > 0);
}

#endif

/* --- d2_BringWindowToFront.c --- */

typedef struct {
	int id;
	char pad04[0x40 - 0x4];
	struct D2_WIN* parent;
	char pad44[0x2f4 - 0x44];
} D2_ZORDER_ELEMENT;

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00472fc0 */
/* ADDRESS: GOLDDE 0x00472fd0 */
void d2_BringWindowToFront(int win)
{
	GOLD_GUI_WINDOW* w;
	GuiEnt* tmp[0x181];
	int i;
	int first;
	int last;
	int n;

	first = -1;
	last = -1;
	w = &d2_Windows[win];
	for (i = 0x2ff; i >= 0; i--) {
		if (((GuiEnt**) d2_ZOrderStack)[i] != 0 && ((GuiEnt**) d2_ZOrderStack)[i]->id == w->id) {
			last = i;
			break;
		}
		if (((GuiEnt**) d2_ZOrderStack)[i] != 0 && ((GuiEnt**) d2_ZOrderStack)[i]->parent == (void*) w && first == -1) {
			first = i;
		}
	}
	if (first == -1) {
		first = last;
	}
	n = (first - last) * 4 + 4;
	memcpy(tmp, &d2_ZOrderStack[last], n);
	memmove(&d2_ZOrderStack[last], &d2_ZOrderStack[first + 1], 0xbf8 - first * 4);
	for (i = 0x2ff; i >= 0; i--) {
		if (d2_ZOrderStack[i] != 0) {
			break;
		}
	}
	memcpy(&d2_ZOrderStack[i + 1], tmp, n);
	for (i = 0; i < w->count; i++) {
		d2_ReorderControlStack(w->list[i]);
	}
}
#else
/* ADDRESS: GOLDTL 0x0046f540 */
/* ADDRESS: GOLDDETL 0x00462aa0 */
void d2_BringWindowToFront(int win)
{
	D2_WIN* w;
	D2_ZORDER_ELEMENT* tmp[0x181];
	int i;
	int first;
	int last;
	int n;

	first = -1;
	last = -1;
	w = &((D2_WIN*) d2_Windows)[win];
	for (i = d2_ELEMENT_CAPACITY - 1; i >= 0; i--) {
		if (((D2_ZORDER_ELEMENT**) d2_ZOrderStack)[i] != 0 &&
			((D2_ZORDER_ELEMENT**) d2_ZOrderStack)[i]->id == w->slot) {
			last = i;
			break;
		}
		if (((D2_ZORDER_ELEMENT**) d2_ZOrderStack)[i] != 0 && ((D2_ZORDER_ELEMENT**) d2_ZOrderStack)[i]->parent == w &&
			first == -1) {
			first = i;
		}
	}
	if (first == -1) {
		first = last;
	}
	n = (first - last) * 4 + 4;
	memcpy(tmp, &((D2_ZORDER_ELEMENT**) d2_ZOrderStack)[last], n);
	memmove(
		&((D2_ZORDER_ELEMENT**) d2_ZOrderStack)[last],
		&((D2_ZORDER_ELEMENT**) d2_ZOrderStack)[first + 1],
		(d2_ELEMENT_CAPACITY - 2) * 4 - first * 4
	);
	for (i = d2_ELEMENT_CAPACITY - 1; i >= 0; i--) {
		if (((D2_ZORDER_ELEMENT**) d2_ZOrderStack)[i] != 0) {
			break;
		}
	}
	memcpy(&((D2_ZORDER_ELEMENT**) d2_ZOrderStack)[i + 1], tmp, n);
	for (i = 0; i < w->count; i++) {
		d2_ReorderControlStack(w->children[i]);
	}
}
#endif

/* --- d2_InsertControlAfterWindow.c --- */
#if !defined(REBREW_GOLD)

typedef struct D2_90_Slot {
	int id;
	int used;
	int value;
	int pad0c;
	int x;
	int y;
	int w;
	int h;
	int type;
	char pad24[0x30 - 0x24];
	int top;
	int bottom;
	char pad38[0x40 - 0x38];
	char* link;
	int pad44;
	int hidden48;
	int hidden4c;
	char* owner;
	char pad54[0x88 - 0x54];
	int result;
	char pad8c[0x2f4 - 0x8c];
} D2_90_Slot;
/* SIZE 0x2f4 */

/* GOLDDETL native has no bound test before either memmove (0x462bf7). */
#if defined(REBREW_GOLDDETL)
#define MOVE_BOUND_CHECK 1
#else
#define MOVE_BOUND_CHECK (i < d2_ELEMENT_CAPACITY - 1)
#endif
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0046f650 */
/* ADDRESS: GOLDDETL 0x00462bb0 */
void d2_InsertControlAfterWindow(int slot, void* parent)
{
	int i;
	D2_90_Slot* p;

	for (i = 0; i < d2_ELEMENT_CAPACITY - 1; i++) {
		if (((D2_90_Slot**) d2_ZOrderStack)[i] == (D2_90_Slot*) &((D2_CONTROL_TL*) d2_Controls)[slot]) {
			if (i == d2_ELEMENT_CAPACITY - 1) {
				((D2_90_Slot**) d2_ZOrderStack)[d2_ELEMENT_CAPACITY - 1] = 0;
			}
			else if (MOVE_BOUND_CHECK) {
				memmove(
					&((D2_90_Slot**) d2_ZOrderStack)[i],
					&((D2_90_Slot**) d2_ZOrderStack)[i + 1],
					(d2_ELEMENT_CAPACITY - 2) * 4 - i * 4
				);
			}
			break;
		}
	}
	for (i = d2_ELEMENT_CAPACITY - 1; i >= 0; i--) {
		p = ((D2_90_Slot**) d2_ZOrderStack)[i];
		if (p && ((p->link == parent && p->type != 0x40) || p->id == *(int*) ((char*) parent + 0x27c))) {
			break;
		}
	}
	if (i >= 0) {
		if (MOVE_BOUND_CHECK) {
			memmove(
				&((D2_90_Slot**) d2_ZOrderStack)[i + 2],
				&((D2_90_Slot**) d2_ZOrderStack)[i + 1],
				(d2_ELEMENT_CAPACITY - 2) * 4 - i * 4
			);
		}
		((D2_90_Slot**) d2_ZOrderStack)[i + 1] = (D2_90_Slot*) &((D2_CONTROL_TL*) d2_Controls)[slot];
	}
	else {
		ReportMessage("Toby, wir haben ein Problem...");
	}
}
#endif
#endif

/* --- d2_AddElementToWindow.c --- */

void d2_ReorderControlInWindow(int, void*);
void d2_GetWindowBorderSize(void*, int*, int*);

#if defined(REBREW_GOLD)
int d2_CreateElement(short x, short y, int type);
/* ADDRESS: GOLD 0x004731c0 */
/* ADDRESS: GOLDDE 0x004731d0 */
int d2_AddElementToWindow(short x, short y, int image, int window)
{
	GOLD_GUI_WINDOW* owner;
	int index;
	int height;

	owner = &d2_Windows[window];
	window = 0;
	if (!owner->active) {
		return -1;
	}
	if (owner->count >= 0x180) {
		ReportMessage("Too many objects on window!");
		return -1;
	}
	owner->list[owner->count] =
		d2_CreateElement(x + owner->x - *(short*) ((char*) owner + 0x258), y + owner->y - (short) owner->scroll, image);
	index = owner->list[owner->count];
	if (index != -1) {
		d2_ReorderControlInWindow(index, (char*) owner);
		d2_Controls[index].parent = (void*) owner;
		d2_Controls[index].f22 = 0;
		d2_Controls[index].f24 = d2_ScreenHeight;
		d2_Controls[index].f1e = 0;
		d2_Controls[index].f20 = d2_ViewportWidth;
		d2_Controls[index].f40 = d2_Controls[owner->id].f40;
		*(int*) ((char*) &d2_Controls[index] + 0x38) = *(int*) ((char*) &d2_Controls[owner->id] + 0x38);
		++owner->count;
		d2_GetWindowBorderSize(owner, &window, &image);
		height = d2_Controls[index].f16;
		if (y + height > *(int*) ((char*) owner + 0x244)) {
			*(int*) ((char*) owner + 0x244) = y + window * 2 + height;
		}
	}
	return index;
}
#else
/* ADDRESS: GOLDTL 0x0046f740 */
/* ADDRESS: GOLDDETL 0x00462ca0 */
int d2_AddElementToWindow(int x, int y, int resourceId, int win)
{
	D2_WIN* w;
	int id;

	w = &((D2_WIN*) d2_Windows)[win];
	if (!w->active) {
		return -1;
	}
	if (w->count >= 0x180) {
		ReportMessage("Too many objects on window!");
		return -1;
	}
	w->children[w->count] =
		d2_CreateElement(w->left - (*(int*) &w->pad3c[0x22c]) + x, w->top - (*(int*) &w->pad3c[0x21c]) + y, resourceId);
	id = w->children[w->count];
	if (id != -1) {
		d2_AddWindowChild(id, win);
	}
	return id;
}
#endif

/* --- d2_AddWindowImage.c --- */

/* SIZE 0x3cc */
typedef struct {
	int i[0x2f4 / 4];
} D2_WIN_IMAGE_ENT;
/* SIZE 0x2f4 */

#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif

void d2_GetWindowBorderSize(void*, int*, int*);
void d2_InsertControlAfterWindow(int slot, void* parent);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00473340 */
/* ADDRESS: GOLDDE 0x00473350 */
int d2_AddWindowImage(short x, short y, int image, int window_id, int context)
{
	GOLD_GUI_WINDOW* window;
	int element;

	window = &d2_Windows[window_id];
	if (window->active == 0) {
		return -1;
	}
	if (window->count >= 0x180) {
		ReportMessage("Too many objects on window!");
		return -1;
	}
	window->list[window->count] = d2_CreateElement((window->x + x), (window->y - (short) window->scroll + y), image);
	element = window->list[window->count];
	if (element != -1) {
		d2_ReorderControlInWindow(element, (void*) window);
		d2_Controls[element].parent = (void*) window;
		d2_Controls[element].f22 = 0;
		d2_Controls[element].f24 = d2_ScreenHeight;
		d2_Controls[element].f1e = 0;
		d2_Controls[element].f20 = d2_ViewportWidth;
		d2_Controls[element].f40 = d2_Controls[window->id].f40;
		*(int*) ((char*) &d2_Controls[element] + 0x38) = *(int*) ((char*) &d2_Controls[window->id] + 0x38);
		d2_SetElementScale(element, context);
		window->count++;
		d2_GetWindowBorderSize((void*) window, (int*) &x, &window_id);
		if (y + d2_Controls[element].f16 > *(int*) ((char*) window + 0x244)) {
			*(int*) ((char*) window + 0x244) = y + *(int*) &x * 2 + d2_Controls[element].f16;
		}
	}
	return element;
}
#else
/* ADDRESS: GOLDTL 0x0046f7e0 */
/* ADDRESS: GOLDDETL 0x00462d40 */
int d2_AddWindowImage(int x, int y, int resourceId, int win, int scaleType)
{
	D2_WIN* w;
	int id;

	w = &((D2_WIN*) d2_Windows)[win];
	if (w->active == 0) {
		return -1;
	}
	if (w->count >= 0x180) {
		ReportMessage("Too many objects on window!");
		return -1;
	}
	w->children[w->count] =
		d2_CreateElement((short) (w->left + x), (short) (w->top - (*(int*) &w->pad3c[0x21c]) + y), resourceId);
	id = w->children[w->count];
	if (id != -1) {
		d2_InsertControlAfterWindow(id, w);
		(*(int*) &((D2_CONTROL_TL*) d2_Controls)[id].parent) = (int) w;
		(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_top) = 0;
		(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_bottom) = d2_ScreenHeight;
		(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_left) = 0;
		(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_right) = d2_ViewportWidth;
		(*&((D2_CONTROL_TL*) d2_Controls)[id].value_050) = (*&((D2_CONTROL_TL*) d2_Controls)[w->slot].value_050);
		(*&((D2_CONTROL_TL*) d2_Controls)[id].value_048) = (*&((D2_CONTROL_TL*) d2_Controls)[w->slot].value_048);
		d2_SetElementScale(id, scaleType);
		w->count++;
		if ((*&((D2_CONTROL_TL*) d2_Controls)[id].height) + y > (*(int*) &w->pad3c[0x218])) {
			(*(int*) &w->pad3c[0x218]) = (*&((D2_CONTROL_TL*) d2_Controls)[id].height) + y;
		}
	}
	return id;
}
#endif

/* --- d2_SetLabelText.c --- */

#ifdef REBREW_GOLD
int d2_MeasureTextWidth(char* text, int font);
#else
int d2_MeasureTextWidth(char* text, int font);
#endif

/* ADDRESS: GOLD 0x004734c0 */
/* ADDRESS: GOLDTL 0x0046f940 */
/* ADDRESS: GOLDDETL 0x00462ea0 */
/* ADDRESS: GOLDDE 0x004734d0 */
void d2_SetLabelText(int index, char* text)
{
	const char* source;
	char* destination;
	char c;

	source = text;
	destination = (char*) ((D2_GUI_CONTROL*) d2_Controls)[index].value_088;
	do {
		c = *source++;
		*destination++ = c;
	} while (c != 0);
	if (((D2_GUI_CONTROL*) d2_Controls)[index].value_06c == 0 &&
		((D2_GUI_CONTROL*) d2_Controls)[index].value_070 == 0) {
		((D2_GUI_CONTROL*) d2_Controls)[index].width =
			d2_MeasureTextWidth(text, ((D2_GUI_CONTROL*) d2_Controls)[index].font);
	}
}

/* --- d2_SetControlText.c --- */

#if defined(REBREW_GOLD)
void* d2_GetResourceBankEntry(void*, unsigned short);
int d2_MeasureTextWidth(char*, int);
#include <string.h>

/* ADDRESS: GOLD 0x00473530 */
/* ADDRESS: GOLDDE 0x00473540 */
void d2_SetControlText(int id, char* text)
{
	GuiEnt* entry;
	char* left;
	char* right;
	int idx;
	int unused;
	int data;

	idx = id;
	entry = &d2_Controls[idx];
	if (entry->kind == d2_CONTROL_TEXT_BUTTON) {
		data = (int) entry->data;
		left = (char*) d2_GetResourceBankEntry((void*) data, 0);
		right = (char*) d2_GetResourceBankEntry((void*) data, 1);
		id = d2_MeasureTextWidth(text, d2_DefaultFontId) + ((SHP_SHAPE_HEADER*) right)->f_6.u16 + 4 +
			 ((SHP_SHAPE_HEADER*) left)->f_6.u16;
		strncpy((char*) entry + 0x7c, text, 0x3f);
		d2_Controls[idx].w = id;
		return;
	}
	if (!d2_QueryElementResourceSize(id, &id, &unused)) {
		id = 0x18;
	}
	strncpy((char*) &d2_Controls[idx] + 0x7c, text, 0x3f);
	entry = &d2_Controls[idx];
	if (*(int*) ((char*) entry + 0x5c) == 0) {
		d2_Controls[idx].w = (d2_MeasureTextWidth(text, entry->font) + id + 6);
	}
	else {
		entry->w = id;
	}
}
#else
typedef struct {
	int i[0x2f4 / 4];
} D2_CTRL_TEXT_ENT;
/* SIZE 0x2f4 */

#include "Develop/DieGildeAddOn/game/game_data.h"

void* d2_GetBankEntry(char* p, int i);
int d2_MeasureTextWidth(char* s, int font);
int d2_GetElementResourceSize(int slot, int* w, int* h);
/* ADDRESS: GOLDTL 0x0046f9b0 */
/* ADDRESS: GOLDDETL 0x00462f10 */
void d2_SetControlText(int idx, char* text)
{
	D2_CTRL_TEXT_ENT* e;
	int w;
	int h;
	int c;
	D2_SHAPE_ENTRY* p0;
	D2_SHAPE_ENTRY* p1;

	e = (D2_CTRL_TEXT_ENT*) &((D2_CONTROL_TL*) d2_Controls)[idx];
	if (((D2_CONTROL_TL*) e)->kind == d2_CONTROL_TEXT_BUTTON) {
		c = *(int*) &((D2_CONTROL_TL*) e)->data;
		p0 = d2_GetBankEntry((char*) c, 0);
		p1 = d2_GetBankEntry((char*) c, 1);
		w = d2_MeasureTextWidth(text, d2_DefaultFontId) + p1->f_2.u16 + p0->f_2.u16 + 4;
		strncpy((char*) e + 0x8c, text, 0x3f);
		((D2_CONTROL_TL*) d2_Controls)[idx].width = w;
		return;
	}
	if (d2_GetElementResourceSize(idx, &w, &h) == 0) {
		w = 0x18;
	}
	strncpy((char*) (D2_CTRL_TEXT_ENT*) &((D2_CONTROL_TL*) d2_Controls)[idx] + 0x8c, text, 0x3f);
	if (((D2_CONTROL_TL*) d2_Controls)[idx].value_06c == 0) {
		((D2_CONTROL_TL*) d2_Controls)[idx].width =
			d2_MeasureTextWidth(text, ((D2_CONTROL_TL*) d2_Controls)[idx].font) + w + 6;
	}
	else {
		((D2_CONTROL_TL*) d2_Controls)[idx].width = w;
	}
}
#endif

/* --- d2_ShowTxt.c --- */
/* Private TL field views are inferred from native accesses; they allocate no storage. */

#ifdef REBREW_GOLD
typedef GuiWin D2_TEXT_WINDOW;
typedef GuiEnt D2_TEXT_ENTRY;
#define D2E_w w
#define D2E_f16 f16
#define D2E_f1c f1c
#define D2E_f1e f1e
#define D2E_f20 f20
#define D2E_f22 f22
#define D2E_f24 f24
#define D2E_f40 f40
#define D2E_bild_offset bild_offset
typedef short D2_TEXT_COORD;

#include "Develop/Units/d2.v1/gold_window.h"

int d2_MeasureTextWidth(char* text, int font);
void d2_ReorderControlInWindow(int id, void* parent);

#define d2_TEXT_WINDOWS ((D2_TEXT_WINDOW*) d2_Windows)
#define d2_TEXT_ENTRIES d2_Controls
#define d2_TEXT_ERROR "Too many objects on window!"
#define d2_TEXT_DEFAULT_FONT d2_DefaultFontId
#define d2_TEXT_TAG "d2:ShowTxt"
#define d2_TEXT_ALLOCATE_INDEX d2_AllocGuiElement
#define d2_TEXT_MEASURE d2_MeasureTextWidth
#define d2_TEXT_INSERT d2_ReorderControlInWindow
#else
/* Field spellings follow the existing Gold view's roles, not TL offsets. */
typedef struct D2_TEXT_WINDOW {
	char pad00[4];
	int x;
	int y;
	int width;
	int height;
	char pad14[0x28 - 0x14];
	int* list;
	int count;
	char pad30[0x254 - 0x30];
	int max_height;
	int scroll;
	char pad25c[0x27c - 0x25c];
	int id;
	char pad280[0x28c - 0x280];
	int font;
	int active;
	char pad294[0x3cc - 0x294];
} D2_TEXT_WINDOW;

typedef D2_CONTROL_TL D2_TEXT_ENTRY;
#define D2E_w width
#define D2E_f16 height
#define D2E_f1c mode
#define D2E_f1e clip_left
#define D2E_f20 clip_right
#define D2E_f22 clip_top
#define D2E_f24 clip_bottom
#define D2E_f40 value_050
#define D2E_bild_offset value_088

typedef int D2_TEXT_COORD;

#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];

int d2_MeasureTextWidth(char* text, int font);
void d2_InsertControlAfterWindow(int slot, void* parent);

#define d2_TEXT_WINDOWS ((D2_TEXT_WINDOW*) d2_Windows)
#define d2_TEXT_ENTRIES ((D2_TEXT_ENTRY*) d2_Controls)
#define d2_TEXT_ERROR "Too many objects on window!"
#define d2_TEXT_DEFAULT_FONT d2_DefaultFontId
#define d2_TEXT_TAG "d2:ShowTxt"
#define d2_TEXT_ALLOCATE_INDEX d2_AllocateElement
#define d2_TEXT_MEASURE d2_MeasureTextWidth
#define d2_TEXT_INSERT d2_InsertControlAfterWindow
#endif

#ifdef REBREW_GOLD
typedef char D2_TEXT_WINDOW_SIZE_CHECK[sizeof(D2_TEXT_WINDOW) == 0x3c4 ? 1 : -1];
typedef char D2_TEXT_ENTRY_SIZE_CHECK[sizeof(D2_TEXT_ENTRY) == 0x2ec ? 1 : -1];
#else
typedef char D2_TEXT_WINDOW_SIZE_CHECK[sizeof(D2_TEXT_WINDOW) == 0x3cc ? 1 : -1];
typedef char D2_TEXT_ENTRY_SIZE_CHECK[sizeof(D2_TEXT_ENTRY) == 0x2f4 ? 1 : -1];
#endif

/* Inferred from allocation label d2:ShowTxt, not an attested C identifier. */
/* ADDRESS: GOLD 0x00473640 */
/* ADDRESS: GOLDTL 0x0046fac0 */
/* ADDRESS: GOLDDETL 0x00463020 */
/* ADDRESS: GOLDDE 0x00473650 */
int d2_ShowTxt(D2_TEXT_COORD x, D2_TEXT_COORD y, char* text, int win)
{
	D2_TEXT_WINDOW* w;
	int id;

	w = &d2_TEXT_WINDOWS[win];
	if (w->active == 0) {
		return -1;
	}
	if (w->count >= 0x180) {
		ReportMessage(d2_TEXT_ERROR);
		return -1;
	}
	id = d2_TEXT_ALLOCATE_INDEX();
	d2_TEXT_ENTRIES[id].D2E_bild_offset = (int) m_alloc(0x101, d2_TEXT_TAG);
	if (d2_TEXT_ENTRIES[id].D2E_bild_offset == 0) {
		return -1;
	}
	strcpy((char*) d2_TEXT_ENTRIES[id].D2E_bild_offset, text);
	if (w->font != 0) {
		d2_TEXT_ENTRIES[id].font = w->font;
	}
	else {
		d2_TEXT_ENTRIES[id].font = d2_TEXT_DEFAULT_FONT;
	}
	d2_TEXT_ENTRIES[id].kind = 0x43;
	d2_TEXT_ENTRIES[id].x = w->x + x;
	d2_TEXT_ENTRIES[id].y = w->y - w->scroll + y;
	d2_TEXT_ENTRIES[id].D2E_w = d2_TEXT_MEASURE(text, d2_TEXT_ENTRIES[id].font) + 0x60;
#ifdef REBREW_GOLD
	d2_TEXT_ENTRIES[id].D2E_f16 = d2_FontHeight;
#else
	d2_TEXT_ENTRIES[id].D2E_f16 = *(unsigned short*) ((char*) d2_GetResourceData(d2_TEXT_ENTRIES[id].font) + 8);
#endif
	d2_TEXT_ENTRIES[id].D2E_f1c = 2;
	d2_TEXT_ENTRIES[id].parent = w;
	d2_TEXT_ENTRIES[id].data = (char*) w;
	d2_TEXT_ENTRIES[id].D2E_f22 = w->y;
	d2_TEXT_ENTRIES[id].D2E_f24 = w->height + w->y;
	d2_TEXT_ENTRIES[id].D2E_f1e = w->x;
	d2_TEXT_ENTRIES[id].D2E_f20 = w->width + w->x;
	d2_TEXT_ENTRIES[id].D2E_f40 = d2_TEXT_ENTRIES[w->id].D2E_f40;
#ifdef REBREW_GOLD
	*(unsigned char*) ((char*) &d2_TEXT_ENTRIES[id] + 0x7c) = 0;
	if (d2_TEXT_ENTRIES[id].D2E_f16 + y > *(int*) ((char*) w + 0x244)) {
		*(int*) ((char*) w + 0x244) = d2_TEXT_ENTRIES[id].D2E_f16 + y;
	}
#else
	if (d2_TEXT_ENTRIES[id].D2E_f16 + y > w->max_height) {
		w->max_height = d2_TEXT_ENTRIES[id].D2E_f16 + y;
	}
#endif
	d2_TEXT_INSERT(id, w);
	w->list[w->count] = id;
	w->count++;
	return id;
}

/* --- d2_CreateShowTxtElement.c --- */

typedef struct {
	int i[0x2f4 / 4];
} D2_SHOWTXT_ENT;
/* SIZE 0x2f4 */

#if defined(REBREW_GOLD)
#include "Develop/Units/m_alloc/m_alloc.h"

#define SHOWTXT_ENTRY(i) (((D2_CONTROL_GOLD*) d2_Controls)[i])
#define SHOWTXT_FIELD(i, member) (SHOWTXT_ENTRY(i).member)
#define SHOWTXT_TEXT(i) SHOWTXT_FIELD(i, value_078)
#define SHOWTXT_ALLOCATE d2_AllocGuiElement
#define SHOWTXT_TAG "d2:ShowTxt"
/* These four-byte globals supply the low-word views stored in Gold controls. */
#define SHOWTXT_FONT d2_DefaultFontId
#define SHOWTXT_HEIGHT d2_FontHeight
#define SHOWTXT_SCREEN_HEIGHT d2_ScreenHeight
#define SHOWTXT_SCREEN_WIDTH d2_ViewportWidth
#define SHOWTXT_MEASURE d2_MeasureTextWidth
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

int d2_MeasureTextWidth(char*, int);

#define SHOWTXT_ENTRY(i) (((D2_CONTROL_TL*) d2_Controls)[i])
#define SHOWTXT_FIELD(i, member) (*(int*) &SHOWTXT_ENTRY(i).member)
#define SHOWTXT_TEXT(i) SHOWTXT_FIELD(i, value_088)
#define SHOWTXT_ALLOCATE d2_AllocateElement
#define SHOWTXT_TAG "d2:ShowTxt"
#define SHOWTXT_FONT d2_DefaultFontId
#define SHOWTXT_HEIGHT d2_FontHeight
#define SHOWTXT_SCREEN_HEIGHT d2_ScreenHeight
#define SHOWTXT_SCREEN_WIDTH d2_ViewportWidth
#define SHOWTXT_MEASURE d2_MeasureTextWidth
#endif

/* ADDRESS: GOLDTL 0x0046fcd0 */
/* ADDRESS: GOLDDETL 0x00463230 */
/* ADDRESS: GOLDDE 0x00473860 */
int d2_CreateShowTxtElement(D2_GUI_COORD xpos, D2_GUI_COORD ypos, char* name)
{
	int idx;
	char c;
	char* s;
	char* d;

	idx = SHOWTXT_ALLOCATE();
	SHOWTXT_TEXT(idx) = (int) m_alloc(0x101, SHOWTXT_TAG);
	if (SHOWTXT_TEXT(idx) == 0) {
		return -1;
	}
	s = name;
	d = (char*) SHOWTXT_TEXT(idx);
	do {
		c = *s;
		s++;
		*d = c;
		d++;
	} while (c != 0);
	memcpy(&SHOWTXT_FIELD(idx, font), &SHOWTXT_FONT, sizeof(SHOWTXT_FIELD(idx, font)));
	SHOWTXT_FIELD(idx, kind) = 0x43;
	SHOWTXT_FIELD(idx, x) = xpos;
	SHOWTXT_FIELD(idx, y) = ypos;
	SHOWTXT_FIELD(idx, width) = SHOWTXT_MEASURE(name, SHOWTXT_FIELD(idx, font)) + 0x60;
	memcpy(&SHOWTXT_FIELD(idx, height), &SHOWTXT_HEIGHT, sizeof(SHOWTXT_FIELD(idx, height)));
	SHOWTXT_FIELD(idx, mode) = 2;
	SHOWTXT_FIELD(idx, clip_top) = 0;
	SHOWTXT_FIELD(idx, clip_bottom) = SHOWTXT_SCREEN_HEIGHT;
	SHOWTXT_FIELD(idx, clip_left) = 0;
	SHOWTXT_FIELD(idx, clip_right) = SHOWTXT_SCREEN_WIDTH;
	return idx;
}

/* --- d2_AddWindowText.c --- */
#if !defined(REBREW_GOLD)

/* SIZE 0x3cc */

typedef struct {
	int i[0x2f4 / 4];
} d2_AddWindowText_Ent;
/* SIZE 0x2f4 */

void d2_InsertControlAfterWindow(int slot, void* parent);

/* ADDRESS: GOLDTL 0x0046fdf0 */
/* ADDRESS: GOLDDETL 0x00463350 */
int d2_AddWindowText(int x, int y, char* text, int win)
{
	D2_WIN* w;
	int id;

	w = &((D2_WIN*) d2_Windows)[win];
	if (w->active == 0) {
		return -1;
	}
	if (w->count >= 0x180) {
		ReportMessage("Too many objects on window!");
		return -1;
	}
	id = d2_AllocateElement();
	strcpy(((char*) &((D2_CONTROL_TL*) d2_Controls)[id] + 0x90), text);
	if ((*(int*) &w->pad280[12]) != 0) {
		(*&((D2_CONTROL_TL*) d2_Controls)[id].font) = (*(int*) &w->pad280[12]);
	}
	else {
		(*&((D2_CONTROL_TL*) d2_Controls)[id].font) = d2_DefaultFontId;
	}
	(*&((D2_CONTROL_TL*) d2_Controls)[id].kind) = 0x46;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].x) = w->left + x;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].y) = w->top - (*(int*) &w->pad3c[0x21c]) + y;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].width) =
		d2_MeasureTextWidth(text, (*&((D2_CONTROL_TL*) d2_Controls)[id].font)) + 0x60;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].height) = d2_FontHeight;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].mode) = 2;
	(*(int*) &((D2_CONTROL_TL*) d2_Controls)[id].parent) = (int) w;
	(*(int*) &((D2_CONTROL_TL*) d2_Controls)[id].data) = (int) w;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_top) = 0;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_bottom) = d2_ScreenHeight;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_left) = 0;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_right) = d2_ViewportWidth;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].value_050) = (*&((D2_CONTROL_TL*) d2_Controls)[w->slot].value_050);
	d2_InsertControlAfterWindow(id, w);
	w->children[w->count] = id;
	w->count++;
	return id;
}
#endif

/* --- d2_SetEditControlText.c --- */

typedef struct D2_98_Slot {
	char pad0[0x18];
	int w;
	char pad1c[0x40 - 0x1c];
	char* link;
	char pad44[0x84 - 0x44];
	int font;
	int pad88;
	char* buf;
	char copy[0x40];
	int len;
	char padd4[0x2f4 - 0xd4];
} D2_98_Slot;
/* SIZE 0x2f4 */

int d2_MeasureTextWidth(char* text, int font);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00473b20 */
/* ADDRESS: GOLDDE 0x00473b30 */
void d2_SetEditControlText(int slot, char* text)
{
	GuiEnt* s;
	char* par;
	int n;

	s = &d2_Controls[slot];
	par = (char*) s->parent;
	if (par && s->buf) {
		if (s->u.edit.len) {
			memmove(
				s->buf,
				s->buf + s->u.edit.len,
				strlen(*(char**) (par + 0x2c)) - (s->buf - *(char**) (par + 0x2c)) + 1
			);
		}
		n = strlen(text);
		s->u.edit.len = n;
		memmove(s->buf + n, s->buf, strlen(*(char**) (par + 0x2c)) - (s->buf - *(char**) (par + 0x2c)) + 1);
		memcpy(s->buf, text, n);
		s->w = d2_MeasureTextWidth(text, s->font);
		strcpy(s->u.edit.copy, text);
	}
}
#else
/* ADDRESS: GOLDTL 0x0046ff90 */
/* ADDRESS: GOLDDETL 0x004634f0 */
void d2_SetEditControlText(int slot, char* text)
{
	D2_98_Slot* s;
	char* par;
	int n;

	s = &((D2_98_Slot*) d2_Controls)[slot];
	par = s->link;
	if (par && s->buf) {
		if (s->len) {
			memmove(s->buf, s->buf + s->len, strlen(*(char**) (par + 0x3c)) - (s->buf - *(char**) (par + 0x3c)) + 1);
		}
		n = strlen(text);
		s->len = n;
		memmove(s->buf + n, s->buf, strlen(*(char**) (par + 0x3c)) - (s->buf - *(char**) (par + 0x3c)) + 1);
		memcpy(s->buf, text, n);
		s->w = d2_MeasureTextWidth(text, s->font);
		strcpy(s->copy, text);
	}
}
#endif

/* --- d2_FrameTimerCallback.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern int d2_PreviousFrameCounter;
extern int d2_RenderedFrameCounter;

/* ADDRESS: GOLDTL 0x00470080 */
void __stdcall d2_FrameTimerCallback(int timerId, int msg, int userData, int reserved1, int reserved2)
{
	int previous;

	previous = d2_RenderedFrameCounter;
	d2_RenderedFrameCounter = 0;
	d2_PreviousFrameCounter = previous;
}
#endif

/* --- d2_Open.c --- */

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/m_alloc/m_alloc.h"

int d2_LockSurface(void* surface);
void d2_ClearSurface(void* surface);
int d2_UnlockSurface(void* surface);
char* d2_SelectFont(int id);

#include "Develop/Units/d2.v1/gold_window.h"
extern int d2_MainHwnd;
extern GuiObj d2_Forms[];
extern int d2_PixelFormatCode;
extern int dd_PixelFormatCode;
extern FILE* d2_ResourceFile;
extern char d2_ResourceFilePath[];
extern char d2_ResourceBaseDir[];
extern int d2_ResourceCount;
extern signed char d2_ResourceResolutionTier;
extern float d2_UiCenterScale;
extern int d2_ScreenHalfWidth;
extern int d2_ScreenHalfHeight;
extern int d3_ScreenWidth;
extern int d3_ScreenHeight;
extern int g_631208;
extern int g_631210;
extern int d2_WinIconsResourceId;
extern int d2_SliderInputResourceId;
extern int d2_ButtonPulldownResourceId;
extern int d2_MiscResourceId;
extern int d2_MouseCursorResourceId;
extern int d2_ExtraSymbolsResourceId;
extern int d2_HeadlineGoldBigResourceId;

#define OPEN_FONT "_FONT"
#else
extern int d2_MainHwnd;
extern char* d2_DirtyRectBuffers;
extern char* d2_RedrawInfo1;
extern char* d2_RedrawInfo2;
extern unsigned int d3_MaxTextureWidth;
extern unsigned int d3_CapsMaxTextureDim;
extern int d2_MaxTextureSize;
extern int d2_UseDxt5Textures;
extern int g_14ce77c;
extern signed char d2_CreateSurfFlagBit1;
extern signed char d2_CreateSurfFlagBit5;
extern int d2_MaxBmpTextureSize;
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/Units/d2.v1/d2_window_view.h"

extern FILE* d2_ResourceFile;
extern char d2_ResourceFilePath[];
extern char d2_ResourceBaseDir[];
extern int d2_ExcludedShapeCount;
extern char* d2_ExcludedShapeNames;
extern int d2_DefaultShapeSurfaceFmt;
#include "Develop/Units/d2.v1/d2_capacity.h"
#include "Develop/Units/d2.v1/d2_surface.h"
extern int d2_WinIconsResourceId;
extern int d2_SliderInputResourceId;
extern int d2_ButtonPulldownResourceId;
extern int d2_MiscResourceId;
extern int d2_MouseCursorResourceId;
extern int d2_ExtraSymbolsResourceId;
extern int d3_ScreenWidth;
extern int d3_ScreenHeight;

int d2_Show(int idx, char* path);
void d2_InitQuadVertexBuffer(void);
void d2_SetClipRect(int left, int top, int right, int bottom);
int shp_InitRenderState(int windowHandle, int screenWidth);
void* d2_CreateSurface(int* info, int kind);
void d2_GetSurfaceDesc(int win, char* buf);
int d2_LockSurface(void* win);
void d2_ClearSurface(void* win);
int d2_UnlockSurface(void* win);
int d2_WriteSurfacePixel(int x, int y, unsigned char r, unsigned char g, unsigned char b, void* win);
char* d2_SelectFont(int handle);
void* d3_LoadTextureWithDefaultTint(const char* name, int force_full_resolution);
#include "Develop/Units/d2.v1/d2_gui.h"
#endif

/* ADDRESS: GOLD 0x00473c00 */
/* ADDRESS: GOLDTL 0x004700a0 */
/* ADDRESS: GOLDDETL 0x004635e0 */
/* ADDRESS: GOLDDE 0x00473c10 */
int d2_Open(int windowHandle, int screenWidth, int screenHeight, char* projectName, char* resourceSubpath)
{
#if defined(REBREW_GOLD)
	char path[0x100];
	int descriptor[0x40 / sizeof(int)];
	int screen_info[0x7c / sizeof(int)];
	int temporary_info[0x7c / sizeof(int)];
	char* separator;
	int i;
	int j;
	char c;

	d2_MainHwnd = 0;
	d2_ZOrderStack = m_alloc(0xc00, "d2:zorder");
	d2_Controls = m_alloc(0x8c400, "d2:obj");
	d2_FileObjTable = m_alloc(0x2a000, "d2:fileobj");
	g_6ed994 = m_alloc(0x3000, "d2:d2_RedrawInfo0");
	g_6ed998 = m_alloc(0x3000, "d2:d2_RedrawInfo1");
	d2_RedrawInfo2 = m_alloc(0x3000, "d2:d2_RedrawInfo2");
	d2_DirtyRects = m_alloc(0x3c00, "d2:RedrawInfoVirtual");
	memset(d2_Windows, 0, 0x16980);
	*(int*) d2_Controls = 0;
	*(int*) d2_FileObjTable = 0;
	d2_ZOrderStack[0] = 0;
	memset(&d2_DirtyMaxX, 0, 0x10);
	memset(d2_OverlaySprites, 0, 0x80);
	for (i = 0; i < 0x30; i++) {
		*(int*) &d2_Forms[i] = i;
	}
	for (i = 0; i < 0x60; i++) {
		*(int*) &d2_Windows[i] = i;
	}
	for (i = 0; i < 0x300; i++) {
		((D2_CONTROL_GOLD*) d2_Controls)[i].value_000 = i;
	}
	d2_PixelFormatCode = dd_PixelFormatCode;
	if (d2_ResourceFile) {
		return 0;
	}
	sprintf(path, "%sgfx\\%s", projectName, resourceSubpath);
	i = 0;
	do {
		c = path[i];
		d2_ResourceFilePath[i] = c;
		i++;
	} while (c);
	i = 0;
	do {
		c = path[i];
		d2_ResourceBaseDir[i] = c;
		i++;
	} while (c);
	separator = strrchr(d2_ResourceBaseDir, '\\');
	if (separator) {
		separator[1] = 0;
	}
	d2_ResourceFile = fopen(path, "rb");
	if (d2_ResourceFile == 0) {
		return 0;
	}
	fread(&d2_ResourceCount, 4, 1, d2_ResourceFile);
	if (d2_ResourceCount > 0x800) {
		fclose(d2_ResourceFile);
		ReportMessage("d2_Open:Too many Objects in GFX-File...");
		return 0;
	}
	for (i = 0; i < d2_ResourceCount; i++) {
		fread(d2_FileObjTable + i * 0x54, 0x54, 1, d2_ResourceFile);
	}
	fclose(d2_ResourceFile);
	shp_InitRenderState(0, 1);
	for (i = 0; i < d2_ResourceCount; i++) {
		if ((*(unsigned char*) (d2_FileObjTable + i * 0x54 + 0x44) & 1) &&
			*(int*) (d2_FileObjTable + i * 0x54 + 0x38)) {
			d2_Show(i, 0);
		}
	}
	d2_UiCenterScale = (float) screenWidth * 0.00125f;
	if (screenWidth == 0x320) {
		d2_ResourceResolutionTier = 0;
	}
	else if (screenWidth == 0x400) {
		d2_ResourceResolutionTier = 1;
	}
	else if (screenWidth == 0x480) {
		d2_ResourceResolutionTier = 2;
	}
	d2_MainHwnd = windowHandle;
	d2_ScreenHeight = screenHeight;
	d2_ViewportWidth = screenWidth;
	d2_SetClipRect(0, 0, screenWidth, screenHeight);

	d2_ScreenHalfWidth = d3_ScreenWidth / 2;
	d2_ScreenHalfHeight = d3_ScreenHeight / 2;
	memset(descriptor, 0, sizeof(descriptor));
	descriptor[1] = d3_ScreenWidth;
	descriptor[2] = d3_ScreenHeight;
	d2_GoldUiDrawingSurface = (char*) d2_CreateSurface(descriptor, 0xb);
	if (d2_GoldUiDrawingSurface == 0) {
		return 0;
	}
	memset(descriptor, 0, sizeof(descriptor));
	descriptor[1] = 0x100;
	descriptor[2] = 0x100;
	g_6ed930 = d2_CreateSurface(descriptor, 3);
	if (g_6ed930 == 0) {
		return 0;
	}
	memset(descriptor, 0, sizeof(descriptor));
	descriptor[1] = d3_ScreenWidth;
	descriptor[2] = d3_ScreenHeight;
	descriptor[8] = g_631208;
	d2_ScreenSurface = (int) d2_CreateSurface(descriptor, 4);
	if (d2_ScreenSurface == 0) {
		return 0;
	}
	memset(descriptor, 0, sizeof(descriptor));
	descriptor[1] = d3_ScreenWidth;
	descriptor[2] = d3_ScreenHeight;
	descriptor[8] = g_631210;
	g_6ed928 = (void*) d2_CreateSurface(descriptor, 6);
	if (g_6ed928 == 0) {
		return 0;
	}
	d2_QuerySurfaceDesc((char*) d2_ScreenSurface, screen_info);
	d2_QuerySurfaceDesc(d2_GoldUiDrawingSurface, temporary_info);
	if (d2_LockSurface((char*) d2_ScreenSurface)) {
		d2_ClearSurface((char*) d2_ScreenSurface);
		d2_UnlockSurface((void*) d2_ScreenSurface);
	}
	d2_SelectFont(d2_FindResourceByName(OPEN_FONT));
	d2_BlackTexture = (char*) d3_CreateSceneResource("BLACK", 0);
	if (d2_BlackTexture == 0) {
		ReportMessage("d2_Open: Could not init transparency...");
	}
	d2_WinIconsResourceId = d2_FindResourceByName("_WIN_ICONS");
	d2_SliderInputResourceId = d2_FindResourceByName("_SLIDER_INPUT");
	d2_DefaultFontId = d2_FindResourceByName(OPEN_FONT);
	d2_ButtonPulldownResourceId = d2_FindResourceByName("_BUTTON_PULLDOWN");
	d2_WinBorderResourceId = d2_FindResourceByName("_WIN_BORDER");
	d2_WinBorderPergaResourceId = d2_FindResourceByName("_WIN_BORDER_PERGA");
	d2_MiscResourceId = d2_FindResourceByName("_MISC");
	d2_MouseCursorResourceId = d2_FindResourceByName(("_MOUSE_CURSOR"));
	j = d2_FindResourceByName("_EXTRA_SYMBOLS");
	d2_ExtraSymbolsResourceId = j;
	d2_HeadlineGoldBigResourceId = d2_FindResourceByName("_TEXT_CURSOR");
	if (d2_HeadlineGoldBigResourceId == -1) {
		d2_HeadlineGoldBigResourceId = j + 8;
	}
	return 1;
#else
	char path[0x100];
	char message[0x400];
	char line[0x100];
	char name[0x100];
	char info[0x7c];
	char* p;
	char* q;
	char c;
	int i;
	int j;

	d2_MainHwnd = 0;
	d2_ZOrderStack = (void**) m_alloc(d2_ELEMENT_CAPACITY * 4, "d2:zorder");
	d2_Controls = m_alloc(d2_ELEMENT_CAPACITY * 0x2f4, "d2:obj");
	d2_FileObjTable = m_alloc(0x2a000, "d2:fileobj");
	d2_DirtyRectBuffers = m_alloc(d2_ELEMENT_CAPACITY * 0x10, "d2:d2_RedrawInfo0");
	d2_RedrawInfo1 = m_alloc(d2_ELEMENT_CAPACITY * 0x10, "d2:d2_RedrawInfo1");
	d2_RedrawInfo2 = m_alloc(d2_ELEMENT_CAPACITY * 0x10, "d2:d2_RedrawInfo2");
	d2_DirtyRects = m_alloc(d2_ELEMENT_CAPACITY * 0x14, "d2:RedrawInfoVirtual");
	d2_MaxTextureSize = d3_MaxTextureWidth;
	if (!(d3_MaxTextureWidth < d3_CapsMaxTextureDim)) {
		d2_MaxTextureSize = d3_CapsMaxTextureDim;
	}
	d2_UseDxt5Textures = 1;
	d2_CreateSurfFlagBit1 = g_14ce77c & 2;
	d2_CreateSurfFlagBit5 = g_14ce77c & 0x20;
	d2_MaxBmpTextureSize = d3_MaxTextureWidth;
	if (!(d3_MaxTextureWidth < d3_CapsMaxTextureDim)) {
		d2_MaxBmpTextureSize = d3_CapsMaxTextureDim;
	}
	d2_CreateRenderToSurface();
	d2_InitQuadVertexBuffer();
	memset(d2_Windows, 0, 0x16c80);
	*(int*) d2_Controls = 0;
	*(int*) d2_FileObjTable = 0;
	*(int*) d2_ZOrderStack = 0;
	memset(&d2_DirtyMaxX, 0, 0x10);
	memset(d2_OverlaySprites, 0, 0x80);
	for (i = 0; i < 0x30; i++) {
		*(int*) ((int) &d2_Forms + i * 0x2bc) = i;
	}
	for (i = 0; i < 0x60; i++) {
		*(int*) ((char*) d2_Windows + i * 0x3cc) = i;
	}
	for (i = 0; i < d2_ELEMENT_CAPACITY; i++) {
		*(int*) ((char*) &((D2_CONTROL_TL*) d2_Controls)[i]) = i;
	}
	if (d2_ResourceFile) {
		return 0;
	}
	sprintf(path, "%sgfx\\%s", projectName, resourceSubpath);
	i = 0;
	do {
		c = path[i];
		d2_ResourceFilePath[i] = c;
		i++;
	} while (c);
	i = 0;
	do {
		c = path[i];
		d2_ResourceBaseDir[i] = c;
		i++;
	} while (c);
	p = strrchr(d2_ResourceBaseDir, '\\');
	if (p) {
		p[1] = 0;
	}
	d2_ResourceFile = fopen(path, "rb");
	if (d2_ResourceFile == 0) {
		sprintf(message, "Could not open graphicfile:%s", path);
		return 0;
	}
	fread(&d2_ResourceCount, 4, 1, d2_ResourceFile);
	if (0x800 < d2_ResourceCount) {
		fclose(d2_ResourceFile);
		ReportMessage("d2_Open:Too many Objects in GFX-File...");
		return 0;
	}
	for (i = 0; i < d2_ResourceCount; i++) {
		fread(d2_FileObjTable + i * 0x54, 0x54, 1, d2_ResourceFile);
	}
	fclose(d2_ResourceFile);
	sprintf(path, "%sgfx\\no_compression.ini", projectName);
	d2_ResourceFile = fopen(path, "rt");
	if (d2_ResourceFile) {
		d2_ExcludedShapeCount = 0;
		fseek(d2_ResourceFile, 0, 0);
		do {
			for (i = 0; i < 0x18; i++) {
				((int*) line)[i] = 0;
			}
			fgets(line, 0x60, d2_ResourceFile);
			q = strchr(line, '"');
			if (q) {
				q++;
				*strchr(q, '"') = 0;
				p = q;
				do {
					c = *p;
					name[p - q] = c;
					p++;
				} while (c);
				d2_ExcludedShapeCount++;
			}
		} while (!(*(unsigned char*) ((char*) d2_ResourceFile + 0xc) & 0x10));
		d2_ExcludedShapeNames = m_alloc(d2_ExcludedShapeCount * 0x30, "d2:compinfo");
		fseek(d2_ResourceFile, 0, 0);
		d2_ExcludedShapeCount = 0;
		do {
			for (i = 0; i < 0x18; i++) {
				((int*) line)[i] = 0;
			}
			fgets(line, 0x60, d2_ResourceFile);
			q = strchr(line, '"');
			if (q) {
				q++;
				*strchr(q, '"') = 0;
				p = q;
				do {
					c = *p;
					name[p - q] = c;
					p++;
				} while (c);
				p = name;
				q = d2_ExcludedShapeNames + d2_ExcludedShapeCount * 0x30;
				d2_ExcludedShapeCount++;
				do {
					c = *p++;
					*q++ = c;
				} while (c);
			}
		} while (!(*(unsigned char*) ((char*) d2_ResourceFile + 0xc) & 0x10));
		fclose(d2_ResourceFile);
	}
	shp_InitRenderState(0, 1);
	for (i = 0; i < d2_ResourceCount; i++) {
		if ((*(unsigned char*) (d2_FileObjTable + i * 0x54 + 0x44) & 1) &&
			*(int*) (d2_FileObjTable + i * 0x54 + 0x38)) {
			d2_Show(i, 0);
		}
	}
	d2_UiCenterScale = (float) screenWidth * 0.00125f;
	if (screenWidth == 0x320) {
		d2_ResourceResolutionTier = 0;
	}
	else if (screenWidth == 0x400) {
		d2_ResourceResolutionTier = 1;
	}
	else if (screenWidth == 0x480) {
		d2_ResourceResolutionTier = 2;
	}
	d2_ViewportWidth = screenWidth;
	d2_MainHwnd = windowHandle;
	d2_ScreenHeight = screenHeight;
	d2_SetClipRect(0, 0, screenWidth, screenHeight);
	d2_CenterX = (unsigned int) d3_ScreenWidth >> 1;
	d2_DialogCenterY = (unsigned int) d3_ScreenHeight >> 1;
	for (i = 0; i < 0x17; i++) {
		((int*) info)[i] = 0;
	}
	d2_ScreenSurface = 0;
	*(int*) (info + 4) = d3_ScreenWidth;
	*(int*) (info + 8) = d3_ScreenHeight;
	(*(void(__stdcall**)(void*, int, int, void*))(*(char**) d3_Direct3DDevice8 + 0x40))(
		d3_Direct3DDevice8,
		0,
		0,
		info + 0x24
	);
	d2_ScreenSurface = (int) d2_CreateSurface((int*) info, 4);
	if (!d2_ScreenSurface) {
		return 0;
	}
	d2_GetSurfaceDesc(d2_ScreenSurface, info + 0x5c);
	if (d2_LockSurface((void*) d2_ScreenSurface)) {
		d2_ClearSurface((void*) d2_ScreenSurface);
		d2_UnlockSurface((void*) d2_ScreenSurface);
	}
	for (i = 0; i < 0x17; i++) {
		((int*) info)[i] = 0;
	}
	*(int*) (info + 4) = 0x20;
	*(int*) (info + 8) = 0x20;
	*(int*) (info + 0x28) = d2_DefaultShapeSurfaceFmt;
	d2_WhiteSurface = (D2_SURFACE*) d2_CreateSurface((int*) info, 2);
	if (!d2_WhiteSurface) {
		return 0;
	}
	d2_LockSurface((void*) d2_WhiteSurface);
	for (i = 0; i < 0x20; i++) {
		for (j = 0; j < 0x20; j++) {
			d2_WriteSurfacePixel(j, i, 0xff, 0xff, 0xff, (void*) d2_WhiteSurface);
		}
	}
	d2_UnlockSurface((void*) d2_WhiteSurface);
	d2_SelectFont(d2_FindResourceByName("_FONT"));
	d2_BlackTexture = d3_LoadTextureWithDefaultTint("BLACK", 0);
	if (d2_BlackTexture == 0) {
		ReportMessage("d2_Open: Could not init transparency...");
	}
	d2_WinIconsResourceId = d2_FindResourceByName("_WIN_ICONS");
	d2_SliderInputResourceId = d2_FindResourceByName("_SLIDER_INPUT");
	d2_DefaultFontId = d2_FindResourceByName("_FONT");
	d2_ButtonPulldownResourceId = d2_FindResourceByName("_BUTTON_PULLDOWN");
	d2_WinBorderResourceId = d2_FindResourceByName("_WIN_BORDER");
	d2_WinBorderPergaResourceId = d2_FindResourceByName("_WIN_BORDER_PERGA");
	d2_MiscResourceId = d2_FindResourceByName("_MISC");
	d2_MouseCursorResourceId = d2_FindResourceByName("_MOUSE_CURSOR");
	d2_ExtraSymbolsResourceId = d2_FindResourceByName("_EXTRA_SYMBOLS");
	d2_HeadlineGoldBigResourceId = d2_FindResourceByName("_HEADLINE_GOLD_BIG");
	return 1;
#endif
}

/* --- d2_BringFormToFront.c --- */

#ifdef REBREW_GOLD
extern GuiObj d2_Forms[]; /* 0x00fb1020 */
#endif
#ifndef REBREW_GOLD
extern D2_FORM_RECORD d2_Forms[];
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00474190 */
/* ADDRESS: GOLDDE 0x004741a0 */
void d2_BringFormToFront(int k)
{
	int j;

	for (j = 0; j < d2_Forms[k].count; j++) {
		d2_BringWindowToFront(d2_Forms[k].wins[j]);
	}
}
#else
/* ADDRESS: GOLDTL 0x004707d0 */
/* ADDRESS: GOLDDETL 0x00463d10 */
void d2_BringFormToFront(int k)
{
	int j;

	for (j = 0; j < *(int*) (((char*) d2_Forms) + k * 0x2bc + 0x184); j++) {
		d2_BringWindowToFront(((int*) (((char*) d2_Forms) + k * 0x2bc + 4))[j]);
	}
}
#endif

/* --- d2_LoadForm.c --- */
#pragma intrinsic(memset)
extern char d2_FormRecordsV1[96][3796];
extern char d2_FormRecordsV2[96][4124];

extern char str_empty[];
extern int d2_LoadFormDirectFlag;
extern int d2_WinBorderResourceId;
extern int vfs_RootDir;

void* vfs_Tfopen(const char* name, const char* mode, void* root);
unsigned int vfs_ReadData(void* buf, unsigned int size, unsigned int count, void* stream);
int vfs_fseek(void* f, int off, int whence);
void CloseVfsStream(void* f);
#if defined(REBREW_GOLD)
int d2_CreateWindow(short a, short b, short c, int d, unsigned int e);
#else
int d2_CreateWindow(unsigned int a, unsigned int b, unsigned int c, int d, unsigned int e);
#endif
#if defined(REBREW_GOLD)
int d2_CreateChildWindow(short, short, short, short, unsigned int, int);
#else
int d2_CreateChildWindow(int x, int y, int width, int height, int flags, int parent);
#endif
void d2_SetBackgroundTexture(char* name, int win);
int d2_FindResourceByName(const char* name);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
#endif
int txt_FindEntryIndex(const char*);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
#if defined(REBREW_GOLD)
void d2_PositionControl(short, short, int);
#else
#endif

extern char d2_FormsPath[];
#if defined(REBREW_GOLD)
extern int d2_CurrentFormIndex;
#define FORM_COORD short
#else
#define FORM_COORD int
#endif

/* One window of a form file. Both file versions start with the same members. */
typedef struct FORM_FILE_WINDOW {
	short x;
	short y;
	short width;
	short height;
	int flags;
	short control_x[48];
	short control_y[48];
	short control_count;
	int control_kind[48];
	char control_name[48][64];
	int control_param[48];
	char caption[64];
	char font[64];   /* 0xe90 */
	int parent;      /* 0xed0, one based */
	char image[64];  /* 0xed4 */
	short margin[4]; /* 0xf14 */
	unsigned char gauge_length[48];
	char texture[64]; /* 0xf4c */
	float alpha;      /* 0xf8c */
	char border[64];  /* 0xf90 */
	char unk_fd0[0x4c];
} FORM_FILE_WINDOW; /* 0x101c */

/* One window of a form file without a version number. */
typedef struct FORM_FILE_WINDOW_V0 {
	short x;
	short y;
	short width;
	short height;
	int flags;
	char unk_00c[0xe84];
	short font;      /* 0xe90 */
	int parent;      /* 0xe94, one based */
	int image;       /* 0xe98 */
	short margin[4]; /* 0xe9c */
	char unk_ea4[0x30];
} FORM_FILE_WINDOW_V0; /* 0xed4 */

#if defined(REBREW_GOLD)
typedef struct D2_102_FORM_SLOT {
	int index;
	int windows[96];
	int window_count; /* 0x184 */
	char unk_188[8];
	int used;         /* 0x190 */
	int last_control; /* 0x194 */
	int unk_198;
	int unk_19c;
	int unk_1a0;
	char unk_1a4[0x88];
	char name[0x80]; /* 0x22c */
} D2_102_FORM_SLOT;  /* 0x2ac */

typedef struct D2_102_FORM_WINDOW {
	int index;
	short x;
	short y;
	short width;
	short height;
	int flags; /* 0x0c */
	short margin[4];
	int* controls;
	int control_count;
	char unk_020[0xc];
	char* caption; /* 0x2c */
	char unk_030[0x210];
	int caption_id; /* 0x240 */
	char unk_244[0x28];
	int frame; /* 0x26c */
	char unk_270[8];
	int border; /* 0x278 */
	short font; /* 0x27c */
	char unk_27e[0x10a];
	int image; /* 0x388 */
	char unk_38c[8];
	float alpha; /* 0x394 */
	char unk_398[0x2c];
} D2_102_FORM_WINDOW; /* 0x3c4 */

/* Gold view of a control record; the member names follow the T&L record. */
typedef struct D2_LOADFORM_CONTROL_GOLD {
	char unk_000[8];
	int value_008;
	char unk_00c[0x34];
	int value_050; /* 0x040 */
	char unk_044[4];
	int value_058; /* 0x048 */
	int value_05c; /* 0x04c */
	char unk_050[0x29c];
} D2_LOADFORM_CONTROL_GOLD; /* 0x2ec */
#else
typedef struct D2_102_FORM_SLOT {
	int index;
	int windows[96];
	int window_count; /* 0x184 */
	char unk_188[8];
	int used;         /* 0x190 */
	int last_control; /* 0x194 */
	int unk_198;
	int unk_19c;
	int unk_1a0;
	char unk_1a4[0x90];
	char name[0x88]; /* 0x234 */
} D2_102_FORM_SLOT;  /* 0x2bc */

typedef struct D2_102_FORM_WINDOW {
	int index;
	int x;
	int y;
	int width;
	int height;
	int flags; /* 0x14 */
	int margin[4];
	int* controls;
	int control_count;
	char unk_030[0xc];
	char* caption; /* 0x3c */
	char unk_040[0x210];
	int caption_id; /* 0x250 */
	char unk_254[0x28];
	int frame; /* 0x27c */
	char unk_280[8];
	int border; /* 0x288 */
	int font;   /* 0x28c */
	char unk_290[0x108];
	int image; /* 0x398 */
	char unk_39c[8];
	float alpha; /* 0x3a4 */
	char unk_3a8[0x24];
} D2_102_FORM_WINDOW; /* 0x3cc */
#endif

#define FORM_COUNT 48
#define FORMS ((D2_102_FORM_SLOT*) d2_Forms)
/* A form starts with its index, so the word at the one based window number is that window's id. */
#define FORM_WORDS ((int*) d2_Forms)
#define WINDOWS ((D2_102_FORM_WINDOW*) d2_Windows)
#ifdef REBREW_GOLD
#define CONTROLS ((D2_LOADFORM_CONTROL_GOLD*) d2_Controls)
#else
#define CONTROLS ((D2_CONTROL_TL*) d2_Controls)
#endif
#define FORM_FILE ((FORM_FILE_WINDOW*) d2_FormRecordsV2)
#define FORM_FILE_V0 ((FORM_FILE_WINDOW_V0*) d2_FormRecordsV1)

/* ADDRESS: GOLDTL 0x00470820 */
/* ADDRESS: GOLD 0x004741e0 */
/* ADDRESS: GOLDDE 0x004741f0 */
/* ADDRESS: GOLDDETL 0x00463d60 */
int d2_LoadForm(FORM_COORD x, FORM_COORD y, char* name)
{
	char message[256];
	char path[256] = "";
	char header[5];
	void* file;
	int version;
	int count;
	int slot;
	int i;
	int j;
	int parent_id;
	int number;
	unsigned int form_word;
	D2_102_FORM_WINDOW* parent;
	FORM_FILE_WINDOW* record;
	FORM_FILE_WINDOW* current;
	D2_102_FORM_WINDOW* window;
	int window_id;
	int control;
	int text_control;
	int text;
#if defined(REBREW_GOLD)
	int resource;
#endif
	unsigned char param;
	int wide;
	int high;

	strcpy(path, name);
	if (!d2_LoadFormDirectFlag) {
		strcpy(path, d2_FormsPath);
		strcat(path, name);
		strcat(path, ".form");
	}
	file = vfs_Tfopen(path, "rb", (void*) vfs_RootDir);
	if (!file) {
		sprintf(message, "Konnte die Form\n %s\nnicht laden...", name);
		return -1;
	}
	vfs_ReadData(header, 1, 4, file);
	header[4] = 0;
	version = (signed char) header[3] - '0';
	if (version == 2) {
		vfs_ReadData(&count, 4, 1, file);
		vfs_ReadData(d2_FormRecordsV2, sizeof(FORM_FILE_WINDOW), count, file);
	}
	else {
		version = 0;
		vfs_fseek(file, 0, 0);
		vfs_ReadData(&count, 4, 1, file);
		vfs_ReadData(d2_FormRecordsV1, sizeof(FORM_FILE_WINDOW_V0), count, file);
	}
	CloseVfsStream(file);
	i = 1;
	while (FORMS[i].window_count) {
		if (i >= FORM_COUNT) {
			return -1;
		}
		i++;
	}
	if (i >= FORM_COUNT) {
		return -1;
	}
	slot = i;
	FORMS[slot].last_control = d2_MaxAllocatedElementId - 1;
	for (i = 0; i < count; i++) {
		form_word = slot * (sizeof(D2_102_FORM_SLOT) / sizeof(int));
		current = &FORM_FILE[i];
		record = current;
		if (version == 0) {
			record = (FORM_FILE_WINDOW*) &FORM_FILE_V0[i];
			current = record;
			number = ((FORM_FILE_WINDOW_V0*) record)->parent;
			if (((FORM_FILE_WINDOW_V0*) record)->parent) {
				parent_id = FORM_WORDS[form_word + number];
				parent = &WINDOWS[parent_id];
			}
		}
		if (version == 2) {
			if (record->parent) {
				parent_id = FORM_WORDS[form_word + record->parent];
				parent = &WINDOWS[parent_id];
			}
			if (record->parent) {
				FORMS[slot].windows[i] = d2_CreateChildWindow(
					(short) (record->x - parent->x),
					(short) (record->y - parent->y),
					record->width,
					record->height,
					record->flags,
					parent_id
				);
			}
			else {
				FORMS[slot].windows[i] =
					d2_CreateWindow(record->x, record->y, record->width, record->height, record->flags);
			}
			if (record->texture[0]) {
				d2_SetBackgroundTexture(record->texture, d2_CurrentWindowId);
			}
			if ((WINDOWS[d2_CurrentWindowId].flags & 1) && record->alpha == 0.0f) {
				WINDOWS[d2_CurrentWindowId].alpha = 0.65f;
			}
			else {
				WINDOWS[d2_CurrentWindowId].alpha = record->alpha;
			}
		}
		if (version == 0) {
			if (number) {
				FORMS[slot].windows[i] = d2_CreateChildWindow(
					(short) (record->x - parent->x),
					(short) (record->y - parent->y),
					record->width,
					record->height,
					record->flags,
					parent_id
				);
			}
			else {
				FORMS[slot].windows[i] =
					d2_CreateWindow(record->x, record->y, record->width, record->height, record->flags);
			}
		}
		window = &WINDOWS[FORMS[slot].windows[i]];
		if (version == 2) {
			if (current->font[0]) {
				window->font = d2_FindResourceByName(current->font);
			}
			else {
				window->font = d2_FindResourceByName("_FONT");
			}
			if (current->image[0]) {
				window->image = d2_FindResourceByName(current->image);
				d2_AddRefcount(window->image);
			}
			window->margin[0] = current->margin[0];
			window->margin[1] = current->margin[1];
			window->margin[2] = current->margin[2];
			window->margin[3] = current->margin[3];
			if (window->flags & 4) {
				window->border = d2_FindResourceByName(current->border);
				if (window->border == -1) {
					window->border = d2_WinBorderResourceId;
				}
			}
		}
		CONTROLS[WINDOWS[FORMS[slot].windows[i]].frame].value_050 = (int) &FORMS[slot];
		window_id = FORMS[slot].windows[i];
		FORMS[slot].window_count++;
		for (j = 0; j < current->control_count; j++) {
			if (current->control_kind[j] < 0x40) {
#if defined(REBREW_GOLD)
				resource = d2_FindResourceByName(current->control_name[j]);
				if (resource != -1) {
					control = d2_AddElementToWindow(current->control_x[j], current->control_y[j], resource, window_id);
					if (current->control_param[j] == 0x12) {
						CONTROLS[control].value_058 = 1;
						CONTROLS[control].value_05c = 0;
					}
					if (current->control_param[j] == 8) {
						CONTROLS[control].value_058 = 0;
						CONTROLS[control].value_05c = 1;
					}
					CONTROLS[control].value_050 = (int) &FORMS[slot];
				}
#else
				control = d2_AddElementToWindow(
					current->control_x[j],
					current->control_y[j],
					d2_FindResourceByName(current->control_name[j]),
					window_id
				);
				if (current->control_param[j] == 0x12) {
					CONTROLS[control].value_058 = 1;
					CONTROLS[control].value_05c = 0;
				}
				if (current->control_param[j] == 8) {
					CONTROLS[control].value_058 = 0;
					CONTROLS[control].value_05c = 1;
				}
				CONTROLS[control].value_050 = (int) &FORMS[slot];
#endif
			}
			if (current->control_kind[j] == 'C' && strcmp(current->control_name[j], str_empty) != 0) {
				text = txt_FindEntryIndex(current->control_name[j]);
				if (text != -1) {
					text_control =
						d2_ShowTxt(current->control_x[j], current->control_y[j], txt_TextEntries[text], window_id);
					CONTROLS[text_control].value_008 = txt_FindEntryIndex(current->control_name[j]);
					CONTROLS[text_control].value_050 = (int) &FORMS[slot];
				}
			}
			else if (current->control_kind[j] == 'A') {
				param = (unsigned char) current->control_param[j];
				wide = (current->control_param[j] >> 8) & 0xff;
				high = (current->control_param[j] >> 16) & 0xff;
				control =
					d2_AddWindowInputIcon(current->control_x[j], current->control_y[j], wide, high, param, window_id);
				CONTROLS[control].value_050 = (int) &FORMS[slot];
			}
			else if (current->control_kind[j] == 'E') {
				param = (unsigned char) current->control_param[j];
				control = d2_AddWindowValueGauge(
					current->control_x[j],
					current->control_y[j],
					current->gauge_length[j],
					0,
					100,
					d2_FindResourceByName(current->control_name[j]),
					param,
					window_id
				);
				CONTROLS[control].value_050 = (int) &FORMS[slot];
			}
		}
		if (current->caption[0]) {
			text = txt_FindEntryIndex(current->caption);
			if (text != -1) {
				strcpy(window->caption, txt_TextEntries[text]);
			}
			window->caption_id = text;
		}
		else {
			window->caption_id = -1;
		}
		if (version == 0) {
			window->margin[0] = ((FORM_FILE_WINDOW_V0*) current)->margin[0];
			window->margin[1] = ((FORM_FILE_WINDOW_V0*) current)->margin[1];
			window->margin[2] = ((FORM_FILE_WINDOW_V0*) current)->margin[2];
			window->margin[3] = ((FORM_FILE_WINDOW_V0*) current)->margin[3];
			if (((FORM_FILE_WINDOW_V0*) current)->font) {
				window->font = ((FORM_FILE_WINDOW_V0*) current)->font;
			}
			else {
				window->font = d2_FindResourceByName("_FONT");
			}
			if (((FORM_FILE_WINDOW_V0*) current)->image > 0) {
				window->image = ((FORM_FILE_WINDOW_V0*) current)->image;
			}
		}
	}
	FORMS[slot].used = 1;
	FORMS[slot].unk_19c = 1;
	FORMS[slot].unk_1a0 = 1;
	FORMS[slot].index = slot;
	d2_CurrentFormIndex = slot;
	d2_LoadFormDirectFlag = 0;
	strcpy(FORMS[slot].name, name);
	window = &WINDOWS[FORMS[slot].windows[0]];
#if defined(REBREW_GOLD)
	if (x && y) {
#else
	if (x || y) {
#endif
		d2_PositionControl(x, y, window->frame);
	}
	if (window->x + window->width > d2_ViewportWidth) {
		d2_PositionControl(d2_ViewportWidth - window->width, window->y, window->frame);
	}
	return slot;
}

/* --- d2_OpenForm.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int d2_LoadForm(int x, int y, char* form_name);
void d2_CenterForm(int form_handle, int mode);

/* ADDRESS: GOLDTL 0x00471130 */
int d2_OpenForm(short x, short y, int form_name)
{
	int form_handle;

	form_handle = d2_LoadForm(x, y, (char*) form_name);
	if (form_handle != -1) {
		d2_CenterForm(form_handle, 3);
	}
	return form_handle;
}
#endif

/* --- d2_LoadFormDirect.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern int d2_LoadFormDirectFlag;

int d2_LoadForm(int posX, int posY, char* formName);

/* ADDRESS: GOLDTL 0x00471160 */
int d2_LoadFormDirect(int posX, int posY, char* formName)
{
	d2_LoadFormDirectFlag = 1;
	return d2_LoadForm(posX, posY, formName);
}
#endif

/* --- d2_CreateRenderableForm.c --- */

typedef struct {
	int i[0x3cc / 4];
} D2_FORM_WIN;
/* SIZE 0x3cc */

typedef struct {
	int i[0x2f4 / 4];
} D2_FORM_ENT;
/* SIZE 0x2f4 */

typedef struct {
	int pad000;
	int wins[0x60];
	int count;
	char pad188[0x198 - 0x188];
	int ready;
	char pad19c[0x1a4 - 0x19c];
	int surf[2];
	int back[2];
	char pad1b4[0x2bc - 0x1b4];
} D2_FORM_PAGE;
/* SIZE 0x2bc */

typedef struct {
	int f00;
	int w;
	int h;
	char pad0c[0x28 - 0xc];
	int fmt;
	char pad2c[0x5c - 0x2c];
} D2_FORM_TEX_DESC;
/* SIZE 0x5c */

/* Gold window table 0xf8f120; the Gold record is 0x3c4 bytes, not the shared
 * Win_1015f40 size, so rows are addressed with the native stride. */
#ifndef REBREW_GOLD
extern Win_1015f40 d2_Windows[0x60];
extern D2_FORM_RECORD d2_Forms[];
#endif
extern int d3_RenderPixelFormat;

#if defined(REBREW_GOLD)
int d2_LoadForm(short, short, char*);
void* d2_CreateSurface(int*, int);
#else
int d2_LoadForm(int, int, char*);
void* d2_CreateSurface(int*, int);
#endif

#if defined(REBREW_GOLD)
/* Opens a screen page: creates it, flags its window and every child GUI entity
 * (+0x38), and builds the two 0x40-byte descriptors stored at +0x1a4/+0x1a8. */
/* ADDRESS: GOLD 0x00474b20 */
/* ADDRESS: GOLDDE 0x00474b30 */
int d2_CreateRenderableForm(int x, int y, char* formName)
{
	int buf[0x10];
	int r;
	char* rec;
	GOLD_GUI_WINDOW* w;
	int i;
	int j;

	r = d2_LoadForm(x, y, formName);
	if (r != 0) {
		rec = (char*) d2_Forms + r * 0x2ac;
		for (i = 0; i < *(int*) (rec + 0x184); i++) {
			w = &((GOLD_GUI_WINDOW*) d2_Windows)[((int*) (rec + 4))[i]];
			*(int*) ((char*) &d2_Controls[w->id] + 0x38) = 1;
			for (j = 0; j < w->count; j++) {
				*(int*) ((char*) &d2_Controls[w->list[j]] + 0x38) = 1;
			}
		}
		*(int*) (rec + 0x198) = 1;
		w = &((GOLD_GUI_WINDOW*) d2_Windows)[*(int*) (rec + 4)];
		memset(buf, 0, sizeof(buf));
		buf[1] = w->width;
		buf[2] = w->height;
		*(int*) (rec + 0x1a4) = (int) d2_CreateSurface(buf, 3);
		memset(buf, 0, sizeof(buf));
		buf[1] = w->width;
		buf[2] = w->height;
		*(int*) (rec + 0x1a8) = (int) d2_CreateSurface(buf, 3);
		return r;
	}
	return 0;
}
#else
/* ADDRESS: GOLDTL 0x00471170 */
/* ADDRESS: GOLDDETL 0x00464670 */
int d2_CreateRenderableForm(int x, int y, char* formName)
{
	int id;
	int i;
	int j;
	D2_FORM_PAGE* p;
	D2_FORM_WIN* w;
	D2_FORM_TEX_DESC d;

	id = d2_LoadForm(x, y, formName);
	if (id != 0) {
		p = &((D2_FORM_PAGE*) d2_Forms)[id];
		for (i = 0; i < p->count; i++) {
			w = &((D2_FORM_WIN*) d2_Windows)[p->wins[i]];
			(*&((D2_CONTROL_TL*) d2_Controls)[w->i[0x27c / 4]].value_048) = 1;
			for (j = 0; j < w->i[0x2c / 4]; j++) {
				(*&((D2_CONTROL_TL*) d2_Controls)[((int*) w->i[0x28 / 4])[j]].value_048) = 1;
			}
		}
		p->ready = 1;
		for (i = 0; i < 2; i++) {
			memset(&d, 0, sizeof(d));
			d.w = 0x100;
			d.h = 0x100;
			d.fmt = d3_RenderPixelFormat;
			p->surf[i] = (int) d2_CreateSurface((int*) &d, 0x10);
			memset(&d, 0, sizeof(d));
			d.w = 0x100;
			d.h = 0x100;
			d.fmt = d3_RenderPixelFormat;
			p->back[i] = (int) d2_CreateSurface((int*) &d, 0x10);
		}
		return id;
	}
	return 0;
}
#endif

/* --- d2_SetFormTextures.c --- */

typedef struct FORM_STATE {
	char pad0[0x190];
	int used;
	int pad194;
	int ready;
	char pad19c[D2_FORM_SIZE - 0x19c];
} FORM_STATE;

#ifdef REBREW_GOLD
#define RESET_FORM_TEXTURES d2_RestoreFormPageTextures
void d2_RestoreFormPageTextures(int form);
#else
#define RESET_FORM_TEXTURES d2_ResetFormBackground
#endif

#ifndef REBREW_GOLD
extern D2_FORM_RECORD d2_Forms[];
#endif

/* ADDRESS: GOLD 0x00474c90 */
/* ADDRESS: GOLDTL 0x004712d0 */
/* ADDRESS: GOLDDETL 0x004647d0 */
/* ADDRESS: GOLDDE 0x00474ca0 */
int d2_SetFormTextures(int formId, char* topTex, char* bottomTex)
{
	FORM_STATE* form;

	form = &((FORM_STATE*) d2_Forms)[formId];
	if (!form->used) {
		return 0;
	}
	if (!form->ready) {
		return 0;
	}
	if (topTex && bottomTex) {
		RESET_FORM_TEXTURES(formId);
		d2_CaptureFormPageTextures(formId, topTex, bottomTex);
		d2_RenderFormToTextures(formId);
	}
	return 1;
}

/* --- d2_ResetFormBackground.c --- */
#if !defined(REBREW_GOLD)
#ifndef REBREW_GOLD
extern D2_FORM_RECORD d2_Forms[];
#endif

void d2_BlitBufferToSurface(int a, int b, int c, int d, int e, int f, int g, int h);

/* ADDRESS: GOLDTL 0x00471340 */
/* ADDRESS: GOLDDETL 0x00464840 */
void d2_ResetFormBackground(int form_idx)
{
	char* base;
	char** pp;
	int j;

	base = ((char*) d2_Forms) + form_idx * 0x2bc;
	pp = (char**) (base + 0x1ac);
	for (j = 2; j != 0; j--) {
		d2_BlitBufferToSurface(
			0,
			0,
			*(int*) (*pp + 4),
			*(int*) (*pp + 8),
			*(int*) (*pp + 0x20),
			0,
			0,
			*(int*) ((char*) pp - 8)
		);
		pp++;
	}
	base[0x1b4] = 0;
	base[0x1f4] = 0;
}
#endif

/* --- d2_CaptureFormPageTextures.c --- */

typedef struct D2_108_Obj {
	char pad0[0x190];
	int used;
	int pad194;
	int ready;
	char pad19c[0x1ac - 0x19c];
	int h1;
	char* h2;
	char name1[0x40];
	char name2[0x40];
	char pad234[0x2bc - 0x234];
} D2_108_Obj;
/* SIZE 0x2bc */

#ifndef REBREW_GOLD
extern D2_FORM_RECORD d2_Forms[];
#endif

char* d3_FindTextureByName(char* name);
void d2_BlitBufferToSurface(int a, int b, int c, int d, int e, int f, int g, int h);

#if defined(REBREW_GOLD)
typedef struct ObjGold {
	char pad0[0x1a4];
	char* h1;
	char* h2;
	char name1[0x40];
	char name2[0x40];
	char pad22c[0x2ac - 0x22c];
} ObjGold;

void d3_SetTextureColorKey(char* tex, int flag);
void d2_BlitSurfaceToTexture(int a, int b, int c, int d, int e, int f, int g, char* h);
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);

/* ADDRESS: GOLD 0x00474d80 */
/* ADDRESS: GOLDDE 0x00474d90 */
void d2_CaptureFormPageTextures(int slot, char* upper, char* lower)
{
	ObjGold* form;
	char* upperTex;
	char* lowerTex;

	form = &((ObjGold*) d2_Forms)[slot];
	upperTex = 0;
	if (upper != 0) {
		strcpy(form->name1, upper);
		upperTex = d3_FindTextureByName(upper);
		if (upperTex != 0) {
			d3_SetTextureColorKey(upperTex, 1);
			d2_BlitSurfaceToTexture(
				0,
				0,
				*(int*) (upperTex + 0x74),
				*(int*) (upperTex + 0x74),
				*(int*) (upperTex + 0x60),
				0,
				0,
				form->h2
			);
		}
	}
	if (lower != 0) {
		strcpy(form->name2, lower);
		lowerTex = d3_FindTextureByName(lower);
		if (lowerTex != 0) {
			d3_SetTextureColorKey(lowerTex, 1);
			d2_BlitSurfaceToTexture(
				0,
				0,
				*(int*) (lowerTex + 0x74),
				*(int*) (form->h2 + 8) - *(int*) (upperTex + 0x74),
				*(int*) (lowerTex + 0x60),
				0,
				*(int*) (upperTex + 0x74),
				form->h2
			);
		}
	}
	d2_BlitSurfaceToSurface(0, 0, *(int*) (form->h1 + 4), *(int*) (form->h1 + 8), (int) form->h2, 0, 0, (int) form->h1);
}
#else
/* ADDRESS: GOLDTL 0x004713b0 */
/* ADDRESS: GOLDDETL 0x004648b0 */
void d2_CaptureFormPageTextures(int slot, char* upperName, char* lowerName)
{
	D2_108_Obj* form;
	char* upperTex;
	char* lowerTex;

	form = &((D2_108_Obj*) d2_Forms)[slot];
	upperTex = 0;
	if (upperName) {
		strcpy(form->name1, upperName);
		upperTex = d3_FindTextureByName(upperName);
		if (upperTex) {
			d3_SetTextureFormatAndReload(upperTex, d3_RenderPixelFormat);
			d2_BlitBufferToSurface(
				0,
				0,
				((D3_TEXTURE_TL*) upperTex)->width,
				((D3_TEXTURE_TL*) upperTex)->width,
				((D3_TEXTURE_TL*) upperTex)->texture_handle.s32,
				0,
				0,
				form->h1
			);
		}
	}
	if (lowerName) {
		strcpy(form->name2, lowerName);
		lowerTex = d3_FindTextureByName(lowerName);
		if (lowerTex) {
			d3_SetTextureFormatAndReload(lowerTex, d3_RenderPixelFormat);
			d2_BlitBufferToSurface(
				0,
				0,
				((D3_TEXTURE_TL*) lowerTex)->width,
				*(int*) (form->h2 + 8),
				((D3_TEXTURE_TL*) lowerTex)->texture_handle.s32,
				0,
				((D3_TEXTURE_TL*) upperTex)->width,
				(int) form->h2
			);
		}
	}
}
#endif

/* --- d2_RenderFormToTextures.c --- */

#ifndef REBREW_GOLD
extern D2_FORM_RECORD d2_Forms[];
extern Win_1015f40 d2_Windows[0x60];
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif

void d2_ClearOwnerDirtyRects(struct D2_DIRTY_OWNER* base);
void d2_DrawField(int idx, int surf);
void d2_DrawValueGauge(int idx, int surf);
int d2_DrawWordWrappedText(int x, int y, int w, int h, int surf, void* text, int flags);
void d2_DrawWindow(int idx, int surf);
int d2_GetElementResourceSize(int slot, int* w, int* h);
char* d2_SelectFont(int idx);
void d2_BlitBufferToSurface(int x, int y, int w, int h, int src, int sx, int sy, int t);
void d2_SetClipRect(int left, int top, int right, int bottom);
void d2_FlushQueuedQuads(int a, int b, int surf);
#if defined(REBREW_GOLD)
int d2_DrawSpriteFromSet(int x, int y, int surf, void* font, int index);
#else
int d2_DrawSpriteFromSet(int x, int y, int surf, void* font, int c);
#endif
int d2_DrawHighlightSprite(int x, int y, int surf, void* font, int c);
void d2_DrawAnimationSlot(int idx, int surf);

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"

/* Form record fields */
#define FORM_WINDOW(form, i) (((int*) ((form) + 4))[i])
#define FORM_WINDOW_COUNT(form) (*(int*) ((form) + 0x184))
#define FORM_ORIGIN_X(form) (*(int*) ((form) + 0x188))
#define FORM_ORIGIN_Y(form) (*(int*) ((form) + 0x18c))
#define FORM_SURFACE(form) (*(int*) ((form) + 0x1a4))
#define FORM_UPPER_TEXTURE(form) ((form) + 0x1ac)
#define FORM_LOWER_TEXTURE(form) ((form) + 0x1ec)

extern int d2_CurrentFont;
extern short d2_LastDrawnShapeWidth;
extern short d2_LastDrawnShapeHeight;

void d2_RestoreOwnerDirtyRects(struct D2_DIRTY_OWNER* form);
int d2_LockSurface(void* surface);
int d2_UnlockSurface(void* surface);
void d2_QueueDirtyRect(int x, int y, int w, int h, Window* form);
void shp_ShowShapeFromBankMode2(int x, int y, int surface, void* bank, unsigned char index);
char* d3_FindTextureByName(char* name);
int d2_BlitSurfaceClipped(int x, int y, int w, int h, char* s, int sx, int sy, int* dds);

/* ADDRESS: GOLD 0x00474e70 */
/* ADDRESS: GOLDDE 0x00474e80 */
void d2_RenderFormToTextures(int slot)
{
	char* form;
	GOLD_GUI_WINDOW* win;
	D2_CONTROL_GOLD* obj;
	char* upper;
	char* lower;
	char* text;
	int surf;
	int row;
	int col;
	int x;
	int y;
	int w;
	int h;
	int flags;
	int width;
	int font;

	form = (char*) &((GuiObj*) d2_Forms)[slot];
	if (*(int*) (form + 0x190) == 0) {
		return;
	}
	if (*(int*) (form + 0x198) == 0) {
		return;
	}
	d2_RestoreOwnerDirtyRects((struct D2_DIRTY_OWNER*) form);
	surf = FORM_SURFACE(form);
	d2_LockSurface((void*) surf);
	for (row = 0; row < FORM_WINDOW_COUNT(form); row++) {
		win = &((GOLD_GUI_WINDOW*) d2_Windows)[FORM_WINDOW(form, row)];
		d2_DrawWindow(FORM_WINDOW(form, row), surf);
		if (((D2_CONTROL_GOLD*) d2_Controls)[win->id].parent == 0) {
			d2_QueueDirtyRect(
				win->x - FORM_ORIGIN_X(form),
				win->y - FORM_ORIGIN_Y(form),
				win->width,
				win->height,
				(Window*) form
			);
		}
		for (col = 0; col < win->count; col++) {
			obj = &((D2_CONTROL_GOLD*) d2_Controls)[win->list[col]];
			x = obj->x - FORM_ORIGIN_X(form);
			y = obj->y - FORM_ORIGIN_Y(form);
			if (obj->used != 0) {
				d2_SetClipRect(obj->clip_left, obj->clip_top, obj->clip_right, obj->clip_bottom);
				switch (obj->kind) {
				case 1:
					d2_DrawSpriteFromSet(x, y, surf, (char*) obj->data, 0);
					if (obj->value_02c != 0) {
						d2_DrawShapeFrameHighlighted(x, y, surf, (char*) obj->data, 0);
					}
					if (obj->parent == 0) {
						d2_QueueDirtyRect(x, y, d2_LastDrawnShapeWidth, d2_LastDrawnShapeHeight, (Window*) form);
					}
					break;
				case 0x11:
					if (obj->mode > 0 && d2_DirectDrawModeFlag != 1) {
						obj->mode--;
					}
					break;
				case 4:
					d2_DrawAnimSlotFrame(obj->value_078, surf);
					if (obj->parent == 0) {
						d2_QueueDirtyRect(x, y, d2_LastDrawnShapeWidth, d2_LastDrawnShapeHeight, (Window*) form);
					}
					break;
				case 5:
				case 8:
					if (obj->flags_1c0 & 2) {
						if (&((D2_CONTROL_GOLD*) d2_Controls)[d2_CurrentElementId] == obj || obj->value_028 != 0) {
							if (obj->flags_1c0 & 1) {
								obj->value_02c = 1;
							}
						}
						else if (obj->flags_1c0 & 1) {
							obj->value_02c = 0;
						}
					}
					if (*(int*) obj->unk_044 != 0) {
						shp_ShowShapeFromBankMode2(
							x + 8,
							y + 8,
							surf,
							(char*) obj->data,
							(unsigned char) obj->value_078
						);
					}
					d2_DrawSpriteFromSet(x, y, surf, (char*) obj->data, (unsigned char) obj->value_078);
					if (obj->value_02c != 0) {
						d2_DrawShapeFrameHighlighted(x, y, surf, (char*) obj->data, (unsigned char) obj->value_078);
					}
					if (obj->parent == 0) {
						if (*(int*) obj->unk_044 != 0) {
							d2_QueueDirtyRect(
								x,
								y,
								d2_LastDrawnShapeWidth + 8,
								d2_LastDrawnShapeHeight + 8,
								(Window*) form
							);
						}
						else {
							d2_QueueDirtyRect(x, y, d2_LastDrawnShapeWidth, d2_LastDrawnShapeHeight, (Window*) form);
						}
					}
					text = (char*) obj->payload;
					if (*text == 0) {
						break;
					}
					if (obj->font != 0) {
						d2_SelectFont(obj->font);
					}
					flags = 0;
					if (obj->value_02c != 0) {
						flags = 2;
					}
					else if (*(int*) obj->unk_050 != 0) {
						flags = 1;
					}
					if (obj->value_05c != 0) {
						flags |= 8;
					}
					if (*(int*) obj->unk_060 != 0) {
						flags |= 0x10;
					}
					d2_QueryElementResourceSize(obj->value_000, &w, &h);
					if (obj->value_1cc == -1) {
						x = obj->x + w + 6;
						width = obj->width + w * 3;
					}
					else {
						x = obj->value_1cc;
						width = obj->width;
					}
					if (obj->value_1d0 == -1) {
						y = obj->y - 1;
					}
					else {
						y = obj->value_1d0;
					}
					d2_DrawWordWrappedText(x, y, width, obj->height, surf, text, flags);
					break;
				case 0x41:
					d2_DrawField(obj->value_078, surf);
					break;
				case 0x43:
					if (obj->mode > 0) {
						d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
						font = d2_CurrentFont;
						d2_SelectFont(obj->font);
						flags = 0;
						if (obj->value_02c != 0) {
							flags = 2;
						}
						else if (*(int*) obj->unk_050 != 0) {
							flags = 1;
						}
						if (obj->value_05c != 0) {
							flags |= 8;
						}
						d2_DrawWordWrappedText(
							obj->x,
							obj->y,
							obj->width,
							obj->height,
							surf,
							(void*) obj->value_078,
							flags
						);
						d2_SelectFont(font);
					}
					break;
				case 0x45:
					d2_SetClipRect(obj->clip_left, obj->clip_top, obj->clip_right, obj->clip_bottom);
					if (obj->parent != 0) {
						d2_SetSurfaceClipRect(
							obj->clip_left,
							obj->clip_top,
							((GOLD_GUI_WINDOW*) obj->parent)->width,
							((GOLD_GUI_WINDOW*) obj->parent)->height,
							(char*) surf
						);
					}
					d2_DrawValueGauge(obj->value_000, surf);
					if (obj->parent == 0) {
						d2_QueueDirtyRect(obj->x, obj->y - 4, obj->width, obj->height + 8, (Window*) form);
					}
					d2_SetSurfaceClipRect(0, 0, ((int*) surf)[1], ((int*) surf)[2], (char*) surf);
					break;
				}
			}
			d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
		}
	}
	d2_UnlockSurface((void*) surf);
	if (*FORM_UPPER_TEXTURE(form) != 0 || *FORM_LOWER_TEXTURE(form) != 0) {
		if (*FORM_UPPER_TEXTURE(form) != 0) {
			upper = d3_FindTextureByName(FORM_UPPER_TEXTURE(form));
			if (upper != 0) {
				d2_BlitSurfaceClipped(
					0,
					0,
					*(int*) (upper + 0x74),
					*(int*) (upper + 0x74),
					(char*) FORM_SURFACE(form),
					0,
					0,
					*(int**) (upper + 0x60)
				);
			}
		}
		if (*FORM_LOWER_TEXTURE(form) != 0) {
			lower = d3_FindTextureByName(FORM_LOWER_TEXTURE(form));
			if (lower != 0) {
				d2_BlitSurfaceClipped(
					0,
					*(int*) (upper + 0x74),
					*(int*) (lower + 0x74),
					((int*) FORM_SURFACE(form))[2] - *(int*) (upper + 0x74),
					(char*) FORM_SURFACE(form),
					0,
					0,
					*(int**) (lower + 0x60)
				);
			}
		}
	}
}
#else
/* ADDRESS: GOLDTL 0x00471490 */
/* ADDRESS: GOLDDETL 0x00464990 */
void d2_RenderFormToTextures(int k)
{
	char* base;
	int page;
	int ybase;
	char* surf;
	char* texture;
	int surfInt;
	int saved;
	int v;
	int flags;
	int col;
	register D2_WIN* win;
	int row;
	int w;
	int h;
	D2_CONTROL_TL* obj;
	int sx;
	int sy;
	int top;
	int ctop;
	int cright;
	int cleft;
	int cw;
	char* txt;
	int oh1;
	int oh2 = 0;
	int tflags;

	saved = d2_QueuedQuadCount;
	base = (char*) &d2_Forms[k];
	if (*(int*) (base + 0x190) == 0) {
		return;
	}
	if (*(int*) (base + 0x198) == 0) {
		return;
	}
	d2_ClearOwnerDirtyRects((struct D2_DIRTY_OWNER*) base);
	for (page = 0; page < 2; page++) {
		ybase = page * -256;
		surf = ((char**) (base + 0x1a4))[page];
		if ((*(unsigned char*) surf & 0x10) == 0) {
			ReportMessage("Invalid form surface flags nicht da.... blah");
			return;
		}
		texture = ((char**) (base + 0x1ac))[page];
		d2_BlitBufferToSurface(
			0,
			0,
			*(int*) (texture + 4),
			*(int*) (texture + 8),
			(int) *(char**) (texture + 0x20),
			0,
			0,
			(int) surf
		);
		for (row = 0; row < *(int*) (base + 0x184); row++) {
			win = &((D2_WIN*) d2_Windows)[((int*) (base + 4))[row]];
			oh1 = win->left;
			oh2 = win->top;
			win->top = ybase + oh2;
			d2_DrawWindow(((int*) (base + 4))[row], (int) surf);
			win->left = oh1;
			win->top = oh2;
			for (col = 0; col < win->count; col++) {
				obj = &((D2_CONTROL_TL*) d2_Controls)[win->children[col]];
				sx = ((D2_CONTROL_TL*) d2_Controls)[win->children[col]].x - *(int*) (base + 0x188);
				sy = ybase - *(int*) (base + 0x18c) + (*obj).y;
				if ((*obj).value_004 != 0) {
					ctop = (*obj).clip_bottom + ybase < 0x100 ? (*obj).clip_bottom + ybase : 0x100;
					cright = (*obj).clip_right < 0x100 ? (*obj).clip_right : 0x100;
					cleft = (*obj).clip_top + ybase;
					cleft = cleft <= 0 ? 0 : cleft;
					cw = (*obj).clip_left < 0 ? 0 : (*obj).clip_left;
					d2_SetClipRect(cw, cleft, cright, ctop);
					switch ((*obj).kind) {
					case 1:
						if ((*obj).value_03c) {
							d2_DrawHighlightSprite(sx, sy, (int) surf, *(char**) (&(*obj).data), 0);
						}
						else {
							d2_DrawSpriteFromSet(sx, sy, (int) surf, *(char**) (&(*obj).data), 0);
						}
						break;
					case 4:
						d2_DrawAnimationSlot((*obj).value_088, (int) surf);
						break;
					case 5:
					case 8:
						if ((*obj).flags_1d0 & 2) {
							if ((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId] == ((char*) obj) ||
								(*obj).value_038 != 0) {
								if ((*obj).flags_1d0 & 1) {
									(*obj).value_03c = 1;
								}
							}
							else {
								if ((*obj).flags_1d0 & 1) {
									(*obj).value_03c = 0;
								}
							}
						}
						if ((*obj).value_03c) {
							d2_DrawHighlightSprite(sx, sy, (int) surf, *(char**) (&(*obj).data), (*obj).value_088);
						}
						else {
							d2_DrawSpriteFromSet(sx, sy, (int) surf, *(char**) (&(*obj).data), (*obj).value_088);
						}
						if (*(unsigned char*) (&(*obj).payload.fields.value_08c) == 0) {
							break;
						}
						if ((*obj).font != 0) {
							d2_SelectFont((*obj).font);
						}
						tflags = 0;
						if ((*obj).value_03c) {
							tflags = 2;
						}
						else if ((*obj).value_060) {
							tflags = 1;
						}
						if ((*obj).value_06c) {
							tflags |= 8;
						}
						if ((*obj).value_070) {
							tflags |= 0x10;
						}
						d2_GetElementResourceSize(obj->value_000, &w, &h);
						if ((*obj).value_1dc != -1) {
							sx = (*obj).value_1dc - *(int*) (base + 0x188);
							top = (*obj).width;
						}
						else {
							sx = w - *(int*) (base + 0x188);
							sx = sx + (*obj).x + 6;
							top = w + w * 2 + (*obj).width;
						}
						if ((*obj).value_1e0 != -1) {
							sy = ybase - *(int*) (base + 0x18c);
							sy = sy + (*obj).value_1e0;
						}
						else {
							sy = ybase - *(int*) (base + 0x18c);
							sy = sy + (*obj).y - 1;
						}
						txt = ((char*) obj) + 0x8c;
						d2_DrawWordWrappedText(sx, sy, top, (*obj).height, (int) surf, txt, tflags);
						break;
					case 0x41:
						d2_DrawField((*obj).value_088, (int) surf);
						break;
					case 0x43:
						if ((*obj).mode > 0) {
							d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
							surfInt = d2_CurrentFont;
							d2_SelectFont((*obj).font);
							flags = 0;
							if ((*obj).value_03c) {
								flags = 2;
							}
							else if ((*obj).value_060) {
								flags = 1;
							}
							if ((*obj).value_06c) {
								flags |= 8;
							}
							d2_DrawWordWrappedText(
								sx,
								sy,
								(*obj).width,
								(*obj).height,
								(int) surf,
								*(char**) (&(*obj).value_088),
								flags
							);
							d2_SelectFont(surfInt);
						}
						break;
					case 0x45:
						oh1 = (*obj).x;
						oh2 = (*obj).y;
						(*obj).x = oh1 - *(int*) (base + 0x188);
						v = ybase - *(int*) (base + 0x18c);
						v = v + oh2;
						(*obj).y = v;
						d2_DrawValueGauge(obj->value_000, (int) surf);
						(*obj).x = oh1;
						(*obj).y = oh2;
						break;
					}
				}
				d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
			}
		}
		d2_FlushQueuedQuads(saved, (int) d2_RenderToSurface, (int) surf);
	}
}
#endif

/* --- d2_SetGroupVisibility.c --- */

typedef struct D2_110_FORM_WINDOWS {
	int pad0;
	int windows[0x60];
	int count;
	char pad188[0x190 - 0x188];
	int used;
	char pad194[0x19c - 0x194];
	int shown;
	char pad1a0[D2_FORM_SIZE - 0x1a0];
} D2_110_FORM_WINDOWS;

#ifdef REBREW_GOLD
extern GuiObj d2_Forms[];
#else
extern D2_FORM_RECORD d2_Forms[];
#endif

/* ADDRESS: GOLDTL 0x00471a30 */
/* ADDRESS: GOLDDETL 0x00464f30 */
/* ADDRESS: GOLDDE 0x004754d0 */
void d2_SetFormControlsEnabled(int formId, int visible)
{
	D2_110_FORM_WINDOWS* form;
	D2_GUI_WINDOW* window;
	int i;
	int j;

	form = &((D2_110_FORM_WINDOWS*) d2_Forms)[formId];
	if (form->used) {
		for (i = 0; i < form->count; i++) {
			window = (D2_GUI_WINDOW*) &d2_Windows[form->windows[i]];
			for (j = 0; j < window->control_count; j++) {
				((D2_GUI_CONTROL*) d2_Controls)[window->control_ids[j]].disabled = (visible == 0);
			}
		}
		form->shown = visible;
	}
}

/* --- d2_SetFormVisibility.c --- */

typedef struct D2_111_Obj {
	int pad0;
	int wins[0x60];
	int count;
	char pad188[0x190 - 0x188];
	int used;
	char pad194[0x19c - 0x194];
	int shown;
	int active;
	char pad1a4[0x2bc - 0x1a4];
} D2_111_Obj;
/* SIZE 0x2bc */

typedef struct D2_111_Slot {
	char pad0[0x20];
	int type;
	char pad24[0x48 - 0x24];
	int hidden;
	int pad4c;
	D2_111_Obj* owner;
	char pad54[0x2f4 - 0x54];
} D2_111_Slot;
/* SIZE 0x2f4 */

#ifdef REBREW_GOLD
extern GuiObj d2_Forms[];
#endif

#ifndef REBREW_GOLD
extern D2_FORM_RECORD d2_Forms[];
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00475580 */
/* ADDRESS: GOLDDE 0x00475590 */
void d2_SetFormVisibility(int index, int value)
{
	GuiObj* object;
	int i;

	object = &d2_Forms[index];
	if (object->used != 0) {
		for (i = 0; i < 0x300; i++) {
			if (d2_Controls[i].kind != 0 && d2_Controls[i].f40 == (int) object) {
				d2_SetSlotVisibility(i, value);
			}
		}
		*(int*) ((char*) object + 0x1a0) = value;
	}
}
#else
/* ADDRESS: GOLDTL 0x00471af0 */
/* ADDRESS: GOLDDETL 0x00464ff0 */
void d2_SetFormVisibility(int formId, int visible)
{
	D2_111_Obj* form;
	int i;

	form = &((D2_111_Obj*) d2_Forms)[formId];
	if (form->used) {
		for (i = 0; i < d2_ELEMENT_CAPACITY; i++) {
			if (((D2_CONTROL_TL*) d2_Controls)[i].kind &&
				*(D2_111_Obj**) &((D2_CONTROL_TL*) d2_Controls)[i].value_050 == form) {
				((D2_CONTROL_TL*) d2_Controls)[i].value_048 = (visible == 0);
			}
		}
		form->active = visible;
	}
}
#endif

/* --- d2_CenterDialogWindows.c --- */

#ifdef REBREW_GOLD
/* Offset of the frame control id of a window. */
#define WINDOW_CONTROL 0x26c
#define SCREEN_CENTER_X d2_ScreenHalfWidth
#define SCREEN_CENTER_Y d2_ScreenHalfHeight
#else
#define WINDOW_CONTROL 0x27c
#define SCREEN_CENTER_X d2_CenterX
#define SCREEN_CENTER_Y d2_DialogCenterY
#endif
extern int SCREEN_CENTER_X;
extern int SCREEN_CENTER_Y;

typedef struct D2_112_FORM_WINDOWS {
	int pad0;
	int windows[0x60];
	int count;
	char pad188[D2_FORM_SIZE - 0x188];
} D2_112_FORM_WINDOWS;

#ifdef REBREW_GOLD
extern GuiObj d2_Forms[];
#else
extern D2_FORM_RECORD d2_Forms[];
#endif

void d2_PositionControl(D2_COORD x, D2_COORD y, int slot);

/* ADDRESS: GOLDTL 0x00471b60 */
/* ADDRESS: GOLDDETL 0x00465060 */
/* ADDRESS: GOLDDE 0x00475600 */
void d2_CenterDialogWindows(int formId)
{
	D2_112_FORM_WINDOWS* form;
	D2_GUI_WINDOW* window;
	int i;

	form = &((D2_112_FORM_WINDOWS*) d2_Forms)[formId];
	for (i = 0; i < form->count; i++) {
		window = (D2_GUI_WINDOW*) &d2_Windows[form->windows[i]];
		if (((D2_GUI_CONTROL*) d2_Controls)[*(int*) ((char*) window + WINDOW_CONTROL)].parent == 0) {
			d2_PositionControl(
				SCREEN_CENTER_X - window->width / 2,
				SCREEN_CENTER_Y - window->height / 2,
				*(int*) ((char*) window + WINDOW_CONTROL)
			);
		}
	}
}

/* --- d2_PositionWindow.c --- */
#if !defined(REBREW_GOLD)
/* One call after both if/else pairs: msvc6 duplicates the call tail into */
/* each arm of the second test, as the reference does. */

/* SIZE 0x3cc */

void d2_PositionControl(D2_COORD x, D2_COORD y, int slot);

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x00465100 */
void d2_PositionWindow(int k, unsigned char center)
{
	D2_WIN* w;
	int x;
	int y;

	w = &((D2_WIN*) d2_Windows)[k];
	if (center & 1) {
		x = d2_CenterX - w->width / 2;
	}
	else {
		x = w->left;
	}
	if (center & 2) {
		y = d2_DialogCenterY - w->height / 2;
	}
	else {
		y = w->top;
	}
	d2_PositionControl(x, y, w->slot);
}
#endif
#endif

/* --- d2_form_controls.c --- */
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
extern GuiObj d2_Forms[];

typedef GOLD_GUI_WINDOW CenterWindow;
void d2_PositionControl(short x, short y, int slot);

#define CENTER_WINDOW(idx) (&((CenterWindow*) d2_Windows)[idx])
#define CENTER_X(w) ((w)->x)
#define CENTER_Y(w) ((w)->y)
#define CENTER_W(w) ((w)->width)
#define CENTER_H(w) ((w)->height)
#define CENTER_ID(w) ((w)->id)
#define CENTER_ORIGIN (*(int*) &d2_ScreenHalfWidth)
#define CENTER_SCREEN_WIDTH (*(short*) &d2_ViewportWidth)
#define CENTER_SCREEN_HEIGHT (*(short*) &d2_ScreenHeight)
#define CENTER_MOVE d2_PositionControl
#else
extern char d2_ScreenHalfWidth[];
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
void d2_PositionControl(int, int, int);
#include "Develop/client_types.h"
typedef D2_FORM_RECORD Obj;

extern D2_FORM_RECORD d2_Forms[];

void d2_CenterWindow(int win, int flags);
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
extern int d2_CurrentFormIndex;
extern Win_1015f40 d2_Windows[0x60];
typedef struct D2_114_Slot {
	int id;
	int used;
	int value;
	char* data;
	int x;
	int y;
	int w;
	int h;
	int type;
	char pad24[0x38 - 0x24];
	int text;
	char pad3c[0x48 - 0x3c];
	int hidden;
	char pad4c[0x58 - 0x4c];
	int dirty;
	char pad5c[0x88 - 0x5c];
	int result;
	char* buf;
	char pad90[0x2f4 - 0x90];
} D2_114_Slot;

int d2_GetControlValue(int id);

typedef int CenterWindow;
#define CENTER_WINDOW(idx) ((CenterWindow*) ((int) &d2_Windows + (idx) * D2_WINDOW_SIZE))
#define CENTER_X(w) ((w)[1])
#define CENTER_Y(w) ((w)[2])
#define CENTER_W(w) ((w)[3])
#define CENTER_H(w) ((w)[4])
#define CENTER_ID(w) (*(int*) ((char*) (w) + 0x27c))
#define CENTER_ORIGIN (*(int*) &d2_ScreenHalfWidth)
#define CENTER_SCREEN_WIDTH (*(int*) &d2_ViewportWidth)
#define CENTER_SCREEN_HEIGHT (*(int*) &d2_ScreenHeight)
#define CENTER_MOVE d2_PositionControl
#endif

/* ADDRESS: GOLDTL 0x00471c80 */
/* ADDRESS: GOLDDETL 0x00465180 */
/* ADDRESS: GOLD 0x00475720 */
/* ADDRESS: GOLDDE 0x00475730 */
void d2_CenterWindow(int idx, int flags)
{
	CenterWindow* p;
	float value;
	float bound;
	int t;

	p = CENTER_WINDOW(idx);
	if (flags & 1) {
		t = CENTER_W(p) / 2;
		value =
			(float) (CENTER_X(p) + t) - (float) CENTER_ORIGIN / d2_UiCenterScale + (float) CENTER_ORIGIN - (float) t;
	}
	else {
		value = (float) CENTER_X(p);
	}
	if (flags & 2) {
		bound = (float) (CENTER_Y(p) + CENTER_H(p) / 2) * d2_UiCenterScale - (float) (CENTER_H(p) / 2);
	}
	else {
		bound = (float) CENTER_Y(p);
	}
	if ((float) (CENTER_SCREEN_WIDTH - CENTER_W(p)) < value) {
		value = (float) (CENTER_SCREEN_WIDTH - CENTER_W(p));
	}
	if ((float) (CENTER_SCREEN_HEIGHT - CENTER_H(p)) < bound) {
		bound = (float) (CENTER_SCREEN_HEIGHT - CENTER_H(p));
	}
	CENTER_MOVE((int) value, (int) bound, CENTER_ID(p));
}

/* ADDRESS: GOLDTL 0x00471d80 */
/* ADDRESS: GOLD 0x00475840 */
/* ADDRESS: GOLDDE 0x00475850 */
/* ADDRESS: GOLDDETL 0x00465280 */
void d2_CenterForm(int k, int flags)
{
	d2_CenterWindow(d2_Forms[k].wins[0], flags);
}

/* --- d2_PositionFormWindows.c --- */
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"

#define FORM_WINDOWS(i) ((char*) &((GuiObj*) d2_Forms)[i])
#define FORM_WINDOW_CONTROL(i) (((GOLD_GUI_WINDOW*) d2_Windows)[i].id)
#define FORM_CONTROL_HAS_PARENT(i) (d2_Controls[i].parent != 0)
#define FORM_POSITION_WINDOW d2_CenterWindowAxes
#else
#include "Develop/Units/d2.v1/d2_gui.h"
void d2_PositionWindow(int, unsigned char);

#define FORM_WINDOWS(i) ((char*) ((int) &d2_Forms + (i) * 0x2bc))
#define FORM_WINDOW_CONTROL(i) (*(int*) (((int) &d2_Controls + 0x31c) + (i) * 0x3cc))
#define FORM_CONTROL_HAS_PARENT(i) (*(int*) (*(int*) &d2_Controls + (i) * 756 + 0x40) != 0)
#define FORM_POSITION_WINDOW d2_PositionWindow
#endif

/* ADDRESS: GOLDTL 0x00471db0 */
/* ADDRESS: GOLDDETL 0x004652b0 */
/* ADDRESS: GOLDDE 0x00475870 */
void d2_PositionFormWindows(int groupIndex, int center)
{
	char* base;
	int i;
	int id;
	int t;

	base = FORM_WINDOWS(groupIndex);
	for (i = 0; i < *(int*) (base + 0x184); i++) {
		id = *(int*) (base + 4 + i * 4);
		t = FORM_WINDOW_CONTROL(id);
		if (!FORM_CONTROL_HAS_PARENT(t)) {
			FORM_POSITION_WINDOW(id, center);
		}
	}
}

/* --- d2_DestroyForm.c --- */
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_gui.h"

#include <string.h>
extern GuiObj d2_Forms[];
int d2_CloseWindow(int);
void d2_ReleaseSurface(void*);

/* ADDRESS: GOLD 0x004758e0 */
/* ADDRESS: GOLDDE 0x004758f0 */
void d2_DestroyForm(int index)
{
	GuiObj* object;
	int i;

	/* NOLINTNEXTLINE(misc-redundant-expression): the redundant test reproduces the native code */
	if (index > 0x30 && index < 1) {
		return;
	}

	object = &d2_Forms[index];
	if (d2_Forms[index].used == 0) {
		return;
	}
	for (i = d2_Forms[index].count - 1; i >= 0; i--) {
		d2_CloseWindow(d2_Forms[index].wins[i]);
	}
	if (*(int*) ((char*) object + 0x1a4) != 0) {
		d2_ReleaseSurface((void*) *(int*) ((char*) object + 0x1a4));
	}
	if (*(int*) ((char*) object + 0x1a8) != 0) {
		d2_ReleaseSurface((void*) *(int*) ((char*) object + 0x1a8));
	}
	memset(object, 0, sizeof(*object));
}
#else
#include "Develop/DieGildeAddOn/game/client_data.h"

#include <string.h>

extern int d2_CloseWindow(int index);
extern void d2_ReleaseSurface(void* o);
/* ADDRESS: GOLDTL 0x00471e30 */
/* ADDRESS: GOLDDETL 0x00465330 */
void d2_DestroyForm(int dialogIndex)
{
	D2_FORM_RECORD* base;
	int i;
	int* slot;
	int* items;

	if (dialogIndex > 0x30) {
		if (dialogIndex < 1) {
			return;
		}
	}
	base = &d2_Forms[dialogIndex];
	if (base->used == 0) {
		return;
	}
	items = (int*) d2_FormPageWindows;
	for (i = d2_Forms[dialogIndex].count - 1; i >= 0; i--) {
		d2_CloseWindow(items[dialogIndex * 175 + i]);
	}
	slot = (int*) base->h;
	for (i = 0; i < 2; i++) {
		if (slot[-2] != 0) {
			d2_ReleaseSurface((void*) slot[-2]);
		}
		if (slot[0] != 0) {
			d2_ReleaseSurface((void*) slot[0]);
		}
		slot++;
	}
	memset(base, 0, 700);
}
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00471ee0 */
void d2_SetControlValue(int i, int v)
{
	*(&((D2_GUI_CONTROL*) d2_Controls)[(*(int*) (((char*) d2_Forms) + d2_CurrentFormIndex * D2_FORM_SIZE + 0x194) + i)]
		   .value_038) = v;
}

/* ADDRESS: GOLDTL 0x00471f20 */
char* d2_GetFormControl(int j, int k)
{
	D2_WIN* m;

	m = (D2_WIN*) (((char*) d2_Windows) +
				   ((int*) (((char*) d2_Forms) + d2_CurrentFormIndex * D2_FORM_SIZE + 4))[k] * D2_WINDOW_SIZE);
	if (j > m->count) {
		return 0;
	}
	return (char*) &((D2_GUI_CONTROL*) d2_Controls)[(m->children)[j]];
}

#endif

/* --- d2_GetControlValue.c --- */

typedef struct D2_117_Slot {
	int id;
	int used;
	int value;
	char* data;
	int x;
	int y;
	int w;
	int h;
	int type;
	char pad24[0x38 - 0x24];
	int text;
	char pad3c[0x48 - 0x3c];
	int hidden;
	char pad4c[0x58 - 0x4c];
	int dirty;
	char pad5c[0x88 - 0x5c];
	int result;
	char* buf;
	char pad90[0x2f4 - 0x90];
} D2_117_Slot;

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00475970 */
/* ADDRESS: GOLDDE 0x00475980 */
int d2_GetControlValue(int slot)
{
	GuiEnt* s;
	char* d;

	s = &d2_Controls[slot];
	if (s->kind == 0x41) {
		d = s->data;
		if (*(int*) (d + 0x28) & 0x10) {
			return *(int*) (d + 0x14c);
		}
		if (*(int*) (d + 0x28) & 1) {
			return (int) (d + 0x2c);
		}
		if (*(int*) (d + 0x28) & 2) {
			return *(int*) (d + 0x12c);
		}
	}
	if (s->dirty) {
		return s->f28;
	}
	if (s->kind == 0x45) {
		return (int) s->buf;
	}
	return -1;
}
#else
/* ADDRESS: GOLDTL 0x00471f80 */
/* ADDRESS: GOLDDETL 0x004653e0 */
int d2_GetControlValue(int slot)
{
	D2_117_Slot* s;
	char* d;

	s = (D2_117_Slot*) &((D2_CONTROL_TL*) d2_Controls)[slot];
	if ((*&((D2_CONTROL_TL*) s)->kind) == 0x41) {
		d = (*(char**) &((D2_CONTROL_TL*) s)->data);
		if (*(int*) (d + 0x28) & 0x10) {
			return *(int*) (d + 0x14c);
		}
		if (*(int*) (d + 0x28) & 1) {
			return (int) (d + 0x2c);
		}
		if (*(int*) (d + 0x28) & 2) {
			return *(int*) (d + 0x12c);
		}
	}
	if ((*&((D2_CONTROL_TL*) s)->value_058)) {
		return (*&((D2_CONTROL_TL*) s)->value_038);
	}
	if ((*&((D2_CONTROL_TL*) s)->kind) == 0x45) {
		return (int) (*(char**) &((D2_CONTROL_TL*) s)->payload.fields.value_08c);
	}
	return -1;
}
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00471ff0 */
int d2_GetFormControlValue(int j, int k)
{
	D2_WIN* m;

	m = (D2_WIN*) (((char*) d2_Windows) +
				   ((int*) (((char*) d2_Forms) + d2_CurrentFormIndex * D2_FORM_SIZE + 4))[k] * D2_WINDOW_SIZE);
	if (j > m->count) {
		return 0;
	}
	return d2_GetControlValue((m->children)[j]);
}
#endif

/* --- d2_SetElementScale.c --- */

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00472050 */
/* ADDRESS: GOLDDETL 0x00465450 */
int d2_GetElementResourceSize(int slot, int* w, int* h)
{
	D2_CONTROL_TL* s;
	char* f;
	char* g;

	if (slot != -1) {
		s = &((D2_CONTROL_TL*) d2_Controls)[slot];
		if (s->kind == 1 || s->kind == 8 || s->kind == 5) {
			f = d2_GetResourceData(s->value_008);
			if (f) {
				if (s->kind != 8 && s->kind != 5) {
					*w = *(unsigned short*) (f + 6);
					*h = *(unsigned short*) (f + 8);
					return 1;
				}
				g = ((char**) *(char**) (f + 0x18))[s->value_088];
				if (g) {
					*w = *(unsigned short*) (g + 2);
					*h = *(unsigned short*) (g + 6);
				}
				return 1;
			}
		}
	}
	return 0;
}
#endif

/* --- d2_GetFieldData.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct D2_119_Slot {
	int id;
	int used;
	int value;
	char* data;
	int x;
	int y;
	int w;
	int h;
	int type;
	char pad24[0x38 - 0x24];
	int text;
	char pad3c[0x48 - 0x3c];
	int hidden;
	char pad4c[0x58 - 0x4c];
	int dirty;
	char pad5c[0x88 - 0x5c];
	int result;
	char* buf;
	char pad90[0x2f4 - 0x90];
} D2_119_Slot;
/* SIZE 0x2f4 */

/* SIZE 0x3cc */
typedef D2_FORM_RECORD Obj;
/* SIZE 0x2bc */

#ifndef REBREW_GOLD
extern D2_FORM_RECORD d2_Forms[];
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00472100 */
char* d2_GetFieldData(int slot_idx, int win_idx)
{
	D2_WIN* w;
	D2_CONTROL_TL* s;

	w = &((D2_WIN*) d2_Windows)[d2_Forms[d2_CurrentFormIndex].wins[win_idx]];
	if (slot_idx > w->count) {
		return 0;
	}
	s = &((D2_CONTROL_TL*) d2_Controls)[w->children[slot_idx]];
	if (s->kind == 0x41) {
		return *(char**) &s->data;
	}
	return 0;
}
#endif
#endif

/* --- d2_SetSlotVisibility.c --- */

/* ADDRESS: GOLD 0x00475a90 */
/* ADDRESS: GOLDTL 0x00472170 */
/* ADDRESS: GOLDDETL 0x00465500 */
/* ADDRESS: GOLDDE 0x00475aa0 */
void d2_SetSlotVisibility(int id, int visible)
{
	D2_GUI_CONTROL* control;
	D2_GUI_WINDOW* window;
	int i;

	control = &((D2_GUI_CONTROL*) d2_Controls)[id];
	control->value_048 = (visible == 0);
	if (control->kind == d2_CONTROL_WINDOW) {
		window = (D2_GUI_WINDOW*) &d2_Windows[control->value_088];
		for (i = 0; i < window->control_count; i++) {
			d2_SetSlotVisibility(window->control_ids[i], visible);
		}
#ifdef REBREW_GOLD
		if (((int*) ((char*) window + 0x3b8))[0] != -1) {
			d2_SetSlotVisibility(((int*) ((char*) window + 0x3b8))[0], visible);
		}
		if (((int*) ((char*) window + 0x3b8))[1] != -1) {
			d2_SetSlotVisibility(((int*) ((char*) window + 0x3b8))[1], visible);
		}
		if (((int*) ((char*) window + 0x3b8))[2] != -1) {
			d2_SetSlotVisibility(((int*) ((char*) window + 0x3b8))[2], visible);
		}
#endif
	}
}

/* --- d2_SetChildControlHidden.c --- */

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004721e0 */
int* d2_SetChildControlHidden(int a, int b, int c)
{
	int n;
	int value;
	int count;
	D2_WIN* win;
	int* arr;
	int idx;
	int flag;

	n = d2_CurrentFormIndex;
	value = d2_FormPageWindows[n].i[b];
	win = &((D2_WIN*) d2_Windows)[value];
	count = win->count;
	if (a > count - 1) {
		return (int*) win;
	}
	arr = win->children;
	idx = arr[a];
	flag = (c == 0);
	((D2_CONTROL_TL*) d2_Controls)[idx].value_048 = flag; /* no return: native leaves the base in eax, no callers */
}
#endif

/* --- d2_GetWindowListItem.c --- */

#if !defined(REBREW_GOLD)
typedef D2_FORM_RECORD Obj;
/* SIZE 0x2bc */
#endif

#ifdef REBREW_GOLD
extern GuiObj d2_Forms[];
#endif
#ifndef REBREW_GOLD
extern D2_FORM_RECORD d2_Forms[];
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00475b70 */
/* ADDRESS: GOLDDE 0x00475b80 */
int d2_GetWindowListItem(int group, int item, int index)
{
	GOLD_GUI_WINDOW* p;

	if (group != -1) {
		p = &d2_Windows[d2_Forms[group].wins[item]];
	}
	else {
		p = &d2_Windows[item];
	}
	if (index > p->count) {
		return -1;
	}
	return p->list[index];
}
#else
/* ADDRESS: GOLDTL 0x00472250 */
/* ADDRESS: GOLDDETL 0x00465570 */
int d2_GetWindowListItem(int k, int i, int j)
{
	D2_WIN* w;

	if (k != -1) {
		w = &((D2_WIN*) d2_Windows)[d2_Forms[k].wins[i]];
	}
	else {
		w = &((D2_WIN*) d2_Windows)[i];
	}
	if (j > w->count) {
		return -1;
	}
	return w->children[j];
}
#endif

/* --- d2_GetValueStep.c --- */
/* ADDRESS: GOLDTL 0x004722c0 */
/* ADDRESS: GOLDDETL 0x004655e0 */
/* ADDRESS: GOLDDE 0x00475bf0 */
int d2_GetValueStep(char* element)
{
	int step;
	int value_range;

	step = 1;
	value_range = *(int*) (element + 0x18) - *(int*) (element + 0x1c);
	if (value_range >= 125000) {
		step = 10000;
	}
	else if (value_range >= 100000) {
		step = 5000;
	}
	else if (value_range >= 75000) {
		step = 4000;
	}
	else if (value_range >= 50000) {
		step = 3000;
	}
	else if (value_range >= 37500) {
		step = 2000;
	}
	else if (value_range >= 25000) {
		step = 1500;
	}
	else if (value_range >= 12500) {
		step = 1000;
	}
	else if (value_range >= 5000) {
		step = 500;
	}
	else if (value_range >= 2500) {
		step = 200;
	}
	else if (value_range >= 1000) {
		step = 100;
	}
	else if (value_range >= 250) {
		step = 50;
	}
	else if (value_range >= 100) {
		step = 10;
	}
	return step;
}

/* --- d2_SetElementValue.c --- */

#ifdef REBREW_GOLD
#define d2_GUI_POOL d2_Controls
#define d2_GUI_ID_LIMIT 0x300
#define d2_GUI_NUMBER_OFFSET 0x80
#define d2_GUI_DIRTY_OFFSET 0x48
#define d2_GUI_STATE_OFFSET 0x28
#else
#define d2_GUI_POOL d2_Controls
#define d2_GUI_ID_LIMIT d2_ELEMENT_CAPACITY
#define d2_GUI_NUMBER_OFFSET 0x90
#define d2_GUI_DIRTY_OFFSET 0x58
#define d2_GUI_STATE_OFFSET 0x38
#endif

/* Inferred interface: widget kind and flags select the payload. */
/* ADDRESS: GOLDTL 0x00472380 */
/* ADDRESS: GOLDDETL 0x004656a0 */
/* ADDRESS: GOLDDE 0x00475cb0 */
void d2_SetElementValue(int id, ...)
{
	D2_GUI_ITEM* e;
	char* sub;
	int fl;
	int step;
	int v;
	int n;
	int firstValue;
	int secondValue;
	int thirdValue;
	int fourthValue;
	char* text;
	va_list ap;

	if (id == -1 || id > d2_GUI_ID_LIMIT) {
		return;
	}
	va_start(ap, id);
	e = &((D2_GUI_ITEM*) d2_GUI_POOL)[id];
	if (e->kind == 0x41) {
		sub = e->data;
		if (*(int*) (sub + 0x28) & 1) {
			text = va_arg(ap, char*);
			if (strlen(text) > 0xfe) {
				va_end(ap);
				return;
			}
			strcpy(sub + 0x2c, text);
			va_end(ap);
			return;
		}
		if (*(int*) (sub + 0x28) & 2) {
			firstValue = va_arg(ap, int);
			secondValue = va_arg(ap, int);
			thirdValue = va_arg(ap, int);
			*(int*) (sub + 0x1c) = firstValue;
			*(int*) (sub + 0x18) = secondValue;
			*(int*) (sub + 0x12c) = thirdValue;
			itoa(thirdValue, sub + 0x2c, 10);
			fl = *(int*) (sub + 0x28);
			if (fl & 0x80) {
				step = d2_GetValueStep(sub);
				*(int*) (sub + 0x18) -= (*(int*) (sub + 0x18) - *(int*) (sub + 0x1c)) % step;
				*(int*) (sub + 0x1c) += (*(int*) (sub + 0x18) - *(int*) (sub + 0x1c)) % step;
				v = *(int*) (sub + 0x12c) / step * step;
				n = (*(int*) (sub + 0x18) - *(int*) (sub + 0x1c)) / step;
				*(int*) (sub + 0x12c) = v;
				if (n > 0x19) {
					*(int*) (sub + 0x18) = step * 25;
				}
				if (v == -1 && (fl & 0x40)) {
					va_end(ap);
					return;
				}
				*(int*) (sub + 0x12c) = *(int*) (sub + 0x1c) > v ? *(int*) (sub + 0x1c) : v;
			}
			va_end(ap);
			return;
		}
	}
	if (e->kind == 0x45) {
		firstValue = va_arg(ap, int);
		secondValue = va_arg(ap, int);
		thirdValue = va_arg(ap, int);
		*(int*) ((char*) e + d2_GUI_NUMBER_OFFSET) = firstValue;
		*(int*) ((char*) e + d2_GUI_NUMBER_OFFSET + 4) = secondValue;
		*(int*) ((char*) e + d2_GUI_NUMBER_OFFSET - 4) = thirdValue;
		if (*((unsigned char*) e + d2_GUI_NUMBER_OFFSET + 8) & 0x10) {
			fourthValue = va_arg(ap, int);
			*(int*) ((char*) e + d2_GUI_NUMBER_OFFSET + 0x10) = fourthValue;
		}
	}
	else if (*(int*) ((char*) e + d2_GUI_DIRTY_OFFSET) != 0 || *(int*) ((char*) e + d2_GUI_DIRTY_OFFSET + 4) != 0) {
		firstValue = va_arg(ap, int);
		*(int*) ((char*) e + d2_GUI_STATE_OFFSET + 4) = *(int*) ((char*) e + d2_GUI_STATE_OFFSET) =
			(unsigned char) firstValue;
	}
	va_end(ap);
}

/* --- d2_SetFormElementValue.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)

typedef struct {
	int i[0x3cc / 4];
} D2_FORM_WINDOW;
/* SIZE 0x3cc */

typedef struct {
	int i[0x2f4 / 4];
} D2_FORM_ENTRY_VIEW;
/* SIZE 0x2f4 */

typedef Page_1038144 D2_FORM_PAGE_VIEW;
/* SIZE 0x2bc */

#if !defined(REBREW_GOLD)
extern Win_1015f40 d2_Windows[0x60];
extern Page_1038144 d2_FormPageWindows[];

/* ADDRESS: GOLDTL 0x00472510 */
void d2_SetFormElementValue(int idx, int slot, int value1, int value2, int value3, int value4)
{
	D2_FORM_WINDOW* w;
	D2_CONTROL_TL* e;
	char* sub;

	w = &((D2_FORM_WINDOW*) d2_Windows)[d2_FormPageWindows[d2_CurrentFormIndex].i[slot]];
	if (idx > w->i[0x2c / 4]) {
		return;
	}
	e = &((D2_CONTROL_TL*) d2_Controls)[((int*) w->i[0x28 / 4])[idx]];
	if ((*&e->kind) == 0x41) {
		sub = (char*) (*(int*) &e->data);
		if (*(int*) (sub + 0x28) & 1) {
			if (strlen((char*) value1) > 0xfe) {
				return;
			}
			strcpy(sub + 0x2c, (char*) value1);
			return;
		}
		if (*(int*) (sub + 0x28) & 2) {
			*(int*) (sub + 0x1c) = value1;
			*(int*) (sub + 0x18) = value2;
			*(int*) (sub + 0x12c) = value3;
			return;
		}
	}
	if ((*&e->kind) == 0x45) {
		(*&e->payload.fields.value_090) = value1;
		(*&e->payload.fields.value_094) = value2;
		(*&e->payload.fields.value_08c) = value3;
		if (*((unsigned char*) &e->payload.fields.value_098) & 0x10) {
			(*&e->payload.fields.value_0a0) = value4;
		}
	}
	else if ((*&e->value_058) != 0 || (*&e->value_05c) != 0) {
		(*&e->value_03c) = (*&e->value_038) = (unsigned char) value1;
	}
}
#endif
#endif

/* --- d2_SetElementEnabled.c --- */

/* ADDRESS: GOLD 0x00475e30 */
/* ADDRESS: GOLDTL 0x00472640 */
/* ADDRESS: GOLDDETL 0x00465830 */
/* ADDRESS: GOLDDE 0x00475e40 */
void d2_SetElementEnabled(int elementId, int enabled)
{
	int disabled;

	if (elementId != -1) {
		disabled = enabled == 0;
		((D2_GUI_CONTROL*) d2_Controls)[elementId].disabled = disabled;
		((D2_GUI_CONTROL*) d2_Controls)[elementId].value_060 = disabled;
	}
}

/* --- d2_SetElementScale.c --- */
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00475e70 */
/* ADDRESS: GOLDDE 0x00475e80 */
void d2_SetElementScale(int id, int scale)
{
	int w;
	int idx;
	int d;
	int cw;
	int ch;

	if (id == -1) {
		return;
	}
	idx = id;
	if (!d2_QueryElementResourceSize(idx, &w, &id)) {
		d2_QueryElementResourceSize(idx, &w, &id);
		return;
	}
	ch = id;
	cw = w;
	*(int*) ((char*) &d2_Controls[idx] + 0x70) = scale;
	if (scale > 1) {
		d2_Controls[idx].w = (cw * scale);
		d2_Controls[idx].f16 = (ch * scale);
	}
	if (scale < -1) {
		d = abs(scale);
		d2_Controls[idx].w = (cw / d);
		d2_Controls[idx].f16 = (ch / d);
	}
}
#else
/* ADDRESS: GOLDTL 0x00472680 */
/* ADDRESS: GOLDDETL 0x00465870 */
void d2_SetElementScale(int id, int scale)
{
	int h;
	int w;
	int n;
	int w0;
	int h0;

	if (id == -1) {
		return;
	}
	if (d2_GetElementResourceSize(id, &h, &w) == 0) {
		d2_GetElementResourceSize(id, &h, &w);
		return;
	}
	w0 = w;
	h0 = h;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].value_080) = scale;
	if (scale > 1) {
		(*&((D2_CONTROL_TL*) d2_Controls)[id].width) = h0 * scale;
		(*&((D2_CONTROL_TL*) d2_Controls)[id].height) = w0 * scale;
	}
	if (scale < -1) {
		n = abs(scale);
		(*&((D2_CONTROL_TL*) d2_Controls)[id].width) = h0 / n;
		(*&((D2_CONTROL_TL*) d2_Controls)[id].height) = w0 / n;
	}
}
#endif

/* --- d2_SetFieldMultiplier.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern char g_102d280[];
/* ADDRESS: GOLDTL 0x00472740 */
void d2_SetFieldMultiplier(int element_id, int multiplier)
{
	*(int*) (g_102d280 + ((D2_CONTROL_TL*) (d2_Controls))[element_id].value_088 * 0x160) = multiplier;
}
#endif
/* --- d2_SetBildArgument.c --- */

/* ADDRESS: GOLDTL 0x00472770 */
/* ADDRESS: GOLDDETL 0x00465930 */
/* ADDRESS: GOLDDE 0x00475f40 */
void d2_SetBildArgument(int i, int v)
{
#ifdef REBREW_GOLD
	*(int*) (d2_BildArgument2 + d2_Controls[i].bild_offset * 0x160) = v;
#else
	*(int*) (d2_BildArgument2 + *(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[i].value_088)) * 0x160) = v;
#endif
}

/* --- d2_SetForm.c --- */

typedef D2_FORM_RECORD Obj;

#ifdef REBREW_GOLD
extern GuiObj d2_Forms[]; /* 0x00fb1020 */
#endif
#ifdef REBREW_GOLD
extern char* d2_CurrentWindow;
#endif

#ifndef REBREW_GOLD
extern Win_1015f40 d2_Windows[0x60];
#endif
#ifndef REBREW_GOLD
extern D2_FORM_RECORD d2_Forms[];
#endif
#ifndef REBREW_GOLD
extern char* d2_CurrentWindow;
#endif

void* d3_LoadTextureWithDefaultTint(const char* name, int force_full_resolution);
int d2_LockSurface(void*);
int d2_WriteSurfacePixel(int x, int y, unsigned char r, unsigned char g, unsigned char b, void* s);
int d2_UnlockSurface(void*);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00475f60 */
/* ADDRESS: GOLDDE 0x00475f70 */
int d2_SetForm(int k, int i)
{
	if (k) {
		d2_CurrentFormIndex = k;
	}
	else {
		k = d2_CurrentFormIndex;
	}
	if (i > d2_Forms[k].count || i < 0) {
		ReportMessage("d2_SetForm(): invalid win number");
		return 0;
	}
	d2_CurrentWindowId = d2_Forms[k].wins[i];
	d2_CurrentWindow = (char*) &d2_Windows[d2_CurrentWindowId];
	return 1;
}
#else
/* ADDRESS: GOLDTL 0x004727a0 */
/* ADDRESS: GOLDDETL 0x00465960 */
int d2_SetForm(int k, int i)
{
	if (k) {
		d2_CurrentFormIndex = k;
	}
	else {
		k = d2_CurrentFormIndex;
	}
	if (i > d2_Forms[k].count || i < 0) {
		ReportMessage("d2_SetForm(): invalid win number");
		return 0;
	}
	d2_CurrentWindowId = d2_Forms[k].wins[i];
	(*(D2_WIN**) &d2_CurrentWindow) = &((D2_WIN*) d2_Windows)[d2_CurrentWindowId];
	return 1;
}
#endif

/* --- d2_GetFormWindow.c --- */

#ifndef REBREW_GOLD
extern D2_FORM_RECORD d2_Forms[];
#endif

/* ADDRESS: GOLD 0x00475fe0 */
/* ADDRESS: GOLDTL 0x00472830 */
/* ADDRESS: GOLDDETL 0x004659f0 */
/* ADDRESS: GOLDDE 0x00475ff0 */
int d2_GetFormWindow(int formIndex, int windowIndex)
{
	if (windowIndex > *(int*) ((char*) d2_Forms + formIndex * D2_FORM_SIZE + 0x184) || windowIndex < 0) {
		return -1;
	}
	return ((int*) ((char*) d2_Forms + formIndex * D2_FORM_SIZE + 4))[windowIndex];
}

/* --- d2_SelectFont.c --- */

/* Offset of the line height in a font bank, and the variable that keeps it. */
#ifdef REBREW_GOLD
#define FONT_BANK_HEIGHT 0x2e
#else
#define FONT_BANK_HEIGHT 8
#endif
extern int d2_FontHeight;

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
	d2_FontHeight = *(unsigned short*) (d2_CurrentFontBank + FONT_BANK_HEIGHT);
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

/* --- d2_SetElementFont.c --- */

/* Offset of the font of a window. */
#ifdef REBREW_GOLD
#define WINDOW_FONT 0x27c
typedef short WINDOW_FONT_ID;
#else
#define WINDOW_FONT 0x28c
typedef int WINDOW_FONT_ID;
#endif
extern UI_FIELD d2_UiFields[0x10];

/* ADDRESS: GOLD 0x004760a0 */
/* ADDRESS: GOLDTL 0x00472900 */
/* ADDRESS: GOLDDETL 0x00465ac0 */
/* ADDRESS: GOLDDE 0x004760b0 */
void d2_SetElementFont(int id, int font)
{
	D2_GUI_CONTROL* control;

	control = &((D2_GUI_CONTROL*) d2_Controls)[id];
	control->font = font;
	switch (control->kind) {
	case 0x40:
		*(WINDOW_FONT_ID*) ((char*) &d2_Windows[control->value_088] + WINDOW_FONT) = font;
		break;
	case 0x41:
		d2_UiFields[control->value_088].font = font;
		break;
	}
}

/* --- d2_Plot.c --- */

typedef D2_FORM_RECORD Obj;

void ReportMessage(const char*);
int d2_LockSurface(void*);
int d2_UnlockSurface(void*);
int d2_WriteSurfacePixel(int x, int y, unsigned char r, unsigned char g, unsigned char b, void* s);
void* d3_LoadTextureWithDefaultTint(const char* name, int force_full_resolution);

#if defined(REBREW_GOLD)

/* ADDRESS: GOLD 0x00476210 */
/* ADDRESS: GOLDDE 0x00476220 */
void d2_Plot(int x, int y, unsigned char r, unsigned char g, unsigned char b)
{
	GOLD_GUI_WINDOW* win;
	int border;

	win = &d2_Windows[d2_CurrentWindowId];
	if (win->active == 0) {
		return;
	}
	if (win->surface == 0) {
		ReportMessage("d2_Plot:Window is not a paintbox!");
		return;
	}
	border = d2_PlotRadius & 0xff;
	if (x < border || x > win->width - border || y < border || y > win->height - border) {
		return;
	}
	d2_LockSurface((void*) win->surface);
	switch (d2_PlotRadius & 0xff) {
	case 0:
		d2_WriteSurfacePixel(x, y, r, g, b, (void*) win->surface);
		break;
	case 1:
		d2_WriteSurfacePixel(x - 1, y, r, g, b, (void*) win->surface);
		d2_WriteSurfacePixel(x + 1, y, r, g, b, (void*) win->surface);
		d2_WriteSurfacePixel(x, y + 1, r, g, b, (void*) win->surface);
		d2_WriteSurfacePixel(x, y - 1, r, g, b, (void*) win->surface);
		d2_WriteSurfacePixel(x, y, r, g, b, (void*) win->surface);
		break;
	case 2:
		d2_WriteSurfacePixel(x - 1, y, r, g, b, (void*) win->surface);
		d2_WriteSurfacePixel(x + 1, y, r, g, b, (void*) win->surface);
		d2_WriteSurfacePixel(x - 2, y, r, g, b, (void*) win->surface);
		d2_WriteSurfacePixel(x + 2, y, r, g, b, (void*) win->surface);
		d2_WriteSurfacePixel(x, y, r, g, b, (void*) win->surface);
		d2_WriteSurfacePixel(x, y + 1, r, g, b, (void*) win->surface);
		d2_WriteSurfacePixel(x, y - 1, r, g, b, (void*) win->surface);
		d2_WriteSurfacePixel(x, y + 2, r, g, b, (void*) win->surface);
		d2_WriteSurfacePixel(x, y - 2, r, g, b, (void*) win->surface);
		d2_WriteSurfacePixel(x + 1, y + 1, r, g, b, (void*) win->surface);
		d2_WriteSurfacePixel(x - 1, y - 1, r, g, b, (void*) win->surface);
		d2_WriteSurfacePixel(x - 1, y + 1, r, g, b, (void*) win->surface);
		d2_WriteSurfacePixel(x + 1, y - 1, r, g, b, (void*) win->surface);
		break;
	}
	d2_UnlockSurface((void*) win->surface);
}
#else
extern Win_1015f40 d2_Windows[0x60];

/* ADDRESS: GOLDTL 0x00472960 */
/* ADDRESS: GOLDDETL 0x00465b20 */
void d2_Plot(int x, int y, unsigned char r, unsigned char g, unsigned char b)
{
	D2_WIN* w;

	w = &((D2_WIN*) d2_Windows)[d2_CurrentWindowId];
	if (w->active == 0) {
		return;
	}
	if (w->surf == 0) {
		ReportMessage("d2_Plot:Window is not a paintbox!");
		return;
	}
	if (x < (unsigned char) d2_PlotRadius || x > w->width - (unsigned char) d2_PlotRadius ||
		y < (unsigned char) d2_PlotRadius || y > w->height - (unsigned char) d2_PlotRadius) {
		return;
	}
	d2_LockSurface(w->surf);
	switch ((unsigned char) d2_PlotRadius) {
	case 0:
		d2_WriteSurfacePixel(x, y, r, g, b, w->surf);
		break;
	case 1:
		d2_WriteSurfacePixel(x - 1, y, r, g, b, w->surf);
		d2_WriteSurfacePixel(x + 1, y, r, g, b, w->surf);
		d2_WriteSurfacePixel(x, y + 1, r, g, b, w->surf);
		d2_WriteSurfacePixel(x, y - 1, r, g, b, w->surf);
		d2_WriteSurfacePixel(x, y, r, g, b, w->surf);
		break;
	case 2:
		d2_WriteSurfacePixel(x - 1, y, r, g, b, w->surf);
		d2_WriteSurfacePixel(x + 1, y, r, g, b, w->surf);
		d2_WriteSurfacePixel(x - 2, y, r, g, b, w->surf);
		d2_WriteSurfacePixel(x + 2, y, r, g, b, w->surf);
		d2_WriteSurfacePixel(x, y, r, g, b, w->surf);
		d2_WriteSurfacePixel(x, y + 1, r, g, b, w->surf);
		d2_WriteSurfacePixel(x, y - 1, r, g, b, w->surf);
		d2_WriteSurfacePixel(x, y + 2, r, g, b, w->surf);
		d2_WriteSurfacePixel(x, y - 2, r, g, b, w->surf);
		d2_WriteSurfacePixel(x + 1, y + 1, r, g, b, w->surf);
		d2_WriteSurfacePixel(x - 1, y - 1, r, g, b, w->surf);
		d2_WriteSurfacePixel(x - 1, y + 1, r, g, b, w->surf);
		d2_WriteSurfacePixel(x + 1, y - 1, r, g, b, w->surf);
		break;
	}
	d2_UnlockSurface(w->surf);
}
#endif

/* --- d2_DrawLine.c --- */
void d2_Plot(int, int, unsigned char, unsigned char, unsigned char);

/* Draws the line from (x0,y0) to (x1,y1) in RGB. Axis-parallel lines use straight
 * runs. Other lines use the Bresenham error accumulator. */
/* ADDRESS: GOLD 0x004764e0 */
/* ADDRESS: GOLDTL 0x00472c30 */
/* ADDRESS: GOLDDETL 0x00465df0 */
/* ADDRESS: GOLDDE 0x004764f0 */
void d2_DrawLine(int x0, int y0, int x1, int y1, unsigned char r, unsigned char g, unsigned char b)
{
	int n;
	int sx;
	int sy;
	int dx;
	int dy;
	int e;
	int d2;
	int e2;

	if (y0 == y1) {
		if (x1 < x0) {
			n = x0 - x1;
			for (; n > 0; n--) {
				d2_Plot(x1++, y0, r, g, b);
			}
			return;
		}
		n = x1 - x0;
		for (; n > 0; n--) {
			d2_Plot(x0++, y0, r, g, b);
		}
		return;
	}
	if (x0 == x1) {
		if (y1 < y0) {
			n = y0 - y1;
			for (; n > 0; n--) {
				d2_Plot(x1, y1++, r, g, b);
			}
			return;
		}
		n = y1 - y0;
		for (; n > 0; n--) {
			d2_Plot(x1, y0++, r, g, b);
		}
		return;
	}
	if (x0 < x1) {
		sx = 1;
		dx = x1 - x0;
	}
	else {
		sx = -1;
		dx = x0 - x1;
	}
	if (y0 < y1) {
		sy = 1;
		dy = y1 - y0;
	}
	else {
		sy = -1;
		dy = y0 - y1;
	}
	d2_Plot(x0, y0, r, g, b);
	if (dx > dy) {
		e2 = (dy - dx) * 2;
		d2 = dy * 2;
		e = d2 - dx;
		do {
			x0 += sx;
			if (e >= 0) {
				y0 += sy;
				e += e2;
			}
			else {
				e += d2;
			}
			d2_Plot(x0, y0, r, g, b);
		} while (x0 != x1);
		return;
	}
	e2 = (dx - dy) * 2;
	d2 = dx * 2;
	e = d2 - dy;
	do {
		y0 += sy;
		if (e >= 0) {
			x0 += sx;
			e += e2;
		}
		else {
			e += d2;
		}
		d2_Plot(x0, y0, r, g, b);
	} while (y0 != y1);
}

/* --- d2_paintbox_drawing.c --- */
void d2_ClearSurface(void* a);

#if defined(REBREW_GOLD)

#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"

extern int d2_CurrentWindowId; /* 0x006ed938 */

void ReportMessage(const char* msg);
int d2_ClearSurfaceClippedRect(int x, int y, int width, int height, char* surface);

#else
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
extern int d2_CurrentWindowId;

#include "Develop/Units/Error/error_message.h"
typedef struct D2_135_Win {
	int pad0;
	int left;
	int x;
	short h;
	short pad0e;
	int margin;
	unsigned char flags;
	char pad15[0x28 - 0x15];
	int* children;
	int count;
	char pad30[0x38 - 0x30];
	int surface;
	char* text;
	char pad40[0x254 - 0x40];
	int view;
	int base;
	int sel;
	int off;
	int pos;
	int scroll;
	char pad26c[0x290 - 0x26c];
	int used;
	char pad294[0x3a0 - 0x294];
	void* tex;
	float alpha;
	char pad3a8[0x3b8 - 0x3a8];
	int hot[3];
	char pad3c4[0x3cc - 0x3c4];
} D2_135_Win;

void d2_ClearSurfaceRect(int a, int b, int c, int d, int e);
typedef struct {
	int i[0x3cc / 4];
} D2_PAINTBOX_WIN;

extern int d2_ResourceOffset;

void* d2_GetResourceData(int id);
int d2_LockSurface(void* surf);
int d2_DrawSpriteFromSet(int x, int y, int surf, void* src, int mode);
int d2_UnlockSurface(void* surf);

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00476700 */
/* ADDRESS: GOLDDE 0x00476710 */
void d2_ClearPaintbox(void)
{
	GOLD_GUI_WINDOW* m;

	m = &d2_Windows[d2_CurrentWindowId];
	if (m->active == 0) {
		ReportMessage("d2_ClearPaintbox:Invalidate window!");
		return;
	}
	if (m->surface == 0) {
		ReportMessage("d2_ClearPaintbox:Window has no paintbox!");
		return;
	}
	d2_ClearSurface((void*) m->surface);
}

/* ADDRESS: GOLD 0x00476750 */
/* ADDRESS: GOLDDE 0x00476760 */
void d2_ClearPaintboxRect(int x, int y, int width, int height)
{
	char* window;
	int paintbox;

	window = (char*) d2_Windows + d2_CurrentWindowId * 0x3c4;
	if (!*(int*) (window + 0x280)) {
		ReportMessage("d2_ClearPaintbox:Invalidate window!");
		return;
	}
	paintbox = *(int*) (window + 0x28);
	if (!paintbox) {
		ReportMessage("d2_ClearPaintbox:Window has no paintbox!");
		return;
	}
	d2_ClearSurfaceClippedRect(x, y, width, height, (char*) paintbox);
}

#else
/* ADDRESS: GOLDTL 0x00472e50 */
/* ADDRESS: GOLDDETL 0x00466010 */
void d2_ClearPaintbox(void)
{
	char* m;

	m = ((char*) d2_Windows) + d2_CurrentWindowId * 0x3cc;
	if (((D2_WIN_VIEW_TL*) m)->active == 0) {
		ReportMessage("d2_ClearPaintbox:Invalidate window!");
		return;
	}
	if (((D2_WIN_VIEW_TL*) m)->surf.s32 == 0) {
		ReportMessage("d2_ClearPaintbox:Window has no paintbox!");
		return;
	}
	d2_ClearSurface((void*) ((D2_WIN_VIEW_TL*) m)->surf.s32);
}

/* ADDRESS: GOLDTL 0x00472ea0 */
/* ADDRESS: GOLDDETL 0x00466060 */
void d2_ClearPaintboxRect(int x, int y, int width, int height)
{
	D2_135_Win* w;

	w = &((D2_135_Win*) d2_Windows)[d2_CurrentWindowId];
	if (!w->used) {
		ReportMessage("d2_ClearPaintbox:Invalidate window!");
		return;
	}
	if (!w->surface) {
		ReportMessage("d2_ClearPaintbox:Window has no paintbox!");
		return;
	}
	d2_ClearSurfaceRect(x, y, width, height, w->surface);
}

/* ADDRESS: GOLDTL 0x00472f10 */
void d2_DrawShape(int x, int y, int id)
{
	D2_PAINTBOX_WIN* w;
	int src;

	w = &((D2_PAINTBOX_WIN*) d2_Windows)[d2_CurrentWindowId];
	if (w->i[0x290 / 4] == 0) {
		ReportMessage("d2_DrawShape:Invalidate window!");
		return;
	}
	if (w->i[0x38 / 4] == 0) {
		ReportMessage("d2_DrawShape:Window has no paintbox!");
		return;
	}
	src = (int) d2_GetResourceData(id);
	if (src != 0) {
		d2_LockSurface((void*) w->i[0x38 / 4]);
		d2_DrawSpriteFromSet(x, y, w->i[0x38 / 4], (void*) src, d2_ResourceOffset);
		d2_UnlockSurface((void*) w->i[0x38 / 4]);
	}
}

#endif

/* --- d2_DrawResourceOnWindow.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern int d2_ResourceOffset;
typedef struct {
	char pad00[0x38];
	int f38;
	char pad3c[0x3cc - 0x3c];
} D2_WINDOW_SURFACE_SLOT;

void* d2_GetResourceData(int a);
int d2_DrawSpriteFromSet(int x, int y, int unused, void* set, int idx);

/* ADDRESS: GOLDTL 0x00472fa0 */
void d2_DrawResourceOnWindow(int x, int y, int resourceId)
{
	D2_WINDOW_SURFACE_SLOT* t;
	int resource;

	t = (D2_WINDOW_SURFACE_SLOT*) ((char*) d2_Windows + 0x3cc * d2_CurrentWindowId);
	resource = (int) d2_GetResourceData(resourceId);
	d2_DrawSpriteFromSet(x, y, t->f38, (void*) resource, d2_ResourceOffset);
}
#endif

/* --- d2_DrawSpriteClipped.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct {
	char pad0000[0x2c];
	int f02c;
	int f030;
	int f034;
	int f038;
} D2_CLIP_RECT_CTX;
/* SIZE 0x3c */

void d2_SetClipRect(int left, int top, int right, int bottom);
int d2_DrawSpriteFromSet(int x, int y, int surf, void* font, int c);

/* ADDRESS: GOLDTL 0x00472fe0 */
void d2_DrawSpriteClipped(int x, int y, int bild, D2_CLIP_RECT_CTX* ctx)
{
	char* font;

	font = d2_GetResourceData(bild);
	d2_SetClipRect(ctx->f02c, ctx->f030, ctx->f034, ctx->f038);
	d2_DrawSpriteFromSet(x, y, (int) ctx, font, d2_ResourceOffset);
}
#endif

/* --- d2_SetControlAnimationState.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct D2_138_Slot {
	char pad0[0x20];
	int type;
	char pad24[0x88 - 0x24];
	int result;
	char pad8c[0x2f4 - 0x8c];
} D2_138_Slot;
/* SIZE 0x2f4 */

typedef Anim_100e7a0 Anim;
/* SIZE 0x14 */

extern Anim_100e7a0 d2_AnimationSlots[0x30];
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00473030 */
void d2_SetControlAnimationState(int slot, char mode)
{
	D2_138_Slot* s;

	if (slot > 0x400) {
		return;
	}
	s = (D2_138_Slot*) &((D2_CONTROL_TL*) d2_Controls)[slot];
	if (((D2_CONTROL_TL*) s)->kind != 4) {
		return;
	}
	if (mode == 0) {
		d2_AnimationSlots[((D2_CONTROL_TL*) s)->value_088].frame = 0;
		d2_AnimationSlots[((D2_CONTROL_TL*) s)->value_088].running = 0;
	}
	else if (mode == 1) {
		d2_AnimationSlots[((D2_CONTROL_TL*) s)->value_088].frame =
			d2_AnimationSlots[((D2_CONTROL_TL*) s)->value_088].seq[0x16] - 1;
		d2_AnimationSlots[((D2_CONTROL_TL*) s)->value_088].running = 1;
	}
}
#endif
#endif

/* --- d2_StartScreenFade.c --- */
typedef struct Sprite {
	int fade_flags;
	char pad4[0x44 - 4];
	int left;
	int top;
	int width;
	int height;
	int duration_ticks;
	int start_tick;
	int last_update_tick;
	void* texture;
} Sprite;
/* SIZE 0x64 */

#define OVERLAY_SPRITE_SLOT_COUNT 0x20

#ifdef REBREW_GOLD
void* d3_CreateSceneResource(const char* name, int top);
#define LOAD_FADE_TEXTURE(name) d3_CreateSceneResource((const char*) (name), 1)
#else
void* d3_LoadTextureWithDefaultTint(const char* name, int force_full_resolution);
#define LOAD_FADE_TEXTURE(name) d3_LoadTextureWithDefaultTint((const char*) (name), 0)
#endif

/* ADDRESS: GOLD 0x004767c0 */
/* ADDRESS: GOLDTL 0x004730c0 */
/* ADDRESS: GOLDDETL 0x004660d0 */
/* ADDRESS: GOLDDE 0x004767d0 */
Sprite* d2_StartScreenFade(
	int left,
	int top,
	int width,
	int height,
	int textureName,
	int duration_ticks,
	int fade_flags
)
{
	int i;
	Sprite* sprite;

	for (i = 0; i < OVERLAY_SPRITE_SLOT_COUNT; i++) {
		if (((Sprite**) d2_OverlaySprites)[i] == 0) {
			break;
		}
	}
	if (i >= OVERLAY_SPRITE_SLOT_COUNT) {
		return 0;
	}
	sprite = m_alloc(100, "d2:fadeinfo");
	sprite->left = left;
	sprite->top = top;
	sprite->width = width;
	sprite->height = height;
	sprite->fade_flags = fade_flags;
	sprite->duration_ticks = duration_ticks;
	sprite->texture = LOAD_FADE_TEXTURE(textureName);
	sprite->start_tick = tb_TimerTicks;
	sprite->last_update_tick = tb_TimerTicks;
	((Sprite**) d2_OverlaySprites)[i] = sprite;
	return sprite;
}

/* --- d2_ReleaseOverlaySprite.c --- */

/* Offset of the texture of an overlay sprite. */
#define SPRITE_TEXTURE 0x60

/* ADDRESS: GOLD 0x00476850 */
/* ADDRESS: GOLDTL 0x00473150 */
/* ADDRESS: GOLDDETL 0x00466160 */
/* ADDRESS: GOLDDE 0x00476860 */
void d2_ReleaseOverlaySprite(void* node)
{
	int i;

	for (i = 0; i < 32; i++) {
		if (d2_OverlaySprites[i] == node) {
			d2_OverlaySprites[i] = 0;
#ifdef REBREW_GOLD
			d3_ReleaseSceneResource(*(SCENE_RESOURCE**) ((char*) node + SPRITE_TEXTURE));
#else
			if (*(int*) ((char*) node + SPRITE_TEXTURE) != 0) {
				d3_SafeReleaseSceneResource(*(int*) ((char*) node + SPRITE_TEXTURE));
			}
#endif
			m_FreeTracked(node);
			return;
		}
	}
}

/* --- d2_screen_fades.c --- */
#if !defined(REBREW_GOLD)
extern volatile int tb_TimerTicks;

typedef struct Fade Fade;

struct Fade {
	unsigned int flags;
	char p4[0x40];
	int x44;
	int x48;
	int x4c;
	int x50;
	int duration;
	unsigned int start;
	unsigned int last;
	Fade* link;
};

void d2_DrawTexturedQuad(int, int, int, int, int, float);
void d2_ReleaseOverlaySprite(void*);

/* ADDRESS: GOLDTL 0x00473190 */
/* ADDRESS: GOLDDETL 0x004661a0 */
void d2_UpdateScreenFade(Fade* t, int unused)
{
	float elapsed;
	float v;

	elapsed = (((unsigned int) tb_TimerTicks) - t->start);
	if (((unsigned int) tb_TimerTicks) - t->last > 3) {
		elapsed = (float) (int) (t->last + 3) - (int) t->start;
	}
	if (t->flags & 1) {
		v = elapsed / t->duration;
	}
	else if (t->flags & 2) {
		v = 1.0f - elapsed / t->duration;
	}
	if (!(v > 0.0f)) {
		v = 0.0f;
	}
	else if (!(v < 1.0f)) {
		v = 1.0f;
	}
	if (t->link != 0) {
		d2_DrawTexturedQuad(t->x44, t->x48, t->x4c, t->x50, t->link->x50, v);
	}
	if ((t->flags & 4) && (t->flags & 8)) {
		d2_ReleaseOverlaySprite(t);
		return;
	}
	if (((t->flags & 1) && v == 1.0f) || ((t->flags & 2) && v == 0.0f)) {
		t->flags |= 4;
	}
	t->last = (tb_TimerTicks);
}

/* ADDRESS: GOLDTL 0x004732c0 */
/* ADDRESS: GOLDDETL 0x004662d0 */
void d2_UpdateAllScreenFades(void)
{
	int a;
	int v;

	for (a = (int) &d2_OverlaySprites; a < ((int) &d2_OverlaySprites + 0x80); a += 4) {
		v = *(int*) a;
		if (v != 0) {
			d2_UpdateScreenFade((Fade*) v, *(int*) &d2_ScreenSurface);
		}
	}
}
#endif

/* --- d2_FreeAllSprites.c --- */
#if !defined(REBREW_GOLD)

void d2_ReleaseOverlaySprite(void*);

/* ADDRESS: GOLDDETL 0x00466300 */
void d2_FreeAllSprites(void)
{
	int a;
	int v;

	for (a = (int) &d2_OverlaySprites; a < ((int) &d2_OverlaySprites + 0x80); a += 4) {
		v = *(int*) a;
		if (v != 0) {
			d2_ReleaseOverlaySprite((void*) v);
			*(int*) a = 0;
		}
	}
}
#endif

/* --- d2_SweepFadeOverlays.c --- */
#if !defined(REBREW_GOLD)

/* Sprites flagged 8 are released and their slot cleared; the rest get flag 4.
 * Calls d2_ReleaseOverlaySprite (GOLDTL 0x00473150), not Gold's d2_ReleaseOverlaySprite. */

/* ADDRESS: GOLDDETL 0x00466330 */
void d2_SweepFadeOverlays(void)
{
	int p;
	for (p = (int) &d2_OverlaySprites; p < ((int) &d2_OverlaySprites + 0x80); p += 4) {
		int n;
		int f;
		n = *(int*) p;
		if (n != 0) {
			f = *(int*) n;
			if (f & 8) {
				d2_ReleaseOverlaySprite((char*) n);
				*(int*) p = 0;
			}
			else {
				*(int*) n = f | 4;
			}
		}
	}
}
#endif

/* --- d2_GetResourceKind.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct {
	unsigned char bytes[3];
} RECORD3;

/* ADDRESS: GOLDTL 0x00473360 */
char d2_GetResourceKind(char* buf)
{
	union {
		char shape[9];
		RECORD3 record;
	} u;
	int tag;
	char kind;

	if (buf == 0) {
		return 0;
	}
	memset(u.shape, 0, 9);
	u.shape[8] = 0;
	memcpy(u.shape, buf, 8);
	u.shape[8] = 0;
	if (strcmp(u.shape, "SHAPBANK") == 0) {
		if (*(int*) buf == 0 && *(unsigned short*) (buf + 4) > 1) {
			return 5;
		}
		tag = *(int*) buf;
		if (tag == 1) {
			return 4;
		}
		if (tag == 2) {
			return 7;
		}
		kind = tag == 3 ? 8 : 1;
		return kind;
	}
	u.record = *(RECORD3*) buf;
	kind = u.record.bytes[2] == 2 ? 17 : 0;
	return kind;
}

typedef struct D2_144_VfsEntry {
	char name[0x30];
	int offset;
	void* data;
	int size;
	int kind;
	int refs;
	unsigned char flags;
	char pad45[3];
	int stamp;
	int parent;
	short w50;
	short w52;
} D2_144_VfsEntry;
/* SIZE 0x54 */

extern int d2_ResourceCount;

void* d2_GetBankEntry(char* p, int i);

/* Loads one entry from the named resource file into the shared entry table,
 * appending one sub-entry per sub-resource for the multi-part kinds. */
/* ADDRESS: GOLDTL 0x00473400 */
int d2_LoadResourceFile(char* path, char* name)
{
	int size;
	FILE* f;
	char* buf;
	int kind;
	int index;
	int save;
	int base;

	f = fopen(path, "rb");
	fseek(f, 0, 2);
	size = ftell(f);
	buf = malloc(size);
	fseek(f, 0, 0);
	fread(buf, size, 1, f);
	index = d2_ResourceCount;
	save = index;
	kind = ((D2_144_VfsEntry*) d2_FileObjTable)[index].kind = d2_GetResourceKind(buf) & 0xff;
	if (kind == 1 || kind == 5 || kind == 4 || kind == 8) {
		D2_SHAPE_ENTRY* p;
		p = d2_GetBankEntry(buf, 0);
		((D2_144_VfsEntry*) d2_FileObjTable)[index].w50 = p->f_2.s16;
		((D2_144_VfsEntry*) d2_FileObjTable)[index].w52 = p->f_6.s16;
		((D2_144_VfsEntry*) d2_FileObjTable)[index].parent = index;
	}
	if (kind == 0x11) {
		((D2_144_VfsEntry*) d2_FileObjTable)[index].w50 = *(short*) (buf + 0xc);
		((D2_144_VfsEntry*) d2_FileObjTable)[index].w52 = *(short*) (buf + 0xe);
	}
	((D2_144_VfsEntry*) d2_FileObjTable)[index].size = size;
	strcpy(((D2_144_VfsEntry*) d2_FileObjTable)[index].name, name);
	((D2_144_VfsEntry*) d2_FileObjTable)[index].flags |= 1;
	((D2_144_VfsEntry*) d2_FileObjTable)[index].flags &= 0xfd;
	kind = ((D2_144_VfsEntry*) d2_FileObjTable)[index].kind;
	if (kind == 5 || kind == 8) {
		base = index;
		for (size = 0; size < (int) *(unsigned short*) (buf + 4) - 1; size++) {
			D2_SHAPE_ENTRY* p;
			index++;
			((D2_144_VfsEntry*) d2_FileObjTable)[index].offset = 0;
			strcpy(((D2_144_VfsEntry*) d2_FileObjTable)[index].name, "...");
			p = d2_GetBankEntry(buf, size + 1);
			((D2_144_VfsEntry*) d2_FileObjTable)[index].w50 = p->f_2.s16;
			((D2_144_VfsEntry*) d2_FileObjTable)[index].w52 = p->f_6.s16;
			((D2_144_VfsEntry*) d2_FileObjTable)[index].kind = ((D2_144_VfsEntry*) d2_FileObjTable)[base].kind;
			((D2_144_VfsEntry*) d2_FileObjTable)[index].parent = base;
		}
	}
	free(buf);
	fclose(f);
	d2_ResourceCount = index;
	return d2_Show(save, path);
}
#endif

/* --- d3_ReleaseBackBuffer.c --- */
#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDTL 0x00473610 */
/* ADDRESS: GOLDDETL 0x00466370 */
short d3_ReleaseBackBuffer(void)
{
	int obj;
	int r;

	obj = *(int*) (d2_ScreenSurface + 0x24);
	r = ((int(__stdcall*)(int)) * (int*) (*(int*) obj + 8))(obj);
	d3_LastReleaseRefCount = r;
	*(int*) (d2_ScreenSurface + 0x24) = 0;
	return r;
}
#endif

/* --- d3_AcquireBackBuffer.c --- */
#if !defined(REBREW_GOLD)
typedef void(__stdcall* f)(void*, int, int, int);

/* ADDRESS: GOLDDETL 0x004663a0 */
void d3_AcquireBackBuffer(void)
{
	void* obj;

	obj = d3_Direct3DDevice8;
	(*(f) ((int*) *(int*) obj)[0x40 / 4])(obj, 0, 0, d2_ScreenSurface + 0x24);
}
#endif
