/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */
typedef void(__stdcall* D3_PRESENT_FN)(void*, int, int, int, int);

#if defined(REBREW_GOLDDETL)
#define PRESENT_SURFACE 0x1473630
#else
#define PRESENT_SURFACE 0x14ce730
#endif

/* ADDRESS: GOLDDETL 0x00419950 */
void d3_PresentFrame(void)
{
	void* obj;

	obj = d3_Direct3DDevice8;
	((D3_PRESENT_FN) ((int*) *(int*) obj)[0xf])(obj, 0, 0, *(int*) PRESENT_SURFACE, 0);
}
