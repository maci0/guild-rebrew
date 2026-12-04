#include "Develop/Units/d3/d3_object.h"
extern char d3_Initialized;


void __cdecl d3_RenderFrame(int, int, int);

#if defined(REBREW_GOLD)
void __cdecl d3_ClearViewport(void*);
void __cdecl d3_ClearSoftwareViewport(void*, unsigned char, unsigned char, unsigned char);
#define d3_Initialized (*(char*)0x633451)
#endif

/* ADDRESS: GOLD 0x00448a50 */
/* ADDRESS: GOLDDE 0x0043c460 */
void __cdecl d3_RenderDefaultFrame(void)
{
	if (d3_Initialized == 0) {
		return;
	}
	if (*&d3_SceneRenderLock > 0) {
		return;
	}
#if defined(REBREW_GOLD)
	if (*(unsigned char*)0x633450) {
		d3_ClearViewport((void*)0xfc2930);
	} else if (!*(unsigned char*)0x631222) {
		unsigned int c = *(unsigned int*)0x6334a0;
		d3_ClearSoftwareViewport((void*)0xfc2930, *(unsigned char*)0x6334a2,
		    (((unsigned short)c) >> 8), c);
	}
#endif
	d3_RenderFrame(0x40, 1, 1);
}
