#include "Develop/Units/d3/d3_d3d.h"
extern char str_D_develop_Units_d3_d3_d3d_c[];
extern void * d3d_VertexBuffer;

/* ADDRESS: GOLD 0x00437060 */
void __cdecl d3_SetZEnable(unsigned char mode)
{
	if (d3d_Device != 0 && *(int*) 0x633420 != 0 && (*(unsigned char*) 0xfe798d & 0x10) != 0 && mode != *(unsigned char*) 0x63342d) {
		void* obj = d3d_Device;
		int value = (mode != 0) + 1;
		*(int*) 0xfe79a0 = value;
		d3d_LastResult = ((int (__stdcall*)(void*, int, int)) (*(int**) obj)[0x58 / 4])(obj, 7, value);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x2bb, (char*) 0x5fa1b8);
		}
		*(unsigned char*) 0x63342d = mode;
	}
}

#include "Develop/Units/m_alloc/m_alloc.h"
extern int dd_ComResult;

/* Inferred name: releases Gold's depth surface, viewport and rendering device. */
/* ADDRESS: GOLD 0x004370e0 */
void __cdecl d3d_ReleaseRenderDevice(void)
{
    void* object;

    m_FreeTracked(d3d_VertexBuffer);
    object = *(void**)0x633420;
    d3d_VertexBuffer = 0;
    if (object != 0) {
        if (*(void**)0x631208 != 0) {
            void* surf = *(void**)0x631208;
            d3d_LastResult = ((int (__stdcall*)(void*, int, void*))
                (*(void***)surf)[8])(surf, 0, object);
            if (d3d_LastResult != 0)
                d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x2e1, (char*)0x5fa388);
            object = *(void**)0x633420;
        }
        dd_ComResult = ((int (__stdcall*)(void*))(*(void***)object)[2])(object);
        *(void**)0x633420 = 0;
    }
    if (*(void**)0x63341c != 0) {
        object = d3d_Device;
        d3d_LastResult = ((int (__stdcall*)(void*, void*))
            (*(void***)object)[6])(object, *(void**)0x63341c);
        if (d3d_LastResult != 0)
            d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x2e6, (char*)0x5fa348);
        object = *(void**)0x63341c;
        dd_ComResult = ((int (__stdcall*)(void*))(*(void***)object)[2])(object);
        *(void**)0x63341c = 0;
    }
    object = d3d_Device;
    if (object != 0) {
        dd_ComResult = ((int (__stdcall*)(void*))(*(void***)object)[2])(object);
        d3d_Device = 0;
    }
    object = *(void**)0x633414;
    if (object != 0) {
        dd_ComResult = ((int (__stdcall*)(void*))(*(void***)object)[2])(object);
        *(void**)0x633414 = 0;
    }
    *(unsigned char*)0x63342d = 0;
}
