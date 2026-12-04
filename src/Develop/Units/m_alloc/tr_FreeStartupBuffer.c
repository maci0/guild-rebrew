#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern char* err_TraceStackEnd;
extern char* err_TraceStackBase;

/* ADDRESS: GOLD 0x0042ebc0 */
/* ADDRESS: GOLDTL 0x0042e0e0 */
/* ADDRESS: GOLDDE 0x00427eb0 */
void __cdecl tr_FreeStartupBuffer(void)
{
	if (err_TraceStackBase != 0 && err_TraceStackBase >= err_TraceStackTop) {
		m_FreeTracked(err_TraceStackBase);
		err_TraceStackTop = 0;
		err_TraceStackEnd = 0;
		err_TraceStackBase = 0;
		return;
	}
	__asm { int 3 }
}
