/* SIZE 0x2 */
typedef struct {
	unsigned char kind : 5;
	unsigned char f5 : 1;
	unsigned char f6 : 1;
	unsigned char f7 : 1;
	unsigned char g0 : 1;
} Bits;

extern char* evt_CurrentScript;
#include "Develop/Units/m_alloc/m_alloc_checks.h"
void evt_LogScriptError(char* g, int h, const char* msg);

/* Offset of the texture-mode bits in the emitter object. */
#if defined(REBREW_GOLD)
#define TEXTURE_MODE_BITS 0xcc
#else
#define TEXTURE_MODE_BITS 0xd4
#endif

/* ADDRESS: GOLD 0x0040f750 */
/* ADDRESS: GOLDTL 0x00410660 */
/* ADDRESS: GOLDDE 0x0040f460 */
int SetEmitterTextureMode(char** a, unsigned char* k)
{
	char* e;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "invalid object");
		return 0;
	}
	((Bits*) (e + TEXTURE_MODE_BITS))->kind = *k;
	return 0;
}
