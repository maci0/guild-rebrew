#include "Develop/Units/d3/d3_camera.h"

void __cdecl d3_BuildViewMatrix(void*, char*, int, void*);
void __cdecl d3_MatrixToEulerAngles(void*, int);

/* ADDRESS: GOLD 0x00458900 */
void __cdecl fcn_00458900(void* a1, int a2)
{
	char buf[0x40];

	d3_BuildViewMatrix(a1, (*(unsigned char*) ((char*) a1 + 0x210) & 0x80) ? 0 : d3_ActiveCamera,
	    1, buf);
	d3_MatrixToEulerAngles(buf, a2);
}
