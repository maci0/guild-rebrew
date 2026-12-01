#ifdef REBREW_GOLD
#define VA_67530C 0x5f1294
#define VA_675310 0x5f1298
#define VA_6B5C54 0x631084
#define VA_6B5C58 0x631088
#else
#define VA_67530C 0x67530c
#define VA_675310 0x675310
#define VA_6B5C54 0x6b5c54
#define VA_6B5C58 0x6b5c58
#endif

#if defined(REBREW_GOLDDE)
#define GRID_CACHE_X 0x620284
#define GRID_CACHE_Y 0x620288
#define UNIVERSE_CACHE_A 0x65ef74
#define UNIVERSE_CACHE_B 0x65ef78
#else
#define GRID_CACHE_X VA_67530C
#define GRID_CACHE_Y VA_675310
#define UNIVERSE_CACHE_A VA_6B5C54
#define UNIVERSE_CACHE_B VA_6B5C58
#endif

/* ADDRESS: GOLD 0x0040af90 */
/* ADDRESS: GOLDTL 0x0040bdc0 */
/* ADDRESS: GOLDDE 0x0040acc0 */
void __cdecl ch_ResetGridAndUniverseCache(void)
{
	*(int*) GRID_CACHE_X = -1;
	*(int*) GRID_CACHE_Y = -1;
	*(int*) UNIVERSE_CACHE_A = 0;
	*(int*) UNIVERSE_CACHE_B = 0;
}
