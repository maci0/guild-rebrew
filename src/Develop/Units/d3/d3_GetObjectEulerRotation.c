#include "Develop/Units/d3/d3_camera.h"


#if defined(REBREW_GOLD)
void d3_BuildViewMatrix(void*, char*, int, void*);
void d3_MatrixToEulerAngles(void*, int);

/* ADDRESS: GOLD 0x00458900 */
void d3_GetObjectEulerRotation(void* a1, int a2)
{
	char buf[0x40];

	d3_BuildViewMatrix(a1, (*(unsigned char*) ((char*) a1 + 0x210) & 0x80) ? 0 : d3_ActiveCamera,
	    1, buf);
	d3_MatrixToEulerAngles(buf, a2);
}
#else
void d3_ComposeObserverMatrix(void*, char*, int, void*);
void d3_MatrixToEulerAngles(void*, int);

/* ADDRESS: GOLDDE 0x0044aaf0 */
void d3_GetObjectEulerRotation(void* obj, int a2)
{
	char buf[0x40];

	d3_ComposeObserverMatrix(obj, (*(unsigned char*) ((char*) obj + 0x214) & 0x20) ? 0 : d3_ActiveCamera,
	    1, buf);
	d3_MatrixToEulerAngles(buf, a2);
}
#endif
