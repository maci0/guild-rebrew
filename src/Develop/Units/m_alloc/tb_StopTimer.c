/* tb_StopTimer: if (e=[0x6333c8]) and [0x5eb288](e)==0, clear [0x6333c8]; call [0x5eb274]([0xfe7a80]+5). */

#include "Develop/DieGildeAddOn/game/client_timer.h"
int (__stdcall* f1_5eb288)(int);
int (__stdcall* f2_5eb274)(int);

extern unsigned int tb_TimeCaps[2];
void tb_StopTimer(void)
{
	int e;
	e = tb_TimerId;
	if (e != 0) {
		if (((int (__stdcall*)(int)) *(void**) 0x5eb288)(e) == 0) {
			tb_TimerId = e * 0;
		}
	}
	((int (__stdcall*)(int)) *(void**) 0x5eb274)(*(int*) tb_TimeCaps + 5);
}
