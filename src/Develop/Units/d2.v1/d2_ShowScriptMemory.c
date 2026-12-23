/* clang-format off */
#include "Develop/Units/d2.v1/d2_window_view.h"
/* clang-format on */

/* SIZE 0x3cc */

/* clang-format off */
#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
/* clang-format on */

int d2_CreateWindow(int, int, int, int, int);
void d2_SetElementFont(int, int);
int main_RunFrameLoop(void*, int);
int io_AppendText(char*, ...);
int sprintf(char*, const char*, ...);
int d2_UpdateWindowDrag(char*);
void d2_CloseWindow(int);

void d2_ShowScriptMemory(void)
{
	D2_WIN* w;
	char buf[0x100];
	int h;
	int total;
	int i;
	EVT_SCRIPT_RECORD* e;

	h = d2_CreateWindow(0x20, 0x60, 0x280, 0x190, 0x414);
	d2_SetElementFont(((D2_WIN*) d2_Windows)[h].slot, 0x54);
	while (main_RunFrameLoop((void*) d2_ShowScriptMemory, 0x657c7) != 0) {
		w = &((D2_WIN*) d2_Windows)[h];
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		d2_CurrentWindowId = h;
		io_AppendText("$C");
		io_AppendText("Scripts running no:%i$N", evt_CountActiveScripts());
		io_AppendText("Id       Name     \t\t\t      FunctionCnt  VarCnt   UsedMem$A");
		io_AppendText("============================================================$A");
		total = 0;
		for (i = 0; i < 128; i++) {
			e = (EVT_SCRIPT_RECORD*) (evt_ScriptSlots + i * 0xc98);
			if ((((char*) e)[0] != 0 && e->f_100 != -1) || (e->f_124 & 1)) {
				sprintf(buf, "%i  %s   %i   %i   %i$A", e->f_100, e, e->f_110, e->f_114, evt_CalcScriptMemSize(e));
				io_AppendText(buf);
				total += evt_CalcScriptMemSize(e);
			}
		}
		io_AppendText("Total-Memory:%i$N", total);
		d2_UpdateWindowDrag((char*) w);
	}
	d2_CloseWindow(h);
}
