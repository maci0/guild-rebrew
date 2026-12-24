#ifdef REBREW_GOLD
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_d3d_device.h"
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_object.h"
extern char d3_ClipVertices[];
extern char d3_SoftwareRasterizers[];
extern char d3_AnimListTailSentinel[360];
extern int d3_SceneBackgroundColor;
extern unsigned int d3s_ShadowCellCount;
extern void* d3_PolyList1;
extern void* d3_PolyList2;
extern int g_fc2dcc;
extern int* g_fc2dc8;
extern unsigned char dd_BlueBits;
extern unsigned char dd_GreenBits;
extern unsigned char dd_RedBits;
double atan2(double, double);
#pragma intrinsic(atan2)

/* Gold renderer configuration block (0x60 bytes). */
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

extern D3_GOLD_INIT_CONFIG d3_InitConfig;
extern char d3_Universes[64][992];
extern unsigned char d3_HardwareAvailable;
#define GOLD_SHADOW_OBJECT (*(char**) &d3_FrameVertexCount)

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
void d3_SetZEnable(int on);
void d3_InitFloorTileRenderer(int a, int b, unsigned char c, unsigned char d);
void d3_InitShadowSystem(int bpp, int a, int b, int c, int d, int e, int f);
void d3_AddObjectDrawData(char* object);
void d3_AllocObjectGeometry(char* geometry);
void d3_SetHardwareRendering(int on);
void d3_SetViewport(float, float, float, float, int, int, int, unsigned int, unsigned int);
void d3_ResetRenderGeometryScratch(void);

extern char d3_SceneRootSentinel[];
extern char d3_AnimListSentinel[];
extern char d3_ModelListSentinel[];
extern char d3_ModelListTailSentinel[];
extern int d3_ObjectBasePathDir;
/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
 * destination boundary, then dwords, then the tail. Inputs: edi destination,
 * esi source, ebx byte count. Clobbers ebx, ecx, esi and edi; the compiler
 * saves the ebx, esi and edi it sees used. Asm because the original likely
 * used an inline asm copy macro, and no MSVC 6 memcpy spelling emits this
 * sequence (docs/handwritten-asm.md). */
