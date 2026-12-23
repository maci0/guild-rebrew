/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern char d3_SceneRootSentinel[];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern VECTOR3 g_633b1c;
extern unsigned int d3_FloorBlueTable[256];
extern Pal_1041d20 d3_ActiveFogPalette[6];
extern char d3_CurrentLightingPreset[];
extern char d3_SceneObjectHeadSentinel;
extern char d3_Universes[];
extern char* d3_MegaCamera;
extern int d3_FrontViewCamera;
extern int d3_TopViewCamera;
/* clang-format on */
void d3_DisposeObject(void*);
void d3_DestroyFloor(void*);
void d3_FreeSkyDome(void*);
void d3_CreateSceneCameras(void);

/* ADDRESS: GOLD 0x004473f0 */
/* ADDRESS: GOLDDE 0x004473f0 */
void d3_ClearSceneState(void)
{
	unsigned int* p;
	char* copyDst;
	int copyCount;
	int offset;

	while (*(void**) ((char*) &d3_SceneObjectHeadSentinel + 0x1f0) != (void*) d3_SceneRootSentinel) {
		d3_DisposeObject(*(void**) ((char*) &d3_SceneObjectHeadSentinel + 0x1f0));
	}
	while (*(void**) &d3_SceneRenderListHead != (void*) d3_SceneRenderListTailSentinel) {
		d3_FreeMeshObject(*(void**) &d3_SceneRenderListHead);
	}
	if (d3_CurrentFloor != 0) {
		d3_DestroyFloor((void*) d3_CurrentFloor);
		d3_CurrentFloor = 0;
	}
	if (*(void**) &d3_ActiveSky != 0) {
		d3_FreeSkyDome(*(void**) &d3_ActiveSky);
		*(void**) &d3_ActiveSky = 0;
	}
	if (*(void**) (d3_ActiveScene + 0x3c8) != 0) {
		m_FreeTracked(*(void**) (d3_ActiveScene + 0x3c8));
		*(void**) (d3_ActiveScene + 0x3c8) = 0;
	}
	d3_SceneRootSentinelTail = (char*) &d3_SceneObjectHeadSentinel;
	*(float*) 0x5fcc74 = 200.0f;
	*(void**) ((char*) &d3_SceneObjectHeadSentinel + 0x1f0) = d3_SceneRootSentinel;
	*(int*) &g_633b1c = 0;
	*(int*) ((char*) &g_633b1c + 0x8) = 0;
	*(float*) &d3_SceneAmbientColor = 200.0f;
	*(float*) ((char*) &d3_SceneAmbientColor + 0x8) = 200.0f;
	*(float*) ((char*) &d3_SceneAmbientColor + 0x4) = 200.0f;
	*(int*) ((char*) &g_633b1c + 0x4) = 0;
	for (p = (unsigned int*) ((char*) d3_ActiveFogPalette + 0x8); (int) p < 0xfba9b0; p += 3) {
		p[-2] = 0;
		p[0] = 0;
		p[-1] = 0;
	}
	copyCount = 0x48;
	for (p = (unsigned int*) ((char*) d3_CurrentLightingPreset + 0x4); (int) p < ((int) d3_FloorBlueTable + 0x4);
		 p += 0x18) {
		p[-1] = *(unsigned int*) &d3_SceneAmbientColor;
		p[0] = *(unsigned int*) ((char*) &d3_SceneAmbientColor + 0x4);
		p[1] = *(unsigned int*) ((char*) &d3_SceneAmbientColor + 0x8);
		p[2] = *(unsigned int*) &g_633b1c;
		p[3] = *(unsigned int*) ((char*) &g_633b1c + 0x4);
		p[4] = *(unsigned int*) ((char*) &g_633b1c + 0x8);
		copyDst = (char*) (p + 5);
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (copyDst);
			const char* copy_src_ = (const char*) (0xfba960);
			int copy_len_ = (int) (copyCount);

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
			mov edi, copyDst        ; edi = destination
			mov esi, 0xfba960       ; esi = source
			mov ebx, copyCount      ; ebx = byte count
			lea ecx, [edi+edi*2]    ; ecx = 3 * destination
			and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx            ; bytes left after the head
			jle short ResetCopyTail ; too short for the aligned path: do it all bytewise
			rep movsb               ; copy one byte at a time
			mov ecx, ebx            ; ecx = bytes after the head
			and ebx, 3              ; ebx = tail bytes
			shr ecx, 2              ; ecx = whole dwords
			rep movsd               ; copy four bytes at a time
		ResetCopyTail:
			add ecx, ebx            ; ecx = remaining bytes
			rep movsb               ; copy one byte at a time
		}
		/* clang-format on */
#endif
	}
	*(int*) &d3_MegaCamera = 0;
	*(int*) 0x6338c0 = 0;
	d3_FrontViewCamera = 0;
	d3_TopViewCamera = 0;
	d3_CreateSceneCameras();
	offset = d3_CurrentContextIndex * 0x3e0;
	*(int*) (offset + 0xfd7c24) = 0;
	d3_UniverseStateFlags = 0;
	*(int*) 0x5fb5c0 = 4;
	*(int*) 0x5fb5c4 = 0xf;
	*(int*) (offset + 0xfd7c20) = 0;
	*(char*) (offset + 0xfd7f75) = 0;
	*(char*) (offset + 0xfd7f74) = 0;
	*(char*) (offset + ((int) d3_Universes)) = 0;
}
