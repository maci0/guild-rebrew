/* clang-format off */

#if defined(REBREW_GOLD)
#define d2_BlitRawShape16 d2_BlitRawShape16_in_header
#endif

#if !defined(REBREW_GOLDDETL)
#define d2_SetActiveTextColor d2_SetActiveTextColor_in_header
#define shp_EncodeSpriteBlock shp_EncodeSpriteBlock_in_header
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"

#if !defined(REBREW_GOLDDETL)
#include "Develop/Units/d2.v1/d2_gui.h"
#include <stdio.h>
#include <stdlib.h>
#endif

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object.h"
#endif
#include "Develop/Units/d2.v1/rgb.h"
#include "Develop/Units/d2.v1/d2_shape_bank.h"

#if !defined(REBREW_GOLDDETL)
#include "Develop/Units/m_alloc/m_alloc.h"
#endif
#include <string.h>

#if !defined(REBREW_GOLDDETL)
#include "Develop/Units/d2.v1/shp_shape_header.h"
#include "Develop/Units/Error/error_message.h"
#endif

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/anim_slot.h"
#endif

#if !defined(REBREW_GOLD)
#include "Develop/client_types.h"
#endif

#if defined(REBREW_GOLD)
#undef d2_BlitRawShape16
#endif

#if !defined(REBREW_GOLDDETL)
#undef d2_SetActiveTextColor
#undef shp_EncodeSpriteBlock
#endif
/* clang-format on */

#if defined(REBREW_GOLD)
#define shp_LightTable shp_ColorRemapTable16
#endif

#if !defined(REBREW_GOLDDETL)
/* shp_HalfPixelMask16 declared in d2_gui.h */
#define SHP_KEY_RGB shp_KeyColor
#define SHP_TAG_TMP_ADDR "shp_t:GrabBit24:ShapeHeader"
#endif

#if defined(REBREW_GOLD)
#define SHP_PITCH(p) ((unsigned short) (p))
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define SHP_PITCH(p) (p)
#endif

#if !defined(REBREW_GOLDDETL)
#define SHP_PACK_RGB d2_PackColorForPixelFormat
#define SHP_PALETTE shp_ActivePalette
#define SHP_MARKER_A ((RGB_COLOR*) &shp_KeyColorRedMask)
#define SHP_MARKER_B ((RGB_COLOR*) shp_KeyColorBlue)
#endif

#if defined(REBREW_GOLD)
#define MODE2_CHECK_INDEX(index) ((unsigned short) (unsigned char) (index))
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define MODE2_CHECK_INDEX(index) (index)
#endif

#if defined(REBREW_GOLD)
#define TEXT_COLOR shp_FillColor32
#endif

#if !defined(REBREW_GOLD)
#define TEXT_COLOR d2_ActiveTextColorPacked16
#endif

#if defined(REBREW_GOLD)
#define WITH_MODE_CHECK_INDEX(index) ((unsigned short) (unsigned char) (index))
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define WITH_MODE_CHECK_INDEX(index) (index)
#endif

#if defined(REBREW_GOLD)
#define ANIMATION_SLOT_COUNT 16
#endif

#if !defined(REBREW_GOLD)
/* SIZE 0x14 */
#define ANIMATION_SLOT_COUNT 0x30
#endif

#if !defined(REBREW_GOLDDETL)
typedef struct SHP_SHAPE_HEADER_shp_EncodeSpriteBlock {
	union {
		int s32;
		unsigned int u32;
	} f_0;
	union {
		short s16;
		unsigned short u16;
	} f_4;
	union {
		short s16;
		unsigned short u16;
	} f_6;
	union {
		short s16;
		unsigned short u16;
	} f_8;
	union {
		short s16;
		unsigned short u16;
	} f_a;
	unsigned char f_c;
	char f_d;
	union {
		short s16;
		unsigned short u16;
	} f_e;
	union {
		short s16;
		unsigned short u16;
	} f_10;
	union {
		short s16;
		unsigned short u16;
	} f_12;
	union {
		short s16;
		unsigned short u16;
	} f_14;
	union {
		short s16;
		unsigned short u16;
	} f_16;
	union {
		short s16;
		unsigned short u16;
	} f_18;
	union {
		short s16;
		unsigned short u16;
	} f_1a;
	union {
		short s16;
		unsigned short u16;
	} f_1c;
} SHP_SHAPE_HEADER_shp_EncodeSpriteBlock;

#endif

#if defined(REBREW_GOLD)
typedef struct {
	int p0;
	short row_stride;
	char p6[2];
	char p8[0xc];
	unsigned char bpp;
	char p15[7];
	int source_pixels;
} Surf0047b210;

/* SIZE 0x20 */
typedef struct {
	char p0[0xc];
	char kind;
	char mode;
} Img0047b210;

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct {
	int p0;
	int row_stride;
	char p8[0xc];
	unsigned char bpp;
	char p15[7];
	int source_pixels;
} Surf;

/* SIZE 0xe */
typedef struct {
	char p0[0xc];
	char kind;
	char mode;
} Img;

/* if (rows > 0) while (rows != 0) {...}, not a do-while: that form puts dst */
/* and rows in the dead surf/spr parameter slots like the reference. */
typedef struct D2_GFX_SURFACE16 {
	char pad0[0x10];
	int pitch;
	char pad14[8];
	unsigned short* bits;
} D2_GFX_SURFACE16;

#endif

#if !defined(REBREW_GOLDDETL)
typedef struct Block {
	char pad_000[0x0a];
	unsigned short row_count;
} Block;

typedef struct Surf16 {
	char pad_000[0x10];
	int pitch;
	char pad_014[0x1c - 0x14];
	unsigned short* bits;
} Surf16;

#endif
#pragma pack(push, 1)

#if !defined(REBREW_GOLDDETL)
/* SIZE 0x2a */
typedef struct {
	char p0[6];
	unsigned short h;
	char p8[4];
	unsigned char kind;
	char pd[0x19];
	int x26;
} Spr;

#endif
#pragma pack(pop)

#if !defined(REBREW_GOLDDETL)
/* SIZE 0x20 */
typedef struct {
	char p0[0x10];
	int x10;
	char p14[8];
	int bits;
} Surf_d2_BlitShape;

typedef struct Shape Shape;

typedef struct Bank Bank;

typedef struct Shape_d2_SetShapeBankPalette {
	unsigned int len;
	short pad4;
	unsigned short w;
	short pad8;
	unsigned short h;
	unsigned char type;
} Shape_d2_SetShapeBankPalette;

/* SIZE 0xd */
typedef struct Bank_d2_SetShapeBankPalette {
	char magic[8];
	char ver;
	char pad9[0x2a - 9];
	unsigned short count;
	unsigned short maxw;
	unsigned short maxh;
	unsigned int size;
	unsigned char type;
} Bank_d2_SetShapeBankPalette;

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct Shape_d2_InsertShapeIntoBank {
	unsigned int len;
	short pad4;
	unsigned short w;
	short pad8;
	unsigned short h;
	unsigned char type;
} Shape_d2_InsertShapeIntoBank;

/* SIZE 0xd */
typedef struct Bank_d2_InsertShapeIntoBank {
	char magic[8];
	char ver;
	char pad9;
	char name[0x2a - 0xa];
	unsigned short count;
	unsigned short maxw;
	unsigned short maxh;
	unsigned int size;
	unsigned char type;
} Bank_d2_InsertShapeIntoBank;

typedef struct Shape_d2_RemoveShapeFromBank {
	unsigned int len;
	short pad4;
	unsigned short w;
	short pad8;
	unsigned short h;
	unsigned char type;
} Shape_d2_RemoveShapeFromBank;

/* SIZE 0xd */
typedef struct Bank_d2_RemoveShapeFromBank {
	char magic[8];
	char ver;
	char pad9;
	char name[0x2a - 0xa];
	unsigned short count;
	unsigned short maxw;
	unsigned short maxh;
	unsigned int size;
	unsigned char type;
} Bank_d2_RemoveShapeFromBank;

typedef struct Shape_shp_ShowShapeFromBank {
	unsigned int len;
	short pad4;
	unsigned short w;
	short pad8;
	unsigned short h;
	unsigned char type;
} Shape_shp_ShowShapeFromBank;

/* SIZE 0xd */
typedef struct Bank_shp_ShowShapeFromBank {
	char magic[8];
	char ver;
	char pad9;
	char name[0x2a - 0xa];
	unsigned short count;
	unsigned short maxw;
	unsigned short maxh;
	unsigned int size;
	unsigned char type;
} Bank_shp_ShowShapeFromBank;

typedef struct Shape_d2_DrawGrayscaleShapeFrame {
	unsigned int len;
	short pad4;
	unsigned short w;
	short pad8;
	unsigned short h;
	unsigned char type;
} Shape_d2_DrawGrayscaleShapeFrame;

/* SIZE 0xd */
typedef struct Bank_d2_DrawGrayscaleShapeFrame {
	char magic[8];
	char ver;
	char pad9;
	char name[0x2a - 0xa];
	unsigned short count;
	unsigned short maxw;
	unsigned short maxh;
	unsigned int size;
	unsigned char type;
} Bank_d2_DrawGrayscaleShapeFrame;

/* SIZE 0x35 */
typedef struct Tex {
	char pad0[0x10];
	int pw;
} Tex;

#endif

#if !defined(REBREW_GOLDDETL)
typedef struct Shape_shp_ShowShapeFromBankMode2 {
	unsigned int len;
	short pad4;
	unsigned short w;
	short pad8;
	unsigned short h;
	unsigned char type;
} Shape_shp_ShowShapeFromBankMode2;

/* SIZE 0xd */
typedef struct Bank_shp_ShowShapeFromBankMode2 {
	char magic[8];
	char ver;
	char pad9;
	char name[0x2a - 0xa];
	unsigned short count;
	unsigned short maxw;
	unsigned short maxh;
	unsigned int size;
	unsigned char type;
} Bank_shp_ShowShapeFromBankMode2;

#endif

#if defined(REBREW_GOLD)
/* The text color as a pair of 16-bit pixels; T&L keeps the components too. */
typedef int COLOR_COMPONENT;

#endif

#if !defined(REBREW_GOLD)
/* The text color as a pair of 16-bit pixels; T&L keeps the components too. */
typedef unsigned char COLOR_COMPONENT;

typedef struct {
	char* obj;
	signed char frame;
	unsigned char tick;
	unsigned short cur;
	int looping;
	char dir;
	char padd;
	short x;
	short y;
	short pad12;
} D2_ANIM_SLOT_TL;

typedef struct Anim {
	void* seq;
	unsigned char frame;
	unsigned char b5;
	short w6;
	int looping;
	char running;
	char padd;
	short x;
	short y;
	short pad12;
} Anim;

#endif

#if defined(REBREW_GOLD)
extern unsigned short* shp_ColorRemapTable16;
#endif

#if !defined(REBREW_GOLDDETL)
extern short d2_LastDrawnShapeHeight;
extern short d2_LastDrawnShapeWidth;
#endif
extern int shp_RenderStateReady;
extern unsigned short shp_HalfPixelMask16;
extern int shp_ShapeBlendMode;
extern int shp_SuppressDraw;

#if defined(REBREW_GOLD)
extern int g_f8a64c;
extern int g_f8a630;
extern unsigned char g_14650e4;
extern unsigned char g_1463581;
extern unsigned char g_1464fc4;
extern unsigned char dd_RedShift;
extern unsigned char dd_GreenShift;
extern unsigned char dd_BlueShift;
extern unsigned short g_f8a11c;
extern unsigned int g_f8a640;
#endif

#if !defined(REBREW_GOLDDETL)
extern RGB_COLOR shp_KeyColor;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
short d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);
#endif

#if !defined(REBREW_GOLDDETL)
extern RGB_COLOR g_100f1a0;
extern unsigned char shp_ActivePalette[1024];
#endif

#if defined(REBREW_GOLD)
extern unsigned short* g_6f0460;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void gfx_UnpackPixelRgb(int, unsigned char*, unsigned char*, unsigned char*);
#endif

#if defined(REBREW_GOLD)
void d2_BlitRleShape16Clipped(int, int, int, Spr*);
void d2_BlitRleShape8(int, int, int, Spr*);
#endif

#if !defined(REBREW_GOLDDETL)
int d2_AppendShapeToBank(Shape* shape, Bank* bank);
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern int shp_LoadedPalettePointer;
extern unsigned short shp_LoadedPalette16[256];
int d2_DrawAlternateScaledSpriteNoop(int x, int y, char* surface, char* entry, int scale);
#endif

#if defined(REBREW_GOLD)
extern unsigned int shp_FillColor32;
#endif

#if !defined(REBREW_GOLD)
extern int d2_ActiveTextColorPacked16;
extern RGB_COLOR d2_ActiveTextColorRgb;
#endif

#if defined(REBREW_GOLDDETL)
int d2_PackColorForPixelFormat(COLOR_COMPONENT r, COLOR_COMPONENT g, COLOR_COMPONENT b);
#endif
extern volatile int tb_AnimationTicks;
extern int d2_AnimLastTick;

#if !defined(REBREW_GOLD)
extern D2_ANIM_SLOT_TL d2_AnimationSlots[48];
#endif

#if defined(REBREW_GOLD)
int d2_DrawSpriteFromSet(int x, int y, int dst, void* rec, unsigned char frame);
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
unsigned int d2_DrawScaledRleSprite(int x, unsigned int y, char* s, unsigned short* spr, unsigned int zoom);
#endif

#if !defined(REBREW_GOLD)
void d2_SetClipRect(int left, int top, int right, int bottom);
#endif
void d2_ClearAnimationSlot(int index);

#if !defined(REBREW_GOLDDETL)
unsigned int shp_KeyColorRedMask = 0xff0000;
unsigned char shp_KeyColorBlue[3] = {255};
#endif
int d2_ClipRight = 640;
int d2_ClipBottom = 480;

#if !defined(REBREW_GOLDDETL)
int d2_RenderSurfaceWidth = 800;
short d2_LastDrawnShapeWidth = 0;
short d2_LastDrawnShapeHeight = 0;
#endif
int shp_RenderStateReady = 0;
int d2_ClipLeft = 0;
int d2_ClipTop = 0;

#if defined(REBREW_GOLD)
unsigned short* g_6f0460 = 0;
#endif
int d2_AnimLastTick = 0;

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00f8a520 */
/* ADDRESS: GOLDDE 0x00f8a520 */
Anim d2_AnimationSlots[16];
#endif

#if !defined(REBREW_GOLD)
D2_ANIM_SLOT_TL d2_AnimationSlots[48];
#endif

#if defined(REBREW_GOLD)
int g_f8a64c;
#endif

