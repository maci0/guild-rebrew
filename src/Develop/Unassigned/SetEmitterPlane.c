extern char g_6b7e98[];
extern char g_676b64[];


int __cdecl m_is_tracked(void* p);
void __cdecl evt_LogScriptError(void* vm, int line, char* file);

#if defined(REBREW_GOLD)
#include "Develop/Units/m_alloc/m_alloc_checks.h"
extern char* evt_CurrentScript;
#define g_6b7e98 evt_CurrentScript
#define g_676b64 (*(char*) 0x5f2ae4)
#define m_is_tracked m_is_tracked
#define EMITTER_PLANE 0x9c
#else
#define EMITTER_PLANE 0xa4
#endif

/* ADDRESS: GOLDTL 0x00410380 */
/* ADDRESS: GOLDDE 0x0040f180 */
int __cdecl SetEmitterPlane(void** pp, int* normalX, int* normalY, int* normalZ, int* distance)
{
	void* obj;
	float scaledX;
	float scaledY;
	float scaledZ;

	obj = *pp;
	if (!m_is_tracked(obj)) {
		evt_LogScriptError(*(void**) &g_6b7e98,
			*(int*) ((char*) *(void**) &g_6b7e98 + 0x118), (char*) &g_676b64);
		return 0;
	}
	scaledY = (float) *normalY * 0.01f;
	scaledZ = (float) *normalZ * 0.01f;
	scaledX = (float) *normalX * 0.01f;
	*(float*) ((char*) obj + EMITTER_PLANE) = scaledX;
	*(float*) ((char*) obj + EMITTER_PLANE + 4) = scaledY;
	*(float*) ((char*) obj + EMITTER_PLANE + 8) = scaledZ;
	*(float*) ((char*) obj + EMITTER_PLANE + 12) = (float) *distance;
	return 0;
}
