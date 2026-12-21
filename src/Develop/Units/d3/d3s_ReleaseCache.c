/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
typedef struct {
	void* pad[2];
	int(__stdcall* Release)(void*);
} D3S_CACHE_VTBL;
/* SIZE 0xc */

extern unsigned long d3_LastReleaseRefCount;
extern unsigned int d3_ShadowMaxTextureSize;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int* d3_InteriorSupermap;

void gv_Free3Fields(int* slot);

/* ADDRESS: GOLDTL 0x00456cf0 */
/* ADDRESS: GOLDDETL 0x0044c4b0 */
void d3s_ReleaseCache(void)
{
	int a;
	void* o;

	for (a = ((int) &d3_ShadowMaxTextureSize + 0x14); a <= ((int) &d3_ShadowMaxTextureSize + 0x1c); a += 4) {
		o = *(void**) a;
		if (o != 0) {
			(*(int*) &d3_LastReleaseRefCount) = (*(D3S_CACHE_VTBL**) o)->Release(o);
			*(void**) a = 0;
		}
	}
	(*(int*) &d3_ShadowMaxTextureSize) = 0;
	(*(int*) &d3_ShadowTextureSize) = 0;
	d3s_FreeCache();
	if (d3_InteriorSupermap != 0) {
		gv_Free3Fields(d3_InteriorSupermap);
		d3_InteriorSupermap = 0;
	}
}
