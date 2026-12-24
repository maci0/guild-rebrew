/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */
typedef long(__stdcall*
				 CreateVertexBufferFn)(D3D_DEVICE_VIEW*, unsigned int, unsigned long, unsigned long, int, void**);

extern unsigned int d3d_CapsFVFCaps;
extern unsigned int d3_RenderVertexFvf;
extern unsigned int d3_RenderVertexStride;
extern int d3_RenderVertexBufferCapacity;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char d3_SceneRenderListHeadSentinel[];
extern int g_1040954;
extern int g_1040c78;
extern int d3_RenderVertexBufferCursor;

/* ADDRESS: GOLDDETL 0x00447b30 */
void d3_InitRenderVertexBuffer(void)
{
	unsigned int fvf;
	unsigned int stride;

	fvf = ((d3d_CapsFVFCaps & 0x100000) | 0x210000) >> 15;
	d3_RenderVertexFvf = fvf;
	stride = ((fvf & 0x20) | 0x80) >> 3;
	d3_SceneRenderListHead = d3_SceneRenderListTailSentinel;
	g_1040954 = 0;
	g_1040c78 = 0;
	d3_SceneRenderListTail = d3_SceneRenderListHeadSentinel;
	d3_RenderVertexStride = stride;
	((CreateVertexBufferFn) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->unk_00[23])(
		(d3_Direct3DDevice8),
		d3_RenderVertexBufferCapacity * stride,
		0x248,
		fvf,
		0,
		&tp_d3_RenderVertexBuffer
	);
	d3_RenderVertexBufferCursor = 0;
}
