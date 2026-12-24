#ifdef REBREW_GOLD
/* clang-format off */
#include <string.h>
#include "Develop/Units/d3/d3_d3d.h"
extern char d3_SceneRenderListTailSentinel[];
/* clang-format on */
extern char d3_Universes[];
extern int d3_CurrentContextIndex;
extern char d3_SceneRootSentinel[];
extern char* d3_SceneRootSentinelTail;
extern char* d3_SceneRenderListHead;
extern int g_fb9598;
extern int d3_CurrentFloor;
extern int d3_ActiveScene;
extern int d3_SceneRenderLock;
void m_FreeTracked(void*);
void d3_InitializeSceneLevel(char*);
void d3_SetNodePosition(char*, float*);
void d3_SetObjectRotation(char*, float*);
void d3_SetActiveCamera(char*);
void d3sm_Destroy(void*);
void d3sm_Rebuild(void*, int);
void* d3sm_CreateMap(int, int, int);
void d3_ClearAuxSlotState(char*);
void d3_TraverseSceneObjects(char*, int, int, void*);
void d3_SetFog(int, int, int);
#define I32(p) (*(int*) (p))
#define U32(p) (*(unsigned int*) (p))
#define U8(p) (*(unsigned char*) (p))
#define F32(p) (*(float*) (p))

extern char d3_MegaCamera[];
extern char d3_SceneAmbientColor[];
extern char d3_ActiveSky[];
extern char d3_UniverseStateFlags[];
extern char d3_DebugSelectedNode[];
extern char d3_SceneContextSwitched[];
extern char d3_SceneFogStart[];
extern char d3_SceneFogEnd[];
extern char d3_ShadowSupermapDepth[];
extern char d3_ActiveCamera[];
extern unsigned char d3_CurrentLightingPreset[672];
extern unsigned char d3_ActiveFogPalette[72];
extern int g_fb9900;
extern int g_fb9904;
extern int g_fb9908;
extern int g_fc52f0;
extern int g_633b1c;
extern int g_633b20;
extern int g_633b24;
extern int g_6334a0;
int g_5fb5c0 = 4;
int g_5fb5c4 = 15;
extern float g_5fcc74;
extern unsigned char g_633450;
extern int g_633df8;
extern int g_fc2de0;
extern int g_fc2dc8;
extern int g_fc2dcc;
extern int g_633414;
extern unsigned int g_6339dc;
/* ADDRESS: GOLD 0x004478e0 */
/* ADDRESS: GOLDDE 0x004478e0 */
char d3_SelectSceneContext(int index, char force)
{
	char* camera;

	if (index >= 0x40) {
		return 0;
	}
	if (index != d3_CurrentContextIndex) {
		if (!force && g_fb9900 != 0 && g_fb9908 != 0) {
			m_FreeTracked((void*) g_fb9908);
			g_fb9908 = 0;
			g_fb9900 = 0;
			g_fb9904 = 0;
		}
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x80) = g_fc52f0;
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x84) = (int) d3_SceneRootSentinelTail;
		if (I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x80) == (int) d3_SceneRootSentinel &&
			I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x84) == (int) d3_SceneRootSentinel) {
			I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x84) = 0;
			I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x80) = 0;
		}
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa4) = (int) d3_SceneRenderListHead;
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa8) = g_fb9598;
		if (I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa4) == ((int) d3_SceneRenderListTailSentinel) &&
			I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa8) == ((int) d3_SceneRenderListTailSentinel)) {
			I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa8) = 0;
			I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa4) = 0;
		}
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xac) = d3_CurrentFloor;
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xb8) = I32(d3_ActiveSky);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x3d8) = I32(d3_UniverseStateFlags);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xbc) = I32(d3_SceneAmbientColor);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xc0) = I32(d3_SceneAmbientColor + 4);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xc4) = I32(d3_SceneAmbientColor + 8);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xc8) = g_633b1c;
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xcc) = g_633b20;
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xd0) = g_633b24;
		{
			int copyBytes = 0x2a0;
			char* copyPtr = d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x128;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (copyPtr);
				const char* copy_src_ = (const char*) (d3_CurrentLightingPreset);
				int copy_len_ = (int) (copyBytes);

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
            mov edi, copyPtr      ; edi = destination
            mov esi, offset d3_CurrentLightingPreset ; esi = source
            mov ebx, copyBytes    ; ebx = byte count
            lea ecx, [edi+edi*2]  ; ecx = 3 * destination
            and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
            sub ebx, ecx          ; bytes left after the head
            jle short copy_tail_0 ; too short for the aligned path: do it all bytewise
            rep movsb             ; copy one byte at a time
            mov ecx, ebx          ; ecx = bytes after the head
            and ebx, 3            ; ebx = tail bytes
            shr ecx, 2            ; ecx = whole dwords
            rep movsd             ; copy four bytes at a time
        copy_tail_0:
            add ecx, ebx          ; ecx = remaining bytes
            rep movsb             ; copy one byte at a time
        }
		/* clang-format on */
