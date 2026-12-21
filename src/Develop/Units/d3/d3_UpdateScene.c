/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern char d3_AnimListSentinel[];
#if defined(REBREW_GOLD)
#define SCENE_CONTEXT_START 0xfd7c20
#define SCENE_CONTEXT_END 0xfe7420
#define SCENE_LAST_FRAME_TICK 0x6334a8
#define SCENE_FRAME_COUNT 0x6334ac
#define SCENE_FRAME_RATE 0x63348c
#define SCENE_LAST_SHORT_TICK 0x6334b0
#define SCENE_SHORT_COUNT 0x6334b4
#define SCENE_SHORT_RATE 0x633490
#define SCENE_NODE_NEXT 0x1f0
#define d3_SceneObjectSentinel d3_SceneRootSentinel
#define d3_VisitSceneObjects d3_VisitSceneObjectsUntilStopped
#define d3_UpdateSceneObjectAnimCallback d3_AdvanceSceneObjectAnimation
#define d3_IncrementScenePass d3_ResetSceneState
#define SCENE_CONTEXT_SIZE 0x3e0
char d3_AdvanceSceneObjectAnimation(char* object, void* ctx);
#elif defined(REBREW_GOLDDETL)
#define SCENE_CONTEXT_END ((int) d3_AnimListSentinel)
#define SCENE_CONTEXT_START 0xfe8240
#define SCENE_LAST_FRAME_TICK 0x66138c
#define SCENE_FRAME_COUNT 0x661390
#define SCENE_FRAME_RATE 0x661368
#define SCENE_LAST_SHORT_TICK 0x661394
#define SCENE_SHORT_COUNT 0x661398
#define SCENE_SHORT_RATE 0x66136c
#define SCENE_NODE_NEXT 0x1f4
#define SCENE_CONTEXT_SIZE 0x3dc
#else
#define SCENE_CONTEXT_END ((int) d3_AnimListSentinel)
#define SCENE_CONTEXT_START 0x1043340
#define SCENE_LAST_FRAME_TICK 0x6b806c
#define SCENE_FRAME_COUNT 0x6b8070
#define SCENE_FRAME_RATE 0x6b8048
#define SCENE_LAST_SHORT_TICK 0x6b8074
#define SCENE_SHORT_COUNT 0x6b8078
#define SCENE_SHORT_RATE 0x6b804c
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
		frames = *(unsigned int*) SCENE_FRAME_COUNT + 1;
		elapsed = now - *(unsigned int*) SCENE_LAST_FRAME_TICK;
		node = (char*) tb_TimerDelay;
		*(unsigned int*) SCENE_FRAME_COUNT = frames;
		if (elapsed > 60 && elapsed > 0) {
			*(unsigned int*) SCENE_FRAME_COUNT = 0;
			*(unsigned int*) SCENE_LAST_FRAME_TICK = now;
			*(unsigned int*) SCENE_FRAME_RATE = frames * 1000 / (elapsed * (unsigned int) node);
		}
		frames2 = *(unsigned int*) SCENE_SHORT_COUNT + 1;
		elapsed2 = now - *(unsigned int*) SCENE_LAST_SHORT_TICK;
		*(unsigned int*) SCENE_SHORT_COUNT = frames2;
		if (elapsed2 > 10 && elapsed2 > 0) {
			*(unsigned int*) SCENE_SHORT_COUNT = 0;
			*(unsigned int*) SCENE_LAST_SHORT_TICK = now;
			*(unsigned int*) SCENE_SHORT_RATE = frames2 * 1000 / (elapsed2 * (unsigned int) node);
		}
	}
	d3_IncrementScenePass(mode);
	d3_SceneRenderLock--;
}
