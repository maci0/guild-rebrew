/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
extern int d3d_PresentWindow;
/* clang-format on */
typedef void(__stdcall* D3_PRESENT_FN)(void*, int, int, int, int);

#define PRESENT_SURFACE ((int) &d3d_PresentWindow)

/* ADDRESS: GOLDDETL 0x00419950 */
void d3_PresentFrame(void)
{
	void* obj;

	obj = d3_Direct3DDevice8;
	((D3_PRESENT_FN) ((int*) *(int*) obj)[0xf])(obj, 0, 0, *(int*) PRESENT_SURFACE, 0);
}
