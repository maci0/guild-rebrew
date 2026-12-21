/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* SIZE 0x3dc */
typedef struct {
	int used;
	char p4[0x344];
	int res;
#if defined(REBREW_GOLD)
	char p34c[0x94];
#else
	char p34c[0x90];
#endif
} Slot;

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern D3_SCENE_CONTEXT_SLOT d3_SceneContextSlots[64];
extern char* d3_MegaCamera;

void d3_ClearSceneState(void);
void d3_SelectSceneContext(int, int);
void d3_DisposeObject(void*);
void d3_FreeMeshObject(void*);
void d3_ReleaseRenderDeviceContext(int);
void d3_FreeSkyDome(int);
void m_FreeTracked(int);

#if defined(REBREW_GOLD)
void d3_ClearScene(void);
void d3_DestroyEffect(void*);
void d3_DestroyFloor(char*);
void d3_DestroySky(char*);
#define d3_ClearSceneState d3_ClearScene
#define d3_FreeMeshObject d3_DestroyEffect
#define d3_ReleaseRenderDeviceContext(value) d3_DestroyFloor((char*) (value))
#define d3_FreeSkyDome(value) d3_DestroySky((char*) (value))
#endif

/* ADDRESS: GOLD 0x00447e60 */
/* ADDRESS: GOLDTL 0x004437a0 */
/* ADDRESS: GOLDDETL 0x0043bbf0 */
/* ADDRESS: GOLDDE 0x00447e60 */
char d3_DisposeSceneContext(int idx)
{
	int prev;
	char ok;

	ok = 0;
	if (idx >= 0 && idx < 0x40) {
		if (idx != d3_CurrentContextIndex) {
			if (((Slot*) d3_SceneContextSlots)[idx].used != 0) {
				prev = d3_CurrentContextIndex;
				d3_SelectSceneContext(idx, 1);
				while (((void*) d3_ObjectListHead) != &(*d3_SceneObjectSentinel)) {
					d3_DisposeObject((d3_ObjectListHead));
				}
				while (((void*) d3_SceneRenderListHead) != &(*d3_SceneRenderListTailSentinel)) {
					d3_FreeMeshObject((d3_SceneRenderListHead));
				}
				if (d3_CurrentFloor != 0) {
					d3_ReleaseRenderDeviceContext(d3_CurrentFloor);
					d3_CurrentFloor = 0;
				}
				if (d3_ActiveSky != 0) {
					d3_FreeSkyDome(d3_ActiveSky);
					d3_ActiveSky = 0;
				}
				if (((Slot*) d3_SceneContextSlots)[idx].res != 0) {
					m_FreeTracked(((Slot*) d3_SceneContextSlots)[idx].res);
					((Slot*) d3_SceneContextSlots)[idx].res = 0;
				}
				d3_UniverseStateFlags = 0;
				d3_MegaCamera = 0;
				if (prev != d3_CurrentContextIndex) {
					d3_SelectSceneContext(prev, 1);
				}
			}
		}
		else {
			d3_ClearSceneState();
		}
		ok = 1;
	}
	return ok;
}
