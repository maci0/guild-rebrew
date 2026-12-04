#if defined(REBREW_GOLDDE)
#define SCENE_CONTEXT_START 0xfe8240
#define SCENE_CONTEXT_END 0xff7940
#define SCENE_LAST_FRAME_TICK 0x66138c
#define SCENE_FRAME_COUNT 0x661390
#define SCENE_FRAME_RATE 0x661368
#define SCENE_LAST_SHORT_TICK 0x661394
#define SCENE_SHORT_COUNT 0x661398
#define SCENE_SHORT_RATE 0x66136c
#else
#define SCENE_CONTEXT_START 0x1043340
#define SCENE_CONTEXT_END 0x1052a40
#define SCENE_LAST_FRAME_TICK 0x6b806c
#define SCENE_FRAME_COUNT 0x6b8070
#define SCENE_FRAME_RATE 0x6b8048
#define SCENE_LAST_SHORT_TICK 0x6b8074
#define SCENE_SHORT_COUNT 0x6b8078
#define SCENE_SHORT_RATE 0x6b804c
#endif

extern int d3_ActiveScene;
extern char d3_SceneObjectSentinel[];
extern unsigned int tb_TimerDelay;
extern volatile int gm_GameTicks;
extern int d3_CurrentContextIndex;
extern int d3_ActiveCamera;
extern int d3_SceneRenderLock;
extern char g_6b8018;

void __cdecl d3_UpdateTextureScrollOffsets(unsigned int now);
char __cdecl d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (__cdecl* cb)(char*, void*), void* ctx);
char __cdecl d3_UpdateSceneObjectAnimCallback(char* node, void* ctx);
void __cdecl d3_IncrementScenePass(int mode);


typedef struct {
	char* node;
	char pad[0x3d8];
} D3_SCENE_CTX_ENTRY;
/* SIZE 0x3dc */


#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043e4d0 */
int __cdecl d3_UpdateScene(void)
{
	/* stub */
	return 0;
}
#else
/* Flushes cached timing and walks the scene tree, then refreshes both
 * frame-rate counters. Re-entrant calls only run the trailing mode hook. */
/* ADDRESS: GOLDTL 0x0043b170 */
/* ADDRESS: GOLDDE 0x00433f30 */
void __cdecl d3_UpdateScene(unsigned int flags, char force, unsigned int mode, char deep)
{
	if (d3_SceneRenderLock < 0) {
		d3_SceneRenderLock = 0;
	}
	if (!g_6b8018 || d3_SceneRenderLock != 0 || !d3_ActiveCamera) {
		return;
	}
	d3_SceneRenderLock = 1;
	if (force) {
		unsigned int now;
		unsigned int elapsed;
		unsigned int frames;
		unsigned int scale;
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
							d3_VisitSceneObjects((char*) d3_ActiveScene, node, fl, d3_UpdateSceneObjectAnimCallback, (void*) (now | 0x80000000));
							node = *(char**) (node + 0x1f4);
						} while (node != d3_SceneObjectSentinel);
					}
				}
				i++;
				entry++;
			} while ((int) entry < (int) SCENE_CONTEXT_END);
		}
		scale = tb_TimerDelay;
		elapsed = now - *(unsigned int*) SCENE_LAST_FRAME_TICK;
		frames = ++*(unsigned int*) SCENE_FRAME_COUNT;
		if (elapsed > 60 && elapsed > 0) {
			*(unsigned int*) SCENE_FRAME_COUNT = 0;
			*(unsigned int*) SCENE_LAST_FRAME_TICK = now;
			*(unsigned int*) SCENE_FRAME_RATE = frames * 1000 / (elapsed * scale);
		}
		elapsed = now - *(unsigned int*) SCENE_LAST_SHORT_TICK;
		frames = ++*(unsigned int*) SCENE_SHORT_COUNT;
		if (elapsed > 10 && elapsed > 0) {
			*(unsigned int*) SCENE_SHORT_COUNT = 0;
			*(unsigned int*) SCENE_LAST_SHORT_TICK = now;
			*(unsigned int*) SCENE_SHORT_RATE = frames * 1000 / (elapsed * scale);
		}
	}
	d3_IncrementScenePass(mode);
	d3_SceneRenderLock--;
}
#endif
