/* clang-format off */
#include <string.h>
#include "Develop/Units/d3/d3_d3d.h"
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
void d3_InitSceneContext(char*);
void d3_SetNodePosition(char*, float*);
void d3_SetObjectRotation(char*, float*);
void d3_SetActiveCamera(char*);
void d3sm_Destroy(void*);
void d3sm_Build(void*, int);
void* d3sm_Create(int, int, int);
void d3_ClearObjectOverlayCoords(char*);
void d3_VisitSceneNodes(char*, int, int, void*);
void d3_SetFogParameters(int, int, int);
#define I32(p) (*(int*) (p))
#define U32(p) (*(unsigned int*) (p))
#define U8(p) (*(unsigned char*) (p))
#define F32(p) (*(float*) (p))

extern char d3_SceneAmbientColorB[];
extern char d3_MegaCamera[];
extern char d3_SceneAmbientColor[];
extern char d3_ActiveSky[];
extern char d3_UniverseStateFlags[];
extern char d3_DebugSelectedNode[];
extern char d3_SceneContextSwitched[];
extern char d3_SceneAmbientColorG[];
extern char d3_SceneFogStart[];
extern char d3_SceneFogEnd[];
extern char d3_ShadowSupermapDepth[];
extern char d3_ActiveCamera[];
/* ADDRESS: GOLD 0x004478e0 */
char d3_SelectSceneContext(int index, char force)
{
	char* camera;
	void* ddraw;
	void* copyPtr;
	int copyBytes;

	if (index >= 0x40) {
		return 0;
	}
	if (index != d3_CurrentContextIndex) {
		if (!force && I32(0xfb9900) != 0 && I32(0xfb9908) != 0) {
			m_FreeTracked((void*) I32(0xfb9908));
			I32(0xfb9908) = 0;
			I32(0xfb9900) = 0;
			I32(0xfb9904) = 0;
		}
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x80) = I32(0xfc52f0);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x84) = (int) d3_SceneRootSentinelTail;
		if (I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x80) == (int) d3_SceneRootSentinel &&
			I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x84) == (int) d3_SceneRootSentinel) {
			I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x84) = 0;
			I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x80) = 0;
		}
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa4) = (int) d3_SceneRenderListHead;
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa8) = g_fb9598;
		if (I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa4) == 0xfb9280 &&
			I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa8) == 0xfb9280) {
			I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa8) = 0;
			I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa4) = 0;
		}
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xac) = d3_CurrentFloor;
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xb8) = I32(d3_ActiveSky);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x3d8) = I32(d3_UniverseStateFlags);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xbc) = I32(d3_SceneAmbientColor);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xc0) = I32(d3_SceneAmbientColorG);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xc4) = I32(d3_SceneAmbientColorB);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xc8) = I32(0x633b1c);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xcc) = I32(0x633b20);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xd0) = I32(0x633b24);
		copyPtr = d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x128;
		copyBytes = 0x2a0;
#ifdef NOASM
        {
        	char* copy_dst_ = (char*) (copyPtr);
        	const char* copy_src_ = (const char*) (0xfba9c0);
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
            mov esi, 0xfba9c0     ; esi = source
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
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xd4) = I32(0x6334a0);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xd8) = I32(d3_SceneFogStart);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xdc) = I32(d3_SceneFogEnd);
		copyPtr = d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xe0;
		copyBytes = 0x48;
