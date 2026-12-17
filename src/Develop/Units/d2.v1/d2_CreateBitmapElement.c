/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/control_kinds.h"
/* clang-format on */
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
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
#endif
#ifndef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
#endif

int d2_AllocateElement(void);
Surf* d2_CreateSurface(Desc*, int);
int d2_LockSurface(Surf*);
void d2_UnlockSurface(Surf*);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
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
	/* clang-format off */
	__asm {
		mov edi, d
		mov ebx, n
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L1
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L1:
		add ecx, ebx
		rep stosb
	}
	/* clang-format on */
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
	((D2_CONTROL_TL*) d2_Controls)[idx].kind = d2_CONTROL_BITMAP_ELEMENT;
	((D2_CONTROL_TL*) d2_Controls)[idx].x = x;
	((D2_CONTROL_TL*) d2_Controls)[idx].y = y;
	((D2_CONTROL_TL*) d2_Controls)[idx].height = h;
	((D2_CONTROL_TL*) d2_Controls)[idx].width = w;
	((D2_CONTROL_TL*) d2_Controls)[idx].value_008 = -1;
	((D2_CONTROL_TL*) d2_Controls)[idx].clip_top = 0;
	((D2_CONTROL_TL*) d2_Controls)[idx].clip_bottom = d2_ScreenHeight;
	((D2_CONTROL_TL*) d2_Controls)[idx].clip_left = 0;
	((D2_CONTROL_TL*) d2_Controls)[idx].clip_right = d2_ViewportWidth;
	fill0((char*) &desc, 0x5c);
	desc.h = h;
	desc.w = w;
	desc.x28 = 0x17;
	*(Surf**) &((D2_CONTROL_TL*) d2_Controls)[idx].payload.fields.value_08c = d2_CreateSurface(&desc, 0);
	s = *(Surf**) &((D2_CONTROL_TL*) d2_Controls)[idx].payload.fields.value_08c;
	if (d2_LockSurface(s)) {
		for (i = 0; i < h; i++) {
			memcpy(s->bits + s->pitch * i, src + i * w * 2, w * 2);
		}
		d2_UnlockSurface(*(Surf**) &((D2_CONTROL_TL*) d2_Controls)[idx].payload.fields.value_08c);
	}
	return idx;
}
