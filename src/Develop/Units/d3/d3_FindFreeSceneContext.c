extern char d3_Universes[];
#if defined(REBREW_GOLD)
#define SCENE_CTX_START ((int) &d3_Universes + 0x3d5)
#define SCENE_CTX_END ((int) &d3_Universes + 0xfbd5)
#define SCENE_CTX_STRIDE 0x3e0
#elif defined(REBREW_GOLDDETL)
#define SCENE_CTX_START ((int) &d3_Universes + 0x3d5)
#define SCENE_CTX_END ((int) &d3_Universes + 0xfad5)
#define SCENE_CTX_STRIDE 0x3dc
#else
#define SCENE_CTX_START ((int) &d3_Universes + 0x3d5)
#define SCENE_CTX_END ((int) &d3_Universes + 0xfad5)
#define SCENE_CTX_STRIDE 0x3dc
#endif

/* ADDRESS: GOLDTL 0x00413160 */
/* ADDRESS: GOLDDETL 0x004118d0 */
/* ADDRESS: GOLDDE 0x00411bb0 */
int d3_FindFreeSceneContext(void)
{
	int i;
	int a;

	i = 0;
	for (a = SCENE_CTX_START; a < SCENE_CTX_END; a += SCENE_CTX_STRIDE, i++) {
		if (*(char*) (a - 1) == 0 && *(char*) a == 0) {
			return i;
		}
	}
	return -1;
}
