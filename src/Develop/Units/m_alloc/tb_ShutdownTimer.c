__declspec(dllimport) unsigned int __stdcall timeKillEvent(unsigned int);
__declspec(dllimport) unsigned int __stdcall timeEndPeriod(unsigned int);
extern unsigned int tb_TimeCaps[2]; extern int tb_TimerId;

typedef unsigned int (__stdcall* MM_TIME_KILL_EVENT_FN)(unsigned int);
typedef unsigned int (__stdcall* MM_TIME_END_PERIOD_FN)(unsigned int);

/* ADDRESS: GOLDDE 0x00427c30 */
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
