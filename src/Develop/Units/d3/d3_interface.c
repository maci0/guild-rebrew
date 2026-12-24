/* Scenes ("universes") as a whole: selecting, clearing and filling one of the scene contexts. */
/* clang-format off */
#include <math.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/d3/d3_d3d_device.h"
#include "Develop/Units/dd_vesa/dd_device.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

extern char d3_Universes[];
extern D3_SCENE_CONTEXT_SLOT d3_SceneContextSlots[64];
extern int d3_MegaCamera;
extern char d3_SceneRootSentinel[];
extern char d3_SceneObjectHeadSentinel;
void d3_ClearSceneState(void);
void d3_DisposeObject(void*);

#ifdef REBREW_GOLD
extern int d3_SceneRenderLock;
extern int d3_ScreenWidth;
extern int d3_ScreenHeight;
void d3_FreeObjectLightNodes(void);
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*callback)(char*, void*), void* context);
void d3_DestroyFloor(char*);
void d3_FreeSkyDome(char*);
void d3_InflateObject(char*);
void d3d_BeginScene(unsigned char fog, int color, unsigned char light);
void d3d_SetBlendAndAlphaState(char blend, char additive, unsigned int test);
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

extern int g_fb9598;
extern char d3_DebugSelectedNode[];
extern char d3_SceneContextSwitched[];
extern char d3_SceneFogStart[];
extern char d3_SceneFogEnd[];
extern char d3_ShadowSupermapDepth[];
extern unsigned char d3_CurrentLightingPreset[672];
extern unsigned char d3_ActiveFogPalette[72];
extern unsigned char g_633450;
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
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xb8) = d3_ActiveSky;
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x3d8) = d3_UniverseStateFlags;
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xbc) = I32(&d3_SceneAmbientColor.x);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xc0) = I32(&d3_SceneAmbientColor.y);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xc4) = I32(&d3_SceneAmbientColor.z);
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
		camera = (char*) d3_MegaCamera;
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
		d3_ActiveSky = I32(d3_Universes + index * 0x3e0 + 0xb8);
		g_5fb5c0 = I32(d3_Universes + index * 0x3e0 + 0x3cc);
		g_5fb5c4 = I32(d3_Universes + index * 0x3e0 + 0x3d0);
		d3_UniverseStateFlags = I32(d3_Universes + index * 0x3e0 + 0x3d8);
		I32(&d3_SceneAmbientColor.x) = I32(d3_Universes + index * 0x3e0 + 0xbc);
		I32(&d3_SceneAmbientColor.y) = I32(d3_Universes + index * 0x3e0 + 0xc0);
		I32(&d3_SceneAmbientColor.z) = I32(d3_Universes + index * 0x3e0 + 0xc4);
		g_633b1c = I32(d3_Universes + index * 0x3e0 + 0xc8);
		d3_ActiveCamera = 0;
		g_633b20 = I32(d3_Universes + index * 0x3e0 + 0xcc);
		g_633b24 = I32(d3_Universes + index * 0x3e0 + 0xd0);
		g_5fcc74 = d3_SceneAmbientColor.x * 0.3f + d3_SceneAmbientColor.y * 0.59f + d3_SceneAmbientColor.z * 0.11f;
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
		if (I32(d3_DebugSelectedNode) == d3_MegaCamera) {
			I32(d3_DebugSelectedNode) = I32(d3_Universes + index * 0x3e0 + 0x88);
		}
		d3_MegaCamera = I32(d3_Universes + index * 0x3e0 + 0x88);
		if (d3_MegaCamera != 0) {
			d3_SetNodePosition((char*) d3_MegaCamera, (float*) (d3_Universes + index * 0x3e0 + 0x8c));
			d3_SetObjectRotation((char*) d3_MegaCamera, (float*) (d3_Universes + index * 0x3e0 + 0x98));
			d3_SetActiveCamera((char*) d3_MegaCamera);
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
extern float d3_SceneFogStart;
extern float d3_SceneFogEnd;
extern char d3_InteriorSupermap[];
extern int d3_ShadowSupermapDepth;
extern char d3_SceneContextSwitched;
extern char d3_CurrentLightingPreset[672];
extern Pal_1041d20 d3_ActiveFogPalette[6];
extern int d3_DebugSelectedNode;
extern int g_67a37c;
extern int g_67a380;
extern float d3_SceneLightingVec;
extern float g_6b86c8;
extern float g_6b86cc;
void d3_ReleaseRenderDeviceContext(int);
void d3_FreeSkyDome(int);
void d3_ClearAuxSlotState();
void d3_InitSceneLevel(void*);
void d3_SetNodePosition(int, void*);
void d3_SetObjectRotation(int, void*);
void d3_SetActiveCamera(int);
void d3sm_Rebuild(int, int);
void d3_TraverseSceneObjects(int, int, int, int);
void d3sm_Destroy(int);
int d3_SetFog(int, int, int);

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
					*(int*) &d3_InteriorSupermap = (int) d3sm_CreateMap(0, -*&d3_ShadowSupermapDepth, 1);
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
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_10432c8[120];
#endif

/* SIZE 0x3dc */
typedef struct {
	int used;
	char p4[0x344];
	int res;
#if defined(REBREW_GOLD)
	char p34c[0x94];
#else
	char p34c[0x90];
#endif
} Slot;

#if defined(REBREW_GOLD)
#define d3_ReleaseRenderDeviceContext(value) d3_DestroyFloor((char*) (value))
#define d3_FreeSkyDome(value) d3_FreeSkyDome((char*) (value))
#endif

/* ADDRESS: GOLD 0x00447e60 */
/* ADDRESS: GOLDTL 0x004437a0 */
/* ADDRESS: GOLDDETL 0x0043bbf0 */
/* ADDRESS: GOLDDE 0x00447e60 */
char d3_DisposeSceneContext(int idx)
{
	int prev;
	char ok;

	ok = 0;
	if (idx >= 0 && idx < 0x40) {
		if (idx != d3_CurrentContextIndex) {
			if (((Slot*) d3_SceneContextSlots)[idx].used != 0) {
				prev = d3_CurrentContextIndex;
				d3_SelectSceneContext(idx, 1);
				while (((void*) d3_ObjectListHead) != &(*d3_SceneObjectSentinel)) {
					d3_DisposeObject((d3_ObjectListHead));
				}
				while (((void*) d3_SceneRenderListHead) != &(*d3_SceneRenderListTailSentinel)) {
					d3_FreeMeshObject(d3_SceneRenderListHead);
				}
				if (d3_CurrentFloor != 0) {
					d3_ReleaseRenderDeviceContext(d3_CurrentFloor);
					d3_CurrentFloor = 0;
				}
				if (d3_ActiveSky != 0) {
					d3_FreeSkyDome(d3_ActiveSky);
					d3_ActiveSky = 0;
				}
				if (((Slot*) d3_SceneContextSlots)[idx].res != 0) {
					m_FreeTracked((void*) ((Slot*) d3_SceneContextSlots)[idx].res);
					((Slot*) d3_SceneContextSlots)[idx].res = 0;
				}
				d3_UniverseStateFlags = 0;
				d3_MegaCamera = 0;
				if (prev != d3_CurrentContextIndex) {
					d3_SelectSceneContext(prev, 1);
				}
			}
		}
		else {
			d3_ClearSceneState();
		}
		ok = 1;
	}
	return ok;
}

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x00447f70 */
/* ADDRESS: GOLDDE 0x00447f70 */
unsigned char d3_RefreshObjectEffects(int obj, int* pair)
{
	int p;
	int n;

	d3_VisitSceneObjects((char*) *pair, 0, 7, (char (*)(char*, void*)) d3_FreeObjectLightNodes, (void*) obj);
	*(int*) (obj + 0x208) = pair[1];
	p = *(int*) (*pair + 0xa4);
	while (p != ((int) d3_SceneRenderListTailSentinel)) {
		n = *(int*) (p + 0x314);
		if (*(int*) (p + 0x2e0) == obj) {
			d3_FreeMeshObject((char*) p);
		}
		p = n;
	}
	return 1;
}
#else
/* ADDRESS: GOLDTL 0x004438b0 */
/* ADDRESS: GOLDDETL 0x0043bd00 */
char d3_TransferObjectSceneCallback(char* node, char** moveCtx)
{
	char* p;
	char* n;

	*(int*) (node + 0x20c) = (int) moveCtx[1];
	p = *(char**) (moveCtx[0] + 0xa4);
	while (p != d3_SceneRenderListTailSentinel) {
		n = *(char**) (p + 0x314);
		if (*(char**) (p + 0x2e4) == node) {
			d3_FreeMeshObject(p);
		}
		p = n;
	}
	return 1;
}
#endif

typedef struct D3_SCENE_OBJ {
#if defined(REBREW_GOLD)
	char pad000[0x1f0];
#else
	char pad000[0x1f4];
#endif
	struct D3_SCENE_OBJ* next;
	struct D3_SCENE_OBJ* prev;
	struct D3_SCENE_CTX* scene;
} D3_SCENE_OBJ;
/* SIZE 0x200 */

typedef struct D3_SCENE_CTX {
	char pad00[0x80];
	D3_SCENE_OBJ* head;
	D3_SCENE_OBJ* tail;
	char pad88[0xa4 - 0x88];
	void* fa4;
	void* fa8;
} D3_SCENE_CTX;
/* SIZE 0xac */

typedef struct {
	D3_SCENE_CTX* from;
	D3_SCENE_CTX* to;
} D3_SCENE_MOVE_CTX;
/* SIZE 0x8 */

#if defined(REBREW_GOLD)
#define d3_ObjectListHead (*(int*) ((char*) &d3_SceneObjectHeadSentinel + 0x1f0))
#define d3_SceneRootSentinelTail (*(int*) &d3_SceneRootSentinelTail)
#define d3_SceneRenderListTail (*(int*) ((char*) d3_SceneRenderListTailSentinel + 0x318))
#define d3_SceneObjectSentinel d3_SceneRootSentinel
#define d3_VisitSceneObjects(s, o, mask, fn, ctx)                                                                      \
	d3_VisitSceneObjects((char*) (s), (char*) (o), (mask), (char (*)(char*, void*))(fn), (ctx))
#define d3_TransferObjectSceneCallback d3_RefreshObjectEffects
#define d3_InitSceneLevel(ctx) d3_InitializeSceneLevel((char*) (ctx))
#else
void d3_VisitSceneObjects(D3_SCENE_CTX* scene, D3_SCENE_OBJ* node, int mask, void* callback, void* ctx);
#endif

/* ADDRESS: GOLD 0x00447fd0 */
/* ADDRESS: GOLDTL 0x00443900 */
/* ADDRESS: GOLDDETL 0x0043bd50 */
/* ADDRESS: GOLDDE 0x00447fd0 */
char d3_MoveObjectToScene(D3_SCENE_OBJ* o, D3_SCENE_CTX* from, D3_SCENE_CTX* to)
{
	D3_SCENE_OBJ* p;
	D3_SCENE_MOVE_CTX ctx;

	if (o == 0 || from == 0 || to == 0 || o->scene != 0) {
		return 0;
	}
	if (from == to) {
		return 1;
	}
	if (from == ((D3_SCENE_CTX*) d3_ActiveScene)) {
		from->head = (*(D3_SCENE_OBJ**) &d3_ObjectListHead);
		from->tail = (*(D3_SCENE_OBJ**) &d3_SceneRootSentinelTail);
		from->fa4 = (*(void**) &d3_SceneRenderListHead);
		from->fa8 = (*(void**) &d3_SceneRenderListTail);
	}
	for (p = from->head; p != &(*(D3_SCENE_OBJ*) d3_SceneObjectSentinel); p = p->next) {
		if (p == o) {
			break;
		}
	}
	if (p != o) {
		return 0;
	}
	if (o->prev == &(*(D3_SCENE_OBJ*) &d3_SceneObjectHeadSentinel)) {
		from->head = o->next;
	}
	else {
		o->prev->next = o->next;
	}
	if (o->next == &(*(D3_SCENE_OBJ*) d3_SceneObjectSentinel)) {
		from->tail = o->prev;
	}
	else {
		o->next->prev = o->prev;
	}
	if (from == ((D3_SCENE_CTX*) d3_ActiveScene)) {
		(*(D3_SCENE_OBJ**) &d3_ObjectListHead) = from->head;
		(*(D3_SCENE_OBJ**) &d3_SceneRootSentinelTail) = from->tail;
		(*(void**) &d3_SceneRenderListHead) = from->fa4;
		(*(void**) &d3_SceneRenderListTail) = from->fa8;
	}
	ctx.from = from;
	ctx.to = to;
	d3_VisitSceneObjects(from, o, 0x3ff, (void*) d3_TransferObjectSceneCallback, &ctx);
	if (to == ((D3_SCENE_CTX*) d3_ActiveScene)) {
		to->head = (*(D3_SCENE_OBJ**) &d3_ObjectListHead);
		to->tail = (*(D3_SCENE_OBJ**) &d3_SceneRootSentinelTail);
		to->fa4 = (*(void**) &d3_SceneRenderListHead);
		to->fa8 = (*(void**) &d3_SceneRenderListTail);
	}
	else if (to->head == 0) {
		d3_InitSceneLevel(to);
	}
	o->next = &(*(D3_SCENE_OBJ*) d3_SceneObjectSentinel);
	p = to->tail;
	p->next = o;
	o->prev = p;
	to->tail = o;
#if defined(REBREW_GOLD)
	d3_InflateObject((char*) o);
#endif
	if (to == ((D3_SCENE_CTX*) d3_ActiveScene)) {
		(*(D3_SCENE_OBJ**) &d3_ObjectListHead) = to->head;
		(*(D3_SCENE_OBJ**) &d3_SceneRootSentinelTail) = to->tail;
		(*(void**) &d3_SceneRenderListHead) = to->fa4;
		(*(void**) &d3_SceneRenderListTail) = to->fa8;
	}
	return 1;
}

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x004481e0 */
/* ADDRESS: GOLDDE 0x004481e0 */
void d3_ReleaseSceneResource(SCENE_RESOURCE* resource)
{
	if (resource != 0) {
		d3_ReleaseTexture(resource);
	}
}

typedef union ResourceStyle {
	unsigned int value;
	struct {
		unsigned char alpha;
		unsigned char unused;
		unsigned char b0 : 1;
		unsigned char flag : 1;
		unsigned char rest : 6;
		unsigned char high;
	} bits;
} ResourceStyle;

/* ADDRESS: GOLD 0x00448200 */
/* ADDRESS: GOLDDE 0x00448200 */
SCENE_RESOURCE* d3_CreateSceneResource(const char* name, unsigned char flag)
{
	ResourceStyle style;
	SCENE_RESOURCE* resource;

	style.value = 0;
	style.bits.alpha = 0x7f;
	style.bits.flag = flag;
	if (d3d_Device != 0 && d3d_UsedCard.info.alphaShade) {
		resource = d3_LoadOrReuseTexture(name, style.value, 0, 0);
		if (resource != 0) {
			d3_LoadTextureSurface(resource, 0);
		}
		return resource;
	}
	return 0;
}

typedef int(__stdcall* D3_QUAD_TEXTURE_METHOD)(void*, int, void*);
typedef int(__stdcall* D3_QUAD_DRAW_METHOD)(void*, int, unsigned int, void*, int, unsigned int);
typedef struct D3_TEXTURE_QUAD_VERTEX {
	float x, y, z, rhw;
	unsigned int diffuse, specular;
	float u, v;
} D3_TEXTURE_QUAD_VERTEX;

/* Inferred: draw a rotated texture quad and restore the caller's viewport. */
/* ADDRESS: GOLD 0x00448270 */
/* ADDRESS: GOLDDE 0x00448270 */
char d3_DrawRotatedTextureQuad(
	void* textureArg,
	int centerX,
	int centerY,
	int angleArg,
	float width,
	float height,
	float alpha
)
{
	SCENE_RESOURCE* texture = (SCENE_RESOURCE*) textureArg;
	D3_TEXTURE_QUAD_VERTEX vertices[4];
	float corners[4][4];
	float sine, cosine;
	unsigned int color;
	unsigned char opacity;
	float oldWidth, oldHeight, oldX, oldY, textureSize;
	int i;
	int zero;
	int vertexBytes;
	D3_TEXTURE_QUAD_VERTEX* vertexPointer;

	opacity = (int) (alpha * 255.0);
	if (!texture || texture->level <= 0 || !d3d_Device || !g_633450 || d3_SceneRenderLock > 0) {
		return 0;
	}

	++d3_SceneRenderLock;
	oldWidth = d3d_ViewportWidth;
	oldHeight = d3d_ViewportHeight;
	oldX = d3d_ViewportX;
	oldY = d3d_ViewportY;

	d3d_SetViewportProjection(
		(float) d3_ScreenWidth,
		(float) d3_ScreenHeight,
		0,
		0,
		d3d_ViewportNearClip,
		d3d_ViewportFarClip
	);
	d3d_BeginScene(0, 0, 0);

	vertexBytes = sizeof vertices;
	vertexPointer = vertices;
	{
#ifdef NOASM
		{
			char* fill_dst_ = (char*) vertexPointer;
			int fill_len_ = (int) vertexBytes;

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
		 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
		 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, vertexPointer ; edi = destination
			mov ebx, vertexBytes ; ebx = byte count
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
		/* clang-format on */
#endif
	}
	zero = 0;

	d3d_LastResult = ((D3_QUAD_TEXTURE_METHOD) (*(void***) d3d_Device)[38])(d3d_Device, zero, texture->com64);
	if (d3d_LastResult != zero) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_interface.c",
			0x3cd,
			"d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, t->surftext)"
		);
	}

	((void (*)(unsigned char, unsigned char, unsigned char))
		 d3d_SetBlendAndAlphaState)(texture->alpha < 0xff, texture->color_flags & 1, (texture->color_flags >> 1) & 1);

	width *= 0.5f;
	height *= 0.5f;
	textureSize = (float) texture->shifted;

	corners[0][0] = textureSize * width;
	corners[0][1] = textureSize * height;
	corners[0][2] = 1;
	corners[0][3] = 1;
	corners[1][0] = -(textureSize * width);
	corners[1][1] = textureSize * height;
	corners[1][2] = 0;
	corners[1][3] = 1;
	corners[2][0] = -(textureSize * width);
	corners[2][1] = -(textureSize * height);
	corners[2][2] = 0;
	corners[2][3] = 0;
	corners[3][0] = textureSize * width;
	corners[3][1] = -(textureSize * height);
	corners[3][2] = 1;
	corners[3][3] = 0;

	color = ((unsigned int) opacity << 24) | 0xffffff;
	sine = sin((*(float*) &angleArg));
	cosine = cos((*(float*) &angleArg));

	for (i = 0; i < 4; ++i) {
		vertices[i].x = cosine * corners[i][0] - sine * corners[i][1] + centerX;
		vertices[i].y = sine * corners[i][0] + cosine * corners[i][1] + centerY;
		*(int*) &vertices[i].z = zero;
		vertices[i].rhw = 1;
		vertices[i].diffuse = color;
		vertices[i].u = corners[i][2];
		vertices[i].v = corners[i][3];
	}

	d3d_LastResult = ((D3_QUAD_DRAW_METHOD) (*(void***) d3d_Device)[28])(d3d_Device, 6, 0x1c4, vertices, 4, 1);
	if (d3d_LastResult != zero) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_interface.c",
			0x3f0,
			"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_TRIANGLEFAN, D3D_VERTEX_STRUCT, (void*) &TurboBuffer, "
			"4, D3DDP_WAIT)"
		);
	}

	d3d_EndScene();
	d3d_SetViewportProjection(oldWidth, oldHeight, oldX, oldY, d3d_ViewportNearClip, d3d_ViewportFarClip);
	--d3_SceneRenderLock;
	return 1;
}
#endif
