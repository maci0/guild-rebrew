#ifdef REBREW_GOLD
#define VA_7E46C0 0x760640
#define VA_7E5FC0 0x761f40
#else
#define VA_7E46C0 0x7e46c0
#define VA_7E5FC0 0x7e5fc0
#endif

#if defined(REBREW_GOLDDETL)
#define SCENE_OBJECT_CACHE 0x78c800
#define SCENE_OBJECT_CACHE_END 0x78e100
#else
#define SCENE_OBJECT_CACHE VA_7E46C0
#define SCENE_OBJECT_CACHE_END VA_7E5FC0
#endif

/* ADDRESS: GOLD 0x0052e1a0 */
/* ADDRESS: GOLDTL 0x00533880 */
/* ADDRESS: GOLDDETL 0x0051c170 */
/* ADDRESS: GOLDDE 0x0052e170 */
void d3_ClearSceneObjectCache(void)
{
	int a;

	for (a = SCENE_OBJECT_CACHE; a < SCENE_OBJECT_CACHE_END; a += 0xc8) {
		*(int*) a = 0;
	}
}
