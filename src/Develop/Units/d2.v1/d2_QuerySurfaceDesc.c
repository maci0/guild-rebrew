/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
typedef int(__stdcall* DDSURFACE_GETDESC_FN)(void*, int*);

struct DDSURFACE_VTBL {
	char pad[0x58];
	DDSURFACE_GETDESC_FN fn;
};

struct DDSURFACE_OBJ {
	struct DDSURFACE_VTBL* vtbl;
};

/* ADDRESS: GOLD 0x00479110 */
/* ADDRESS: GOLDDE 0x00479120 */
int d2_QuerySurfaceDesc(char* parent, int* out)
{
	struct DDSURFACE_OBJ* obj;
	int result;

	if (*(int*) (parent + 0x20) == 0) {
		return 0;
	}
	*out = 0x7c;
	obj = *(struct DDSURFACE_OBJ**) (parent + 0x20);
	result = obj->vtbl->fn(obj, out);
	return result == 0;
}
