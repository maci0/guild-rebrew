typedef struct IRes IRes;
/* SIZE 0xc */
typedef struct {
	void* slots[2];
	unsigned long(__stdcall* Release)(IRes*);
} IResVtbl;
/* SIZE 0x4 */
struct IRes {
	IResVtbl* v;
};

extern unsigned long d3_LastReleaseRefCount;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_mesh.h"
#include "Develop/Units/d3/d3_object.h"

void d3_ReleaseSkyDomeBuffers(int a);
void d3_SelectSceneContext(int a, int b);
void d3_RebuildFloorMeshes(int a);
void d3_CreateSkyDomeBuffers(int a);
#include "Develop/Units/d3/client_lighting.h"

/* ADDRESS: GOLDTL 0x0043b360 */
/* ADDRESS: GOLDDETL 0x00434120 */
char d3_ResetDeviceObjects(void)
{
	char* o;
	int saved;
	int i;
	char r;

	r = 0;
	d3_ReleaseVertexBufferPtr();
	for (o = d3_ModelListHead; o != d3_ModelListSentinel; o = *(char**) (o + 0x1f8)) {
		if (((D3_MESH*) o)->blendedMesh != 0) {
			d3_LastReleaseRefCount =
				((IRes*) ((D3_MESH*) o)->blendedMesh)->v->Release((IRes*) ((D3_MESH*) o)->blendedMesh);
			((D3_MESH*) o)->blendedMesh = 0;
		}
	}
	if (d3_CurrentFloor != 0) {
		d3_ReleaseTerrainSurfaces(d3_CurrentFloor);
	}
	if (d3_ActiveSky != 0) {
		d3_ReleaseSkyDomeBuffers(d3_ActiveSky);
	}
	d3_ResetSceneAuxSlots();
	saved = d3_CurrentContextIndex;
	for (i = 0; i < 0x40; i++) {
		if (i != saved) {
			d3_SelectSceneContext(i, 1);
			if (d3_CurrentFloor != 0) {
				d3_ReleaseTerrainSurfaces(d3_CurrentFloor);
			}
			if (d3_ActiveSky != 0) {
				d3_ReleaseSkyDomeBuffers(d3_ActiveSky);
			}
			d3_ResetSceneAuxSlots();
		}
	}
	d3_SelectSceneContext(saved, 1);
	d3_ReleaseAllShadowTextures();
	d3_InvalidateDeviceResources();
	d3_ResetGraphicsDevice();
	if (d3_TestCooperativeLevel() == 0) {
		d3_RestoreDeviceResources();
		d3_ResetRenderStates(0);
		d3_AllocRenderVertexBuffer();
		if (d3_CurrentFloor != 0) {
			d3_RebuildFloorMeshes(d3_CurrentFloor);
		}
		if (d3_ActiveSky != 0) {
			d3_CreateSkyDomeBuffers(d3_ActiveSky);
		}
		d3_AllocShadowTextures();
		for (i = 0; i < 0x40; i++) {
			if (i != saved) {
				d3_SelectSceneContext(i, 1);
				if (d3_CurrentFloor != 0) {
					d3_RebuildFloorMeshes(d3_CurrentFloor);
					UpdateSceneLighting(1);
				}
				if (d3_ActiveSky != 0) {
					d3_CreateSkyDomeBuffers(d3_ActiveSky);
				}
			}
		}
		d3_SelectSceneContext(saved, 1);
		UpdateSceneLighting(1);
		r = 1;
	}
	return r;
}
