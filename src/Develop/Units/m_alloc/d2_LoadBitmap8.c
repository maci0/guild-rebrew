#include "Develop/Units/d2.v1/client_dialog_helpers.h"
extern char str_gfx_bitmap[];

void* __cdecl m_alloc(unsigned int, char*);
unsigned char __cdecl d2_GetBMPData(void* a0, void* a1, int a3);


/* ADDRESS: GOLDTL 0x00475740 */
void* __cdecl d2_LoadBitmap8(void* src)
{
	unsigned int dim;
	void* p;

	dim = d2_ReadBmpDimensions(src);
	if (dim == 0)
		return 0;
	p = m_alloc((dim >> 16) * (dim & 0xffff), str_gfx_bitmap);
	d2_GetBMPData(src, p, 1);
	return p;
}
