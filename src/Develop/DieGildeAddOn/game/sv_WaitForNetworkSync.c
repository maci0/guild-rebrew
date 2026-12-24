/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"

/* clang-format off */
#include <string.h>
/* clang-format on */

__declspec(dllimport) unsigned int __stdcall timeGetTime(void);
int cm_RequestSysMessage(int, char*);
int d2_OpenMessageBox(int, int);
void d2_SetFormVisibility(int, int);
int cm_GetCommandStatus(int);
void main_RunFrameLoop(int, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x0051dfd0 */
/* ADDRESS: GOLDDE 0x0052fc10 */
void sv_WaitForNetworkSync(int flags)
{
	char buf[0x7c];
	unsigned int start;
	int s;
	int h;

	start = timeGetTime();
	memset(buf, 0, sizeof(buf));
	strcpy(buf, "sv_NetworkSync");
	s = cm_RequestSysMessage(0xe, buf);
	main_LoopFlags = flags;
	flags |= 0x300000;
	h = d2_OpenMessageBox((int) txt_TextEntries[122], 0);
	d2_SetFormVisibility(h, 0);
	while (cm_GetCommandStatus(s) == 0) {
		if (timeGetTime() > start + 0x5dc) {
			d2_SetFormVisibility(h, 1);
		}
		main_RunFrameLoop(0, flags);
	}
	d2_DestroyForm(h);
}
