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

extern D3_INIT_CONFIG d3_InitConfig;
extern char d3_EditorModeEnabled;
extern char g_1042fc4;
extern char g_1042fc5;
extern unsigned char d3_SceneObjectTailSentinelFlags;
extern unsigned char g_1043277;
extern int d3_DefaultEffectMaterial;
extern char d3_SceneObjectHeadSentinel;
extern unsigned int d3d_CapsMaxActiveLights;
#include "Develop/Units/d3/d3_camera.h"
extern int g_1042ef8;
extern int g_1042c3c;
extern char* d3_ModelListTail;
extern char g_1042a40[];
extern int g_1052ba0;
extern int g_1042324;
extern char* d3_AnimListTail;
extern char g_10421c0[];
extern int d3_DefaultRenderStateFlags;
extern unsigned char d3_TextureMipSkip;
extern char d3_Initialized;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
extern float d3_ViewportHalfWidth;
extern float d3_ViewportHalfFovX;
extern float d3_ViewportHalfHeight;
extern float d3_ViewportHalfFovY;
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
