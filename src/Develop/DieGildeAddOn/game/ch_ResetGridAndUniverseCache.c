extern char* ch_PathGridSceneCache;
extern char* ch_RenderContextSceneCache;
extern int ch_RenderSceneId;
extern int ch_RenderSectorId;
#ifdef REBREW_GOLD
#define VA_67530C ((int) &ch_RenderSceneId)
#define VA_675310 ((int) &ch_RenderSectorId)
#define VA_6B5C54 ((int) &ch_PathGridSceneCache)
#define VA_6B5C58 ((int) &ch_RenderContextSceneCache)
#else
#define VA_67530C ((int) &ch_RenderSceneId)
#define VA_675310 ((int) &ch_RenderSectorId)
#define VA_6B5C54 ((int) &ch_PathGridSceneCache)
#define VA_6B5C58 ((int) &ch_RenderContextSceneCache)
#endif

#if defined(REBREW_GOLDDETL)
#define GRID_CACHE_X ((int) &ch_RenderSceneId)
#define GRID_CACHE_Y ((int) &ch_RenderSectorId)
#define UNIVERSE_CACHE_A ((int) &ch_PathGridSceneCache)
#define UNIVERSE_CACHE_B ((int) &ch_RenderContextSceneCache)
#else
#define GRID_CACHE_X VA_67530C
#define GRID_CACHE_Y VA_675310
#define UNIVERSE_CACHE_A VA_6B5C54
#define UNIVERSE_CACHE_B VA_6B5C58
#endif

/* ADDRESS: GOLD 0x0040af90 */
/* ADDRESS: GOLDTL 0x0040bdc0 */
/* ADDRESS: GOLDDETL 0x0040acc0 */
/* ADDRESS: GOLDDE 0x0040af90 */
void ch_ResetGridAndUniverseCache(void)
{
	*(int*) GRID_CACHE_X = -1;
	*(int*) GRID_CACHE_Y = -1;
	*(int*) UNIVERSE_CACHE_A = 0;
	*(int*) UNIVERSE_CACHE_B = 0;
}
