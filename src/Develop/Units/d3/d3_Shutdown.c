#ifdef REBREW_GOLD
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_animation.h"
extern unsigned char d3_Initialized;
extern int d3_CurrentContextIndex;
extern char* d3_ActiveScene;
extern char* d3_CurrentFloor;
extern char* d3_MegaCamera;
extern char* d3_ActiveSky;
extern char d3_SceneRenderListTailSentinel[796];
extern char* d3_SceneRenderListHead;
extern int d3_ObjectBasePathDir;
extern char* d3_AnimListHead;
extern char d3_SceneRootSentinel[];
extern char* d3_ModelListHead;
extern char d3_ModelListSentinel[512];
extern char d3_AnimListSentinel[356];
extern char d3_SceneContextSlots[];
extern char* d3_ObjectListHead;
void d3_SelectSceneContext(int, int);
void d3_DisposeObject(char*);
void d3_DestroyEffect(char*);
void d3_DestroyFloor(char*);
void d3_DestroySky(char*);
void d3_DestroyAllEffects(void);
void d3_DestroyActiveSky(void);
void d3s_ReleaseCache(void);
void d3_ShutdownFloorTiles(void);
void d3_ReleaseAllRenderTextures(void);
void d3_ResetGeometryScratchState(void);
void d3d_ReleaseRenderDevice(void);
void dd_ReleaseDisplayResources(void);

/* ADDRESS: GOLD 0x0043c240 */
void d3_Shutdown(void)
{
    int saved;
    int i;
    char* context;

    if (d3_Initialized == 0) {
        return;
    }
    *(unsigned int*)(*(char**)(*(char**)0x633448 + 0x1ec) + 0xfc) = (*(unsigned int*)0x633dc4 >> 4) * 25;
    d3_Initialized = 0;
    saved = d3_CurrentContextIndex;
    *(unsigned int*)(*(char**)(*(char**)0x633448 + 0x1ec) + 0x100) = *(unsigned int*)0x633dc4 * 2;
    d3_DisposeObject(*(char**)0x633448);
    *(char**)0x633448 = 0;
    context = d3_SceneContextSlots;
    for (i = 0; i < 64; ++i, context += 0x3e0) {
        if (i != saved && *(int*)context != 0) {
            d3_SelectSceneContext(i, 1);
            while (d3_ObjectListHead != d3_SceneRootSentinel) {
                d3_DisposeObject(d3_ObjectListHead);
            }
            d3_MegaCamera = 0;
            while (d3_SceneRenderListHead != d3_SceneRenderListTailSentinel) {
                d3_DestroyEffect(d3_SceneRenderListHead);
            }
            if (d3_CurrentFloor != 0) {
                d3_DestroyFloor(d3_CurrentFloor);
                d3_CurrentFloor = 0;
            }
            if (d3_ActiveSky != 0) {
                d3_DestroySky(d3_ActiveSky);
                d3_ActiveSky = 0;
            }
            if (*(void**)(d3_ActiveScene + 0x3c8) != 0) {
                m_FreeTracked(*(void**)(d3_ActiveScene + 0x3c8));
                *(void**)(d3_ActiveScene + 0x3c8) = 0;
            }
        }
    }
    if (saved != d3_CurrentContextIndex) {
        d3_SelectSceneContext(saved, 1);
    }
    while (d3_ObjectListHead != d3_SceneRootSentinel) {
        d3_DisposeObject(d3_ObjectListHead);
    }
    if (d3_CurrentFloor != 0) {
        d3_DestroyFloor(d3_CurrentFloor);
        d3_CurrentFloor = 0;
    }
    if (d3_ActiveSky != 0) {
        d3_DestroySky(d3_ActiveSky);
        d3_ActiveSky = 0;
    }
    d3_DestroyAllEffects();
    if (*(void**)(d3_ActiveScene + 0x3c8) != 0) {
        m_FreeTracked(*(void**)(d3_ActiveScene + 0x3c8));
        *(void**)(d3_ActiveScene + 0x3c8) = 0;
    }
    while (d3_ModelListHead != d3_ModelListSentinel) {
        (*(void (**)(char*))(d3_ModelListHead + 0x1e8))(d3_ModelListHead);
    }
    while (d3_AnimListHead != d3_AnimListSentinel) {
        d3_ReleaseAnim(d3_AnimListHead, 1);
    }
    if (*(void**)0xfb9908 != 0 && *(int*)0xfb9900 != 0) {
        m_FreeTracked(*(void**)0xfb9908);
        *(void**)0xfb9908 = 0;
        *(int*)0xfb9900 = 0;
        *(int*)0xfb9904 = 0;
    }
    m_FreeTracked(*(void**)0xfc2de0);
    *(void**)0xfc2de0 = 0;
    m_FreeTracked(*(void**)0xfe75c0);
    *(void**)0xfe75c0 = 0;
    d3_DestroyActiveSky();
    d3s_ReleaseCache();
    d3_ShutdownFloorTiles();
    d3_ReleaseAllRenderTextures();
    d3_ResetGeometryScratchState();
    d3_ObjectBasePathDir = 0;
    if (*(unsigned char*)0x63345c != 0) {
        d3d_ReleaseRenderDevice();
    }
    dd_ReleaseDisplayResources();
}
#else
typedef struct {
	int used;
	char pad4[0x3d8];
} Slot_439490;
/* SIZE 0x3dc */

