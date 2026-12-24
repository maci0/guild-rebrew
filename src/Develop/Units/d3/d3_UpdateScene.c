/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/Units/d3/d3_object.h"
extern char d3_Universes[];
extern unsigned int d3_SceneFrameRate;
extern unsigned int d3_SceneShortFrameRate;
extern unsigned int d3_SceneFrameCount;
extern unsigned int d3_SceneLastFrameTick;
extern unsigned int d3_SceneLastShortTick;
extern unsigned int d3_SceneShortFrameCount;
/* clang-format on */
extern char d3_AnimListSentinel[];
#if defined(REBREW_GOLD)
#define SCENE_CONTEXT_START ((int) d3_Universes + 0x80)
#define SCENE_CONTEXT_END ((int) &d3_Universes + 0xf880)
#define SCENE_NODE_NEXT 0x1f0
#define d3_SceneObjectSentinel d3_SceneRootSentinel
#define d3_IncrementScenePass d3_ResetSceneState
#define SCENE_CONTEXT_SIZE 0x3e0
char d3_UpdateSceneObjectAnimCallback(char* object, void* ctx);
#elif defined(REBREW_GOLDDETL)
#define SCENE_CONTEXT_END ((int) d3_AnimListSentinel)
#define SCENE_CONTEXT_START ((int) d3_Universes + 0x80)
#define SCENE_NODE_NEXT 0x1f4
#define SCENE_CONTEXT_SIZE 0x3dc
#else
#define SCENE_CONTEXT_END ((int) d3_AnimListSentinel)
#define SCENE_CONTEXT_START ((int) d3_Universes + 0x80)
#define SCENE_NODE_NEXT 0x1f4
#define SCENE_CONTEXT_SIZE 0x3dc
#endif

extern int d3_ActiveScene;
extern volatile int gm_GameTicks;
extern int d3_CurrentContextIndex;
extern char* d3_ActiveCamera;

char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*cb)(char*, void*), void* ctx);
void d3_IncrementScenePass(int mode);

typedef struct {
	char* node;
	char pad[SCENE_CONTEXT_SIZE - 4];
} D3_SCENE_CTX_ENTRY;

/* Flushes cached timing and walks the scene tree, then refreshes both
 * frame-rate counters. Re-entrant calls return before the mode hook. */
/* ADDRESS: GOLD 0x0043e4d0 */
/* ADDRESS: GOLDTL 0x0043b170 */
/* ADDRESS: GOLDDETL 0x00433f30 */
/* ADDRESS: GOLDDE 0x0043e4d0 */
void d3_UpdateScene(unsigned int flags, char force, unsigned int mode, char deep)
{
	if (d3_SceneRenderLock < 0) {
		d3_SceneRenderLock = 0;
	}
	if (!d3_Initialized || d3_SceneRenderLock != 0 || !d3_ActiveCamera) {
		return;
	}
	d3_SceneRenderLock = 1;
	if (force) {
		unsigned int now;
		unsigned int elapsed;
		unsigned int frames;
		unsigned int elapsed2;
		unsigned int frames2;
		unsigned int fl;
		int i;
		D3_SCENE_CTX_ENTRY* entry;
		char* node;

		now = gm_GameTicks;
		d3_UpdateTextureScrollOffsets(now);
		fl = flags | 0x181;
		d3_VisitSceneObjects((char*) d3_ActiveScene, 0, fl, d3_UpdateSceneObjectAnimCallback, (void*) now);
		if (deep) {
			i = 0;
			entry = (D3_SCENE_CTX_ENTRY*) SCENE_CONTEXT_START;
			do {
				if (i != d3_CurrentContextIndex) {
					node = entry->node;
					if (node != 0 && node != d3_SceneObjectSentinel) {
						do {
							d3_VisitSceneObjects(
								(char*) d3_ActiveScene,
								node,
								fl,
								d3_UpdateSceneObjectAnimCallback,
								(void*) (now | 0x80000000)
							);
							node = *(char**) (node + SCENE_NODE_NEXT);
						} while (node != d3_SceneObjectSentinel);
					}
				}
				i++;
				entry++;
			} while ((int) entry < (int) SCENE_CONTEXT_END);
		}
		frames = ++d3_SceneFrameCount;
		elapsed = now - d3_SceneLastFrameTick;
		node = (char*) tb_TimerDelay;
		if (elapsed > 60 && elapsed > 0) {
			d3_SceneFrameCount = 0;
			d3_SceneLastFrameTick = now;
			d3_SceneFrameRate = frames * 1000 / (elapsed * (unsigned int) node);
		}
		frames2 = ++d3_SceneShortFrameCount;
		elapsed2 = now - d3_SceneLastShortTick;
		if (elapsed2 > 10 && elapsed2 > 0) {
			d3_SceneShortFrameCount = 0;
			d3_SceneLastShortTick = now;
			d3_SceneShortFrameRate = frames2 * 1000 / (elapsed2 * (unsigned int) node);
		}
	}
	d3_IncrementScenePass(mode);
	d3_SceneRenderLock--;
}
