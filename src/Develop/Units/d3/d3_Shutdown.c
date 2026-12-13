void d3_ShutdownShadowSystem(void);
extern unsigned char g_633451;
extern unsigned char g_63345c;
extern unsigned int g_633dc4;
extern char *g_633448;
extern int g_633444;
extern char g_fd7c20;
extern char g_fe7420;
extern char *g_fc52f0;
extern char g_fc2700;
extern char *g_fb98f4;
extern char g_fb9280;
extern int g_6338c4;
extern char *g_633738;
extern char *g_633dd4;
extern char *g_5fb5b0;
extern char *g_fc2ffc;
extern char g_fc4a40;
extern char *g_fc26e0;
extern char g_fe7440;
extern int g_fb9900;
extern int g_fb9904;
extern void *g_fb9908;
extern void *g_fc2de0;
extern void *g_fe75c0;
extern void *g_fba940;
#ifdef REBREW_GOLD
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_animation.h"
void d3_SelectSceneContext(int, int);
void d3_DisposeObject(char*);
void d3_DestroyEffect(char*);
void d3_DestroyFloor(char*);
void d3_DestroySky(char*);
void d3_DestroyAllEffects(void);
void d3_DestroyActiveSky(void);
void d3_ShutdownFloorTiles(void);
void d3_ResetGeometryScratchState(void);
void d3d_ReleaseRenderDevice(void);
void dd_ReleaseDisplayResources(void);

/* ADDRESS: GOLD 0x0043c240 */
void d3_Shutdown(void)
{
    int saved;
    int i;
    char *context;
    char *temp;

    if (g_633451 == 0) {
        return;
    }
    g_633451 = 0;
    saved = g_633444;
    (*(int **)(g_633448 + 0x1ec))[0x3f] = (g_633dc4 >> 4) * 25;
    (*(int **)(g_633448 + 0x1ec))[0x40] = g_633dc4 * 2;
    d3_DisposeObject(g_633448);
    g_633448 = 0;
    i = 0;
    context = &g_fd7c20;
    do {
        if (i != saved && *(int *)context != 0) {
            d3_SelectSceneContext(i, 1);
            while ((temp = g_fc52f0) != &g_fc2700) {
                d3_DisposeObject(temp);
            }
            g_6338c4 = 0;
            while ((temp = g_fb98f4) != &g_fb9280) {
                d3_DestroyEffect(temp);
            }
            temp = g_633738;
            if (temp != 0) {
                d3_DestroyFloor(temp);
                g_633738 = 0;
            }
            temp = g_633dd4;
            if (temp != 0) {
                d3_DestroySky(temp);
                g_633dd4 = 0;
            }
            temp = *(char **)(g_5fb5b0 + 0x3c8);
            if (temp != 0) {
                m_FreeTracked(temp);
                *(char **)(g_5fb5b0 + 0x3c8) = 0;
            }
        }
        context += 0x3e0;
        i++;
    } while ((int)context < (int)&g_fe7420);
    if (saved != g_633444) {
        d3_SelectSceneContext(saved, 1);
    }
    while ((temp = g_fc52f0) != &g_fc2700) {
        d3_DisposeObject(temp);
    }
    temp = g_633738;
    if (temp != 0) {
        d3_DestroyFloor(temp);
        g_633738 = 0;
    }
    temp = g_633dd4;
    if (temp != 0) {
        d3_DestroySky(temp);
        g_633dd4 = 0;
    }
    d3_DestroyAllEffects();
    temp = *(char **)(g_5fb5b0 + 0x3c8);
    if (temp != 0) {
        m_FreeTracked(temp);
        *(char **)(g_5fb5b0 + 0x3c8) = 0;
    }
    while ((temp = g_fc2ffc) != &g_fc4a40) {
        (*(void (**)(char *))(temp + 0x1e8))(temp);
    }
    while ((temp = g_fc26e0) != &g_fe7440) {
        d3_ReleaseAnim(temp, 1);
    }
    if (g_fb9900 != 0 && (temp = (char *)g_fb9908) != 0) {
        m_FreeTracked(temp);
        g_fb9908 = 0;
        g_fb9900 = 0;
        g_fb9904 = 0;
    }
    m_FreeTracked(g_fc2de0);
    g_fc2de0 = 0;
    m_FreeTracked(g_fe75c0);
    g_fe75c0 = 0;
    d3_DestroyActiveSky();
    d3_ShutdownShadowSystem();
    d3_ShutdownFloorTiles();
    d3_ReleaseAllRenderTextures();
    d3_ResetGeometryScratchState();
    g_fba940 = 0;
    if (g_63345c != 0) {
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
