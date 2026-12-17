typedef int(__stdcall* Fn1)(void* self);

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern unsigned long d3_LastReleaseRefCount;

/* ADDRESS: GOLDTL 0x00452300 */
/* ADDRESS: GOLDDETL 0x00447bb0 */
void d3_ReleaseRenderVertexBuffer(void)
{
	while (d3_SceneRenderListHead != d3_SceneRenderListTailSentinel) {
		d3_FreeMeshObject(d3_SceneRenderListHead);
	}
	(*(int*) &d3_LastReleaseRefCount) =
		((Fn1) ((void**) *(*(void***) &tp_d3_RenderVertexBuffer))[2])((*(void***) &tp_d3_RenderVertexBuffer));
	(*(void***) &tp_d3_RenderVertexBuffer) = 0;
}
