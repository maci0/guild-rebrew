#include "Develop/client_types.h"
extern s_7e46c0 d2_StatusTextObjectCache[32];
#define VA_7E46C0 ((int) d2_StatusTextObjectCache)
#define VA_7E5FC0 ((int) &d2_StatusTextObjectCache + 0x1900)

#if defined(REBREW_GOLDDETL)
#define SCENE_OBJECT_CACHE ((int) d2_StatusTextObjectCache)
#define SCENE_OBJECT_CACHE_END ((int) &d2_StatusTextObjectCache + 0x1900)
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
