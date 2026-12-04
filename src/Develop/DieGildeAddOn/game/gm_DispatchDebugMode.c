#include "Develop/Units/m_alloc/m_alloc.h"
extern unsigned char io_LastKeyScancode;
extern int gm_CachedDebugMode;

extern void __cdecl gm_DispatchDebugSubsystemKeys(void);
#include "Develop/DieGildeAddOn/game/spiel.h"

/* Mode byte g_14cf950 selects O/P/R; every other value re-dispatches the
 * cached mode in g_77480c. */
/* ADDRESS: GOLDTL 0x005365d0 */
void __cdecl gm_DispatchDebugMode(void)
{
	switch (io_LastKeyScancode) {
	case 0x4f:
		gm_CachedDebugMode = 1;
		break;
	case 0x50:
		gm_CachedDebugMode = 2;
		break;
	case 0x52:
		gm_CachedDebugMode = 0;
		break;
	}
	if (gm_CachedDebugMode == 0) {
		gm_DispatchDebugSubsystemKeys();
	} else if (gm_CachedDebugMode == 1) {
		gm_DispatchDebugActionKeys();
	} else if (gm_CachedDebugMode == 2) {
		d2_DispatchDebugHotkey();
	}
}