#endif
		}
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xd4) = g_6334a0;
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xd8) = I32(d3_SceneFogStart);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xdc) = I32(d3_SceneFogEnd);
		{
			char* copyPtr = d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xe0;
			int copyBytes = 0x48;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (copyPtr);
				const char* copy_src_ = (const char*) (d3_ActiveFogPalette);
				int copy_len_ = (int) (copyBytes);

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
            mov edi, copyPtr      ; edi = destination
            mov esi, offset d3_ActiveFogPalette ; esi = source
            mov ebx, copyBytes    ; ebx = byte count
            lea ecx, [edi+edi*2]  ; ecx = 3 * destination
            and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
            sub ebx, ecx          ; bytes left after the head
            jle short copy_tail_1 ; too short for the aligned path: do it all bytewise
            rep movsb             ; copy one byte at a time
            mov ecx, ebx          ; ecx = bytes after the head
            and ebx, 3            ; ebx = tail bytes
            shr ecx, 2            ; ecx = whole dwords
            rep movsd             ; copy four bytes at a time
        copy_tail_1:
            add ecx, ebx          ; ecx = remaining bytes
            rep movsb             ; copy one byte at a time
        }
		/* clang-format on */
#endif
		}
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x3cc) = g_5fb5c0;
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x3d0) = g_5fb5c4;
		U8(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x3dc) = g_633450;
		camera = (char*) I32(d3_MegaCamera);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x88) = (int) camera;
		if (camera != 0) {
			I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x8c) = I32(camera + 0x4c);
			I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x90) = I32(camera + 0x50);
			I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x94) = I32(camera + 0x54);
			I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x98) = I32(camera + 0x84);
			I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x9c) = I32(camera + 0x88);
			I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa0) = I32(camera + 0x8c);
		}
		if (I32(d3_Universes + index * 0x3e0 + 0x80) == 0) {
			d3_InitializeSceneLevel(d3_Universes + index * 0x3e0);
		}
		g_fc52f0 = I32(d3_Universes + index * 0x3e0 + 0x80);
		d3_SceneRootSentinelTail = (char*) I32(d3_Universes + index * 0x3e0 + 0x84);
		d3_SceneRenderListHead = (char*) I32(d3_Universes + index * 0x3e0 + 0xa4);
		g_fb9598 = I32(d3_Universes + index * 0x3e0 + 0xa8);
		d3_CurrentFloor = I32(d3_Universes + index * 0x3e0 + 0xac);
		I32(d3_ActiveSky) = I32(d3_Universes + index * 0x3e0 + 0xb8);
		g_5fb5c0 = I32(d3_Universes + index * 0x3e0 + 0x3cc);
		g_5fb5c4 = I32(d3_Universes + index * 0x3e0 + 0x3d0);
		I32(d3_UniverseStateFlags) = I32(d3_Universes + index * 0x3e0 + 0x3d8);
		I32(d3_SceneAmbientColor) = I32(d3_Universes + index * 0x3e0 + 0xbc);
		I32(d3_SceneAmbientColor + 4) = I32(d3_Universes + index * 0x3e0 + 0xc0);
		I32(d3_SceneAmbientColor + 8) = I32(d3_Universes + index * 0x3e0 + 0xc4);
		g_633b1c = I32(d3_Universes + index * 0x3e0 + 0xc8);
		I32(d3_ActiveCamera) = 0;
		g_633b20 = I32(d3_Universes + index * 0x3e0 + 0xcc);
		g_633b24 = I32(d3_Universes + index * 0x3e0 + 0xd0);
		g_5fcc74 = F32(d3_SceneAmbientColor) * 0.3f + F32(d3_SceneAmbientColor + 4) * 0.59f +
				   F32(d3_SceneAmbientColor + 8) * 0.11f;
		{
			int copyBytes = 0x48;
			char* copyPtr = d3_Universes + index * 0x3e0 + 0xe0;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (d3_ActiveFogPalette);
				const char* copy_src_ = (const char*) (copyPtr);
				int copy_len_ = (int) (copyBytes);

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
            mov edi, offset d3_ActiveFogPalette ; edi = destination
            mov esi, copyPtr      ; esi = source
            mov ebx, copyBytes    ; ebx = byte count
            lea ecx, [edi+edi*2]  ; ecx = 3 * destination
            and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
            sub ebx, ecx          ; bytes left after the head
            jle short copy_tail_2 ; too short for the aligned path: do it all bytewise
            rep movsb             ; copy one byte at a time
            mov ecx, ebx          ; ecx = bytes after the head
            and ebx, 3            ; ebx = tail bytes
            shr ecx, 2            ; ecx = whole dwords
            rep movsd             ; copy four bytes at a time
        copy_tail_2:
            add ecx, ebx          ; ecx = remaining bytes
            rep movsb             ; copy one byte at a time
        }
		/* clang-format on */
