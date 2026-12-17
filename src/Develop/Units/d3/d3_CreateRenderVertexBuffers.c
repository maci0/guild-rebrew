/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */

typedef struct {
	int(*pad[0x17]);
	int(__stdcall* setup)(void*, int, int, int, int, int);
} d3_CreateRenderVertexBuffers_vtbl;
/* SIZE 0x60 */

/* ADDRESS: GOLDDETL 0x00416480 */
void d3_CreateRenderVertexBuffers(void)
{
	void* obj;
	d3_CreateRenderVertexBuffers_vtbl* vt;

	obj = d3_Direct3DDevice8;
	vt = (d3_CreateRenderVertexBuffers_vtbl*) *(int**) obj;
	vt->setup(obj, 0xa00, 0x208, 0x44, 0, (int) &d3_RainVertexBuffer);
	obj = d3_Direct3DDevice8;
	vt = (d3_CreateRenderVertexBuffers_vtbl*) *(int**) obj;
	vt->setup(obj, 0x1500, 0x208, 0x144, 0, (int) &d3_SnowVertexBuffer);
}
