#if defined(REBREW_GOLDDE)
#define SCENE_OBJECT_CACHE 0x78c800
#define SCENE_OBJECT_CACHE_END 0x78e100
#else
#define SCENE_OBJECT_CACHE 0x7e46c0
#define SCENE_OBJECT_CACHE_END 0x7e5fc0
#endif

/* ADDRESS: GOLDTL 0x00533880 */
/* ADDRESS: GOLDDE 0x0051c170 */
void __cdecl d3_ClearSceneObjectCache(void)
{
	int a;

	for (a = SCENE_OBJECT_CACHE; a < SCENE_OBJECT_CACHE_END; a += 0xc8) {
		*(int*) a = 0;
	}
}
