#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_camera.h"
extern void* d3_RenderNodePool;

float d3_CalcFloorFogDistance();
void d3_SetFogRange(float, float);

typedef void (*MaterialStateFn)(unsigned char, unsigned char, int, unsigned char, unsigned char);
typedef void (*BeginPassFn)(unsigned char, int, char);
extern int d3_FogColor;
#if defined(REBREW_GOLDDETL)
#define g_1042a00 g_fe7900
#define g_1052bb0 g_ff7ab0
#endif
extern int g_1042a00, g_1052bb0;
#if defined(REBREW_GOLD)

void d3_ClearViewport(void*);
void d3_ClearSoftwareViewport(void*, unsigned char, unsigned char, unsigned char);
void d3_RenderFloor(void*, unsigned char);
void d3_CollectFlaggedObjects(void);
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*callback)(char*, void*), void* context);
char d3_RenderSceneObject(char*, void*);
char d3_RenderMirroredObject(char*, void*);
void d3_UpdateAndRenderEffect(char*);
void d3_RenderSky(void*);
void d3_UpdateSceneOverlayObjects(void);
void d3_FlushRenderQueues(void);
extern float flt_1_0000ep10;

extern unsigned char g_633450, g_6334a2, d3_FogEnabled, d3_FloorFogClampEnabled;
extern char d3_Initialized;
extern unsigned char g_fe7670, g_fe7671, g_fb9928;
extern char* d3_SceneRenderListHead;
extern int d3_ActiveScene;
extern void *g_633448, *g_63344c;
extern void* d3_ActiveSky;
extern int d3_ViewportRect[4];
extern char d3_SceneRenderListTailSentinel[], g_fb9900[];
extern unsigned int g_6334a0;
extern int g_633b08, d3_FrameUpdatedObjectCount, g_633498, g_633494;
extern int g_fb9904, g_fb9908;
extern float g_fc5338, d3_FrameMinDepth, d3_SceneFogEnd, d3_SceneFogStart;
extern int g_633470, g_633488, g_633474, g_633484, g_633478, d3_LastFramePolyCount, g_633480;
extern int g_fc2dcc, g_fe75b0, g_fc7b60, g_fc2dc4, d3_TextureSwitchCount, d3_FrameTextureBytes;
/* ADDRESS: GOLD 0x0043e200 */
/* ADDRESS: GOLDDE 0x0043e200 */
void d3_RenderScene(unsigned int pass, int overlay)
{
	char* p;
	char* next;
	char* object;
	unsigned char hardware;
	float distance;
	float density;
	if (d3_SceneRenderLock < 0) {
		d3_SceneRenderLock = 0;
	}
	if (!d3_Initialized || d3_SceneRenderLock || !d3_ActiveCamera) {
		return;
	}
	hardware = g_633450;
	d3_SceneRenderLock = 1;
	if (hardware) {
		d3_ClearViewport(d3_ViewportRect);
	}
	else {
		d3_ClearSoftwareViewport(d3_ViewportRect, (g_6334a0 >> 16) & 0xff, (g_6334a0 >> 8) & 0xff, g_6334a0 & 0xff);
	}
	object = g_633448;
	g_633b08 = 0;
	d3_FrameUpdatedObjectCount = 0;
	g_fc5338 = 0.0f;
	d3_FrameMinDepth = 10000000000.0f;
	*(int*) (*(char**) (object + 0x1ec) + 0x100) = 0;
	object = g_633448;
	*(int*) (*(char**) (object + 0x1ec) + 0xfc) = 0;
	if ((void*) d3_CurrentFloor) {
		if (d3_FogEnabled && d3_FloorFogClampEnabled) {
			object = d3_ActiveCamera;
			distance = d3_CalcFloorFogDistance((void*) d3_CurrentFloor, object + 0x4c, object + 0x18c);
			if (distance < d3_SceneFogEnd) {
				density = (1.0f - (d3_SceneFogEnd - distance) / d3_SceneFogEnd) * d3_SceneFogStart;
				d3_SetFogRange(density, distance);
			}
			else {
				d3_SetFogRange(d3_SceneFogStart, d3_SceneFogEnd);
			}
		}
		d3_RenderFloor((void*) d3_CurrentFloor, overlay);
	}
	g_63344c = 0;
	d3_CollectFlaggedObjects();
	g_633498 = 0;
	g_633494 = 0;
	d3_VisitSceneObjects((char*) d3_ActiveScene, 0, pass, d3_RenderSceneObject, 0);
	object = g_633448;
	if (*(int*) (*(char**) (object + 0x1ec) + 0x100) > 0 && (g_fe7671 & 7)) {
		d3_RenderSceneObject(object, 0);
	}
	p = d3_SceneRenderListHead;
	if (p != d3_SceneRenderListTailSentinel) {
		do {
			next = *(char**) (p + 0x314);
			d3_UpdateAndRenderEffect(p);
			p = next;
		} while (next != d3_SceneRenderListTailSentinel);
	}
	if (d3_ActiveSky) {
		d3_RenderSky(d3_ActiveSky);
	}
	if ((unsigned char) overlay) {
		d3_UpdateSceneOverlayObjects();
	}
	if ((g_fe7670 & 0x40) == 0x40 && g_63344c && g_fb9904 && g_fb9908 && (g_fb9928 & 1)) {
		d3_VisitSceneObjects((char*) d3_ActiveScene, 0, pass, d3_RenderMirroredObject, g_fb9900);
	}
	if (d3_FrameMinDepth == 10000000000.0f) {
		d3_FrameMinDepth = 0.0f;
	}
	g_633470 = g_fc2dcc;
	g_633488 = g_fe75b0;
	g_633474 = g_fc7b60;
	g_633484 = g_fc2dc4;
	object = *(char**) ((char*) g_633448 + 0x1cc);
	g_633478 = *(int*) (object + 0xc);
	d3_FlushRenderQueues();
	g_633480 = d3_FrameTextureBytes;
	d3_LastFramePolyCount = d3_TextureSwitchCount;
	--d3_SceneRenderLock;
}
#else
int m_pool_clear();
int d3_EndScenePass();
void d3_SetRenderMaterialState(
	unsigned char alpha,
	unsigned char flags,
	int color,
	unsigned char test,
	unsigned char cull
);
int d3_RenderRootSceneObjects();
int d3_RenderWaterFloorCells();
int d3_RenderFloorTerrain();
int d3_UpdateFloorVisibility();
void d3_BeginScenePass(unsigned char fog, int color, char light);
void d3_CollectSceneLights(int ctx, unsigned char mask);
void d3_UpdateSceneLightFlickers(void);
int d3_SelectActiveObjectLights();
int d3_RenderPlanarReflections();
int d3_RenderSceneList();
int d3_BuildSceneShadows();
int d3_RenderShadowPatches();
int d3_UpdateAndRenderSky();