#endif
		}
		{
			char* copyPtr = d3_Universes + index * 0x3e0 + 0x128;
			int copyBytes = 0x2a0;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (d3_CurrentLightingPreset);
				const char* copy_src_ = (const char*) (copyPtr);
				int copy_len_ = (int) (copyBytes);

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
            mov edi, offset d3_CurrentLightingPreset ; edi = destination
            mov esi, copyPtr      ; esi = source
            mov ebx, copyBytes    ; ebx = byte count
            lea ecx, [edi+edi*2]  ; ecx = 3 * destination
            and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
            sub ebx, ecx          ; bytes left after the head
            jle short copy_tail_3 ; too short for the aligned path: do it all bytewise
            rep movsb             ; copy one byte at a time
            mov ecx, ebx          ; ecx = bytes after the head
            and ebx, 3            ; ebx = tail bytes
            shr ecx, 2            ; ecx = whole dwords
            rep movsd             ; copy four bytes at a time
        copy_tail_3:
            add ecx, ebx          ; ecx = remaining bytes
            rep movsb             ; copy one byte at a time
        }
		/* clang-format on */
#endif
		}
		d3_CurrentContextIndex = index;
		d3_ActiveScene = (int) (d3_Universes + index * 0x3e0);
		if (I32(d3_DebugSelectedNode) == I32(d3_MegaCamera)) {
			I32(d3_DebugSelectedNode) = I32(d3_Universes + index * 0x3e0 + 0x88);
		}
		I32(d3_MegaCamera) = I32(d3_Universes + index * 0x3e0 + 0x88);
		if (I32(d3_MegaCamera) != 0) {
			d3_SetNodePosition((char*) I32(d3_MegaCamera), (float*) (d3_Universes + index * 0x3e0 + 0x8c));
			d3_SetObjectRotation((char*) I32(d3_MegaCamera), (float*) (d3_Universes + index * 0x3e0 + 0x98));
			d3_SetActiveCamera((char*) I32(d3_MegaCamera));
		}
		if (force) {
			goto done;
		}
		if (d3_CurrentFloor == 0) {
			if (g_633df8 != 0) {
				d3sm_Rebuild((void*) g_633df8, 0);
			}
			else {
				g_633df8 = (int) d3sm_CreateMap(0, -I32(d3_ShadowSupermapDepth), 1);
				d3_TraverseSceneObjects((char*) d3_ActiveScene, 0, 0xc0, (void*) d3_ClearAuxSlotState);
			}
		}
		else if (g_633df8 != 0) {
			d3sm_Destroy((void*) g_633df8);
			g_633df8 = 0;
		}
		g_fc2dc8 = g_fc2de0;
		g_fc2dcc = 0;
		d3_SetFog(
			I32(d3_Universes + index * 0x3e0 + 0xd8),
			I32(d3_Universes + index * 0x3e0 + 0xdc),
			I32(d3_Universes + index * 0x3e0 + 0xd4)
		);
	}
	else if (force) {
		goto done;
	}
	U8(d3_SceneContextSwitched) = 0;
	if (g_633450 != 0) {
		if (g_633414 != 0 && d3_SceneRenderLock <= 0) {
			if ((g_6339dc++ & 0xf) == 0) {
				d3d_LastResult = (*(int(__stdcall**)(void*))(*(char**) g_633414 + 0x2c))((void*) g_633414);
				if (d3d_LastResult != 0) {
					d3d_LogResultError(
						"D:\\develop\\Units\\d3\\d3_interface.c",
						0x2aa,
						"d3d_D3D->lpVtbl->EvictManagedTextures(d3d_D3D)"
					);
				}
			}
		}
	}
	U8(d3_SceneContextSwitched) = 1;
