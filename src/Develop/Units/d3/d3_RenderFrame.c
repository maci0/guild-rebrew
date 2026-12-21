#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

void d3_RenderScene(void*, void*);
void d3_UpdateScene(void*, void*, int, int);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043e680 */
/* ADDRESS: GOLDDE 0x0043e680 */
void d3_RenderFrame(int pass, int overlay, int mode)
{
	d3_RenderScene((void*) pass, (void*) overlay);
	d3_UpdateScene((void*) pass, (void*) overlay, mode, 1);
}
#else
/* ADDRESS: GOLDTL 0x0043b320 */
/* ADDRESS: GOLDDETL 0x004340e0 */
void d3_RenderFrame(void* renderPass, void* overlay, int mode)
{
	d3_RenderScene(renderPass, overlay);
	d3_RenderedFaceCount = 0;
	d3_FrameFaceCount = 0;
	d3_FrameVertexCount = 0;
	d3_RenderedVertexCount = 0;
	d3_UpdateScene(renderPass, overlay, mode, 1);
}
#endif