#ifdef NOASM
        {
        	char* copy_dst_ = (char*) (copyPtr);
        	const char* copy_src_ = (const char*) (0xfba960);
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
            mov esi, 0xfba960     ; esi = source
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
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x3cc) = I32(0x5fb5c0);
		I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x3d0) = I32(0x5fb5c4);
		U8(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x3dc) = U8(0x633450);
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
			d3_InitSceneContext(d3_Universes + index * 0x3e0);
		}
		I32(0xfb98f4) = I32(d3_Universes + index * 0x3e0 + 0xa4);
		I32(0xfc28f4) = I32(d3_Universes + index * 0x3e0 + 0x84);
		I32(d3_ActiveSky) = I32(d3_Universes + index * 0x3e0 + 0xb8);
		I32(0xfc52f0) = I32(d3_Universes + index * 0x3e0 + 0x80);
		I32(d3_UniverseStateFlags) = I32(d3_Universes + index * 0x3e0 + 0x3d8);
		d3_CurrentFloor = I32(d3_Universes + index * 0x3e0 + 0xac);
		I32(0x5fb5c4) = I32(d3_Universes + index * 0x3e0 + 0x3d0);
		I32(0xfb9598) = I32(d3_Universes + index * 0x3e0 + 0xa8);
		I32(0x5fb5c0) = I32(d3_Universes + index * 0x3e0 + 0x3cc);
		I32(d3_SceneAmbientColorB) = I32(d3_Universes + index * 0x3e0 + 0xc4);
		I32(d3_SceneAmbientColorG) = I32(d3_Universes + index * 0x3e0 + 0xc0);
		I32(d3_SceneAmbientColor) = I32(d3_Universes + index * 0x3e0 + 0xbc);
		I32(0x633b1c) = I32(d3_Universes + index * 0x3e0 + 0xc8);
		I32(0x633b20) = I32(d3_Universes + index * 0x3e0 + 0xcc);
		I32(0x633b24) = I32(d3_Universes + index * 0x3e0 + 0xd0);
		I32(d3_ActiveCamera) = 0;
		F32(0x5fcc74) = F32(d3_SceneAmbientColorB) * 0.11f + F32(d3_SceneAmbientColorG) * 0.59f + F32(d3_SceneAmbientColor) * 0.3f;
		copyPtr = d3_Universes + index * 0x3e0 + 0xe0;
		copyBytes = 0x48;
#ifdef NOASM
        {
        	char* copy_dst_ = (char*) (0xfba960);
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
            mov edi, 0xfba960     ; edi = destination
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
		copyPtr = d3_Universes + index * 0x3e0 + 0x128;
		copyBytes = 0x2a0;
#ifdef NOASM
        {
        	char* copy_dst_ = (char*) (0xfba9c0);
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
            mov edi, 0xfba9c0     ; edi = destination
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
		d3_CurrentContextIndex = index;
		d3_ActiveScene = (int) (d3_Universes + index * 0x3e0);
		if (I32(d3_DebugSelectedNode) == I32(d3_MegaCamera)) {
			I32(d3_DebugSelectedNode) = I32(d3_Universes + index * 0x3e0 + 0x88);
		}
		I32(d3_MegaCamera) = I32(d3_Universes + index * 0x3e0 + 0x88);
		camera = (char*) I32(d3_MegaCamera);
		if (camera != 0) {
			d3_SetNodePosition(camera, (float*) (d3_Universes + index * 0x3e0 + 0x8c));
			d3_SetObjectRotation((char*) I32(d3_MegaCamera), (float*) (d3_Universes + index * 0x3e0 + 0x98));
			d3_SetActiveCamera((char*) I32(d3_MegaCamera));
		}
		if (force) {
			return 1;
		}
		if (d3_CurrentFloor == 0) {
			if (I32(0x633df8) != 0) {
				d3sm_Build((void*) I32(0x633df8), 0);
			}
			else {
				I32(0x633df8) = (int) d3sm_Create(0, -I32(d3_ShadowSupermapDepth), 1);
				d3_VisitSceneNodes((char*) d3_ActiveScene, 0, 0xc0, (void*) d3_ClearObjectOverlayCoords);
			}
		}
		else if (I32(0x633df8) != 0) {
			d3sm_Destroy((void*) I32(0x633df8));
			I32(0x633df8) = 0;
		}
		I32(0xfc2dc8) = I32(0xfc2de0);
		I32(0xfc2dcc) = 0;
		d3_SetFogParameters(
			I32(d3_Universes + index * 0x3e0 + 0xd8),
			I32(d3_Universes + index * 0x3e0 + 0xdc),
			I32(d3_Universes + index * 0x3e0 + 0xd4)
		);
	}
	else if (force) {
		return 1;
	}
	U8(d3_SceneContextSwitched) = 0;
	if (U8(0x633450) != 0) {
		ddraw = (void*) I32(0x633414);
		if (ddraw != 0 && d3_SceneRenderLock <= 0) {
			if (((int) (U32(0x6339dc)++ & 0xf)) <= 0) {
				d3d_LastResult = (*(int(__stdcall**)(void*))(*(char**) ddraw + 0x2c))(ddraw);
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
	return 1;
}