typedef struct D3_SCENE_DEVICE D3_SCENE_DEVICE;
typedef struct D3_SCENE_DEVICE_VTBL {
	char pad0[0x90];
	int(__stdcall* Clear)(D3_SCENE_DEVICE* self, int count, void* rects, int flags, int color, float z, int stencil);
	int(__stdcall* SetTransform)(D3_SCENE_DEVICE* self, int state, void* m);
	char pad98[0xc8 - 0x98];
	int(__stdcall* SetRenderState)(D3_SCENE_DEVICE* self, int state, int value);
	char padcc[0xf4 - 0xcc];
	int(__stdcall* SetTexture)(D3_SCENE_DEVICE* self, int stage, int tex);
} D3_SCENE_DEVICE_VTBL;
struct D3_SCENE_DEVICE {
	D3_SCENE_DEVICE_VTBL* vtbl;
};

typedef struct D3_SCENE_MESH D3_SCENE_MESH;
typedef struct D3_SCENE_MESH_VTBL {
	void* QueryInterface;
	void* AddRef;
	void* Release;
	int(__stdcall* DrawSubset)(D3_SCENE_MESH* self, int i);
} D3_SCENE_MESH_VTBL;
struct D3_SCENE_MESH {
	D3_SCENE_MESH_VTBL* vtbl;
};

