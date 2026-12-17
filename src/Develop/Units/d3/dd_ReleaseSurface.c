/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
/* ADDRESS: GOLD 0x0041e720 */
/* dd_ReleaseSurface: if(arg) *(void**)0x146356c = arg->vtable[2](arg). */

void dd_ReleaseSurface(void* a)
{
	if (a != 0) {
		*(void**) &dd_ComResult = ((void*(__stdcall*) (void*) )(*(void***) a)[2])(a);
	}
}
