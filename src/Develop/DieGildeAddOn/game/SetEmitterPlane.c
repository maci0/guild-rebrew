extern char str_SetEmitterPlane_invalid_handle[];

int m_is_tracked(void* p);
void evt_LogScriptError(void* vm, int line, char* file);

extern char* evt_CurrentScript;
#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc_checks.h"
/* clang-format on */
#define str_SetEmitterPlane_invalid_handle (*(char*) 0x5f2ae4)
#define m_is_tracked m_is_tracked
#define EMITTER_PLANE 0x9c
#else
#define EMITTER_PLANE 0xa4
#endif

/* ADDRESS: GOLDTL 0x00410380 */
/* ADDRESS: GOLDDETL 0x0040f180 */
int SetEmitterPlane(void** pp, int* normalX, int* normalY, int* normalZ, int* distance)
{
	void* obj;
	float scaledX;
	float scaledY;
	float scaledZ;

	obj = *pp;
	if (!m_is_tracked(obj)) {
		evt_LogScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) ((char*) *(void**) &evt_CurrentScript + 0x118),
			(char*) &str_SetEmitterPlane_invalid_handle
		);
		return 0;
	}
	scaledY = (float) *normalY * 0.01f;
	scaledZ = (float) *normalZ * 0.01f;
	scaledX = (float) *normalX * 0.01f;
	*(float*) ((char*) obj + EMITTER_PLANE) = scaledX;
	*(float*) ((char*) obj + EMITTER_PLANE + 4) = scaledY;
	*(float*) ((char*) obj + EMITTER_PLANE + 8) = scaledZ;
	*(float*) ((char*) obj + EMITTER_PLANE + 12) = *distance;
	return 0;
}
