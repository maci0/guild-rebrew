#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
double atan2(double, double);
#pragma intrinsic(atan2)

/* Gold renderer configuration block (0x60 bytes at 0xfe73e0). */
typedef struct {
	unsigned int w;
	unsigned int h;
	int driver;
	int mode;
	int useD3D;
	unsigned char b14;
	char pad15[3];
	int polyCount;
	int texA;
	int f20;
	int texB;
	int f28;
	int f2c;
	unsigned char b30;
	char pad31[3];
	int tileShift;
	unsigned char b38;
	char pad39[3];
	unsigned char b3c;
	char pad3d[3];
	int shadowBpp;
	float x;
	float y;
	float cw;
	float ch;
	int f54;
	int f58;
	int f5c;
} D3_GOLD_INIT_CONFIG;
/* SIZE 0x60 */

#define GOLD_CONFIG (*(D3_GOLD_INIT_CONFIG*) 0xfe73e0)
#define GOLD_HARDWARE (*(unsigned char*) 0x63345c)
#define GOLD_SHADOW_OBJECT (*(char**) 0x633448)
#define GOLD_NOISE ((unsigned char*) 0xfc7b80)

void d2_NoOp(void);
int rand(void);
char dd_SelectDirectDrawDriver(int mode, int driver, int a2, int a3);
char d3d_SelectRenderDevice(int driver, int a2, int a3);
char dd_InitDisplayMode(unsigned int w, unsigned int h, int driver, int mode, int a2, int a3, unsigned char flags);
void dd_SetSoftwareClipRect(int x0, int y0, int x1, int y1);
void* m_alloc(int size, char* tag);
void d3_InitSineTable(int count, int lights);
void d3_InitTextureStorage(int textures, int hicol, int flags, int mode);
char d3d_CreateRenderDevice(int bits, int a, int b, int c);
void d3d_ApplyRenderOptions(void* options);
void d3_SetZEnable(int on);
void d3_InitFloorTileRenderer(int a, int b, unsigned char c, unsigned char d);
void d3_InitShadowSystem(int bpp, int a, int b, int c, int d, int e, int f);
void d3_AddObjectDrawData(char* object);
void d3_AllocObjectGeometry(char* geometry);
void d3_SetHardwareRendering(int on);
void d3_SetViewportProjectionParams(float, float, float, float, int, int, int, unsigned int, unsigned int);
void d3_ResetRenderGeometryScratch(void);

extern char d3_SceneRootSentinel[];
extern char d3_AnimListSentinel[];
extern int d3_CurrentTick;
extern char d3_ModelListSentinel[];
extern int d3_ObjectBasePathDir;
/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
 * destination boundary, then dwords, then the tail. Inputs: edi destination,
 * esi source, ebx byte count. Clobbers ebx, ecx, esi and edi; the compiler
 * saves the ebx, esi and edi it sees used. Asm because the original likely
 * used an inline asm copy macro, and no MSVC 6 memcpy spelling emits this
 * sequence (docs/handwritten-asm.md). */
