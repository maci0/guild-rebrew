#ifdef REBREW_GOLD
#include "Develop/Units/m_alloc/m_alloc.h"
void __cdecl d3_SelectSceneContext(int, int);
void __cdecl d3_DisposeObject(char*);
void __cdecl d3_DestroyEffect(char*);
void __cdecl d3_DestroyFloor(char*);
void __cdecl d3_DestroySky(char*);
void __cdecl d3_DestroyAllEffects(void);
void __cdecl d3_ReleaseAnim(char*, char);
void __cdecl d3_DestroyActiveSky(void);
void __cdecl d3_ShutdownFloorTiles(void);
void __cdecl d3_ResetGeometryScratchState(void);
void __cdecl d3d_ReleaseRenderDevice(void);
void __cdecl dd_ReleaseDisplayResources(void);

/* ADDRESS: GOLD 0x0043c240 */
void __cdecl d3_Shutdown(void)
{
    int saved;
    int i;
    char* context;

    if (*(unsigned char*)0x633451 == 0) {
        return;
    }
    *(unsigned char*)0x633451 = 0;
    *(unsigned int*)(*(char**)(*(char**)0x633448 + 0x1ec) + 0xfc) = (*(unsigned int*)0x633dc4 >> 4) * 25;
    saved = *(int*)0x633444;
    *(unsigned int*)(*(char**)(*(char**)0x633448 + 0x1ec) + 0x100) = *(unsigned int*)0x633dc4 * 2;
    d3_DisposeObject(*(char**)0x633448);
    *(char**)0x633448 = 0;
    context = (char*)0xfd7c20;
    for (i = 0; i < 64; ++i, context += 0x3e0) {
        if (i != saved && *(int*)context != 0) {
            d3_SelectSceneContext(i, 1);
            while (*(char**)0xfc52f0 != (char*)0xfc2700) {
                d3_DisposeObject(*(char**)0xfc52f0);
            }
            *(int*)0x6338c4 = 0;
            while (*(char**)0xfb98f4 != (char*)0xfb9280) {
                d3_DestroyEffect(*(char**)0xfb98f4);
            }
            if (*(char**)0x633738 != 0) {
                d3_DestroyFloor(*(char**)0x633738);
                *(char**)0x633738 = 0;
            }
            if (*(char**)0x633dd4 != 0) {
                d3_DestroySky(*(char**)0x633dd4);
                *(char**)0x633dd4 = 0;
            }
            if (*(void**)(*(char**)0x5fb5b0 + 0x3c8) != 0) {
                m_FreeTracked(*(void**)(*(char**)0x5fb5b0 + 0x3c8));
                *(void**)(*(char**)0x5fb5b0 + 0x3c8) = 0;
            }
        }
    }
    if (saved != *(int*)0x633444) {
        d3_SelectSceneContext(saved, 1);
    }
    while (*(char**)0xfc52f0 != (char*)0xfc2700) {
        d3_DisposeObject(*(char**)0xfc52f0);
    }
    if (*(char**)0x633738 != 0) {
        d3_DestroyFloor(*(char**)0x633738);
        *(char**)0x633738 = 0;
    }
    if (*(char**)0x633dd4 != 0) {
        d3_DestroySky(*(char**)0x633dd4);
        *(char**)0x633dd4 = 0;
    }
    d3_DestroyAllEffects();
    if (*(void**)(*(char**)0x5fb5b0 + 0x3c8) != 0) {
        m_FreeTracked(*(void**)(*(char**)0x5fb5b0 + 0x3c8));
        *(void**)(*(char**)0x5fb5b0 + 0x3c8) = 0;
    }
    while (*(char**)0xfc2ffc != (char*)0xfc4a40) {
        (*(void (__cdecl**)(char*))(*(char**)0xfc2ffc + 0x1e8))(*(char**)0xfc2ffc);
    }
    while (*(char**)0xfc26e0 != (char*)0xfe7440) {
        d3_ReleaseAnim(*(char**)0xfc26e0, 1);
    }
    if (*(int*)0xfb9900 != 0 && *(void**)0xfb9908 != 0) {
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
    ((void (__cdecl*)(void))0x45aed0)();
    d3_ShutdownFloorTiles();
    ((void (__cdecl*)(void))0x45fcf0)();
    d3_ResetGeometryScratchState();
    *(int*)0xfba940 = 0;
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
// SIZE 0x3dc

typedef void (__cdecl* node_fn_439490)(char* node);

extern char d3_Initialized;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern Slot_1043340 g_1043340[64];
extern int d3_MegaCamera;
extern int d3_CurrentFloor;
extern int d3_ActiveScene;
extern int d3_RenderNodePool;

void __cdecl d3_SelectSceneContext(int a, int b);
void __cdecl d3_DisposeObject(char* p);
void __cdecl d3_FreeMeshObject(char* p);
void __cdecl d3_ReleaseRenderDeviceContext(int a);
void __cdecl d3_FreeSkyDome(int a);
void __cdecl m_FreeTracked(void* p);
void __cdecl d3_ReleaseRenderVertexBuffer(void);
#include "Develop/Units/d3/d3_animation.h"
void __cdecl m_pool_free_all(int* p);
void __cdecl d3_DestroySkySystem(void);
void __cdecl d3s_ReleaseCache(void);
void __cdecl d3_ShutdownNoop(void);
void __cdecl d3_ReleaseAllRenderTextures(void);
void __cdecl d3_ResetLightBuffers(void);
void __cdecl d3_ShutdownFinalNoop(void);

/* ADDRESS: GOLDTL 0x00439490 */
/* ADDRESS: GOLDDE 0x004323a0 */
void __cdecl d3_Shutdown(void)
{
	int saved;
	int i;

	if (d3_Initialized == 0) {
		return;
	}
	saved = d3_CurrentContextIndex;
	d3_Initialized = 0;
	for (i = 0; i < 64; i++) {
		if (i != saved && ((Slot_439490*)g_1043340)[i].used != 0) {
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
	while (g_1042c38 != d3_ModelListSentinel) {
		(*(node_fn_439490*) (g_1042c38 + 0x1ec))(g_1042c38);
	}
	while (g_1042320 != d3_AnimListSentinel) {
		d3_ReleaseAnim(g_1042320, 1);
	}
	m_pool_free_all(&d3_RenderNodePool);
	d3_DestroySkySystem();
	d3s_ReleaseCache();
	d3_ShutdownNoop();
	d3_ReleaseAllRenderTextures();
	d3_ResetLightBuffers();
	d3_ObjectBasePathDir = 0;
	d3_ShutdownFinalNoop();
}

#endif
