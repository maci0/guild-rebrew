/* SIZE 0xc */
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
typedef VECTOR3 Vec3;
/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
/* SIZE 0xc */
typedef Pal_1041d20 Pal;

/* SIZE 0x60 */
typedef struct {
	Vec3 a;
	Vec3 b;
	Pal pal[6];
} Slot;

/* SIZE 0x3dc, Gold 0x3e0 */
typedef struct {
	unsigned char b0;
	char p1[0x7f];
	int x80;
	int x84;
	char p88[0x34c];
	unsigned char b3d4;
	unsigned char b3d5;
	char p3d6[6];
#if defined(REBREW_GOLD)
	int x3dc;
#endif
} Level;

/* SIZE 0x3cc */
typedef struct {
	char p0[0x3c8];
	int x3c8;
} Cfg;

#if defined(REBREW_GOLD)
#define d3_SceneLightingVec g_633b1c
#define g_67a37c g_5fb5c0
#define g_67a380 g_5fb5c4
#define d3_ReleaseRenderDeviceContext d3_DestroyFloor
extern float d3_SceneFogDistance;
extern VECTOR3 d3_SceneAmbientColor;
#else
VECTOR3 d3_SceneAmbientColor = {200.0f, 200.0f, 200.0f};
#endif
extern VECTOR3 d3_SceneLightingVec;
extern Pal_1041d20 d3_ActiveFogPalette[6];
extern char* d3_MegaCamera;
extern char* d3_SideViewCamera;
extern char* d3_FrontViewCamera;
extern char* d3_TopViewCamera;
extern int g_67a37c;
extern int g_67a380;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char d3_Universes[];

void d3_DisposeObject(void*);
#if !defined(REBREW_GOLD)
void d3_ReleaseRenderDeviceContext(char*);
#endif
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDDE 0x004473f0 */
/* ADDRESS: GOLD 0x004473f0 */
/* ADDRESS: GOLDTL 0x00442e30 */
/* ADDRESS: GOLDDETL 0x0043b280 */
void d3_ClearSceneState(void)
{
	int i;
	char* d;
	int n;

	while ((*(void**) &d3_ObjectListHead) != &(*d3_SceneObjectSentinel)) {
		d3_DisposeObject((*(void**) &d3_ObjectListHead));
	}
	while (((void*) d3_SceneRenderListHead) != &(*d3_SceneRenderListTailSentinel)) {
		d3_FreeMeshObject((char*) d3_SceneRenderListHead);
	}
	if (d3_CurrentFloor != 0) {
		d3_ReleaseRenderDeviceContext((char*) d3_CurrentFloor);
		d3_CurrentFloor = 0;
	}
	if (d3_ActiveSky != 0) {
		d3_FreeSkyDome((char*) d3_ActiveSky);
		d3_ActiveSky = 0;
	}
	if (((Cfg*) d3_ActiveScene)->x3c8 != 0) {
		m_FreeTracked((void*) ((Cfg*) d3_ActiveScene)->x3c8);
		((Cfg*) d3_ActiveScene)->x3c8 = 0;
	}
	(*(void**) &d3_ObjectListHead) = &(*d3_SceneObjectSentinel);
	(*(void**) &d3_SceneRootSentinelTail) = &d3_SceneObjectHeadSentinel;
	d3_SceneLightingVec.x = 0.0f;
	d3_SceneLightingVec.y = 0.0f;
	d3_SceneLightingVec.z = 0.0f;
#if defined(REBREW_GOLD)
	d3_SceneFogDistance = 200.0f;
#endif
	d3_SceneAmbientColor.x = 200.0f;
	d3_SceneAmbientColor.y = 200.0f;
	d3_SceneAmbientColor.z = 200.0f;
	for (i = 0; i < 6; i++) {
		d3_ActiveFogPalette[i].color = 0;
		d3_ActiveFogPalette[i].f8 = 0.0f;
		d3_ActiveFogPalette[i].f4 = 0.0f;
	}
	n = 0x48;
	for (i = 0; i < 7; i++) {
		((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].a.x = d3_SceneAmbientColor.x;
		((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].a.y = d3_SceneAmbientColor.y;
		((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].a.z = d3_SceneAmbientColor.z;
		((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].b.x = d3_SceneLightingVec.x;
		((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].b.y = d3_SceneLightingVec.y;
		((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].b.z = d3_SceneLightingVec.z;
		d = (char*) ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].pal;
		/*
		 * TODO: replace this inline-asm copy with proper C once a spelling is
		 * found; recorded C copy probes did not emit the prelude
		 * (archived docs/codegen-walls.md section 6b).
		 */
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (d);
			const char* copy_src_ = (const char*) (&d3_ActiveFogPalette);
			int copy_len_ = (int) (n);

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
			mov edi, d                          ; edi = destination
			mov esi, offset d3_ActiveFogPalette ; esi = source
			mov ebx, n                          ; ebx = byte count
			lea ecx, [edi+edi*2]                ; ecx = 3 * destination
			and ecx, 3                          ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                        ; bytes left after the head
			jle short L1                        ; too short for the aligned path: do it all bytewise
			rep movsb                           ; copy one byte at a time
			mov ecx, ebx                        ; ecx = bytes after the head
			and ebx, 3                          ; ebx = tail bytes
			shr ecx, 2                          ; ecx = whole dwords
			rep movsd                           ; copy four bytes at a time
		L1:
			add ecx, ebx                        ; ecx = remaining bytes
			rep movsb                           ; copy one byte at a time
		}
		/* clang-format on */
#endif
	}
	d3_MegaCamera = 0;
	d3_SideViewCamera = 0;
	d3_FrontViewCamera = 0;
	d3_TopViewCamera = 0;
	d3_CreateSceneCameras();
	d3_UniverseStateFlags = 0;
	g_67a37c = 4;
	g_67a380 = 0xf;
	((Level*) d3_Universes)[d3_CurrentContextIndex].x84 = 0;
	((Level*) d3_Universes)[d3_CurrentContextIndex].x80 = 0;
	((Level*) d3_Universes)[d3_CurrentContextIndex].b3d5 = 0;
	((Level*) d3_Universes)[d3_CurrentContextIndex].b3d4 = 0;
	((Level*) d3_Universes)[d3_CurrentContextIndex].b0 = 0;
}