#if !defined(REBREW_GOLD)
unsigned short shp_HalfPixelMask16;
int shp_SuppressDraw;
#endif

#if defined(REBREW_GOLDDETL)
RGB_COLOR shp_KeyColor;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
unsigned short shp_LoadedPalette16[256];
#endif

#if defined(REBREW_GOLD)
RGB_COLOR g_100f1a0 = {0};
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
RGB_COLOR g_100f1a0;
#endif

#if !defined(REBREW_GOLD)
int d2_ActiveTextColorPacked16;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
unsigned int shp_HalfPixelMask32;
int shp_LoadedPalettePointer;
#endif

#if !defined(REBREW_GOLD)
RGB_COLOR d2_ActiveTextColorRgb;
int shp_ShapeBlendMode;
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00479cf0 */
/* ADDRESS: GOLDDE 0x00479d00 */
int shp_BuildLightTable(signed char bias)
{
	int i;
	unsigned char red = 0;
	unsigned char green = 0;
	unsigned char blue = 0;
	unsigned int color;

	shp_LightTable = m_alloc(0x20000, "d2:shp:shp_LightTable");
	if (shp_LightTable != 0) {
		for (i = 0; i < 0x10000; i++) {
			gfx_UnpackPixelRgb(i, &red, &green, &blue);
			if (blue < 255 - bias) {
				blue += bias;
			}
			else {
				blue = 255;
			}
			if (green < 255 - bias) {
				green += bias;
			}
			else {
				green = 255;
			}
			if (red < 255 - bias) {
				red += bias;
			}
			else {
				red = 255;
			}
			/* The three colour bytes are passed as bytes; the shared header declares int parameters. */
			color = ((unsigned int (*)(unsigned char, unsigned char, unsigned char))
						 d2_PackColorForPixelFormat)(red, green, blue);
			shp_LightTable[i] = (unsigned short) color;
		}
		return 1;
	}
	return 0;
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004774e0 */
void d2_BlitRleShape16Clipped(void)
{
	d2_LastDrawnShapeWidth = 0;
	d2_LastDrawnShapeHeight = 0;
}

/* ADDRESS: GOLDTL 0x004774f0 */
void d2_BlitRleShapePal16(void)
{
	d2_LastDrawnShapeWidth = 0;
	d2_LastDrawnShapeHeight = 0;
}

/* ADDRESS: GOLDTL 0x00477500 */
void d2_BlitRleShape8(void)
{
	d2_LastDrawnShapeWidth = 0;
	d2_LastDrawnShapeHeight = 0;
}

/* ADDRESS: GOLDTL 0x00477510 */
int shp_AcceptRenderState(void)
{
	return 1;
}

#endif
/* ADDRESS: GOLDTL 0x00477520 */
/* ADDRESS: GOLDDETL 0x00469280 */
/* ADDRESS: GOLD 0x00479de0 */
/* ADDRESS: GOLDDE 0x00479df0 */
int shp_InitRenderState(int suppressDraw, int blendMode)
{
#if defined(REBREW_GOLD)
	char message[132];
	int redShift, greenShift, blueShift;
	unsigned short mask;
	unsigned int wideMask;

	if (suppressDraw == 0) {
		shp_BuildLightTable(0x30);
	}
	g_f8a64c = blendMode;
	g_f8a630 = suppressDraw;
	blueShift = dd_BlueShift;
	greenShift = dd_GreenShift;
	redShift = dd_RedShift;
	shp_RenderStateReady = 1;
	mask = (((1U << (7 - g_1464fc4)) - 1) << blueShift) | (((1U << (7 - g_1463581)) - 1) << greenShift) |
		   (((1U << (7 - g_14650e4)) - 1) << redShift);
	g_f8a11c = mask;
	wideMask = g_f8a11c;
	g_f8a640 = (wideMask << 16) | wideMask;
	sprintf(message, "HighBitMask:%i rShift:%i gShift:%i bShift:%i", (int) wideMask, redShift, greenShift, blueShift);
#elif defined(REBREW_GOLDDETL)
	shp_ShapeBlendMode = blendMode;
	shp_RenderStateReady = 1;
	shp_SuppressDraw = suppressDraw;
	shp_HalfPixelMask16 = 0xbdef;
#else
	shp_ShapeBlendMode = blendMode;
	shp_RenderStateReady = 1;
	shp_SuppressDraw = suppressDraw;
	shp_HalfPixelMask16 = 0xbdef;
#endif
	return 1;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x00479ee0 */
void d2_FreeSpriteRemapLut(void)
{
	int h;
	if (shp_SuppressDraw != 0) {
		return;
	}
	h = (int) shp_ColorRemapTable16;
	if (h != 0) {
		m_FreeTracked(h);
		shp_ColorRemapTable16 = 0;
	}
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00477550 */
/* ADDRESS: GOLDDETL 0x00413700 */
void vfs_ResourceShutdownNoop(void)
{
}

#endif

#if !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLD 0x00479f00 */
/* ADDRESS: GOLDTL 0x00477560 */
/* ADDRESS: GOLDDE 0x00479f10 */
void shp_WriteFrameOffsets(const void* src, char* hdr)
{
	memcpy(hdr + ((SHP_SHAPE_HEADER*) hdr)->f_2a.s32, src, ((SHP_SHAPE_HEADER*) hdr)->f_a.u16 * 4);
}

/* Lay out one wide-glyph text block: scan the three-byte glyph cells for the
   used bounds, blank the two row markers, pack each glyph run into the block
   and return a right-sized copy. */
/* ADDRESS: GOLD 0x00479f30 */
/* ADDRESS: GOLDTL 0x00477590 */
/* ADDRESS: GOLDDE 0x00479f40 */
unsigned int* shp_GrabBit24(
	int originX,
	int originY,
	unsigned int width,
	unsigned int height,
	int pixels,
	char spriteMode,
	int rowStride
)
{
	unsigned short minx;
	unsigned short maxy;
	unsigned short maxx;
	unsigned short miny;
	char ref[3];
	int runs;
	int total;
	int tbl[864];
	unsigned int* buf;
	unsigned int* out;
	unsigned int* rowhdr;
	unsigned int* run;
	int x;
	int y;
	int r;
	int stride;

	ref[0] = 0;
	ref[1] = 0;
	ref[2] = 0;
	maxx = 0;
	minx = width;
	maxy = 0;
	miny = height;
	total = 0;
	buf = m_alloc((width * 0xc + 4) * height + 0x32, (char*) SHP_TAG_TMP_ADDR);
	for (y = 0; y < (int) height; y++) {
		for (x = 0; x < (int) width; x++) {
			stride = pixels + ((originY + y) * SHP_PITCH(rowStride) + originX + x) * 3;
			if (d2_CompareRgb((char*) stride, (char*) &SHP_KEY_RGB) && x > (int) maxx) {
				maxx = x;
			}
			if (d2_CompareRgb((char*) stride, (char*) &SHP_KEY_RGB) && x < (int) minx) {
				minx = x;
			}
			if (d2_CompareRgb((char*) stride, (char*) &SHP_KEY_RGB) && y > (int) maxy) {
				maxy = y;
			}
			if (d2_CompareRgb((char*) stride, (char*) &SHP_KEY_RGB) && y < (int) miny) {
				miny = y;
			}
		}
	}
	if (maxx < minx || maxy < miny) {
		maxx = 0;
		minx = 0;
		maxy = 0;
		miny = 0;
	}
	((SHP_SHAPE_HEADER*) buf)->f_4.u16 = minx;
	((SHP_SHAPE_HEADER*) buf)->f_6.u16 = (maxx + 1);
	((SHP_SHAPE_HEADER*) buf)->f_8.u16 = miny;
	((SHP_SHAPE_HEADER*) buf)->f_a.u16 = (maxy + 1);
	((SHP_SHAPE_HEADER*) buf)->f_e.u16 = minx;
	((SHP_SHAPE_HEADER*) buf)->f_10.u16 = miny;
	((SHP_SHAPE_HEADER*) buf)->f_12.u16 = (maxx + 1);
	((SHP_SHAPE_HEADER*) buf)->f_14.u16 = (maxy + 1);
	if (d2_CompareRgb((char*) &shp_KeyColorRedMask, ref)) {
		for (y = 0; y < (int) height; y++) {
			for (x = 0; x < (int) width; x++) {
				stride = pixels + ((originY + y) * SHP_PITCH(rowStride) + originX + x) * 3;
				if (d2_CompareRgb((char*) shp_KeyColorBlue, ref) &&
					!d2_CompareRgb((char*) stride, (char*) shp_KeyColorBlue)) {
					minx = x;
					miny = y;
					d2_WritePixelRgb((char*) stride, SHP_KEY_RGB.r, SHP_KEY_RGB.g, SHP_KEY_RGB.b);
				}
				if (!d2_CompareRgb((char*) stride, (char*) &shp_KeyColorRedMask)) {
					maxx = x;
					maxy = y;
					d2_WritePixelRgb((char*) stride, SHP_KEY_RGB.r, SHP_KEY_RGB.g, SHP_KEY_RGB.b);
				}
			}
		}
	}
	((SHP_SHAPE_HEADER*) buf)->f_16.u16 = minx;
	((SHP_SHAPE_HEADER*) buf)->f_18.u16 = miny;
	((SHP_SHAPE_HEADER*) buf)->f_1a.u16 = maxx;
	((SHP_SHAPE_HEADER*) buf)->f_1c.u16 = maxy;
	buf[0] = 0x32;
	for (r = 0; r < (int) ((SHP_SHAPE_HEADER*) buf)->f_a.u16; r++) {
		runs = 0;
		rowhdr = (unsigned int*) ((char*) buf + buf[0]);
		buf[0] += 4;
		run = (unsigned int*) ((char*) buf + buf[0]);
		tbl[r] = (char*) rowhdr - (char*) buf;
		for (x = 0; x < (int) ((SHP_SHAPE_HEADER*) buf)->f_6.u16; x++) {
			run[0] = 0;
			run[1] = 0;
			while (x < (int) ((SHP_SHAPE_HEADER*) buf)->f_6.u16 &&
				   !d2_CompareRgb(
					   (char*) (pixels + (x + (originY + r) * SHP_PITCH(rowStride) + originX) * 3),
					   (char*) &SHP_KEY_RGB
				   )) {
				x++;
				run[0]++;
			}
			run[0] *= 3;
			while (run[1] + x < ((SHP_SHAPE_HEADER*) buf)->f_6.u16 &&
				   d2_CompareRgb(
					   (char*) (pixels + (run[1] + (originY + r) * SHP_PITCH(rowStride) + x + originX) * 3),
					   (char*) &SHP_KEY_RGB
				   )) {
				run[1]++;
			}
			memcpy(run + 2, (char*) (pixels + ((originY + r) * SHP_PITCH(rowStride) + originX + x) * 3), run[1] * 3);
			x += run[1] - 1;
			((SHP_SHAPE_HEADER*) buf)->f_2e.u32 += run[1];
			buf[0] += run[1] * 3 + 8;
			run = (unsigned int*) ((char*) buf + buf[0]);
			total++;
			runs++;
		}
		*rowhdr = runs;
	}
	((SHP_SHAPE_HEADER*) buf)->f_2a.u32 = buf[0];
	buf[0] += ((SHP_SHAPE_HEADER*) buf)->f_a.u16 * 4;
	shp_WriteFrameOffsets(tbl, (char*) buf);
	*((char*) buf + 0xd) = spriteMode;
	((SHP_SHAPE_HEADER*) buf)->f_26.s32 = total;
	out = m_alloc(buf[0], "shp_t:ShapeHeader");
	memcpy(out, buf, buf[0]);
	m_FreeTracked(buf);
	return out;
}

/* Crop one 24-bit bitmap block: scan the cells against the hole colour for the
   used bounds, repaint both row markers, copy the bounding rows into the block
   header and return a right-sized copy. */
/* ADDRESS: GOLD 0x0047a450 */
/* ADDRESS: GOLDTL 0x00477ae0 */
/* ADDRESS: GOLDDE 0x0047a460 */
unsigned int* shp_GrabBit24NoRS(int x, int y, int width, int height, char* pixels, char spriteMode, int stride)
{
	unsigned int* working_shape;
	unsigned int* output_cursor;
	unsigned int* result;
	int col;
	int row;
	char* source_pixel;
	char black[3];
	unsigned short xmin;
	unsigned short ymin;
	unsigned short xmax;
	unsigned short ymax;

	black[0] = 0;
	black[1] = 0;
	black[2] = 0;
	xmax = 0;
	xmin = width;
	ymax = 0;
	ymin = height;
	working_shape = m_alloc((width * 0xc + 4) * height + 0x32, "shp_t:GrabBit24NoRS:ShapeHeader");
	for (row = 0; row < height; row++) {
		for (col = 0; col < width; col++) {
			source_pixel = &pixels[((y + row) * SHP_PITCH(stride) + x + col) * 3];
			if (d2_CompareRgb(source_pixel, (char*) &SHP_KEY_RGB) && col > (int) xmax) {
				xmax = col;
			}
			if (d2_CompareRgb(source_pixel, (char*) &SHP_KEY_RGB) && col < (int) xmin) {
				xmin = col;
			}
			if (d2_CompareRgb(source_pixel, (char*) &SHP_KEY_RGB) && row > (int) ymax) {
				ymax = row;
			}
			if (d2_CompareRgb(source_pixel, (char*) &SHP_KEY_RGB) && row < (int) ymin) {
				ymin = row;
			}
		}
	}
	if (xmax < xmin || ymax < ymin) {
		xmax = 0;
		xmin = 0;
		ymax = 0;
		ymin = 0;
	}
	((SHP_SHAPE_HEADER*) working_shape)->f_4.u16 = xmin;
	((SHP_SHAPE_HEADER*) working_shape)->f_6.u16 = (xmax + 1);
	((SHP_SHAPE_HEADER*) working_shape)->f_8.u16 = ymin;
	((SHP_SHAPE_HEADER*) working_shape)->f_a.u16 = (ymax + 1);
	((SHP_SHAPE_HEADER*) working_shape)->f_e.u16 = xmin;
	((SHP_SHAPE_HEADER*) working_shape)->f_10.u16 = ymin;
	((SHP_SHAPE_HEADER*) working_shape)->f_12.u16 = (xmax + 1);
	((SHP_SHAPE_HEADER*) working_shape)->f_14.u16 = (ymax + 1);
	if (d2_CompareRgb((char*) &shp_KeyColorRedMask, black)) {
		for (row = 0; row < height; row++) {
			for (col = 0; col < width; col++) {
				source_pixel = &pixels[((y + row) * SHP_PITCH(stride) + x + col) * 3];
				if (!d2_CompareRgb(source_pixel, (char*) shp_KeyColorBlue)) {
					xmin = col;
					ymin = row;
					d2_WritePixelRgb(source_pixel, SHP_KEY_RGB.r, SHP_KEY_RGB.g, SHP_KEY_RGB.b);
				}
				if (!d2_CompareRgb(source_pixel, (char*) &shp_KeyColorRedMask)) {
					xmax = col;
					ymax = row;
					d2_WritePixelRgb(source_pixel, SHP_KEY_RGB.r, SHP_KEY_RGB.g, SHP_KEY_RGB.b);
				}
			}
		}
	}
	((SHP_SHAPE_HEADER*) working_shape)->f_16.u16 = xmin;
	((SHP_SHAPE_HEADER*) working_shape)->f_18.u16 = ymin;
	((SHP_SHAPE_HEADER*) working_shape)->f_1a.u16 = xmax;
	((SHP_SHAPE_HEADER*) working_shape)->f_1c.u16 = ymax;
	*working_shape = 0x32;
	output_cursor = (unsigned int*) ((char*) working_shape + 0x32);
	for (row = 0; row < (int) ((SHP_SHAPE_HEADER*) working_shape)->f_a.u16; row++) {
		memcpy(
			output_cursor,
			&pixels[((y + row) * SHP_PITCH(stride) + x) * 3],
			((SHP_SHAPE_HEADER*) working_shape)->f_6.u16 * 3
		);
		output_cursor = (unsigned int*) ((char*) output_cursor + ((SHP_SHAPE_HEADER*) working_shape)->f_6.u16 * 3);
		((SHP_SHAPE_HEADER*) working_shape)->f_2e.u32 += ((SHP_SHAPE_HEADER*) working_shape)->f_6.u16;
		*working_shape += ((SHP_SHAPE_HEADER*) working_shape)->f_6.u16 * 3;
	}
	((SHP_SHAPE_HEADER*) working_shape)->f_2a.u32 = 0;
	*((char*) working_shape + 0xd) = spriteMode;
	((SHP_SHAPE_HEADER*) working_shape)->f_26.u32 = 0xffffffff;
	result = m_alloc(*working_shape, "shp_t:ShapeHeader");
	memcpy(result, working_shape, *working_shape);
	m_FreeTracked(working_shape);
	return result;
}

/* ADDRESS: GOLD 0x0047a7c0 */
/* ADDRESS: GOLDTL 0x00477e70 */
/* ADDRESS: GOLDDE 0x0047a7d0 */
char* shp_EncodeSpriteBlock(
	int originX,
	int originY,
	int width,
	int height,
	int sourcePixels,
	unsigned char spriteMode,
#ifdef REBREW_GOLD
	unsigned short rowStride
#else
	int rowStride
#endif
)
{
#ifdef REBREW_GOLD
	unsigned short miny;
	unsigned short minx;
	unsigned short maxx;
	unsigned short maxy;
	unsigned short color;

	int offs[864];
	char* b;
	char* block;
	unsigned short* g;
	unsigned short* q;
	char* r;
	char* out;

	int total;
	int count;
	int i;
	int j;
	int runs;

	miny = height;
	minx = width;
	maxx = 0;
	maxy = 0;
	runs = 0;
	b = (char*) m_alloc((width * 8 + 4) * height + 0x32, "shp_t:GrabBit8:ShapeHeader");
	for (i = 0; i < height; i++) {
		for (j = 0; j < width; j++) {
			if (((unsigned short*) sourcePixels)[(originY + i) * rowStride + originX + j] != 0) {
				if (j > maxx) {
					maxx = j;
				}
				if (j < minx) {
					minx = j;
				}
				if (i > maxy) {
					maxy = i;
				}
				if (i < miny) {
					miny = i;
				}
			}
		}
	}
	if (maxx < minx || maxy < miny) {
		maxx = 0;
		minx = 0;
		maxy = 0;
		miny = 0;
	}
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_4.u16 = minx;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_6.u16 = maxx + 1;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_8.u16 = miny;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_a.u16 = maxy + 1;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_e.u16 = minx;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_10.u16 = miny;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_12.u16 = maxx + 1;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_14.u16 = maxy + 1;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_16.u16 = minx;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_18.u16 = miny;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_1a.u16 = maxx;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_1c.u16 = maxy;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32 = 0x32;
	color = ((unsigned int (*)(unsigned char, unsigned char, unsigned char))
				 d2_PackColorForPixelFormat)(g_100f1a0.r, g_100f1a0.g, g_100f1a0.b);
	g = (unsigned short*) sourcePixels;
	for (i = 0; i < ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_a.u16; i++) {
		block = b + ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32;
		total = 0;
		((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32 += 4;
		q = (unsigned short*) (b + ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32);
		offs[i] = block - b;
		for (j = 0; j < ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_6.u16; j++) {
			*(int*) q = 0;
			*(int*) (q + 2) = 0;
			if (g[(originY + i) * rowStride + originX + j] == color) {
				while (1) {
					if (j >= ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_6.u16) {
						break;
					}
					j++;
					(*(int*) q)++;
					if (g[(originY + i) * rowStride + originX + j] != color) {
						break;
					}
				}
			}
			*(int*) q = *(int*) q * 2;
			while ((unsigned int) (j + *(int*) (q + 2)) < ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_6.u16 &&
				   g[(originY + i) * rowStride + originX + j + *(int*) (q + 2)] != color) {
				(*(int*) (q + 2))++;
			}
			memcpy(q + 4, &g[(originY + i) * rowStride + originX + j], *(int*) (q + 2) * 2);
			count = *(int*) (q + 2);
			if ((unsigned int) count > 0) {
				j = j + count - 1;
			}
			else {
				j = j + count;
			}
			*(int*) (b + 0x2e) += count;
			((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32 += *(int*) (q + 2) * 2 + 8;
			q = (unsigned short*) (b + ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32);
			runs++;
			total++;
		}
		*(int*) block = total;
	}
	*(int*) (b + 0x2a) = ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32 += ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_a.u16
															  << 2;
	shp_WriteFrameOffsets(&offs[0], b);
	b[0xd] = spriteMode;
	*(int*) (b + 0x26) = runs;
	out = (char*) m_alloc(((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32, "shp_t:ShapeHeader");
	r = b;
	memcpy(out, r, ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32);
	m_FreeTracked(b);
	return out;
#else
	unsigned short miny;
	unsigned short minx;
	unsigned short maxy;
	unsigned short maxx;
	unsigned int color;

	int offs[864];
	char* b;
	char* block;
	char* g;
	char* p;
	char* q;
	char* out;
	int rowstride;

	int total;
	int bytes;
	int count;
	int i;
	int j;
	int runs;

	miny = height;
	minx = width;
	maxy = 0;
	maxx = 0;
	runs = 0;
	b = (char*) m_alloc((width * 8 + 4) * height + 0x32, "shp_t:GrabBit8:ShapeHeader");
	i = 0;
	if (height > 0) {
		p = (char*) (sourcePixels + (originX + originY * rowStride) * 2);
		do {
			j = 0;
			if (width > 0) {
				q = p;
				do {
					if (*(unsigned short*) q != 0) {
						if (j > maxx) {
							maxx = j;
						}
						if (j < minx) {
							minx = j;
						}
						if (i > maxy) {
							maxy = i;
						}
						if (i < miny) {
							miny = i;
						}
					}
					j++;
					q += 2;
				} while (j < width);
			}
			i++;
			p += rowStride * 2;
		} while (i < height);
	}
	if (maxx < minx || maxy < miny) {
		maxx = 0;
		minx = 0;
		maxy = 0;
		miny = 0;
	}
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_4.u16 = minx;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_6.u16 = maxx + 1;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_8.u16 = miny;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_a.u16 = maxy + 1;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_e.u16 = minx;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_10.u16 = miny;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_12.u16 = maxx + 1;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_14.u16 = maxy + 1;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_16.u16 = minx;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_18.u16 = miny;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_1a.u16 = maxx;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_1c.u16 = maxy;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32 = 0x32;
	color = ((unsigned int (*)(unsigned char, unsigned char, unsigned char))
				 d2_PackColorForPixelFormat)(g_100f1a0.r, g_100f1a0.g, g_100f1a0.b);
	g = (char*) sourcePixels;
	i = 0;
	if (i < ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_a.u16) {
		rowstride = originY * rowStride;
		do {
			bytes = ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32;
			total = 0;
			block = b + bytes;
			((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32 = bytes + 4;
			q = b + ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32;
			offs[i] = (block - b);
			for (j = 0; j < ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_6.u16;) {
				*(int*) q = 0;
				*(int*) (q + 4) = 0;
				if (*(unsigned short*) (g + (rowstride + originX + j) * 2) == (unsigned short) color) {
					while (1) {
						if (j >= ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_6.u16) {
							break;
						}
						j++;
						(*(int*) q)++;
						if (*(unsigned short*) (g + (rowstride + originX + j) * 2) != (unsigned short) color) {
							break;
						}
					}
				}
				*(int*) q = *(int*) q * 2;
				while ((unsigned int) (j + *(int*) (q + 4)) < ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_6.u16 &&
					   *(unsigned short*) (g + (rowstride + originX + j + *(int*) (q + 4)) * 2) !=
						   (unsigned short) color) {
					(*(int*) (q + 4))++;
				}
				memcpy(q + 8, g + (rowstride + originX + j) * 2, *(int*) (q + 4) * 2);
				count = *(int*) (q + 4);
				if ((unsigned int) count > 0) {
					j = j + count - 1;
				}
				else {
					j = j + count;
				}
				*(int*) (b + 0x2e) = *(int*) (b + 0x2e) + count;
				((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32 =
					((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32 + *(int*) (q + 4) * 2 + 8;
				q = b + ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32;
				runs++;
				total++;
				j++;
			}
			*(int*) block = total;
			i++;
			rowstride = rowstride + rowStride;
		} while (i < ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_a.u16);
	}
	*(int*) (b + 0x2a) = ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32;
	((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32 =
		((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32 +
		(((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_a.u16 << 2);
	shp_WriteFrameOffsets(&offs[0], b);
	b[0xd] = spriteMode;
	*(int*) (b + 0x26) = runs;
	out = (char*) m_alloc(((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32, "shp_t:ShapeHeader");
	q = out;
	p = b;
	memcpy(q, p, ((SHP_SHAPE_HEADER_shp_EncodeSpriteBlock*) b)->f_0.s32);
	m_FreeTracked(b);
	return out;
#endif
}

#if defined(REBREW_GOLD)
#define d2_PackColorForPixelFormat                                                                                     \
	((unsigned int (*)(unsigned char, unsigned char, unsigned char)) d2_PackColorForPixelFormat)
#endif
/* ADDRESS: GOLD 0x0047ab20 */
/* ADDRESS: GOLDTL 0x004781e0 */
/* ADDRESS: GOLDDE 0x0047ab30 */
unsigned int* shp_GrabBit16(int x, int y, int width, int height, int srcBuf, char flags, int srcPitch)
{
	char* shapeBuf;
	unsigned int* result;
	unsigned short max_y;
	unsigned short* pixel;
	unsigned short* scanline;
	unsigned short max_x;
	unsigned short min_x;
	unsigned short min_y;
	int column;
	char* write_cursor;
	char* source_row;
	int row_index;
	int pitch_bytes;
	int row_bytes;
	unsigned int totalBytes;

	max_x = 0;
	max_y = 0;
	min_y = height;
	min_x = width;
	shapeBuf = m_alloc(height * (width * 8 + 4) + 0x32, "shp_t:GrabBit8:ShapeHeader");
	row_index = 0;
	if (height > 0) {
#if defined(REBREW_GOLD)
		do {
			column = 0;
			if (width > 0) {
				pixel = (unsigned short*) (srcBuf + ((y + row_index) * SHP_PITCH(srcPitch) + x) * 2);
				do {
					if (*pixel != 0) {
						if (column > max_x) {
							max_x = column;
						}
						if (column < min_x) {
							min_x = column;
						}
						if (row_index > max_y) {
							max_y = row_index;
						}
						if (row_index < min_y) {
							min_y = row_index;
						}
					}
					column++;
					pixel++;
				} while (column < width);
			}
			row_index++;
		} while (row_index < height);
#else
		scanline = (unsigned short*) (srcBuf + (y * srcPitch + x) * 2);
		do {
			column = 0;
			if (width > 0) {
				pixel = scanline;
				do {
					if (*pixel != 0) {
						if (column > max_x) {
							max_x = column;
						}
						if (column < min_x) {
							min_x = column;
						}
						if (row_index > max_y) {
							max_y = row_index;
						}
						if (row_index < min_y) {
							min_y = row_index;
						}
					}
					column++;
					pixel++;
				} while (column < width);
			}
			row_index++;
			scanline += srcPitch;
		} while (row_index < height);
#endif
	}
	if (max_x < min_x || max_y < min_y) {
		max_x = 0;
		min_x = 0;
		min_y = 0;
		max_y = 0;
	}
	((SHP_SHAPE_HEADER*) shapeBuf)->f_4.u16 = min_x;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 = max_x + 1;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_8.u16 = min_y;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_a.u16 = max_y + 1;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_e.u16 = min_x;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_10.u16 = min_y;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_12.u16 = max_x + 1;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_14.u16 = max_y + 1;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_16.u16 = min_x;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_18.u16 = min_y;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_1a.u16 = max_x;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_1c.u16 = max_y;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_0.u32 = 0x32;
	SHP_PACK_RGB(SHP_KEY_RGB.r, SHP_KEY_RGB.g, SHP_KEY_RGB.b);
	write_cursor = shapeBuf + ((SHP_SHAPE_HEADER*) shapeBuf)->f_0.u32;
	row_index = 0;
	if (((SHP_SHAPE_HEADER*) shapeBuf)->f_a.u16 > 0) {
#if defined(REBREW_GOLD)
		row_bytes = ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
		pitch_bytes = SHP_PITCH(srcPitch) * 2;
		source_row = (char*) (srcBuf + (y * SHP_PITCH(srcPitch) + x) * 2);
		do {
			memcpy(write_cursor, source_row, row_bytes);
			write_cursor += ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
			((SHP_SHAPE_HEADER*) shapeBuf)->f_2e.u32 += ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16;
			((SHP_SHAPE_HEADER*) shapeBuf)->f_0.u32 += ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
			row_bytes = ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
			row_index++;
			source_row += pitch_bytes;
		} while (row_index < ((SHP_SHAPE_HEADER*) shapeBuf)->f_a.u16);
#else
		pitch_bytes = srcPitch * 2;
		row_bytes = ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
		source_row = (char*) (srcBuf + (y * srcPitch + x) * 2);
		do {
			memcpy(write_cursor, source_row, row_bytes);
			row_bytes = ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
			write_cursor += row_bytes;
			((SHP_SHAPE_HEADER*) shapeBuf)->f_2e.u32 += ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16;
			((SHP_SHAPE_HEADER*) shapeBuf)->f_0.u32 += ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
			row_index++;
			source_row += pitch_bytes;
		} while (row_index < ((SHP_SHAPE_HEADER*) shapeBuf)->f_a.u16);
#endif
	}
	((SHP_SHAPE_HEADER*) shapeBuf)->f_2a.u32 = 0;
	shapeBuf[0xd] = flags;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_26.u32 = 0xffffffff;
	result = (unsigned int*) m_alloc(((SHP_SHAPE_HEADER*) shapeBuf)->f_0.u32, "shp_t:ShapeHeader");
	totalBytes = ((SHP_SHAPE_HEADER*) shapeBuf)->f_0.u32;
	memcpy(result, shapeBuf, totalBytes);
	m_FreeTracked(shapeBuf);
	return result;
}
#if defined(REBREW_GOLD)
#undef d2_PackColorForPixelFormat
#endif

/* Lay out one text block: scan the 8-bit glyph rows for the used bounds,
   replace the two row markers with blanks, pack the glyph runs into the
   block and return a right-sized copy. */
/* ADDRESS: GOLD 0x0047ad30 */
/* ADDRESS: GOLDTL 0x00478400 */
/* ADDRESS: GOLDDE 0x0047ad40 */
unsigned int* d2_GrabBit8(
	int xOffset,
	int yOffset,
	unsigned int width,
	unsigned int height,
	int pixelData,
	char mode,
	int stride
)
{
	unsigned short minx;
	unsigned short maxy;
	unsigned short maxx;
	unsigned short miny;
	unsigned char c;
	unsigned short gb;
	int runs;
	int total;
	int tbl[864];
	unsigned int* buf;
	unsigned int* out;
	unsigned int* rowhdr;
	unsigned int* run;
	int x;
	int y;
	int r;

	maxx = 0;
	minx = width;
	maxy = 0;
	miny = height;
	total = 0;
	buf = m_alloc((width * 8 + 4) * height + 0x32, "d2:shp:_GrabBit8:ShapeHeader");
	for (y = 0; y < (int) height; y++) {
		for (x = 0; x < (int) width; x++) {
			if (((unsigned char*) pixelData)[(yOffset + y) * SHP_PITCH(stride) + xOffset + x] && x > (int) maxx) {
				maxx = x;
			}
			if (((unsigned char*) pixelData)[(yOffset + y) * SHP_PITCH(stride) + xOffset + x] && x < (int) minx) {
				minx = x;
			}
			if (((unsigned char*) pixelData)[(yOffset + y) * SHP_PITCH(stride) + xOffset + x] && y > (int) maxy) {
				maxy = y;
			}
			if (((unsigned char*) pixelData)[(yOffset + y) * SHP_PITCH(stride) + xOffset + x] && y < (int) miny) {
				miny = y;
			}
		}
	}
	if (maxx < minx || maxy < miny) {
		maxx = 0;
		minx = 0;
		maxy = 0;
		miny = 0;
	}
	((SHP_SHAPE_HEADER*) buf)->f_4.u16 = minx;
	((SHP_SHAPE_HEADER*) buf)->f_6.u16 = (maxx + 1);
	((SHP_SHAPE_HEADER*) buf)->f_8.u16 = miny;
	((SHP_SHAPE_HEADER*) buf)->f_a.u16 = (maxy + 1);
	((SHP_SHAPE_HEADER*) buf)->f_e.u16 = minx;
	((SHP_SHAPE_HEADER*) buf)->f_10.u16 = miny;
	((SHP_SHAPE_HEADER*) buf)->f_12.u16 = (maxx + 1);
	((SHP_SHAPE_HEADER*) buf)->f_14.u16 = (maxy + 1);
	/* The game indexes by row only here: no pitch, no column. */
	for (y = 0; y < (int) height; y++) {
		for (x = 0; x < (int) width; x++) {
			if (SHP_PALETTE[((unsigned char*) pixelData)[y] * 4] == SHP_KEY_RGB.r &&
				SHP_PALETTE[((unsigned char*) pixelData)[y] * 4 + 1] == SHP_KEY_RGB.g &&
				SHP_PALETTE[((unsigned char*) pixelData)[y] * 4 + 2] == SHP_KEY_RGB.b) {
				((unsigned char*) pixelData)[y] = 0;
			}
		}
	}
	for (y = 0; y < (int) height; y++) {
		for (x = 0; x < (int) width; x++) {
			c = ((unsigned char*) pixelData)[(yOffset + y) * SHP_PITCH(stride) + xOffset + x];
			if (SHP_PALETTE[c * 4] == SHP_MARKER_B->r && SHP_PALETTE[c * 4 + 1] == SHP_MARKER_B->g &&
				SHP_PALETTE[c * 4 + 2] == SHP_MARKER_B->b) {
				minx = x;
				miny = y;
				((unsigned char*) pixelData)[(yOffset + y) * SHP_PITCH(stride) + xOffset + x] = 0;
			}
			if (SHP_PALETTE[c * 4] == SHP_MARKER_A->r) {
				gb = *(unsigned short*) &SHP_MARKER_A->g;
				if (SHP_PALETTE[c * 4 + 1] == (unsigned char) gb &&
					SHP_PALETTE[c * 4 + 2] == ((unsigned char*) &gb)[1]) {
					maxx = x;
					maxy = y;
					((unsigned char*) pixelData)[(yOffset + y) * SHP_PITCH(stride) + xOffset + x] = 0;
				}
			}
		}
	}
	((SHP_SHAPE_HEADER*) buf)->f_16.u16 = minx;
	((SHP_SHAPE_HEADER*) buf)->f_18.u16 = miny;
	((SHP_SHAPE_HEADER*) buf)->f_1a.u16 = maxx;
	((SHP_SHAPE_HEADER*) buf)->f_1c.u16 = maxy;
	buf[0] = 0x32;
	for (r = 0; r < (int) ((SHP_SHAPE_HEADER*) buf)->f_a.u16; r++) {
		runs = 0;
		rowhdr = (unsigned int*) ((char*) buf + buf[0]);
		buf[0] += 4;
		run = (unsigned int*) ((char*) buf + buf[0]);
		tbl[r] = (char*) rowhdr - (char*) buf;
		for (x = 0; x < (int) ((SHP_SHAPE_HEADER*) buf)->f_6.u16; x++) {
			run[0] = 0;
			run[1] = 0;
			while (((unsigned char*) pixelData)[(yOffset + r) * SHP_PITCH(stride) + xOffset + x] == 0 &&
				   x < (int) ((SHP_SHAPE_HEADER*) buf)->f_6.u16) {
				x++;
				run[0]++;
			}
			while (((unsigned char*) pixelData)[run[1] + (yOffset + r) * SHP_PITCH(stride) + x + xOffset] != 0 &&
				   run[1] + x < ((SHP_SHAPE_HEADER*) buf)->f_6.u16) {
				run[1]++;
			}
			memcpy(run + 2, &((unsigned char*) pixelData)[(yOffset + r) * SHP_PITCH(stride) + xOffset + x], run[1]);
			if (run[1] > 0) {
				x += run[1] - 1;
			}
			else {
				x += run[1];
			}
			((SHP_SHAPE_HEADER*) buf)->f_2e.u32 += run[1];
			buf[0] += run[1] + 8;
			run = (unsigned int*) ((char*) buf + buf[0]);
			total++;
			runs++;
		}
		*rowhdr = runs;
	}
	((SHP_SHAPE_HEADER*) buf)->f_2a.u32 = buf[0];
	buf[0] += ((SHP_SHAPE_HEADER*) buf)->f_a.u16 * 4;
	shp_WriteFrameOffsets(tbl, (char*) buf);
	*((char*) buf + 0xd) = mode;
	((SHP_SHAPE_HEADER*) buf)->f_26.s32 = total;
	out = m_alloc(buf[0], "shp_t:ShapeHeader");
	memcpy(out, buf, buf[0]);
	m_FreeTracked(buf);
	return out;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0047b210 */
/* ADDRESS: GOLDDE 0x0047b220 */
Img0047b210* shp_CreateShapeFromSurface(
	int originX,
	int originY,
	int width,
	int height,
	Surf0047b210* s,
	int mode,
	char alpha
)
{
	Img0047b210* r;
	int kind;

	r = 0;
	if (alpha) {
		switch (s->bpp) {
		case 0x18:
			r = ((Img0047b210 * (*)(int, int, int, int, int, int, short) )
					 shp_GrabBit24)(originX, originY, width, height, s->source_pixels, mode, s->row_stride);
			kind = 2;
			break;
		case 0x10:
			r = ((Img0047b210 * (*)(int, int, int, int, int, int, short) )
					 shp_EncodeSpriteBlock)(originX, originY, width, height, s->source_pixels, mode, s->row_stride);
			kind = 1;
			break;
		case 8:
			r = ((Img0047b210 * (*)(int, int, int, int, int, int, short) )
					 d2_GrabBit8)(originX, originY, width, height, s->source_pixels, mode, s->row_stride);
			kind = 0;
			break;
		default:
			break;
		}
	}
	else {
		switch (s->bpp) {
		case 0x18:
			r = ((Img0047b210 * (*)(int, int, int, int, int, int, short) )
					 shp_GrabBit24NoRS)(originX, originY, width, height, s->source_pixels, mode, s->row_stride);
			kind = 2;
			break;
		case 0x10:
			r = ((Img0047b210 * (*)(int, int, int, int, int, int, short) )
					 shp_GrabBit16)(originX, originY, width, height, s->source_pixels, mode, s->row_stride);
			kind = 1;
			break;
		default:
			break;
		}
	}
	if (r != 0) {
		r->kind = kind;
		r->mode = mode;
	}
	return r;
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004788b0 */
Img* shp_CreateSpriteFromSurface(int originX, int originY, int width, int height, Surf* surface, int mode, char alpha)
{
	Img* imageResult;
	int kind;

	imageResult = 0;
	if (alpha) {
		switch (surface->bpp) {
		case 0x18:
			imageResult =
				((Img * (*)(int, int, int, int, int, int, int) )
					 shp_GrabBit24)(originX, originY, width, height, surface->source_pixels, mode, surface->row_stride);
			kind = 2;
			break;
		case 0x10:
			imageResult = (Img*) ((char* (*)(int, int, int, int, int, unsigned char, int) ) shp_EncodeSpriteBlock)(
				originX,
				originY,
				width,
				height,
				surface->source_pixels,
				mode,
				surface->row_stride
			);
			kind = 1;
			break;
		case 8:
			imageResult =
				((Img * (*)(int, int, int, int, int, int, int) )
					 d2_GrabBit8)(originX, originY, width, height, surface->source_pixels, mode, surface->row_stride);
			kind = 0;
			break;
		default:
			break;
		}
	}
	else {
		switch (surface->bpp) {
		case 0x18:
			imageResult = ((
				Img * (*)(int, int, int, int, int, int, int)
			) shp_GrabBit24NoRS)(originX, originY, width, height, surface->source_pixels, mode, surface->row_stride);
			kind = 2;
			break;
		case 0x10:
			imageResult =
				((Img * (*)(int, int, int, int, int, int, int) )
					 shp_GrabBit16)(originX, originY, width, height, surface->source_pixels, mode, surface->row_stride);
			kind = 1;
			break;
		default:
			break;
		}
	}
	if (imageResult != 0) {
		imageResult->kind = kind;
		imageResult->mode = mode;
	}
	return imageResult;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0047b340 */
/* ADDRESS: GOLDDE 0x0047b350 */
int d2_DrawScaledRleSprite(int x, int y, int* surface, char* sprite, int factor)
{
	unsigned int* line_count;
	unsigned int* run;
	unsigned short* row_output;
	unsigned short* output;
	unsigned short* pixels;
	unsigned int carry;
	unsigned int n;
	unsigned int i;
	int height, clipped_height;
	int width;
	int divisor;
	int row;
	int emit;
	int screen_y;
	line_count = (unsigned int*) (sprite + 0x32);
	run = (unsigned int*) (sprite + 0x36);
	row_output = (unsigned short*) surface[7] + surface[4] * y + x;
	height = *(unsigned short*) (sprite + 0xa);
	if (height + y < d2_ClipTop) {
		return 0;
	}
	divisor = factor & 0xff;
	width = *(unsigned short*) (sprite + 6);
	if (width / divisor + x > d2_ClipRight) {
		return 0;
	}
	if (width + x < d2_ClipLeft) {
		return 0;
	}
	if (height / divisor + y > d2_ClipBottom) {
		clipped_height = (d2_ClipBottom - y) * divisor;
	}
	else {
		clipped_height = height;
	}
	carry = 0;
	if (y >= d2_ClipTop) {
		for (row = 0; row < clipped_height; row++) {
			emit = row % divisor == 0;
			output = row_output;
			for (i = 0; i < *line_count; i++) {
				output += ((run[0] >> 1) + carry) / (unsigned int) divisor;
				carry = (run[0] >> (carry + 1)) % (unsigned int) divisor; /* x86 shr masks shift count by 0x1f */
				if (emit) {
					pixels = (unsigned short*) (run + 2);
					for (n = 0; n < (run[1] + carry) / (unsigned int) divisor; n++) {
						*output = *pixels;
						pixels += divisor;
						output++;
					}
					carry = (run[1] + carry) % (unsigned int) divisor;
				}
				run = (unsigned int*) ((char*) run + run[1] * 2 + 8);
			}
			if (emit) {
				row_output += surface[4];
			}
			line_count = run;
			run++;
		}
	}
	else {
		for (row = 0; row < clipped_height; row++) {
			output = row_output;
			emit = row % divisor == 0;
			for (i = 0; i < *line_count; i++) {
				output += ((run[0] >> 1) + carry) / (unsigned int) divisor;
				carry = (run[0] >> (carry + 1)) % (unsigned int) divisor; /* x86 shr masks shift count by 0x1f */
				if (emit) {
					pixels = (unsigned short*) (run + 2);
					for (n = 0; n < (run[1] + carry) / (unsigned int) divisor; n++) {
						screen_y = row / divisor + y;
						if (screen_y >= d2_ClipTop) {
							*output = *pixels;
						}
						pixels += divisor;
						output++;
					}
					carry = (run[1] + carry) % (unsigned int) divisor;
				}
				run = (unsigned int*) ((char*) run + run[1] * 2 + 8);
			}
			if (emit) {
				row_output += surface[4];
			}
			line_count = run;
			run++;
		}
	}
	return 1;
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004789e0 */
unsigned int d2_DrawScaledRleSprite(int x, unsigned int y, char* s, unsigned short* spr, unsigned int zoom)
{
	unsigned short* dst;
	unsigned int* line;
	unsigned int* q;
	unsigned int off;
	int row;
	unsigned int k;
	unsigned int n;
	unsigned int r;
	unsigned short* d;
	unsigned short* src;
	int first;
	unsigned int h;
	unsigned int height;
	unsigned int width;

	q = (unsigned int*) ((char*) spr + 0x36);
	line = (unsigned int*) ((char*) spr + 0x32);
	dst = (unsigned short*) (*(int*) (s + 0x1c) + (*(int*) (s + 0x10) * (int) y + x) * 2);
	height = *(unsigned short*) ((char*) spr + 0xa);
	if ((int) (height + y) < d2_ClipTop) {
		return 0;
	}
	width = *(unsigned short*) ((char*) spr + 6);
	if (x + (int) width / (int) zoom > d2_ClipRight) {
		return 0;
	}
	if (x + (int) width < d2_ClipLeft) {
		return 0;
	}
	if ((int) height / (int) zoom + (int) y > d2_ClipBottom) {
		h = (d2_ClipBottom - (int) y) * zoom;
	}
	else {
		h = height;
	}
	off = 0;
	row = 0;
	if ((int) y >= d2_ClipTop) {
		while (row < (int) h) {
			first = (row % (int) zoom) == 0;
			d = dst;
			k = 0;
			if (*line > 0) {
				do {
					d += ((*q >> 1) + off) / zoom;
					off = ((*q >> 1) + off) % zoom;
					if (first) {
						src = q + 2;
						r = 0;
						n = (q[1] + off) / zoom;
						if (n > 0) {
							do {
								*d++ = *src;
								src += zoom;
								r++;
							} while (r < (q[1] + off) / zoom);
						}
						off = (q[1] + off) % zoom;
					}
					k++;
					q = (unsigned int*) ((char*) q + q[1] * 2 + 8);
				} while (k < *line);
			}
			if (first) {
				dst = (unsigned short*) ((char*) dst + *(int*) (s + 0x10) * 2);
			}
			line = q;
			q++;
			row++;
		}
		return 1;
	}
	while (row < (int) h) {
		d = dst;
		first = (row % (int) zoom) == 0;
		k = 0;
		if (*line > 0) {
			do {
				d += ((*q >> 1) + off) / zoom;
				off = ((*q >> 1) + off) % zoom;
				if (first) {
					src = q + 2;
					r = 0;
					n = (q[1] + off) / zoom;
					if (n > 0) {
						do {
							if ((row / (int) zoom + (int) y) >= d2_ClipTop) {
								*d = *(unsigned short*) src;
							}
							src += zoom;
							d++;
							r++;
						} while (r < (q[1] + off) / zoom);
					}
					off = (q[1] + off) % zoom;
				}
				k++;
				q = (unsigned int*) ((char*) q + q[1] * 2 + 8);
			} while (k < *line);
		}
		if (first) {
			dst += *(int*) (s + 0x10);
		}
		line = q;
		q++;
		row++;
	}

	return 1;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0047b630 */
/* ADDRESS: GOLDDE 0x0047b640 */
int d2_DrawScaledRemappedRleSprite(int x, int y, int* surface, char* sprite, int factor)
{
	unsigned int* line_count;
	unsigned int* run;
	unsigned short* output;
	unsigned short* pixels;
	unsigned int carry;
	unsigned int n;
	unsigned int i;
	int height;
	int limit;
	int divisor;
	int row;
	int emit;
	int clip_y;
	line_count = (unsigned int*) (sprite + 0x32);
	run = (unsigned int*) (sprite + 0x36);
	x = surface[7] + (surface[4] * y + x) * 2;
	clip_y = d2_ClipTop;
	height = *(unsigned short*) (sprite + 0xa);
	if (height + y < clip_y) {
		return 0;
	}
	divisor = factor & 0xff;
	if (height / divisor + y > d2_ClipBottom) {
		limit = (d2_ClipBottom - y) * divisor;
	}
	else {
		limit = height;
	}
	carry = 0;
	if (y >= clip_y) {
		for (row = 0; row < limit; row++) {
			emit = row % divisor == 0;
			output = (unsigned short*) x;
			for (i = 0; i < *line_count; i++) {
				output += ((run[0] >> 1) + carry) / (unsigned int) divisor;
				carry = (run[0] >> (carry + 1)) % (unsigned int) divisor;
				if (emit) {
					pixels = (unsigned short*) (run + 2);
					for (n = 0; n < (run[1] + carry) / (unsigned int) divisor; n++) {
						*output = g_6f0460[*pixels];
						output++;
						pixels += divisor;
					}
					carry = (run[1] + carry) % (unsigned int) divisor;
				}
				run = (unsigned int*) ((char*) run + run[1] * 2 + 8);
			}
			if (emit) {
				x += surface[4] * 2;
			}
			line_count = run;
			run++;
		}
	}
	else {
		for (row = 0; row < limit; row++) {
			output = (unsigned short*) x;
			emit = row % divisor == 0;
			for (i = 0; i < *line_count; i++) {
				output += ((run[0] >> 1) + carry) / (unsigned int) divisor;
				carry = (run[0] >> (carry + 1)) % (unsigned int) divisor;
				if (emit) {
					pixels = (unsigned short*) (run + 2);
					for (n = 0; n < (run[1] + carry) / (unsigned int) divisor; n++) {
						if (row / divisor + y >= d2_ClipTop) {
							*output = g_6f0460[*pixels];
						}
						pixels += divisor;
						output++;
					}
					carry = (run[1] + carry) % (unsigned int) divisor;
				}
				run = (unsigned int*) ((char*) run + run[1] * 2 + 8);
			}
			if (emit) {
				x += surface[4] * 2;
			}
			line_count = run;
			run++;
		}
	}
	return 1;
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00478cb0 */
int d2_DrawAlternateScaledSpriteNoop(int x, int y, char* surface, char* entry, int scale)
{
	return 1;
}

/* SIZE 0x20 */
void d2_DrawRleShape16(int x, int y, D2_GFX_SURFACE16* surf, unsigned char* spr)
{
	unsigned short* dst;
	unsigned short* d;
	unsigned short* src;
	unsigned int* run;
	unsigned int* cnt;
	unsigned int i;
	unsigned int k;
	int rows;

	run = (unsigned int*) (spr + 0x36);
	cnt = (unsigned int*) (spr + 0x32);
	dst = surf->bits + (y * surf->pitch + x);
	rows = *(unsigned short*) (spr + 0xa);
	if (rows > 0) {
		while (rows != 0) {
			d = dst;
			for (k = 0; k < *cnt; k++) {
				d += run[0] / 2;
				src = (unsigned short*) (run + 2);
				for (i = 0; i < run[1]; i++) {
					*d++ = *src++;
				}
				run = (unsigned int*) (run[1] * 2 + (char*) run + 8);
			}
			cnt = run;
			run = run + 1;
			rows--;
		}
	}
}

#endif

#if !defined(REBREW_GOLDDETL)
#if defined(REBREW_GOLD)
#define d2_PackColorForPixelFormat                                                                                     \
	((unsigned int (*)(unsigned char, unsigned char, unsigned char)) d2_PackColorForPixelFormat)
#endif
/* ADDRESS: GOLD 0x0047b8f0 */
/* ADDRESS: GOLDTL 0x00478d50 */
/* ADDRESS: GOLDDE 0x0047b900 */
/* The rows start at 0x32: a segment count, then per segment the byte offset
   to skip, the pixel count and the pixels. */
void d2_DrawGrayscaleRleSprite(int x, int y, Surf16* s, Block* b)
{
	unsigned short* base;
	unsigned short* p;
	unsigned short* px;
	unsigned char* seg;
	unsigned int* line;
	unsigned char cb, cg, cr;
	float v;
	int i;
	unsigned int j;
	unsigned int k;

	seg = (unsigned char*) b + 0x36;
	line = (unsigned int*) ((unsigned char*) b + 0x32);
	base = s->bits + (y * s->pitch + x);
	for (i = 0; i < b->row_count; i++) {
		p = base;
		for (j = 0; j < *line; j++) {
			px = (unsigned short*) (seg + 8);
			p += *(unsigned int*) seg >> 1;
			for (k = 0; k < *(unsigned int*) (seg + 4); k++) {
				gfx_UnpackPixelRgb(*px, &cb, &cg, &cr);
#if defined(REBREW_GOLD)
				v = ((float) cr + (float) cb) * 0.2f + (float) cg * 0.59f;
#else
				v = ((double) cr + (double) cb) * 0.2 + (double) cg * 0.59;
#endif
				*p = d2_PackColorForPixelFormat(v, v, v);
				px++;
				p++;
			}
			seg += *(unsigned int*) (seg + 4) * 2 + 8;
		}
		base += s->pitch;
		line = (unsigned int*) seg;
		seg += 4;
	}
}
#if defined(REBREW_GOLD)
#undef d2_PackColorForPixelFormat
#endif

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* Draws a 16-bit sprite scaled by 8.8 fixed-point steps xStep and yStep onto
 * a 16-bit surface at (x, y). transparent != 0 skips zero pixels. The
 * compiler computes the frame values; the two row loops are inline assembly
 * blocks in the original (docs/handwritten-asm.md): `cmp ax, 0`, the
 * integer part read from ch/bh, `shl eax, 1` and `mul` on a frame slot are
 * not MSVC 6 /O2 output. NOASM builds a C version of the loops. */
/* ADDRESS: GOLDTL 0x00478eb0 */
void d2_DrawScaledSprite16(int x, int y, char* surface, char* sprite, int xStep, int yStep, int transparent)
{
	char* src;
	char* srcBase;
	int byteStride;
	char* dest;
	int srcStep;
	char sprW;
	char sprH;
#ifdef NOASM
	unsigned int row;
	unsigned int col;
	short* out;
	short px;
#endif

	src = sprite + 0x32;
	dest = (char*) (*(int*) (surface + 0x1c) + (x + *(int*) (surface + 0x10) * y) * 2);
	srcBase = src;
	sprW = sprite[6];
	sprH = sprite[0xa];
	byteStride = *(int*) (surface + 0x10) * 2;
	srcStep = *(unsigned short*) (sprite + 6) * 2;
#ifdef NOASM
	row = 0;
	do {
		col = 0;
		out = (short*) dest;
		do {
			px = *(short*) (src + ((col >> 8) & 0xff) * 2);
			if (transparent == 0 || px != 0) {
				*out = px;
			}
			col += xStep;
			out++;
		} while ((char) (col >> 8) < sprW);
		dest += byteStride;
		row += yStep;
		src = srcBase + ((row >> 8) & 0xff) * srcStep;
	} while ((char) (row >> 8) < sprH);
#else
	if (transparent == 0) {
		/* Opaque copy. ebx = row position, ecx = column position (8.8),
		 * edi = output pixel. Writes every source pixel of the row. */
		/* clang-format off */
		__asm {
			xor ebx, ebx              ; row position = 0
		opaque_row:
			xor ecx, ecx              ; column position = 0
			mov edi, dest             ; first output pixel of the row
		opaque_col:
			mov esi, src              ; current source row
			xor eax, eax
			mov al, ch                ; integer column
			shl eax, 1                ; 2 bytes per pixel
			add esi, eax
			mov ax, word ptr [esi]    ; source pixel
			mov word ptr [edi], ax    ; store it
			add ecx, xStep            ; next column position
			add edi, 2                ; next output pixel
			cmp ch, sprW              ; integer column < sprite width
			jl opaque_col
			mov eax, dest
			add eax, byteStride       ; next surface row
			mov dest, eax
			add ebx, yStep            ; next row position
			mov esi, srcBase
			xor eax, eax
			mov al, bh                ; integer row
			mul srcStep               ; byte offset of that sprite row
			add esi, eax
			mov src, esi
			cmp bh, sprH              ; integer row < sprite height
			jl opaque_row
		}
		/* clang-format on */
		return;
	}
	/* Keyed copy: as above, but zero source pixels are not stored. */
	/* clang-format off */
	__asm {
		xor ebx, ebx              ; row position = 0
	keyed_row:
		xor ecx, ecx              ; column position = 0
		mov edi, dest             ; first output pixel of the row
	keyed_col:
		mov esi, src              ; current source row
		xor eax, eax
		mov al, ch                ; integer column
		shl eax, 1                ; 2 bytes per pixel
		add esi, eax
		mov ax, word ptr [esi]    ; source pixel
		cmp ax, 0                 ; zero is transparent
		je keyed_skip
		mov word ptr [edi], ax    ; store it
	keyed_skip:
		add ecx, xStep            ; next column position
		add edi, 2                ; next output pixel
		cmp ch, sprW              ; integer column < sprite width
		jl keyed_col
		mov eax, dest
		add eax, byteStride       ; next surface row
		mov dest, eax
		add ebx, yStep            ; next row position
		mov esi, srcBase
		xor eax, eax
		mov al, bh                ; integer row
		mul srcStep               ; byte offset of that sprite row
		add esi, eax
		mov src, esi
		cmp bh, sprH              ; integer row < sprite height
		jl keyed_row
	}
	/* clang-format on */
#endif
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0047ba50 */
/* ADDRESS: GOLDDE 0x0047ba60 */
void d2_BlitRawShape16(int x, int y, void* surface, void* shape)
{
	int drawHeight;
	int width;
	int skipLeft;
	int skipRight;
	int skipTop;
	int clipped;
	unsigned short* dst;
	unsigned short* src;
	int col;

	clipped = 0;
	skipLeft = 0;
	skipRight = 0;
	skipTop = 0;
	width = ((unsigned short*) shape)[3];
	drawHeight = ((unsigned short*) shape)[5];
	if (x < d2_ClipLeft) {
		skipLeft = d2_ClipLeft - x;
		x = d2_ClipLeft;
		width -= skipLeft;
		clipped = 1;
	}
	else {
		if (x > d2_ClipRight || width + x < d2_ClipLeft) {
			return;
		}
		if (width + x > d2_ClipRight) {
			skipRight = width - d2_ClipRight + x;
			width -= skipRight;
			clipped = 1;
		}
	}
	if (y < d2_ClipTop) {
		skipTop = d2_ClipTop - y;
		y = d2_ClipTop;
		drawHeight -= skipTop;
		clipped = 1;
	}
	else {
		if (y > d2_ClipBottom || drawHeight + y < d2_ClipTop) {
			return;
		}
		if (drawHeight + y > d2_ClipBottom) {
			drawHeight = d2_ClipBottom - y;
			clipped = 1;
		}
	}
	dst = (unsigned short*) ((int*) surface)[7] + ((int*) surface)[4] * y + x;
	src = (unsigned short*) ((char*) shape + 0x32);
	if (clipped == 0) {
		if (((char*) shape)[0xd] == 0) {
			for (; drawHeight > 0; drawHeight--) {
				for (col = width; col > 0; col--) {
					if (*src != 0) {
						*dst = *src;
					}
					dst++;
					src++;
				}
				dst += ((int*) surface)[4] - width;
			}
		}
		else if (((char*) shape)[0xd] == 2) {
			for (; drawHeight > 0; drawHeight--) {
				for (col = width; col > 0; col--) {
					if (*src != 0) {
						*dst = (unsigned short) ((*dst >> 1) & shp_HalfPixelMask16);
					}
					dst++;
					src++;
				}
				dst += ((int*) surface)[4] - width;
			}
		}
		else if (((char*) shape)[0xd] == 3) {
			for (; drawHeight > 0; drawHeight--) {
				for (col = width; col > 0; col--) {
					if (*src != 0) {
						*dst = shp_ColorRemapTable16[*dst];
					}
					dst++;
					src++;
				}
				dst += ((int*) surface)[4] - width;
			}
		}
	}
	else {
		if (((char*) shape)[0xd] == 0) {
			src += ((unsigned short*) shape)[3] * skipTop;
			for (; drawHeight > 0; drawHeight--) {
				src += skipLeft;
				for (col = width; col > 0; col--) {
					if (*src != 0) {
						*dst = *src;
					}
					dst++;
					src++;
				}
				src += skipRight;
				dst += ((int*) surface)[4] - width;
			}
		}
		else if (((char*) shape)[0xd] == 2) {
			src += ((unsigned short*) shape)[3] * skipTop;
			for (; drawHeight > 0; drawHeight--) {
				src += skipLeft;
				for (col = width; col > 0; col--) {
					if (*src != 0) {
						*dst = (unsigned short) ((*dst >> 1) & shp_HalfPixelMask16);
					}
					dst++;
					src++;
				}
				src += skipRight;
				dst += ((int*) surface)[4] - width;
			}
		}
		else if (((char*) shape)[0xd] == 3) {
			src += ((unsigned short*) shape)[3] * skipTop;
			for (; drawHeight > 0; drawHeight--) {
				src += skipLeft;
				for (col = width; col > 0; col--) {
					if (*src != 0) {
						*dst = shp_ColorRemapTable16[*dst];
					}
					dst++;
					src++;
				}
				dst += ((int*) surface)[4] - width;
				src += skipRight;
			}
		}
	}
	{
		extern short d2_LastDrawnShapeWidth;
		extern short d2_LastDrawnShapeHeight;
		d2_LastDrawnShapeWidth = ((unsigned short*) shape)[3];
		d2_LastDrawnShapeHeight = ((unsigned short*) shape)[5];
	}
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00478fa0 */
void d2_BlitRawShape16(int x, int y, int surf, short* shape)
{
	d2_LastDrawnShapeWidth = shape[3];
	d2_LastDrawnShapeHeight = shape[5];
}

#endif

#if !defined(REBREW_GOLDDETL)
#if defined(REBREW_GOLD)
#define d2_BlitRawShape16 ((void (*)(int, int, int, short*)) d2_BlitRawShape16)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define d2_BlitRleShape16Clipped ((void (*)(int, int, int, Spr*)) d2_BlitRleShape16Clipped)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define d2_BlitRleShape8 ((void (*)(int, int, int, Spr*)) d2_BlitRleShape8)
#endif
/* ADDRESS: GOLDTL 0x00478fc0 */
/* ADDRESS: GOLDDE 0x0047bd70 */
int d2_BlitShape(int x, int y, Surf_d2_BlitShape* s, Spr* spr)
{
	int saved;
	int right;
	int h;

	if (shp_SuppressDraw == 0) {
		if (spr->x26 != -1) {
			h = spr->h;
			if (x <= d2_ClipRight) {
				if (h + x >= d2_ClipLeft) {
					right = h + x;
					saved = d2_RenderSurfaceWidth;
					d2_RenderSurfaceWidth = s->x10;
					switch (spr->kind) {
					case 0:
						if (shp_ShapeBlendMode == 0) {
							d2_BlitRleShape8(x, y, s->bits, spr);
						}
						else {
							((void (*)(int, int, int, Spr*)) d2_BlitRleShapePal16)(x, y, s->bits, spr);
						}
						return 1;
					case 1:
						/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
						if (x < d2_ClipLeft) {
							d2_BlitRleShape16Clipped(x, y, s->bits, spr);
						}
						else if (right > d2_ClipRight) {
							d2_BlitRleShape16Clipped(x, y, s->bits, spr);
						}
						else {
							d2_BlitRleSprite(x, y, s->bits, (int) spr);
						}
						return 1;
					case 2:
						return 1;
					}
					d2_RenderSurfaceWidth = saved;
				}
			}
		}
		else {
			switch (spr->kind) {
			case 0:
				return 0;
			case 2:
				return 1;
			case 1:
				d2_BlitRawShape16(x, y, (int) s, (short*) spr);
				return 1;
			}
		}
	}
	return 0;
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef d2_BlitRleShape8
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef d2_BlitRleShape16Clipped
#endif
#if defined(REBREW_GOLD)
#undef d2_BlitRawShape16
#endif

/* ADDRESS: GOLDTL 0x00479110 */
/* ADDRESS: GOLD 0x0047beb0 */
/* ADDRESS: GOLDDE 0x0047bec0 */
int shp_Convert8To16(char* raw)
{
	int* src;
	unsigned short pal[256];
	unsigned short work[0x480];
	int offs[0x360];
	int* res;
	unsigned char* s;
	unsigned char* d2;
	unsigned int* q;
	unsigned int* hdr;
	int i;
	unsigned int counter;
	unsigned int count;
	unsigned int j;
	char flag;
	unsigned int size;
	unsigned short* color;

	src = (int*) raw;
	if (((SHP_SHAPE_HEADER*) src)->f_26.s32 == -1) {
		ReportMessage("shp_Convert8To16: Converting of NoReadAndSkip Shapes not surported...");
		return 0;
	}
	size = ((SHP_SHAPE_HEADER*) src)->f_2e.u32;
	size += *src;
	res = m_alloc(size, "d2:shp:NewShape");
	memcpy(res, src, 0x32);
	((SHP_SHAPE_HEADER*) res)->f_26.s32 = 0;
	((SHP_SHAPE_HEADER*) res)->f_2e.s32 = 0;
	*res = 0x32;
	((SHP_SHAPE_HEADER*) res)->f_c = 1;
	s = (unsigned char*) src + 0x36;
	d2 = (unsigned char*) res + 0x36;
	q = (unsigned int*) ((char*) src + 0x32);
	hdr = (unsigned int*) ((char*) res + 0x32);
	color = pal;
	for (i = 0; i < 0x100; i++) {
		*color++ = ((unsigned short (*)(unsigned char, unsigned char, unsigned char)) d2_PackColorForPixelFormat)(
			((unsigned char*) ((char*) shp_ActivePalette))[i * 4],
			((unsigned char*) ((char*) shp_ActivePalette))[i * 4 + 1],
			((unsigned char*) ((char*) shp_ActivePalette))[i * 4 + 2]
		);
	}
	for (i = 0; i < ((SHP_SHAPE_HEADER*) raw)->f_a.u16; i++) {
		*hdr = *q;
		offs[i] = (char*) hdr - (char*) res;
		*res += 4;
		for (counter = 0; counter < *q; counter++) {
			*(unsigned int*) d2 = *(unsigned int*) s * 2;
			*(unsigned int*) (d2 + 4) = *(unsigned int*) (s + 4);
			count = *(unsigned int*) (s + 4);
			for (j = 0; j < count; j++) {
				flag = *((char*) src + 0xd);
				work[j] = pal[s[8 + j]];
				if (flag == 1) {
					work[j] = ((work[j] >> 1) & shp_HalfPixelMask16);
				}
			}
			memcpy(d2 + 8, work, count * 2);
			((SHP_SHAPE_HEADER*) res)->f_26.s32 += 1;
			((SHP_SHAPE_HEADER*) res)->f_2e.u32 += *(unsigned int*) (s + 4);
			*res += *(unsigned int*) (s + 4) * 2 + 8;
			s += *(unsigned int*) (s + 4) + 8;
			d2 += *(unsigned int*) (d2 + 4) * 2 + 8;
		}
		hdr = (unsigned int*) d2;
		d2 += 4;
		q = (unsigned int*) s;
		s += 4;
	}
	((SHP_SHAPE_HEADER*) res)->f_2a.s32 = *res;
	*res += ((SHP_SHAPE_HEADER*) res)->f_a.u16 * 4;
	shp_WriteFrameOffsets(offs, res);
	return (int) res;
}

#if defined(REBREW_GOLD)
#define d2_PackColorForPixelFormat                                                                                     \
	((unsigned int (*)(unsigned char, unsigned char, unsigned char)) d2_PackColorForPixelFormat)
#endif
/* ADDRESS: GOLD 0x0047c0d0 */
/* ADDRESS: GOLDTL 0x00479330 */
/* ADDRESS: GOLDDE 0x0047c0e0 */
int shp_Convert24To16(char* raw)
{
	register int _dummy_reg_32 = 0;
	register int _dummy_reg_30 = 0;
	register int _dummy_reg_82 = 0;
	int* in;
	int* src;
	register char* out;
	int j;
	int i;
	int k;
	int* res;
	int offs[0x360];
	unsigned short work[0x480];
	char* p;
	char* s;
	int size;

	src = (int*) raw;
	if (*(int*) ((char*) src + 0x26) != -1) {
		size = *src - *(int*) ((char*) src + 0x2e);
		res = m_alloc(size, "d2:shp:NewShape");
		memcpy(res, src, 0x32);

		*res = 0x32;
		((SHP_SHAPE_HEADER*) res)->f_c = 1;
		((SHP_SHAPE_HEADER*) res)->f_26.s32 = 0;
		((SHP_SHAPE_HEADER*) res)->f_2e.s32 = 0;
		p = (char*) src + 0x36;
		out = (char*) res + 0x36;
		in = (char*) src + 0x32;
		s = (char*) res + 0x32;
		for (j = 0; j < *(unsigned short*) ((char*) src + 0xa); j++) {
			*(int*) s = *in;
			size = *res;
			offs[j] = (s - (char*) res);
			*res = size + 4;
			for (i = 0; i < *(unsigned int*) in; i++) {
				*(int*) out = (((unsigned int) *(int*) p * 2) / 3);
				*(int*) (out + 4) = *(int*) (p + 4);
				for (k = 0; k < *(unsigned int*) (p + 4); k++) {
					work[k] = d2_PackColorForPixelFormat(
						*(unsigned char*) (p + 8 + k * 3),
						*(unsigned char*) (p + 9 + k * 3),
						*(signed char*) (p + 10 + 3 * k)
					);
					if (work[k] == 0) {
						work[k] = ((int (*)(int, short, int)) d2_PackColorForPixelFormat)(5, 5, 5);
					}
					if (*(unsigned char*) ((char*) src + 0xd) == 1) {
						work[k] = ((work[k] >> 1) & shp_HalfPixelMask16);
					}
				}
				memcpy(out + 8, work, *(unsigned int*) (p + 4) * 2);
				((SHP_SHAPE_HEADER*) res)->f_26.s32 += 1;
				((SHP_SHAPE_HEADER*) res)->f_2e.s32 += *(int*) (p + 4);
				if (0) {
				}
				*res += *(int*) (p + 4) * 2 + 8;
				p += *(int*) (p + 4) * 3 + 8;
				out += *(int*) (out + 4) * 2 + 8;
			}
			in = p;
			s = out;
			p += 4;
			out = out + 4;
		}
		((SHP_SHAPE_HEADER*) res)->f_2a.s32 = *res;
		*res += ((SHP_SHAPE_HEADER*) res)->f_a.u16 * 4;
		shp_WriteFrameOffsets(offs, res);
		return (int) res;
	}
	size = *src - *(int*) ((char*) src + 0x2e);
	res = m_alloc(size, "d2:shp:NewShape");
	memcpy(res, src, 0x32);

	((SHP_SHAPE_HEADER*) res)->f_26.s32 = -1;
	*res = 0x32;
	((SHP_SHAPE_HEADER*) res)->f_c = 1;
	((SHP_SHAPE_HEADER*) res)->f_2e.s32 = 0;
	in = (int*) ((char*) res + 0x32);
	p = (char*) src + 0x32;
	for (j = 0; j < *(unsigned short*) ((char*) src + 0xa); j++) {
		i &= 0;
		for (; i < *(unsigned short*) ((char*) src + 6);) {
			s = p + (*(unsigned short*) ((char*) src + 6) * j + i) * 3;
			work[i] =
				d2_PackColorForPixelFormat(*(unsigned char*) s, *((unsigned char*) s + 1), *((unsigned char*) s + 2));
			if (*(unsigned char*) ((char*) src + 0xd) == 1) {
				work[i] = (shp_HalfPixelMask16 & (work[i] >> 1));
			}
			i++;
		}
		memcpy(in, work, *(unsigned short*) ((char*) src + 6) * 2);

		size = *(unsigned short*) ((char*) src + 6) * 2;
		in = (int*) ((char*) in + size);
		*res += size;
	}
	((SHP_SHAPE_HEADER*) res)->f_2a.s32 = 0;
	return (int) res;
}
#if defined(REBREW_GOLD)
#undef d2_PackColorForPixelFormat
#endif

/* ADDRESS: GOLDTL 0x00479620 */
/* ADDRESS: GOLDDE 0x0047c3d0 */
int shp_ConvertTo16(char* p, int mode)
{
	if (p[0xc] == 2 && mode == 1) {
		return shp_Convert24To16(p);
	}
	if (p[0xc] == 0 && mode == 1) {
		return shp_Convert8To16(p);
	}
	return 0;
}

/*
 * Copies a shape bank with every shape converted to 16 bit. A 24 bit bank
 * (f_34 == 2) shrinks by one byte per pixel, an 8 bit bank (0) grows by one.
 * Any other bank or mode returns the bank itself, a bank without data returns
 * 0. keepOriginal == 0 frees the source bank.
 */
/* ADDRESS: GOLDTL 0x00479660 */
/* ADDRESS: GOLDDE 0x0047c410 */
void* d2_ConvertShapeBankTo16(D2_SHAPE_BANK* bank, int mode, int keepOriginal)
{
	D2_SHAPE_BANK* n;
	char* shape;
	char* p;
	int i;
	int size;
	int sum = 0;

	size = bank->f_30;
	if (size == 0) {
		return 0;
	}
	for (i = 0; i < bank->f_2a; i++) {
		sum += *(int*) ((char*) bank + ((int*) bank->pad_45)[i] + 0x2e);
	}
	/* Both branches choose the size by f_34 again: that use gives size its native register. */
	if (bank->f_34 == 2 && mode == 1) {
		n = m_alloc(bank->f_34 == 2 ? size - sum : size + sum, "d2:shp:NewBank");
		memcpy(n, bank, sizeof(D2_SHAPE_BANK));
		n->f_30 = 0;
		n->f_34 = 1;
		n->f_2a = 0;
		for (i = 0; i < bank->f_2a; i++) {
			shape = (char*) bank + ((int*) bank->pad_45)[i];
			p = (char*) shp_ConvertTo16(shape, 1);
			d2_AppendShapeToBank((Shape*) p, (Bank*) n);
			if (p) {
				m_FreeTracked(p);
			}
		}
		if (bank->f_3e != 0) {
			n->f_3e = n->f_30;
			memcpy((char*) n + n->f_30, (char*) bank + bank->f_3e, bank->f_43 * 8);
		}
		if (keepOriginal == 0) {
			m_FreeTracked(bank);
		}
		return n;
	}
	if (bank->f_34 == 0 && mode == 1) {
		n = m_alloc(bank->f_34 == 2 ? size - sum : size + sum, "d2:shp:NewBank");
		memcpy(n, bank, sizeof(D2_SHAPE_BANK));
		n->f_30 = 0;
		n->f_34 = 1;
		n->f_2a = 0;
		for (i = 0; i < bank->f_2a; i++) {
			shape = (char*) bank + ((int*) bank->pad_45)[i];
			p = (char*) shp_ConvertTo16(shape, 1);
			d2_AppendShapeToBank((Shape*) p, (Bank*) n);
			if (p) {
				m_FreeTracked(p);
			}
		}
		if (bank->f_3e != 0) {
			n->f_3e = n->f_30;
			memcpy((char*) n + n->f_30, (char*) bank + bank->f_3e, bank->f_43 * 8);
		}
		if (keepOriginal == 0) {
			m_FreeTracked(bank);
		}
		return n;
	}
	return bank;
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00479830 */
int d2_LoadPackedPalette16(unsigned char* src)
{
	unsigned short* out;
	unsigned short* end;
	unsigned char* p;

	if (src == 0) {
		return 0;
	}
	memcpy((void*) ((char*) shp_ActivePalette), src, 0x400);
	out = (unsigned short*) shp_LoadedPalette16;
	shp_LoadedPalettePointer = (int) out;
	end = (unsigned short*) &shp_KeyColor;
	p = src + 1;
	do {
		*out = ((int (*)(char, char, char)) d2_PackColorForPixelFormat)(p[-1], p[0], p[1]);
		out++;
		p += 4;
	} while ((int) out < (int) end);
	return 1;
}

#endif

#if !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDDE 0x0047c5e0 */
int d2_SetShapeBankPalette(char* bank, char* palette)
{
	if (bank == 0) {
		return 0;
	}
	memcpy(bank + 0x445, palette, 0x400);
	return 1;
}

/* d2_SetShapeBankPalette must stay in this file: msvc6's same-TU callee analysis sees
 * that it leaves edx alone, so `b` stays in edx across the call. */
/* ADDRESS: GOLD 0x0047c600 */
/* ADDRESS: GOLDTL 0x004798c0 */
/* ADDRESS: GOLDDE 0x0047c610 */
int d2_AppendShapeToBank(Shape_d2_SetShapeBankPalette* shape, Bank_d2_SetShapeBankPalette* bank)
{
	char magic[9];

	memcpy(magic, "SHAPBANK", 9);
	if (bank->count >= 0xff) {
		return 0;
	}
	if (bank->size == 0 || bank->count == 0) {
		bank->size = 0x845;
		memcpy(bank->magic, magic, 8);
		bank->ver = 1;
		bank->type = shape->type;
		if (!bank->type) {
			d2_SetShapeBankPalette((char*) bank, ((char*) shp_ActivePalette));
		}
	}
	if (bank->type != shape->type) {
		return 0;
	}
	memcpy((char*) bank + bank->size, shape, shape->len);
	*(unsigned int*) ((char*) bank + 0x45 + bank->count * 4) = bank->size;
	bank->size += shape->len;
	if (shape->w > bank->maxw) {
		bank->maxw = shape->w;
	}
	if (shape->h > bank->maxh) {
		bank->maxh = shape->h;
	}
	bank->count++;
	return 1;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x0047c770 */
int d2_DrawShapeFrameDispatch(int x, int y, void* surf, void* bank, unsigned int frameIdx)
{
	int savedPitch;
	int entry;
	unsigned int kind;
	char buf[128];

	if (bank == 0) {
		return 0;
	}
	if ((unsigned short) (unsigned char) frameIdx > *(unsigned short*) ((char*) bank + 0x2a)) {
		sprintf(buf, "shp_ShowShapeFromBank:Shapenr is invalidate! Bank:%s", (char*) bank + 10);
		return 0;
	}
	entry = *(int*) ((char*) bank + (frameIdx & 0xff) * 4 + 0x45) + (int) bank;
	if (shp_SuppressDraw == 0) {
		savedPitch = d2_RenderSurfaceWidth;
		d2_RenderSurfaceWidth = ((int*) surf)[4];
		kind = (unsigned char) *(char*) (entry + 0xc);
		switch (kind) {
		case 0:
			return 0;
		case 1:
			d2_DrawGrayscaleRleSprite(x, y, surf, entry);
			break;
		case 2:
			break;
		default:
			d2_RenderSurfaceWidth = savedPitch;
			return 1;
		}
	}
	return 1;
}

/* ADDRESS: GOLDDE 0x0047c830 */
int d2_DrawOrMeasureSpriteFrame(int x, int y, char* context, char* h, unsigned char idx, char scale, int alt)
{
	char buf[0x80];
	char* e;
	int save;
	int s;
	int r;

	r = 1;
	if (h == 0) {
		return 0;
	}
	if (idx > *(unsigned short*) (h + 0x2a)) {
		sprintf(buf, "shp_ShowShapeFromBank:Shapenr is invalidate! Bank:%s", h + 0xa);
		return 0;
	}
	e = h + *(int*) (h + idx * 4 + 0x45);
	if (shp_SuppressDraw == 0) {
		save = d2_RenderSurfaceWidth;
		d2_RenderSurfaceWidth = *(int*) (context + 0x10);
		switch (*(unsigned char*) (e + 0xc)) {
		case 0:
			return 0;
		case 1:
			if (scale < 0) {
				if (alt != 0) {
					r = d2_DrawScaledRemappedRleSprite(x, y, context, e, abs(scale));
				}
				else {
					r = d2_DrawScaledRleSprite(x, y, context, e, abs(scale));
				}
			}
			return r;
		case 2:
			return r;
		}
		d2_RenderSurfaceWidth = save;
	}
	s = abs(scale);
	d2_LastDrawnShapeWidth = *(unsigned short*) (e + 6) / s;
	d2_LastDrawnShapeHeight = *(unsigned short*) (e + 0xa) / s;
	return r;
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* SIZE 0x35 */
/* ADDRESS: GOLDTL 0x004799a0 */
void d2_InsertShapeIntoBank(Shape_d2_InsertShapeIntoBank* shape, Bank_d2_InsertShapeIntoBank* bank, int idx)
{
	unsigned int* p;

	p = (unsigned int*) ((char*) bank + 0x45 + idx * 4);
	memmove((char*) bank + 0x49 + idx * 4, p, (bank->count - idx) * 4);
	*p = bank->size;
	memcpy((char*) bank + bank->size, shape, shape->len);
	bank->size += shape->len;
	bank->count++;
	if (shape->w > bank->maxw) {
		bank->maxw = shape->w;
	}
	if (shape->h > bank->maxh) {
		bank->maxh = shape->h;
	}
}

/* SIZE 0x35 */
/* ADDRESS: GOLDTL 0x00479a20 */
int d2_RemoveShapeFromBank(Bank_d2_RemoveShapeFromBank* b, int idx)
{
	unsigned int* po;
	unsigned int* q;
	char* sh;
	unsigned int len;
	int i;

	if (!b) {
		return 0;
	}
	if (b->count < idx) {
		return 0;
	}
	po = (unsigned int*) ((char*) b + 0x45 + idx * 4);
	sh = (char*) b + *po;
	len = *(unsigned int*) sh;
	if (idx != b->count) {
		memmove(sh, sh + len, b->size - (sh - (char*) b));
	}
	else {
		memset(sh, 0, len);
	}
	for (i = 0; i < b->count; i++) {
		q = (unsigned int*) ((char*) b + 0x45 + i * 4);
		if (*q > *po) {
			*q -= len;
		}
	}
	memmove(po, (char*) b + 0x49 + idx * 4, (b->count - idx) * 4);
	*(unsigned int*) ((char*) b + 0x45 + b->count * 4) = 0;
	b->count--;
	b->size -= len;
	return 1;
}

/* ADDRESS: GOLDTL 0x00479af0 */
int shp_ShowShapeFromBank(int x, int y, int surface, Bank_shp_ShowShapeFromBank* bank, int idx)
{
	char msg[0x80];

	if (!bank) {
		return 0;
	}
	if (idx > bank->count) {
		sprintf(msg, "shp_ShowShapeFromBank:Shapenr is invalidate! Bank:%s", bank->name);
		return 0;
	}
	d2_BlitShape(x, y, surface, (char*) bank + *(unsigned int*) ((char*) bank + 0x45 + idx * 4));
	return 1;
}

/* ADDRESS: GOLDTL 0x00479b70 */
int d2_DrawGrayscaleShapeFrame(int x, int y, Tex* tex, Bank_d2_DrawGrayscaleShapeFrame* bank, int idx)
{
	char msg[0x80];
	char* shape;
	int saved;

	if (!bank) {
		return 0;
	}
	if (idx > bank->count) {
		sprintf(msg, "shp_ShowShapeFromBank:Shapenr is invalidate! Bank:%s", bank->name);
		return 0;
	}
	shape = (char*) bank + *(unsigned int*) ((char*) bank + 0x45 + idx * 4);
	if (shp_SuppressDraw == 0) {
		saved = d2_RenderSurfaceWidth;
		d2_RenderSurfaceWidth = tex->pw;
		switch (((Shape_d2_DrawGrayscaleShapeFrame*) shape)->type) {
		case 0:
			return 0;
		case 1:
			d2_DrawGrayscaleRleSprite(x, y, tex, shape);
			break;
		case 2:
			break;
		default:
			d2_RenderSurfaceWidth = saved;
			break;
		}
	}
	return 1;
}

int shp_ShowScaledShapeFromBank(int x, int y, char* surface, char* bank, int shapeIndex, char scale, int alt)
{
	char buf[0x80];
	char* entry;
	int save;
	int absScale;
	int result;

	result = 1;
	if (bank == 0) {
		return 0;
	}
	if (shapeIndex > *(unsigned short*) (bank + 0x2a)) {
		sprintf(buf, "shp_ShowShapeFromBank:Shapenr is invalidate! Bank:%s", bank + 0xa);
		return 0;
	}
	entry = bank + *(int*) (bank + shapeIndex * 4 + 0x45);
	if (shp_SuppressDraw == 0) {
		save = d2_RenderSurfaceWidth;
		d2_RenderSurfaceWidth = *(int*) (surface + 0x10);
		switch (*(unsigned char*) (entry + 0xc)) {
		case 0:
			return 0;
		case 1:
			if (scale < 0) {
				if (alt != 0) {
					result = d2_DrawAlternateScaledSpriteNoop(x, y, surface, entry, abs(scale));
				}
				else {
					result = d2_DrawScaledRleSprite(x, y, surface, entry, abs(scale));
				}
			}
			return result;
		case 2:
			return result;
		}
		d2_RenderSurfaceWidth = save;
	}
	absScale = abs(scale);
	d2_LastDrawnShapeWidth = *(unsigned short*) (entry + 6) / absScale;
	d2_LastDrawnShapeHeight = *(unsigned short*) (entry + 0xa) / absScale;
	return result;
}

#endif

#if !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00479d70 */
/* ADDRESS: GOLDDE 0x0047c970 */
int shp_ShowShapeFromBankMode2(int x, int y, int surface, Bank_shp_ShowShapeFromBankMode2* bank, int idx)
{
	char msg[0x80];
	char* sh;
	char saved_mode;

	if (!bank) {
		return 0;
	}
	if (MODE2_CHECK_INDEX(idx) > bank->count) {
		sprintf(msg, "shp_ShowShapeFromBank:Shapenr is invalidate! Bank:%s", bank->name);
		return 0;
	}
#if defined(REBREW_GOLD)
	{
		unsigned int* slot = (unsigned int*) ((char*) bank + 0x45 + (idx & 0xff) * 4);
		sh = (char*) bank + *slot;
		saved_mode = sh[0xd];
		sh[0xd] = 2;
		d2_BlitShape(x, y, surface, (char*) bank + *slot);
	}
#else
	sh = (char*) bank + *(unsigned int*) ((char*) bank + 0x45 + idx * 4);
	saved_mode = sh[0xd];
	sh[0xd] = 2;
	d2_BlitShape(x, y, surface, (char*) bank + *(unsigned int*) ((char*) bank + 0x45 + idx * 4));
#endif
	sh[0xd] = saved_mode;
	return 1;
}

#endif
#if !defined(REBREW_GOLDDETL)
#define d2_PackColorForPixelFormat                                                                                     \
	((int (*)(COLOR_COMPONENT, COLOR_COMPONENT, COLOR_COMPONENT)) d2_PackColorForPixelFormat)
#endif
/* ADDRESS: GOLDTL 0x00479e00 */
/* ADDRESS: GOLDDETL 0x004692b0 */
/* ADDRESS: GOLDDE 0x0047ca10 */
void d2_SetActiveTextColor(COLOR_COMPONENT r, COLOR_COMPONENT g, COLOR_COMPONENT b)
{
	int packed_color;

	packed_color = d2_PackColorForPixelFormat(r, g, b);
	TEXT_COLOR = (packed_color << 16) | packed_color;
#ifndef REBREW_GOLD
	d2_ActiveTextColorRgb.r = r;
	d2_ActiveTextColorRgb.g = g;
	d2_ActiveTextColorRgb.b = b;
#endif
}
#if !defined(REBREW_GOLDDETL)
#undef d2_PackColorForPixelFormat
#endif

#if !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00479e40 */
/* ADDRESS: GOLDDE 0x0047ca40 */
int shp_ShowShapeFromBankWithMode(void* x, void* y, int surface, char* record, int entryIndex)
{
	char buf[0x80];
	char* entry;
	unsigned char saved;

	if (record == 0) {
		return 0;
	}
	if (WITH_MODE_CHECK_INDEX(entryIndex) > *(unsigned short*) (record + 0x2a)) {
		sprintf(buf, "shp_ShowShapeFromBank:Shapenr is invalidate! Bank:%s", record + 0xa);
		return 0;
	}
#if defined(REBREW_GOLD)
	{
		int* slot = (int*) (record + (entryIndex & 0xff) * 4 + 0x45);
		entry = record + *slot;
		saved = entry[0xd];
		entry[0xd] = 5;
		d2_BlitShape((int) x, (int) y, surface, record + *slot);
	}
#else
	entry = record + *(int*) (record + entryIndex * 4 + 0x45);
	saved = entry[0xd];
	entry[0xd] = 5;
	d2_BlitShape((int) x, (int) y, surface, record + *(int*) (record + entryIndex * 4 + 0x45));
#endif
	entry[0xd] = saved;
	return 1;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0047cad0 */
/* ADDRESS: GOLDDE 0x0047cae0 */
int d2_DrawShapeFrameHighlighted(int a, int b, int c, char* p, unsigned char index)
{
	char* entry;
	unsigned char saved;
	if ((unsigned short) index > *(unsigned short*) (p + 0x2a)) {
		return 0;
	}
	entry = p + *(int*) (p + 0x45 + index * 4);
	saved = entry[0xd];
	entry[0xd] = 3;
	d2_BlitShape(a, b, c, p + *(int*) (p + 0x45 + index * 4));
	entry[0xd] = saved;
	return 1;
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00479ed0 */
int shp_ShowShapeFromBankRle(int x, int y, int surface, char* h, int idx)
{
	char* e;
	char save;

	if (idx > *(unsigned short*) (h + 0x2a)) {
		return 0;
	}
	e = h + *(int*) (h + idx * 4 + 0x45);
	save = e[0xd];
	e[0xd] = 1;
	d2_BlitShape(x, y, surface, h + *(int*) (h + idx * 4 + 0x45));
	e[0xd] = save;
	return 1;
}

/* ADDRESS: GOLDTL 0x00479f20 */
int shp_SuppressBankEntryDraw(int x, int y, int surface, char* h, int idx)
{
	char* e;
	char save;

	if (idx > *(unsigned short*) (h + 0x2a)) {
		return 0;
	}
	e = h + *(int*) (h + idx * 4 + 0x45);
	save = e[0xd];
	e[0xd] = 3;
	d2_BlitShape(x, y, surface, h + *(int*) (h + idx * 4 + 0x45));
	e[0xd] = save;
	return 1;
}

/* ADDRESS: GOLDTL 0x00479f70 */
char* d2_LoadShapeBank(const char* bank_path)
{
	FILE* bank_file;
	int bank_size;
	char* bank_bytes;

	bank_file = fopen(bank_path, "rb");
	if (!bank_file) {
		return 0;
	}
	fseek(bank_file, 0, SEEK_END);
	bank_size = ftell(bank_file);
	fseek(bank_file, 0, SEEK_SET);
	bank_bytes = m_alloc(bank_size, "d2:shp:GrabShape:Bank");
	memset(bank_bytes, 0, bank_size);
	fread(bank_bytes, bank_size, 1, bank_file);
	fclose(bank_file);
	return bank_bytes;
}

/* ADDRESS: GOLDTL 0x00479ff0 */
int shp_SaveShapeFile(const char* name, char* data)
{
	void* f;

	f = fopen(name, "wb");
	if (f == 0) {
		return 0;
	}
	fseek(f, 0, 0);
	fwrite(data, *(int*) (data + 0x30), 1, f);
	fclose(f);
	return 1;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0047cb30 */
/* ADDRESS: GOLDDE 0x0047cb40 */
void d2_SetClipRect(int left, int top, int right, int bottom)
{
	d2_ClipLeft = left;
	d2_ClipTop = top;
	d2_ClipRight = right;
	d2_ClipBottom = bottom;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0047a040 */
/* ADDRESS: GOLDDETL 0x004692f0 */
void d2_SetClipRect(int left, int top, int right, int bottom)
{
	d2_ClipLeft = left;
	*(int*) ((char*) &d2_ClipLeft + 4) = top;
	d2_ClipRight = right;
	*(int*) ((char*) &d2_ClipRight + 4) = bottom;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0047cb60 */
/* ADDRESS: GOLDDE 0x0047cb70 */
int d2_GetResourceBankEntry(int obj, unsigned int idx)
{
	if (obj == 0) {
		return 0;
	}
	return *(int*) (obj + 0x45 + (idx & 0xffff) * 4) + obj;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0047a070 */
/* ADDRESS: GOLDDETL 0x00469320 */
char* d2_GetShapeListEntry(char* p, int i)
{
	if (p == 0) {
		return 0;
	}
	return p + *(int*) (p + i * 4 + 0x45);
}

#endif
#if defined(REBREW_GOLD)
#define d2_AnimationSlots (*(char (*)[1]) d2_AnimationSlots)
#endif
/* ADDRESS: GOLDTL 0x0047a090 */
/* ADDRESS: GOLDDETL 0x00469340 */
/* ADDRESS: GOLDDE 0x0047cb90 */
void d2_UpdateAnimations(void)
{
#if defined(REBREW_GOLD)
	int delta;
	int flag;
	int index;
	char* p;
	char* obj;
	char* frames;
	const unsigned short* frame_count;
	signed char c;

	flag = 1;
	if (tb_AnimationTicks - d2_AnimLastTick == 0) {
		return;
	}
	delta = (unsigned int) (tb_AnimationTicks - d2_AnimLastTick) < 1U ? 1 : tb_AnimationTicks - d2_AnimLastTick;
	d2_AnimLastTick = tb_AnimationTicks;
	index = 0;
	for (p = d2_AnimationSlots + 4; (int) p < (int) (d2_AnimationSlots + 0x114); index++, p += 0x11) {
		obj = *(char**) (p - 4);
		if (obj == 0 || *(signed char*) p < 0) {
			continue;
		}
		p[1] += (char) delta;
		frames = obj + *(int*) (obj + 0x3e);
		frame_count = &((D2_SHAPE_BANK*) obj)->f_43;
		if ((unsigned char) p[1] <= (unsigned char) frames[*(signed char*) p * 8 + 1]) {
			continue;
		}
		if (p[8] == 0) {
			p[0]++;
		}
		if (p[8] == 1) {
			p[0]--;
		}
		p[1] = 0;
		if (*(signed char*) p >= *frame_count && p[8] == 0) {
			if (obj[0x42] == 0) {
				p[0] = 0;
				*(unsigned short*) (p + 2) = (unsigned char) frames[0];
			}
			if (obj[0x42] == 1) {
				p[0] = 0xff;
				*(unsigned short*) (p + 2) = (unsigned char) frames[*frame_count * 8 - 8];
			}
			if (obj[0x42] == 3) {
				p[0] = 0;
				*(unsigned short*) (p + 2) = (unsigned char) frames[0];
				d2_ClearAnimationSlot(index);
			}
			flag = 0;
		}
		c = *(signed char*) p;
		if (c < 0 && p[8] == 1) {
			if (obj[0x42] == 0) {
				c = (obj[0x43] - 2);
				p[0] = c;
				*(unsigned short*) (p + 2) = (unsigned char) frames[c * 8];
			}
			if (obj[0x42] == 1) {
				p[0] = 0xff;
				*(unsigned short*) (p + 2) = (unsigned char) frames[0];
			}
			if (obj[0x42] == 3) {
				p[0] = 0;
				*(unsigned short*) (p + 2) = (unsigned char) frames[0];
				d2_ClearAnimationSlot(index);
			}
			flag = 0;
		}
		else if (flag != 0) {
			*(unsigned short*) (p + 2) = (unsigned char) frames[c * 8];
		}
	}
#else
	int delta;
	int ebp;
	int index;
	char* obj;
	unsigned short ax;

	ebp = 1;
	if (tb_AnimationTicks - d2_AnimLastTick == 0) {
		return;
	}
	delta = (unsigned int) (tb_AnimationTicks - d2_AnimLastTick) < 1U ? 1 : tb_AnimationTicks - d2_AnimLastTick;
	d2_AnimLastTick = tb_AnimationTicks;
	for (index = 0; index < 48; index++) {
		obj = d2_AnimationSlots[index].obj;
		if (obj == 0 || d2_AnimationSlots[index].frame < 0) {
			continue;
		}
		d2_AnimationSlots[index].tick += (char) delta;
		if (d2_AnimationSlots[index].tick <= 1) {
			continue;
		}
		if (d2_AnimationSlots[index].dir == 0) {
			d2_AnimationSlots[index].frame++;
		}
		if (d2_AnimationSlots[index].dir == 1) {
			d2_AnimationSlots[index].frame--;
		}
		d2_AnimationSlots[index].tick = 0;
		if (d2_AnimationSlots[index].frame == 0x19) {
			d2_AnimationSlots[index].frame = 0x19;
		}
		if (d2_AnimationSlots[index].frame >= *(unsigned short*) (obj + 4) && d2_AnimationSlots[index].dir == 0) {
			if (obj[0x14] == 0) {
				d2_AnimationSlots[index].frame = 0;
				d2_AnimationSlots[index].cur = 0;
			}
			if (obj[0x14] == 1) {
				d2_AnimationSlots[index].frame = (signed char) 0xff;
				d2_AnimationSlots[index].cur = 0;
			}
			if (obj[0x14] == 3) {
				d2_AnimationSlots[index].frame = 0;
				d2_AnimationSlots[index].cur = 0;
				d2_ClearAnimationSlot(index);
			}
			ebp = 0;
		}
		if (d2_AnimationSlots[index].frame < 0 && d2_AnimationSlots[index].dir == 1) {
			if (obj[0x14] == 0) {
				d2_AnimationSlots[index].frame = (signed char) (obj[4] - 2);
				d2_AnimationSlots[index].cur = d2_AnimationSlots[index].frame;
			}
			if (obj[0x14] == 1) {
				d2_AnimationSlots[index].frame = (signed char) 0xff;
				d2_AnimationSlots[index].cur = 0;
			}
			if (obj[0x14] == 3) {
				d2_AnimationSlots[index].frame = 0;
				d2_AnimationSlots[index].cur = 0;
				d2_ClearAnimationSlot(index);
			}
			ebp = 0;
		}
		else if (ebp != 0) {
			d2_AnimationSlots[index].cur = d2_AnimationSlots[index].frame;
		}
		obj = d2_AnimationSlots[index].obj;
		ax = *(unsigned short*) (obj + 4);
		if (d2_AnimationSlots[index].cur > ax) {
			d2_AnimationSlots[index].cur = (ax - 1);
		}
	}
#endif
}
#if defined(REBREW_GOLD)
#undef d2_AnimationSlots
#endif

#if !defined(REBREW_GOLD)
#define d2_AnimationSlots (*(Anim_100e7a0(*)[ANIMATION_SLOT_COUNT]) d2_AnimationSlots)
#endif
/* ADDRESS: GOLD 0x0047cd10 */
/* ADDRESS: GOLDTL 0x0047a200 */
/* ADDRESS: GOLDDETL 0x004694b0 */
/* ADDRESS: GOLDDE 0x0047cd20 */
int d2_AllocAnimationSlot(short x, short y, unsigned char* img, unsigned char flag)
{
	int i;

	for (i = 0; i < ANIMATION_SLOT_COUNT; i++) {
		if (((Anim*) d2_AnimationSlots)[i].seq == 0) {
			break;
		}
	}
	if (i >= ANIMATION_SLOT_COUNT) {
		return -1;
	}
	((Anim*) d2_AnimationSlots)[i].seq = img;
	((Anim*) d2_AnimationSlots)[i].x = x;
	((Anim*) d2_AnimationSlots)[i].frame = 0;
	((Anim*) d2_AnimationSlots)[i].b5 = 0;
	((Anim*) d2_AnimationSlots)[i].y = y;
	((Anim*) d2_AnimationSlots)[i].w6 = 0;
#ifdef REBREW_GOLD
	((Anim*) d2_AnimationSlots)[i].w6 = img[*(int*) (img + 0x3e)];
#endif
	if (flag & 1) {
		((Anim*) d2_AnimationSlots)[i].looping = 1;
	}
	return i;
}
#if !defined(REBREW_GOLD)
#undef d2_AnimationSlots
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0047cda0 */
/* ADDRESS: GOLDDE 0x0047cdb0 */
void d2_DrawAnimSlotFrame(int slot, int dst)
{
	short x;
	short y;

	if (d2_AnimationSlots[slot].seq != 0) {
		x = d2_AnimationSlots[slot].x;
		y = d2_AnimationSlots[slot].y;
		if (d2_AnimationSlots[slot].looping != 0) {
			((void (*)(int, int, int, void*, unsigned char)) shp_ShowShapeFromBankMode2)(
				x + 6,
				y + 6,
				dst,
				d2_AnimationSlots[slot].seq,
				(unsigned char) d2_AnimationSlots[slot].w6
			);
		}
		d2_DrawSpriteFromSet(x, y, dst, d2_AnimationSlots[slot].seq, (unsigned char) d2_AnimationSlots[slot].w6);
	}
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0047a280 */
void d2_OffsetAnimationSlot(unsigned short firstDelta, unsigned short secondDelta, int index)
{
	*(unsigned short*) (index * 20 + ((int) ((Anim_100e7a0*) d2_AnimationSlots) + 0xe)) += firstDelta;
	*(unsigned short*) (index * 20 + ((int) ((Anim_100e7a0*) d2_AnimationSlots) + 0x10)) += secondDelta;
}

#endif
#if !defined(REBREW_GOLD)
#define d2_AnimationSlots (*(Anim_100e7a0(*)[0x30]) d2_AnimationSlots)
#endif
/* ADDRESS: GOLD 0x0047ce20 */
/* ADDRESS: GOLDDE 0x0047ce30 */
/* ADDRESS: GOLDTL 0x0047a2b0 */
/* ADDRESS: GOLDDETL 0x00469530 */
void d2_ClearAnimationSlot(int index)
{
	memset(&d2_AnimationSlots[index], 0, sizeof(d2_AnimationSlots[index]));
}
#if !defined(REBREW_GOLD)
#undef d2_AnimationSlots
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d2_ClearAllAnimationSlots(void)
{
	memset((void*) ((Anim_100e7a0*) d2_AnimationSlots), 0, 0x3c0);
}

/* ADDRESS: GOLDTL 0x0047a300 */
void d2_LeaveAnimationSlotsUnchanged(void)
{
}

/* ADDRESS: GOLDTL 0x0047a310 */
void d2_FinalizeAnimationSlotsNoop(void)
{
}

#endif
