#include "Develop/client_types.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
typedef Slot_1043340 D3_SCENE_CONTEXT_SLOT;
// SIZE 0x3dc

typedef void (__cdecl* D3_NODE_CLEANUP_FN)(char* node);

extern char d3_Initialized;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern Slot_1043340 g_1043340[64];
extern int d3_MegaCamera;

void __cdecl d3_SelectSceneContext(int a, int b);
void __cdecl d3_DisposeObject(char* p);
void __cdecl d3_ReleaseRenderDeviceContext(int a);
void __cdecl d3_FreeSkyDome(int a);
#include "Develop/Units/d3/d3_animation.h"

/* ADDRESS: GOLDTL 0x004392c0 */
void __cdecl d3_ResetScene(void)
{
	int saved;
	int i;

	if (d3_Initialized == 0) {
		return;
	}
	saved = d3_CurrentContextIndex;
	for (i = 0; i < 64; i++) {
		if (i != saved && g_1043340[i].used != 0) {
			d3_SelectSceneContext(i, 1);
			while (d3_ObjectListHead != d3_SceneObjectSentinel) {
				d3_DisposeObject(d3_ObjectListHead);
			}
			d3_MegaCamera = 0;
			while (d3_SceneRenderListHead != d3_SceneRenderListTailSentinel) {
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
			if (*(void**) (((char*)d3_ActiveScene) + 0x3c8) != 0) {
				m_FreeTracked(*(void**) (((char*)d3_ActiveScene) + 0x3c8));
				*(void**) (((char*)d3_ActiveScene) + 0x3c8) = 0;
			}
		}
	}
	if (saved != d3_CurrentContextIndex) {
		d3_SelectSceneContext(saved, 1);
	}
	while (d3_ObjectListHead != d3_SceneObjectSentinel) {
		d3_DisposeObject(d3_ObjectListHead);
	}
	if (d3_CurrentFloor != 0) {
		d3_ReleaseRenderDeviceContext(d3_CurrentFloor);
		d3_CurrentFloor = 0;
	}
	if (d3_ActiveSky != 0) {
		d3_FreeSkyDome(d3_ActiveSky);
		d3_ActiveSky = 0;
	}
	if (*(void**) (((char*)d3_ActiveScene) + 0x3c8) != 0) {
		m_FreeTracked(*(void**) (((char*)d3_ActiveScene) + 0x3c8));
		*(void**) (((char*)d3_ActiveScene) + 0x3c8) = 0;
	}
	d3_ReleaseRenderVertexBuffer();
	d3_InitRenderVertexBuffer();
	while (g_1042c38 != d3_ModelListSentinel) {
		(*(D3_NODE_CLEANUP_FN*) (g_1042c38 + 0x1ec))(g_1042c38);
	}
	while (g_1042320 != d3_AnimListSentinel) {
		d3_ReleaseAnim(g_1042320, 1);
	}
	d3_ShutdownTextures();
}
