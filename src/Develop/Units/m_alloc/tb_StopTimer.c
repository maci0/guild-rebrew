__declspec(dllimport) unsigned int __stdcall timeKillEvent(unsigned int);
__declspec(dllimport) unsigned int __stdcall timeEndPeriod(unsigned int);
extern unsigned int tb_TimeCaps[2];
extern int tb_TimerId;

/* ADDRESS: GOLD 0x0042e940 */
void tb_StopTimer(void)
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
