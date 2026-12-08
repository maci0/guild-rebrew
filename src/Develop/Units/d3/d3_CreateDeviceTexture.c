#include "Develop/Units/d8_vesa/d3d_device_view.h"
typedef int(__stdcall* Fn1)(void* self);

extern unsigned long d3_LastReleaseRefCount;

long __stdcall D3DXCreateTexture(void* dev, int a, int b, int c, int d, int e, int f, void** out);

/* ADDRESS: GOLDTL 0x00437110 */
/* ADDRESS: GOLDDE 0x00430610 */
int d3_CreateDeviceTexture(int size, int a2, int a3, void** out, unsigned char levels)
{
	if (*out != 0) {
		(*(int*)&d3_LastReleaseRefCount) = ((Fn1) (*(void***) *out)[2])(*out);
		*out = 0;
	}
	return D3DXCreateTexture(d3_Direct3DDevice8, size, size, levels + 1, a3, a2, ~a3 & 1, out);
}
