typedef int(__stdcall* D3_VB_CREATE_FN)(void* self, int len, int usage, int fvf, int pool, void** out);

/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */
extern unsigned int d3_RenderVertexFvf;
extern unsigned int d3_RenderVertexStride;
extern int d3_RenderVertexBufferCapacity;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d3_RenderVertexBufferCursor;

/* ADDRESS: GOLDTL 0x00452360 */
/* ADDRESS: GOLDDETL 0x00447c10 */
void d3_AllocRenderVertexBuffer(void)
{
	((D3_VB_CREATE_FN) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->unk_00[23])(
		((void**) d3_Direct3DDevice8),
		d3_RenderVertexBufferCapacity * (*(int*) &d3_RenderVertexStride),
		0x248,
		(*(int*) &d3_RenderVertexFvf),
		0,
		&tp_d3_RenderVertexBuffer
	);
	d3_RenderVertexBufferCursor = 0;
}
