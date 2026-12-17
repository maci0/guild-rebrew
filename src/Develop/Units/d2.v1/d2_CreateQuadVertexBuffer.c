/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */
extern int tp_d2_QuadVertexBuffer;

typedef int(__stdcall* D2_QUAD_VB_FN)(void*, int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x0046b440 */
int d2_CreateQuadVertexBuffer(void)
{
	void* obj;

	obj = d3_Direct3DDevice8;
	return ((D2_QUAD_VB_FN) ((int*) *(int*)
								 obj)[0x5c / 4])(obj, 0x2a000, 0x228, 0x144, 0, (int) &tp_d2_QuadVertexBuffer) >= 0;
}