/* ADDRESS: GOLD 0x0043bc20 */
/* ADDRESS: GOLDDE 0x0043bc20 */
char d3_Init(D3_GOLD_INIT_CONFIG* cfg_local, int a2, int a3)
{
	unsigned char* p;
	int row;
	int i;
	int pass;
	unsigned char a;
	unsigned char b;
	unsigned char t;

	d3_EditorModeEnabled = d3_HardwareAvailable = 0;
	{
		int len;

		len = 0x60;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) &d3_InitConfig;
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
			mov edi, offset d3_InitConfig    ; edi = destination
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
	if (d3_InitConfig.x + d3_InitConfig.cw > d3_InitConfig.w) {
		d3_InitConfig.x = d3_InitConfig.w - d3_InitConfig.cw;
	}
	if (d3_InitConfig.y + d3_InitConfig.ch > d3_InitConfig.h) {
		d3_InitConfig.y = d3_InitConfig.h - d3_InitConfig.ch;
	}
	if ((d3_InitConfig.mode == 0 || d3_InitConfig.mode == 2 || d3_InitConfig.mode == 4) && d3_InitConfig.useD3D != 0) {
		d3_InitConfig.useD3D = 0;
	}
	if (d3_InitConfig.mode != 0) {
		if (!dd_SelectDirectDrawDriver(d3_InitConfig.mode, d3_InitConfig.driver, a2, a3)) {
			return 0;
		}
		if (!(!d3_InitConfig.useD3D)) {
			d3_HardwareAvailable = d3d_SelectRenderDevice(d3_InitConfig.driver, a2, a3);
		}
		else {
			d3_HardwareAvailable = 0;
		}
	}
	if (!dd_InitDisplayMode(
			d3_InitConfig.w,
			d3_InitConfig.h,
			d3_InitConfig.driver,
			d3_InitConfig.mode,
			a2,
			a3,
			d3_InitConfig.b14
		)) {
		return 0;
	}
	for (p = (unsigned char*) ((char*) d3_ClipVertices + 0x4c); (int) p < ((int) &d3_ClipVertices + 0x284c);
		 p += 0x50) {
		*p &= 0x7f;
	}
	d3_DefaultEffectMaterial = 6;
	*(char*) ((char*) &d3_DefaultEffectMaterial + 0x4) = 0;
	*(char*) ((char*) &d3_DefaultEffectMaterial + 0x5) = 0;
	dd_SetSoftwareClipRect(
		(int) d3_InitConfig.cw,
		(int) d3_InitConfig.ch,
		(int) (d3_InitConfig.cw + d3_InitConfig.x - 1.0f),
		(int) (d3_InitConfig.ch + d3_InitConfig.y - 1.0f)
	);
	*(void**) d3_SoftwareRasterizers = (void*) d2_NoOp;
	*(void**) ((char*) d3_SoftwareRasterizers + 0x4) = (void*) d2_NoOp;
	*(void**) ((char*) d3_SoftwareRasterizers + 0xc) = (void*) d2_NoOp;
	*(void**) ((char*) d3_SoftwareRasterizers + 0x8) = (void*) d2_NoOp;
	*(void**) ((char*) d3_SoftwareRasterizers + 0x10) = (void*) d2_NoOp;
	*(void**) ((char*) d3_SoftwareRasterizers + 0x14) = (void*) d2_NoOp;
	d3_PolyList1 = m_alloc(d3_InitConfig.polyCount * 8, "d3:PolyList1");
	d3_PolyList2 = m_alloc(d3_InitConfig.polyCount * 8, "d3:PolyList2");
	*(void**) &g_fc2dc8 = d3_PolyList1;
	g_fc2dcc = 0;
	*(unsigned char*) ((char*) d3_SceneRootSentinel + 0x213) |= 8;
	*(unsigned char*) ((char*) &d3_SceneObjectHeadSentinel + 0x213) |= 8;
	d3_InitSceneObject((char*) &d3_SceneObjectHeadSentinel);
	d3_InitSceneObject((char*) d3_SceneRootSentinel);
	*(int*) ((char*) &d3_SceneObjectHeadSentinel + 0x1f0) = (int) d3_SceneRootSentinel;
	*(int*) ((char*) d3_SceneRootSentinel + 0x1f4) = ((int) &d3_SceneObjectHeadSentinel);
	*(int*) &d3_ActiveCamera = 0;
	*(int*) &d3_ModelListHead = (int) d3_ModelListSentinel;
	*(int*) ((char*) d3_ModelListSentinel + 0x1fc) = 0;
	*(int*) (d3_ModelListTailSentinel + 0x200) = 0;
	*(int*) ((char*) d3_ModelListSentinel + 0x200) = (int) d3_ModelListTailSentinel;
	*(int*) ((char*) d3_AnimListSentinel + 0x160) = 0;
	*(int*) ((int) &d3_AnimListTailSentinel + 0x164) = 0;
	*(int*) &d3_AnimListHead = (int) d3_AnimListSentinel;
	*(int*) &d3_AnimListTail = ((int) d3_AnimListTailSentinel);
	d3_ObjectBasePathDir = 0;
	d3_InitSineTable(0x200, 1);
	d3_CurrentTick = 0;
	d3_InitConfig.f20 = 0;
	d3_InitTextureStorage(d3_InitConfig.texA, 0, d3_InitConfig.texB, 0x40);
	if (d3_HardwareAvailable) {
		d3_HardwareAvailable =
			d3d_CreateRenderDevice(8, d3_InitConfig.f2c, dd_RedBits + dd_GreenBits + dd_BlueBits, d3_InitConfig.f28);
		if (d3_HardwareAvailable) {
			d3d_ApplyRenderOptions((D3D_RENDER_OPTIONS*) &d3_DefaultRenderStateFlags);
			d3_SetZEnable(1);
			d3_SceneBackgroundColor = 0;
			d3_TextureMipSkip = d3_InitConfig.b3c;
		}
	}
	d3_InitFloorTileRenderer(0x400, 0x40 >> d3_InitConfig.tileShift, d3_InitConfig.b38, d3_InitConfig.b30);
	d3_InitShadowSystem(d3_InitConfig.shadowBpp, 0x80, 0x40, 0x20, 0, 0x40, 0x20);
	InitColorTable();
	GOLD_SHADOW_OBJECT = d3_SpawnObject(4, "shadow_fake");
	*(int*) (GOLD_SHADOW_OBJECT + 0x214) = 3;
	*(unsigned char*) (GOLD_SHADOW_OBJECT + 0x211) |= 0x20;
	d3_AddObjectDrawData(GOLD_SHADOW_OBJECT);
	*(unsigned char*) (*(char**) (GOLD_SHADOW_OBJECT + 0x1ec) + 0x96c) = 1;
	*(char**) (GOLD_SHADOW_OBJECT + 0x1cc) = *(char**) (GOLD_SHADOW_OBJECT + 0x1ec) + 0xf4;
	*(int*) (*(char**) (GOLD_SHADOW_OBJECT + 0x1cc) + 0x10) = 0;
	*(int*) (*(char**) (GOLD_SHADOW_OBJECT + 0x1cc) + 8) = (d3s_ShadowCellCount >> 4) * 25;
	*(int*) (*(char**) (GOLD_SHADOW_OBJECT + 0x1cc) + 0xc) = *(int*) &d3s_ShadowCellCount * 2;
	d3_AllocObjectGeometry(*(char**) (GOLD_SHADOW_OBJECT + 0x1cc));
	*(int*) (*(char**) (GOLD_SHADOW_OBJECT + 0x1cc) + 8) = 0;
	*(int*) (*(char**) (GOLD_SHADOW_OBJECT + 0x1cc) + 0xc) = 0;
	d3_SetHardwareRendering(*(int*) &d3_HardwareAvailable & 0xff);
	d3_Initialized = 1;
	d3_SetViewport(
		d3_InitConfig.x,
		d3_InitConfig.y,
		d3_InitConfig.cw,
		d3_InitConfig.ch,
		d3_InitConfig.f54,
		d3_InitConfig.f58,
		d3_InitConfig.f5c,
		d3_InitConfig.w,
		d3_InitConfig.h
	);
	d3_CurrentContextIndex = 0;
	d3_ViewportHalfFovX = atan2(d3_ViewportHalfWidth, d3_ProjectionDist);
	d3_ViewportHalfFovY = atan2(d3_ViewportHalfHeight, d3_ProjectionScaleY);
	{
		int len;

		len = 0xf800;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) d3_Universes;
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
			mov edi, offset d3_Universes    ; edi = destination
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
	for (row = 0; row < 0x100; row++) {
		for (i = 0; i < 0x100; i++) {
			d3_FloorNoise[row][i] = (rand() << 8) / 0x7fff;
		}
	}
	for (pass = 15; pass != 0; pass--) {
		for (row = 0; row < 0x100; row++) {
			for (i = 0; i < 0x100; i++) {
				a = (rand() << 8) / 0x7fff;
				b = (rand() << 8) / 0x7fff;
				t = d3_FloorNoise[a][b];
				d3_FloorNoise[a][b] = d3_FloorNoise[row][i];
				d3_FloorNoise[row][i] = t;
			}
		}
	}
	d3_ResetRenderGeometryScratch();
	return 1;
}
#else
#include "Develop/Units/m_alloc/m_alloc.h"
double atan2(double, double);
#pragma intrinsic(atan2)