done:
	return 1;
}
#else
void d3_ClearAuxSlotState();
extern float d3_SceneFogStart;
extern float d3_SceneFogEnd;
extern char d3_InteriorSupermap[];
extern int d3_ShadowSupermapDepth;
extern char d3_SceneContextSwitched;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
/* clang-format on */

extern void d3_InitSceneLevel(void*);
extern void d3_SetNodePosition(int, void*);
extern void d3_SetObjectRotation(int, void*);
extern void d3_SetActiveCamera(int);
extern void d3sm_Rebuild(int, int);
extern int d3sm_CreateMap(int, int, int);
extern void d3_TraverseSceneObjects(int, int, int, int);
extern void d3sm_Destroy(int);
extern int d3_SetFog(int, int, int);

extern char d3_Universes[];
extern char d3_CurrentLightingPreset[672];
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Pal_1041d20 d3_ActiveFogPalette[6];
extern int d3_MegaCamera;
extern int d3_DebugSelectedNode;
extern int g_67a37c;
extern int g_67a380;
extern float d3_SceneLightingVec;
extern float g_6b86c8;
extern float g_6b86cc;

typedef struct {
	char pad0[0x80];
	char* f80;
	char* f84;
	int f88;
	int f8c;
	int f90;
	int f94;
	int f98;
	int f9c;
	int fa0;
	char* fa4;
	char* fa8;
	int fac;
	char padb0[8];
	int fb8;
	float fbc;
	float fc0;
	float fc4;
	float fc8;
	float fcc;
	float fd0;
	int fd4;
	int fd8;
	int fdc;
	char fe0[0x48];
	char f128[0x2a0];
	char pad3c8[4];
	int f3cc;
	int f3d0;
	char pad3d4[4];
	int f3d8;
} SceneCtx4432d0;