typedef void (* node_fn_439490)(char* node);

extern char d3_Initialized;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern D3_SCENE_CONTEXT_SLOT d3_SceneContextSlots[64];
extern int d3_MegaCamera;
extern void* d3_RenderNodePool;

void d3_SelectSceneContext(int a, int b);
void d3_DisposeObject(char* p);
void d3_FreeMeshObject(char* p);
void d3_ReleaseRenderDeviceContext(int a);
void d3_FreeSkyDome(int a);
void m_FreeTracked(void* p);
void d3_ReleaseRenderVertexBuffer(void);
#include "Develop/Units/d3/d3_animation.h"
struct M_POOL_BLOCK;
void m_pool_free_all(struct M_POOL_BLOCK** head);
void d3_DestroySkySystem(void);
void d3s_ReleaseCache(void);
void d3_ShutdownNoop(void);
void d3_ReleaseAllRenderTextures(void);
void d3_ResetLightBuffers(void);
void d3_ShutdownFinalNoop(void);

/* ADDRESS: GOLDTL 0x00439490 */
/* ADDRESS: GOLDDE 0x004323a0 */
void d3_Shutdown(void)
{
	int saved;
	int i;

	if (d3_Initialized == 0) {
		return;
	}
	saved = d3_CurrentContextIndex;
	d3_Initialized = 0;
	for (i = 0; i < 64; i++) {
		if (i != saved && ((Slot_439490*)d3_SceneContextSlots)[i].used != 0) {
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
	d3_ReleaseRenderVertexBuffer();
	if (*(void**) (((char*)d3_ActiveScene) + 0x3c8) != 0) {
		m_FreeTracked(*(void**) (((char*)d3_ActiveScene) + 0x3c8));
		*(void**) (((char*)d3_ActiveScene) + 0x3c8) = 0;
	}
	while (d3_ModelListHead != d3_ModelListSentinel) {
		(*(node_fn_439490*) (d3_ModelListHead + 0x1ec))(d3_ModelListHead);
	}
	while (d3_AnimListHead != d3_AnimListSentinel) {
		d3_ReleaseAnim(d3_AnimListHead, 1);
	}
	m_pool_free_all((struct M_POOL_BLOCK**) &d3_RenderNodePool);
	d3_DestroySkySystem();
	d3s_ReleaseCache();
	d3_ShutdownNoop();
	d3_ReleaseAllRenderTextures();
	d3_ResetLightBuffers();
	d3_ObjectBasePathDir = 0;
	d3_ShutdownFinalNoop();
}

#endif