typedef struct {
	unsigned int w;
	unsigned int h;
	char pad8[0x18 - 8];
	int a18;
	int a1c;
	char pad20[0x28 - 0x20];
	unsigned char b28;
	char pad29[0x30 - 0x29];
	unsigned char b30;
	char pad31[3];
	unsigned char b34;
	char pad35[3];
	int bpp;
	float x;
	float y;
	float cw;
	float ch;
	int f4c;
	int f50;
	int f54;
} D3_INIT_CONFIG;
/* SIZE 0x58 */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_object.h"
extern D3_INIT_CONFIG d3_InitConfig;
extern char g_1042fc4;
extern char g_1042fc5;
extern unsigned char g_1043277;
extern int g_1042ef8;
extern int g_1042c3c;
extern char* d3_ModelListTail;
extern char g_1042a40[];
extern int g_1052ba0;
extern int g_1042324;
extern char g_10421c0[];
extern char d3_Universes[];

#if !defined(REBREW_GOLD)
void d3_SetFogEnabled(char on);
void d3_SetViewport(float, float, float, float, int, int, int, unsigned int, unsigned int);

/* ADDRESS: GOLDTL 0x00439020 */
/* ADDRESS: GOLDDETL 0x00432100 */
char d3_Init(D3_INIT_CONFIG* cfg)
{
	unsigned int n;

	d3_EditorModeEnabled = 0;
	{
		int len;

		len = 0x58;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (&d3_InitConfig);
			const char* copy_src_ = (const char*) (cfg);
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
			mov edi, offset d3_InitConfig ; edi = destination
			mov esi, cfg                  ; esi = source
			mov ebx, len                  ; ebx = byte count
			lea ecx, [edi+edi*2]          ; ecx = 3 * destination
			and ecx, 3                    ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                  ; bytes left after the head
			jle short L1                  ; too short for the aligned path: do it all bytewise
			rep movsb                     ; copy one byte at a time
			mov ecx, ebx                  ; ecx = bytes after the head
			and ebx, 3                    ; ebx = tail bytes
			shr ecx, 2                    ; ecx = whole dwords
			rep movsd                     ; copy four bytes at a time
		L1:
			add ecx, ebx                  ; ecx = remaining bytes
			rep movsb                     ; copy one byte at a time
		}
		/* clang-format on */
#endif
	}
	if (d3_InitConfig.x + d3_InitConfig.cw > d3_InitConfig.w) {
		d3_InitConfig.x = d3_InitConfig.w - d3_InitConfig.cw;
	}
	if (d3_InitConfig.y + d3_InitConfig.ch > d3_InitConfig.h) {
		d3_InitConfig.y = d3_InitConfig.h - d3_InitConfig.ch;
	}
	g_1042fc4 = 0;
	g_1042fc5 = 0;
	d3_RenderedFaceCount = 0;
	d3_DefaultEffectMaterial = 6;
	d3_SceneObjectTailSentinelFlags |= 2;
	g_1043277 |= 2;
	d3_InitSceneObject((&d3_SceneObjectHeadSentinel));
	d3_InitSceneObject(d3_SceneObjectSentinel);
	n = d3d_CapsMaxActiveLights;
	d3_ObjectListHead = d3_SceneObjectSentinel;
	d3_SceneRootSentinelTail = (&d3_SceneObjectHeadSentinel);
	d3_ActiveCamera = 0;
	d3_ModelListHead = d3_ModelListSentinel;
	g_1042ef8 = 0;
	g_1042c3c = 0;
	d3_ModelListTail = g_1042a40;
	g_1052ba0 = 0;
	g_1042324 = 0;
	d3_AnimListHead = d3_AnimListSentinel;
	d3_AnimListTail = g_10421c0;
	d3_ObjectBasePathDir = 0;
	if (n > 8) {
		n = 8;
	}
	d3_InitLightBuffers(0x200, n);
	d3_CurrentTick = 0;
	d3_InitTextures(d3_InitConfig.a18, d3_InitConfig.a1c);
	d3_ResetRenderStates(&d3_DefaultRenderStateFlags);
	d3_SetFogEnabled(1);
	d3_FogColor = 0;
	d3_TextureMipSkip = d3_InitConfig.b34;
	d3_SetFloorRenderFlags(d3_InitConfig.b30, d3_InitConfig.b28);
	d3_SelectShadowTextureFormat(d3_InitConfig.bpp, 0x80, 0x100, 0x20, 0, 1, 0x20);
	InitColorTable();
	d3_Initialized = 1;
	d3_SetViewport(
		d3_InitConfig.x,
		d3_InitConfig.y,
		d3_InitConfig.cw,
		d3_InitConfig.ch,
		d3_InitConfig.f4c,
		d3_InitConfig.f50,
		d3_InitConfig.f54,
		d3_InitConfig.w,
		d3_InitConfig.h
	);
	d3_CurrentContextIndex = 0;
	d3_ViewportHalfFovX = atan2(d3_ViewportHalfWidth, d3_ProjectionDist);
	d3_ViewportHalfFovY = atan2(d3_ViewportHalfHeight, d3_ProjectionScaleY);
	{
		int len;

		len = 0xf700;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (&d3_Universes);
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
			mov edi, offset d3_Universes ; edi = destination
			mov ebx, len                 ; ebx = byte count
			xor eax, eax                 ; fill value 0
			lea ecx, [edi+edi*2]         ; ecx = 3 * destination
			and ecx, 3                   ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                 ; bytes left after the head
			jle short L2                 ; too short for the aligned path: do it all bytewise
			rep stosb                    ; fill one byte at a time
			mov ecx, ebx                 ; ecx = bytes after the head
			and ebx, 3                   ; ebx = tail bytes
			shr ecx, 2                   ; ecx = whole dwords
			rep stosd                    ; fill four bytes at a time
		L2:
			add ecx, ebx                 ; ecx = remaining bytes
			rep stosb                    ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d3_InitRenderVertexBuffer();
	return 1;
}
#endif
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_1042a08[2204];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_1042a30[16];
unsigned char _dpad_1042a44[500];
unsigned char _dpad_1042c40[164];
unsigned char _dpad_1042cec[20];
unsigned char _dpad_1042d04[500];
unsigned char _dpad_1042f00[164];
unsigned char _dpad_1042fa8[24];
unsigned char _dpad_1043028[8];
unsigned char _dpad_1043034[12];
unsigned char _dpad_1043044[28];
unsigned char _dpad_1043064[496];
unsigned char _dpad_1043258[31];
unsigned char _dpad_104327b[13];
#endif
#endif
