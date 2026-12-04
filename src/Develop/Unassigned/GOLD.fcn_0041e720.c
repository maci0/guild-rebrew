#include "Develop/Units/d3/d3_object.h"
/* ADDRESS: GOLD 0x0041e720 */
// fcn_0041e720: if(arg) *(void**)0x146356c = arg->vtable[2](arg).

void __cdecl dd_ReleaseSurface(void* a)
{
	if (a != 0) {
		*(void**) &dd_ComResult = ((void* (__stdcall*)(void*)) (*(void***) a)[2])(a);
	}
}