/* ADDRESS: GOLD 0x0043bc20 */
/* ADDRESS: GOLDDE 0x0043bc20 */
char d3_Init(D3_GOLD_INIT_CONFIG* cfg, int a2, int a3)
{
	D3_GOLD_INIT_CONFIG* cfg_local = cfg;
	unsigned char* p;
	unsigned char* q;
	int i = 0;
	int pass;
	unsigned char a;
	unsigned char b;
	unsigned char t;

	GOLD_HARDWARE = d3_EditorModeEnabled = 0;
	{
		int len;

		len = 0x60;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (0xfe73e0);
			const char* copy_src_ = (const char*) (cfg_local);
			int copy_len_ = (int) (len);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, 0xfe73e0    ; edi = destination
			mov esi, cfg_local         ; esi = source
			mov ebx, len         ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
		/* clang-format on */
#endif
	}
	if (GOLD_CONFIG.w < GOLD_CONFIG.x + GOLD_CONFIG.cw) {
		GOLD_CONFIG.x = GOLD_CONFIG.w - GOLD_CONFIG.cw;
	}
	if (GOLD_CONFIG.h < GOLD_CONFIG.y + GOLD_CONFIG.ch) {
		GOLD_CONFIG.y = GOLD_CONFIG.h - GOLD_CONFIG.ch;
	}
	if ((GOLD_CONFIG.mode == 0 || GOLD_CONFIG.mode == 2 || GOLD_CONFIG.mode == 4) && GOLD_CONFIG.useD3D != 0) {
		GOLD_CONFIG.useD3D = 0;
	}
	if (GOLD_CONFIG.mode != 0) {
		if (!dd_SelectDirectDrawDriver(GOLD_CONFIG.mode, GOLD_CONFIG.driver, a2, a3)) {
			return 0;
		}
		if (!(!GOLD_CONFIG.useD3D)) {
			GOLD_HARDWARE = d3d_SelectRenderDevice(GOLD_CONFIG.driver, a2, a3);
		}
		else {
			GOLD_HARDWARE = 0;
		}
	}
	if (!dd_InitDisplayMode(
			GOLD_CONFIG.w,
			GOLD_CONFIG.h,
			GOLD_CONFIG.driver,
			GOLD_CONFIG.mode,
			a2,
			a3,
			GOLD_CONFIG.b14
		)) {
		return 0;
	}
	for (p = (unsigned char*) 0xfc53ac; (int) p < 0xfc7bac; p += 0x50) {
		*p &= 0x7f;
	}
	d3_DefaultEffectMaterial = 6;
	*(char*) 0xfc5064 = 0;
	*(char*) 0xfc5065 = 0;
	dd_SetSoftwareClipRect(
		(int) GOLD_CONFIG.cw,
		(int) GOLD_CONFIG.ch,
		(int) (GOLD_CONFIG.cw + GOLD_CONFIG.x - 1.0f),
		(int) (GOLD_CONFIG.ch + GOLD_CONFIG.y - 1.0f)
	);
	*(void**) 0xfe75e0 = (void*) d2_NoOp;
	*(void**) 0xfe75e4 = (void*) d2_NoOp;
	*(void**) 0xfe75ec = (void*) d2_NoOp;
	*(void**) 0xfe75e8 = (void*) d2_NoOp;
	*(void**) 0xfe75f0 = (void*) d2_NoOp;
	*(void**) 0xfe75f4 = (void*) d2_NoOp;
	*(void**) 0xfc2de0 = m_alloc(GOLD_CONFIG.polyCount * 8, "d3:PolyList1");
	*(void**) 0xfe75c0 = m_alloc(GOLD_CONFIG.polyCount * 8, "d3:PolyList2");
	*(unsigned char*) 0xfc2913 |= 8;
	*(unsigned char*) 0xfc5313 |= 8;
	*(int*) 0xfc2dcc = 0;
	*(void**) 0xfc2dc8 = *(void**) 0xfc2de0;
	d3_InitSceneObject((char*) 0xfc5100);
	d3_InitSceneObject((char*) d3_SceneRootSentinel);
	*(int*) 0xfc52f0 = (int) d3_SceneRootSentinel;
	*(int*) ((char*) d3_SceneRootSentinel + 0x1f4) = 0xfc5100;
	*(int*) &d3_ActiveCamera = 0;
	*(int*) 0xfc2ffc = (int) d3_ModelListSentinel;
	*(int*) 0xfc3000 = 0;
	*(int*) 0xfc4c3c = 0;
	*(int*) 0xfc4c40 = 0xfc2e00;
	*(int*) ((char*) d3_AnimListSentinel + 0x160) = 0;
	*(int*) 0xfc26e4 = 0;
	*(int*) &d3_AnimListHead = (int) d3_AnimListSentinel;
	*(int*) &d3_AnimListTail = 0xfc2580;
	d3_ObjectBasePathDir = 0;
	d3_InitSineTable(0x200, 1);
	d3_CurrentTick = 0;
	GOLD_CONFIG.f20 = 0;
	d3_InitTextureStorage(GOLD_CONFIG.texA, 0, GOLD_CONFIG.texB, 0x40);
	if (GOLD_HARDWARE) {
		GOLD_HARDWARE = d3d_CreateRenderDevice(
			8,
			GOLD_CONFIG.f2c,
			*(unsigned char*) 0x1464fbd + *(unsigned char*) 0x1463580 + *(unsigned char*) 0x1463570,
			GOLD_CONFIG.f28
		);
		if (GOLD_HARDWARE) {
			d3d_ApplyRenderOptions((void*) 0x5fb5b4);
			d3_SetZEnable(1);
			*(int*) 0x6334a0 = 0;
			*(unsigned char*) 0x63342c = GOLD_CONFIG.b3c;
		}
	}
	d3_InitFloorTileRenderer(0x400, 0x40 >> GOLD_CONFIG.tileShift, GOLD_CONFIG.b38, GOLD_CONFIG.b30);
	d3_InitShadowSystem(GOLD_CONFIG.shadowBpp, 0x80, 0x40, 0x20, 0, 0x40, 0x20);
	InitColorTable();
	GOLD_SHADOW_OBJECT = d3_SpawnObject(4, "shadow_fake");
	*(int*) (GOLD_SHADOW_OBJECT + 0x214) = 3;
	*(unsigned char*) (GOLD_SHADOW_OBJECT + 0x211) |= 0x20;
	d3_AddObjectDrawData(GOLD_SHADOW_OBJECT);
	*(char**) (GOLD_SHADOW_OBJECT + 0x1cc) = *(char**) (GOLD_SHADOW_OBJECT + 0x1ec) + 0xf4;
	*(unsigned char*) (*(char**) (GOLD_SHADOW_OBJECT + 0x1ec) + 0x96c) = 1;
	*(int*) (*(char**) (GOLD_SHADOW_OBJECT + 0x1cc) + 0x10) = 0;
	*(int*) (*(char**) (GOLD_SHADOW_OBJECT + 0x1cc) + 8) = (*(unsigned int*) 0x633dc4 >> 4) * 25;
	*(int*) (*(char**) (GOLD_SHADOW_OBJECT + 0x1cc) + 0xc) = *(int*) 0x633dc4 * 2;
	d3_AllocObjectGeometry(*(char**) (GOLD_SHADOW_OBJECT + 0x1cc));
	*(int*) (*(char**) (GOLD_SHADOW_OBJECT + 0x1cc) + 0xc) = 0;
	*(int*) (*(char**) (GOLD_SHADOW_OBJECT + 0x1cc) + 8) = 0;
	d3_SetHardwareRendering(GOLD_HARDWARE);
	d3_Initialized = 1;
	d3_SetViewportProjectionParams(
		GOLD_CONFIG.x,
		GOLD_CONFIG.y,
		GOLD_CONFIG.cw,
		GOLD_CONFIG.ch,
		GOLD_CONFIG.f54,
		GOLD_CONFIG.f58,
		GOLD_CONFIG.f5c,
		GOLD_CONFIG.w,
		GOLD_CONFIG.h
	);
	d3_CurrentContextIndex = 0;
	*(float*) 0xfe7600 = atan2(d3_ViewportHalfWidth, d3_ProjectionDist);
	*(float*) 0xfe75bc = atan2(d3_ViewportHalfHeight, d3_ProjectionScaleY);
	{
		int len;

		len = 0xf800;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (0xfd7ba0);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, 0xfd7ba0    ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	for (p = GOLD_NOISE; (int) p < 0xfd7b80; p += 0x100) {
		for (i = 0; i < 0x100; i++) {
			p[i] = (rand() << 8) / 0x7fff;
		}
	}
	for (pass = 15; pass != 0; pass--) {
		for (p = GOLD_NOISE; (int) p < 0xfd7b80; p += 0x100) {
			for (i = 0; i < 0x100; i++) {
				a = (rand() << 8) / 0x7fff;
				b = (rand() << 8) / 0x7fff;
				q = &GOLD_NOISE[a * 0x100 + b];
				t = *q;
				*q = p[i];
				p[i] = t;
			}
		}
	}
	d3_ResetRenderGeometryScratch();
	return 1;
}
