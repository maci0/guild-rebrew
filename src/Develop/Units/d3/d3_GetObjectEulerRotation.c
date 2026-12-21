#include "Develop/Units/d3/d3_camera.h"

#if defined(REBREW_GOLD)
void d3_BuildViewMatrix(void*, char*, int, void*);
void d3_MatrixToEulerAngles(void*, int);

/* ADDRESS: GOLD 0x00458900 */
/* ADDRESS: GOLDDE 0x00458910 */
void d3_GetObjectEulerRotation(void* obj, int out_angles)
{
	char view_matrix[0x40];

	d3_BuildViewMatrix(obj, (*(unsigned char*) ((char*) obj + 0x210) & 0x80) ? 0 : d3_ActiveCamera, 1, view_matrix);
	d3_MatrixToEulerAngles(view_matrix, out_angles);
}
#else
void d3_ComposeObserverMatrix(void*, char*, int, void*);
void d3_MatrixToEulerAngles(void*, int);

/* ADDRESS: GOLDDETL 0x0044aaf0 */
void d3_GetObjectEulerRotation(void* obj, int out_angles)
{
	char view_matrix[0x40];

	d3_ComposeObserverMatrix(
		obj,
		(*(unsigned char*) ((char*) obj + 0x214) & 0x20) ? 0 : d3_ActiveCamera,
		1,
		view_matrix
	);
	d3_MatrixToEulerAngles(view_matrix, out_angles);
}
#endif