extern void* d3_Direct3DDevice8;
extern char d3_Initialized, d3_FogEnabled, d3_FloorFogClampEnabled;
extern float d3_SceneFogEnd, d3_SceneFogStart, d3_FrameMinDepth, flt_1_0000ep10;
extern int d3_ActiveSky, d3_FrameUpdatedObjectCount, d3_RenderedFaceCount, d3_FrameFaceCount, d3_FrameVertexCount,
	d3_AuxiliaryFrameStat;
extern void* d3_AlphaRenderListHead;
extern char* d3_VisibleObjectListHead;
extern char d3_RenderQualityFlags[1];
extern unsigned char d3_CullDisabled;
#define DEV_43ad20 ((D3_SCENE_DEVICE*) d3_Direct3DDevice8)

extern int d3_ViewportRect[4];
extern float d3_FrameMaxDepth, d3_FogStart, d3_FogEnd;
extern float d3_ReflectionMatrix[16], d3_ReflectionNormalMatrix[16];
extern int d3_RenderedRootObjectCount, d3_LastRenderedVertexCount, d3_RenderedVertexCount;
extern int d3_LastRenderedFaceCount, d3_LastSceneStat, d3_LastFrameFaceCount, d3_LastSceneAuxStat;
extern int d3_PlanarReflectionTarget, d3_LastFramePolyCount;
/* ADDRESS: GOLDTL 0x0043ad20 */
/* ADDRESS: GOLDDETL 0x00433ae0 */
void d3_RenderScene(unsigned int pass, int update_animated_materials)
{
	int v3;
	int cull_mode;
	int* outer;
	int* drawNode;
	float fogDistance;

	if (d3_SceneRenderLock < 0) {
		d3_SceneRenderLock = 0;
	}
	if (d3_Initialized && !d3_SceneRenderLock && *(int*) &d3_ActiveCamera) {
		cull_mode = 3;
		d3_SceneRenderLock = 1;
		DEV_43ad20->vtbl->Clear(DEV_43ad20, 1, d3_ViewportRect, 3, d3_FogColor, 1.0f, 0);
		d3_FrameMaxDepth = 0.0f;
		d3_FrameMinDepth = 10000000000.0f;
		if (*(int*) &d3_CurrentFloor) {
			d3_UpdateFloorVisibility(*(int*) &d3_CurrentFloor);
		}
		*(int*) &d3_PlanarReflectionTarget = 0;
		d3_CollectSceneLights(*(int*) &d3_ActiveCamera, ((unsigned char) d3_RenderQualityFlags[0] & 0x1c) != 0);
		if ((char) update_animated_materials) {
			d3_UpdateSceneLightFlickers();
		}
		if ((unsigned char) d3_RenderQualityFlags[0] & 0x1c) {
			d3_BuildSceneShadows();
		}
		if (*(int*) &d3_CurrentFloor) {
			if (d3_FogEnabled && d3_FloorFogClampEnabled) {
				fogDistance = d3_CalcFloorFogDistance(
					*(int*) &d3_CurrentFloor,
					*(int*) &d3_ActiveCamera + 0x4c,
					*(int*) &d3_ActiveCamera + 0x18c
				);
				if (fogDistance < d3_SceneFogEnd) {
					d3_SetFogRange(
						(1.0f - (d3_SceneFogEnd - fogDistance) / d3_SceneFogEnd) * d3_SceneFogStart,
						fogDistance
					);
				}
				else {
					d3_SetFogRange(d3_SceneFogStart, d3_SceneFogEnd);
				}
			}
			DEV_43ad20->vtbl->SetRenderState(DEV_43ad20, 0x24, *(int*) &d3_FogStart);
			DEV_43ad20->vtbl->SetRenderState(DEV_43ad20, 0x25, *(int*) &d3_FogEnd);
		}
		DEV_43ad20->vtbl->SetRenderState(DEV_43ad20, 0x8b, -1);
		((BeginPassFn) d3_BeginScenePass)(d3_FogEnabled, d3_FogColor, 1);
		if (d3_ActiveSky) {
			d3_UpdateAndRenderSky(d3_ActiveSky);
		}
		if (*(int*) &d3_CurrentFloor) {
			d3_RenderFloorTerrain(*(int*) &d3_CurrentFloor);
		}
		*(int*) &d3_RenderedRootObjectCount = 0;
		d3_FrameUpdatedObjectCount = 0;
		DEV_43ad20->vtbl->SetRenderState(DEV_43ad20, 0x89, 1);
		v3 = (int) d3_VisibleObjectListHead;
		while (v3) {
			d3_RenderRootSceneObjects(v3, 0);
			v3 = *(int*) (v3 + 0x1f0);
		}
		if (*(int*) &d3_PlanarReflectionTarget) {
			d3_RenderPlanarReflections(*(int*) &d3_PlanarReflectionTarget);
		}
		for (outer = d3_AlphaRenderListHead; outer; outer = (int*) outer[10]) {
			DEV_43ad20->vtbl->SetTransform(DEV_43ad20, 0x100, (void*) outer[1]);
			if ((outer[6] & 0x80000000) != 0) {
				d3_SelectActiveObjectLights(
					outer[4],
					outer[5],
					*(int*) (*outer + 0x1cc) + 0x280,
					(int) d3_ReflectionMatrix,
					(int) d3_ReflectionNormalMatrix
				);
			}
			else {
				d3_SelectActiveObjectLights(outer[4], outer[5], *(int*) (*outer + 0x1cc) + 0x280, 0, 0);
			}
			drawNode = outer;
			do {
				v3 = drawNode[3];
				DEV_43ad20->vtbl->SetTexture(DEV_43ad20, 0, *(int*) (v3 + 0x50));
				((MaterialStateFn) d3_SetRenderMaterialState)(
					((unsigned char*) drawNode)[0x1c],
					((*(unsigned char*) (v3 + 0x54) & 1) << 1) | (((unsigned char*) drawNode)[0x1e] & 1),
					drawNode[8],
					(((unsigned char*) drawNode)[0x1e] >> 1) & 1,
					(*(unsigned char*) (v3 + 0x54) >> 3) & 1
				);
				if (!(*(unsigned char*) (v3 + 0x54) & 8) &&
					((unsigned int) drawNode[6] >> 0x1b & 1) != (unsigned int) (cull_mode == 2)) {
					cull_mode = (~drawNode[6] & 0x8000000U | 0x10000000) >> 0x1b;
					DEV_43ad20->vtbl->SetRenderState(DEV_43ad20, 0x16, cull_mode);
				}
				((D3_SCENE_MESH*) drawNode[2])->vtbl->DrawSubset((D3_SCENE_MESH*) drawNode[2], drawNode[6] & 0x7ffffff);
				drawNode = (int*) drawNode[9];
			} while (drawNode);
		}
		DEV_43ad20->vtbl->SetRenderState(DEV_43ad20, 0x16, (d3_CullDisabled == 0) * 2 + 1);
		DEV_43ad20->vtbl->SetRenderState(DEV_43ad20, 0x89, 0);
		if ((unsigned char) d3_RenderQualityFlags[0] & 0x1c) {
			d3_RenderShadowPatches(*(int*) &d3_ActiveCamera);
		}
		if (*(int*) &d3_CurrentFloor) {
			d3_RenderWaterFloorCells(*(int*) &d3_CurrentFloor, update_animated_materials);
		}
		m_pool_clear((int) &d3_RenderNodePool);
		d3_AlphaRenderListHead = 0;
		d3_RenderSceneList();
		d3_EndScenePass();
		if (d3_FrameMinDepth == flt_1_0000ep10) {
			d3_FrameMinDepth = 0.0f;
		}

		d3_LastRenderedFaceCount = d3_RenderedFaceCount;
		d3_LastRenderedVertexCount = d3_RenderedVertexCount;
		d3_LastFrameFaceCount = d3_FrameFaceCount;
		d3_LastFramePolyCount = d3_FrameVertexCount;
		d3_LastSceneStat = g_1042a00;
		d3_AuxiliaryFrameStat = 0;
		d3_LastSceneAuxStat = g_1052bb0;
		d3_SceneRenderLock--;
	}
}
#endif
