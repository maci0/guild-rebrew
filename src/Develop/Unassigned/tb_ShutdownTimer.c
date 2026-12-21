#include "Develop/Units/m_alloc/m_alloc.h"
__declspec(dllimport) unsigned int __stdcall timeKillEvent(unsigned int);
__declspec(dllimport) unsigned int __stdcall timeEndPeriod(unsigned int);

/* ADDRESS: GOLDTL 0x0042de60 */
/* ADDRESS: GOLDDETL 0x00427c30 */
/* ADDRESS: GOLDDE 0x0042e940 */
void tb_ShutdownTimer(void)
{
	int r;

	if (*(int*) &tb_TimerId != 0) {
		r = timeKillEvent(*(int*) &tb_TimerId);
		if (r == 0) {
			*(int*) &tb_TimerId = r;
		}
	}
	timeEndPeriod(*(int*) &tb_TimeCaps + 5);
}
