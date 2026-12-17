/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
/* SIZE 0x3dc */

typedef void (*D3_NODE_CLEANUP_FN)(char* node);

extern char d3_Initialized;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern D3_SCENE_CONTEXT_SLOT d3_SceneContextSlots[64];
extern char* d3_MegaCamera;

void d3_SelectSceneContext(int a, int b);
void d3_DisposeObject(char* p);
void d3_ReleaseRenderDeviceContext(int a);
void d3_FreeSkyDome(int a);
/* clang-format off */
#include "Develop/Units/d3/d3_animation.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x004392c0 */
void d3_ResetScene(void)
{
	int saved;
	int i;

	if (d3_Initialized == 0) {
		return;
	}
	saved = d3_CurrentContextIndex;
	for (i = 0; i < 64; i++) {
		if (i != saved && d3_SceneContextSlots[i].used != 0) {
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
			if (*(void**) (((char*) d3_ActiveScene) + 0x3c8) != 0) {
				m_FreeTracked(*(void**) (((char*) d3_ActiveScene) + 0x3c8));
				*(void**) (((char*) d3_ActiveScene) + 0x3c8) = 0;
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
	if (*(void**) (((char*) d3_ActiveScene) + 0x3c8) != 0) {
		m_FreeTracked(*(void**) (((char*) d3_ActiveScene) + 0x3c8));
		*(void**) (((char*) d3_ActiveScene) + 0x3c8) = 0;
	}
	d3_ReleaseRenderVertexBuffer();
	d3_InitRenderVertexBuffer();
	while (d3_ModelListHead != d3_ModelListSentinel) {
		(*(D3_NODE_CLEANUP_FN*) (d3_ModelListHead + 0x1ec))(d3_ModelListHead);
	}
	while (d3_AnimListHead != d3_AnimListSentinel) {
		d3_ReleaseAnim(d3_AnimListHead, 1);
	}
	d3_ShutdownTextures();
}
