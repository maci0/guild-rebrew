#if defined(REBREW_GOLDDE)
#define GRID_CACHE_X 0x620284
#define GRID_CACHE_Y 0x620288
#define UNIVERSE_CACHE_A 0x65ef74
#define UNIVERSE_CACHE_B 0x65ef78
#else
#define GRID_CACHE_X 0x67530c
#define GRID_CACHE_Y 0x675310
#define UNIVERSE_CACHE_A 0x6b5c54
#define UNIVERSE_CACHE_B 0x6b5c58
#endif

/* ADDRESS: GOLDTL 0x0040bdc0 */
/* ADDRESS: GOLDDE 0x0040acc0 */
void __cdecl ch_ResetGridAndUniverseCache(void)
{
	*(int*) GRID_CACHE_X = -1;
	*(int*) GRID_CACHE_Y = -1;
	*(int*) UNIVERSE_CACHE_A = 0;
	*(int*) UNIVERSE_CACHE_B = 0;
}
