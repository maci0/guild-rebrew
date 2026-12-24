/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/nt_connection.h"
/* clang-format on */
extern char hst_HistoryTextActive;

__declspec(dllimport) unsigned long __stdcall GetTickCount(void);
void cm_RequestSysMessage(int, int*);
void cm_StepCommandQueue(void);

/* ADDRESS: GOLDDETL 0x004a1dc0 */
/* ADDRESS: GOLDDE 0x004b3960 */
void hst_ShowDueHistoryScroll(int mode)
{
	int buf[0x1f];

	if (((*(unsigned char*) &nt_NetSyncFlags) & 8) != 0 || nt_ClientSocket == -1) {
		buf[0] = GetTickCount();
		cm_RequestSysMessage(5, buf);
	}
	while (hst_DueHistoryScrollActive != 0 && nt_ConnectionClosed == 0) {
		cm_StepCommandQueue();
	}
	if (nt_ConnectionClosed == 0 && hst_HistoryTextActive != 0) {
		if (hst_HistoryTextActive == 1) {
			hst_ShowDueTextScroll();
		}
		else if (hst_HistoryTextActive == 2) {
			d2_ShowHistoryScrollDialog(mode);
		}
	}
}