#define CTX_TABLE ((SceneCtx4432d0*) d3_Universes)

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x004432d0 */
/* ADDRESS: GOLDDETL 0x0043b720 */
char d3_SelectSceneContext(int contextIndex, char a1)
{
	if (contextIndex >= 0x40) {
		return 0;
	}
	if (contextIndex != d3_CurrentContextIndex) {
		CTX_TABLE[d3_CurrentContextIndex].f80 = d3_ObjectListHead;
		CTX_TABLE[d3_CurrentContextIndex].f84 = d3_SceneRootSentinelTail;
		if (CTX_TABLE[d3_CurrentContextIndex].f80 == d3_SceneObjectSentinel &&
			CTX_TABLE[d3_CurrentContextIndex].f84 == d3_SceneObjectSentinel) {
			CTX_TABLE[d3_CurrentContextIndex].f84 = 0;
			CTX_TABLE[d3_CurrentContextIndex].f80 = 0;
		}
		CTX_TABLE[d3_CurrentContextIndex].fa4 = d3_SceneRenderListHead;
		CTX_TABLE[d3_CurrentContextIndex].fa8 = d3_SceneRenderListTail;
		if (CTX_TABLE[d3_CurrentContextIndex].fa4 == d3_SceneRenderListTailSentinel &&
			CTX_TABLE[d3_CurrentContextIndex].fa8 == d3_SceneRenderListTailSentinel) {
			CTX_TABLE[d3_CurrentContextIndex].fa8 = 0;
			CTX_TABLE[d3_CurrentContextIndex].fa4 = 0;
		}
		CTX_TABLE[d3_CurrentContextIndex].fac = d3_CurrentFloor;
		CTX_TABLE[d3_CurrentContextIndex].fb8 = d3_ActiveSky;
		CTX_TABLE[d3_CurrentContextIndex].f3d8 = d3_UniverseStateFlags;
		CTX_TABLE[d3_CurrentContextIndex].fbc = d3_SceneAmbientColor.x;
		CTX_TABLE[d3_CurrentContextIndex].fc0 = d3_SceneAmbientColor.y;
		CTX_TABLE[d3_CurrentContextIndex].fc4 = d3_SceneAmbientColor.z;
		CTX_TABLE[d3_CurrentContextIndex].fc8 = d3_SceneLightingVec;
		CTX_TABLE[d3_CurrentContextIndex].fcc = g_6b86c8;
		CTX_TABLE[d3_CurrentContextIndex].fd0 = g_6b86cc;
		{
			char* cp = CTX_TABLE[d3_CurrentContextIndex].f128;
			int cn = 0x2a0;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (cp);
				const char* copy_src_ = (const char*) (&d3_CurrentLightingPreset);
				int copy_len_ = (int) (cn);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
			 * 4-byte destination boundary, then dwords, then the tail. Inputs:
			 * edi destination, esi source, ebx byte count. Clobbers ebx, ecx,
			 * esi and edi; the compiler saves the ebx, esi and edi it sees
			 * used. Asm because the original likely used an inline asm copy
			 * macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, cp                              ; edi = destination
				mov esi, offset d3_CurrentLightingPreset ; esi = source
				mov ebx, cn                              ; ebx = byte count
				lea ecx, [edi+edi*2]                     ; ecx = 3 * destination
				and ecx, 3                               ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx                             ; bytes left after the head
				jle short L58                            ; too short for the aligned path: do it all bytewise
				rep movsb                                ; copy one byte at a time
				mov ecx, ebx                             ; ecx = bytes after the head
				and ebx, 3                               ; ebx = tail bytes
				shr ecx, 2                               ; ecx = whole dwords
				rep movsd                                ; copy four bytes at a time
			L58:
				add ecx, ebx                             ; ecx = remaining bytes
				rep movsb                                ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		CTX_TABLE[d3_CurrentContextIndex].fd4 = *(int*) ((int) &d3_UniverseStateFlags + 0x4);
		CTX_TABLE[d3_CurrentContextIndex].fd8 = *(int*) &d3_SceneFogStart;
		CTX_TABLE[d3_CurrentContextIndex].fdc = *(int*) &d3_SceneFogEnd;
		{
			char* cp = CTX_TABLE[d3_CurrentContextIndex].fe0;
			int cn = 0x48;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (cp);
				const char* copy_src_ = (const char*) (&d3_ActiveFogPalette);
				int copy_len_ = (int) (cn);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
			 * 4-byte destination boundary, then dwords, then the tail. Inputs:
			 * edi destination, esi source, ebx byte count. Clobbers ebx, ecx,
			 * esi and edi; the compiler saves the ebx, esi and edi it sees
			 * used. Asm because the original likely used an inline asm copy
			 * macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, cp                         ; edi = destination
				mov esi, offset d3_ActiveFogPalette ; esi = source
				mov ebx, cn                         ; ebx = byte count
				lea ecx, [edi+edi*2]                ; ecx = 3 * destination
				and ecx, 3                          ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx                        ; bytes left after the head
				jle short L65                       ; too short for the aligned path: do it all bytewise
				rep movsb                           ; copy one byte at a time
				mov ecx, ebx                        ; ecx = bytes after the head
				and ebx, 3                          ; ebx = tail bytes
				shr ecx, 2                          ; ecx = whole dwords
				rep movsd                           ; copy four bytes at a time
			L65:
				add ecx, ebx                        ; ecx = remaining bytes
				rep movsb                           ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		CTX_TABLE[d3_CurrentContextIndex].f3cc = g_67a37c;
		CTX_TABLE[d3_CurrentContextIndex].f3d0 = g_67a380;
		CTX_TABLE[d3_CurrentContextIndex].f88 = d3_MegaCamera;
		if (d3_MegaCamera != 0) {
			CTX_TABLE[d3_CurrentContextIndex].f8c = *(int*) (d3_MegaCamera + 0x4c);
			CTX_TABLE[d3_CurrentContextIndex].f90 = *(int*) (d3_MegaCamera + 0x50);
			CTX_TABLE[d3_CurrentContextIndex].f94 = *(int*) (d3_MegaCamera + 0x54);
			CTX_TABLE[d3_CurrentContextIndex].f98 = *(int*) (d3_MegaCamera + 0x84);
			CTX_TABLE[d3_CurrentContextIndex].f9c = *(int*) (d3_MegaCamera + 0x88);
			CTX_TABLE[d3_CurrentContextIndex].fa0 = *(int*) (d3_MegaCamera + 0x8c);
		}
		if (CTX_TABLE[contextIndex].f80 == 0) {
			d3_InitSceneLevel(&CTX_TABLE[contextIndex]);
		}
		d3_ObjectListHead = CTX_TABLE[contextIndex].f80;
		d3_SceneRootSentinelTail = CTX_TABLE[contextIndex].f84;
		d3_SceneRenderListHead = CTX_TABLE[contextIndex].fa4;
		d3_SceneRenderListTail = CTX_TABLE[contextIndex].fa8;
		d3_CurrentFloor = CTX_TABLE[contextIndex].fac;
		d3_ActiveSky = CTX_TABLE[contextIndex].fb8;
		g_67a37c = CTX_TABLE[contextIndex].f3cc;
		g_67a380 = CTX_TABLE[contextIndex].f3d0;
		d3_UniverseStateFlags = CTX_TABLE[contextIndex].f3d8;
		d3_SceneAmbientColor.x = CTX_TABLE[contextIndex].fbc;
		d3_SceneAmbientColor.y = CTX_TABLE[contextIndex].fc0;
		d3_SceneAmbientColor.z = CTX_TABLE[contextIndex].fc4;
		d3_SceneLightingVec = CTX_TABLE[contextIndex].fc8;
		g_6b86c8 = CTX_TABLE[contextIndex].fcc;
		d3_ActiveCamera = 0;
		g_6b86cc = CTX_TABLE[contextIndex].fd0;
		{
			int cn = 0x48;
			char* cp = CTX_TABLE[contextIndex].fe0;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (&d3_ActiveFogPalette);
				const char* copy_src_ = (const char*) (cp);
				int copy_len_ = (int) (cn);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
			 * 4-byte destination boundary, then dwords, then the tail. Inputs:
			 * edi destination, esi source, ebx byte count. Clobbers ebx, ecx,
			 * esi and edi; the compiler saves the ebx, esi and edi it sees
			 * used. Asm because the original likely used an inline asm copy
			 * macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, offset d3_ActiveFogPalette ; edi = destination
				mov esi, cp                         ; esi = source
				mov ebx, cn                         ; ebx = byte count
				lea ecx, [edi+edi*2]                ; ecx = 3 * destination
				and ecx, 3                          ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx                        ; bytes left after the head
				jle short L105                      ; too short for the aligned path: do it all bytewise
				rep movsb                           ; copy one byte at a time
				mov ecx, ebx                        ; ecx = bytes after the head
				and ebx, 3                          ; ebx = tail bytes
				shr ecx, 2                          ; ecx = whole dwords
				rep movsd                           ; copy four bytes at a time
			L105:
				add ecx, ebx                        ; ecx = remaining bytes
				rep movsb                           ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		{
			char* cp = CTX_TABLE[contextIndex].f128;
			int cn = 0x2a0;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (&d3_CurrentLightingPreset);
				const char* copy_src_ = (const char*) (cp);
				int copy_len_ = (int) (cn);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
			 * 4-byte destination boundary, then dwords, then the tail. Inputs:
			 * edi destination, esi source, ebx byte count. Clobbers ebx, ecx,
			 * esi and edi; the compiler saves the ebx, esi and edi it sees
			 * used. Asm because the original likely used an inline asm copy
			 * macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, offset d3_CurrentLightingPreset ; edi = destination
				mov esi, cp                              ; esi = source
				mov ebx, cn                              ; ebx = byte count
				lea ecx, [edi+edi*2]                     ; ecx = 3 * destination
				and ecx, 3                               ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx                             ; bytes left after the head
				jle short L108                           ; too short for the aligned path: do it all bytewise
				rep movsb                                ; copy one byte at a time
				mov ecx, ebx                             ; ecx = bytes after the head
				and ebx, 3                               ; ebx = tail bytes
				shr ecx, 2                               ; ecx = whole dwords
				rep movsd                                ; copy four bytes at a time
			L108:
				add ecx, ebx                             ; ecx = remaining bytes
				rep movsb                                ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		d3_CurrentContextIndex = contextIndex;
		d3_ActiveScene = (int) &CTX_TABLE[contextIndex];
		if (d3_DebugSelectedNode == d3_MegaCamera) {
			d3_DebugSelectedNode = CTX_TABLE[contextIndex].f88;
		}
		d3_MegaCamera = CTX_TABLE[contextIndex].f88;
		if (d3_MegaCamera != 0) {
			d3_SetNodePosition(d3_MegaCamera, &CTX_TABLE[contextIndex].f8c);
			d3_SetObjectRotation(d3_MegaCamera, &CTX_TABLE[contextIndex].f98);
			d3_SetActiveCamera(d3_MegaCamera);
		}
		if (a1 == 0) {
			if (d3_CurrentFloor == 0) {
				if (*(int*) &d3_InteriorSupermap != 0) {
					d3sm_Rebuild(*(int*) &d3_InteriorSupermap, 0);
				}
				else {
					*(int*) &d3_InteriorSupermap = d3sm_CreateMap(0, -*&d3_ShadowSupermapDepth, 1);
					d3_TraverseSceneObjects(d3_ActiveScene, 0, 0xc0, (int) d3_ClearAuxSlotState);
				}
			}
			else if (*(int*) &d3_InteriorSupermap != 0) {
				d3sm_Destroy(*(int*) &d3_InteriorSupermap);
				*(int*) &d3_InteriorSupermap = 0;
			}
			d3_RenderedFaceCount = 0;
			d3_SetFog(CTX_TABLE[contextIndex].fd8, CTX_TABLE[contextIndex].fdc, CTX_TABLE[contextIndex].fd4);
			d3_SceneContextSwitched = 1;
		}
		return 1;
	}
	if (a1 == 0) {
		d3_SceneContextSwitched = 1;
	}
	return 1;
}
#pragma optimize("", on)
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_10432c0[172];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_10432c8[120];
#endif
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_10432c8[120];
#endif
#endif
