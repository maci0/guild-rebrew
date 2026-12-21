#include "Develop/Units/d2.v1/d2_gui.h"

#include <stdio.h>

/* SIZE 0x7c */
typedef struct {
	int who;
	char pad4[0x7c - 4];
} Msg;

extern char str_gamedata_network_s_SAV[];
extern char str_gamedata_network_s_SRV[];
extern unsigned char gm_PlayerCount;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/vfs/txt_text_entries.h"

void main_PumpWindowMessages(void);
void cm_StepCommandQueue(void);
void cm_RequestSysMessage(int kind, Msg* m);
void sv_WaitForNetworkSync(int v);

/* ADDRESS: GOLD 0x00511300 */
/* ADDRESS: GOLDTL 0x00514a20 */
/* ADDRESS: GOLDDETL 0x004ff4c0 */
/* ADDRESS: GOLDDE 0x005112d0 */
int ls_LoadNetworkGame(char* name)
{
	Msg msg;
	char save[260];
	char path[260];
	char text[512];

	sprintf(path, str_gamedata_network_s_SAV, name);
	sprintf(text, txt_TextEntries[7352], gm_PlayerCount);
	d2_ShowNetworkLoadStatus((unsigned int) text);
	nt_NetSyncFlags = 0;
	do {
		main_PumpWindowMessages();
		cm_StepCommandQueue();
	} while (nt_NetSyncFlags == 0);
	if (nt_NetSyncFlags & 1) {
		sprintf(save, str_gamedata_network_s_SRV, name);
		d2_ShowNetworkLoadStatus((unsigned int) txt_TextEntries[7348]);
		if (ls_SendGame(save) == 0) {
			return 1;
		}
		if (nt_NetSyncFlags & 1) {
			msg.who = gm_PlayerCount;
			cm_RequestSysMessage(6, &msg);
		}
	}
	while (!(nt_NetSyncFlags & 4)) {
		main_PumpWindowMessages();
		cm_StepCommandQueue();
	}
	((int (*)(char*, int)) ls_LoadSavegame)(path, 5);
	sv_WaitForNetworkSync(0x24087);
	d2_ShowNetworkLoadStatus((unsigned int) txt_TextEntries[7351]);
	init_LocalData();
	d2_SuppressOverlay = 0;
	return 0;
}
#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* Reference gap only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_774949[3];
#elif defined(REBREW_GOLD)
unsigned char _dpad_6f258d[3];
#elif defined(REBREW_GOLDDETL)
unsigned char _dpad_71da65[3];
#endif
