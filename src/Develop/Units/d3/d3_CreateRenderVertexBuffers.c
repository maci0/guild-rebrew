#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"


typedef struct {
	int (*pad[0x17]);
	int (__stdcall* setup)(void*, int, int, int, int, int);
} fcn_00418680_vtbl;
// SIZE 0x60

/* ADDRESS: GOLDDE 0x00416480 */
void __cdecl d3_CreateRenderVertexBuffers(void)
{
	void* obj;
	fcn_00418680_vtbl* vt;

	obj = d3_Direct3DDevice8;
	vt = (fcn_00418680_vtbl*) *(int**) obj;
	vt->setup(obj, 0xa00, 0x208, 0x44, 0, (int) &d3_RainVertexBuffer);
	obj = d3_Direct3DDevice8;
	vt = (fcn_00418680_vtbl*) *(int**) obj;
	vt->setup(obj, 0x1500, 0x208, 0x144, 0, (int) &d3_SnowVertexBuffer);
}
