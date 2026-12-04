

#include "Develop/Units/d2.v1/d2_window_view.h"





// SIZE 0x3cc

#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
extern char s_6ab6b8[];
extern char s_6ab67c[];
extern char s_6ab63c[];
extern char s_6ab624[];
extern char s_6ab610[];

int __cdecl d2_CreateWindow(int, int, int, int, int);
void __cdecl d2_SetElementFont(int, int);
int __cdecl main_RunFrameLoop(void*, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl evt_CountActiveScripts(void);
int __cdecl sprintf(char*, const char*, ...);
int __cdecl d2_UpdateWindowDrag(char*);
void __cdecl d2_CloseWindow(int);

void __cdecl d2_ShowScriptMemory(void)
{
	D2_WIN* w;
	char buf[0x100];
	int h;
	int total;
	int i;
	EVT_SCRIPT_RECORD* e;

	h = d2_CreateWindow(0x20, 0x60, 0x280, 0x190, 0x414);
	d2_SetElementFont(((D2_WIN*)d2_Windows)[h].slot, 0x54);
	while (main_RunFrameLoop((void*) d2_ShowScriptMemory, 0x657c7) != 0) {
		w = &((D2_WIN*)d2_Windows)[h];
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		d2_CurrentWindowId = h;
		io_AppendText((char*) "$C");
		io_AppendText((char*) s_6ab6b8, evt_CountActiveScripts());
		io_AppendText((char*) s_6ab67c);
		io_AppendText((char*) s_6ab63c);
		total = 0;
		for (i = 0; i < 128; i++) {
			e = (EVT_SCRIPT_RECORD*) (evt_ScriptSlots + i * 0xc98);
			if ((((char *) e)[0] != 0 && e->f_100 != -1) || (e->f_124 & 1)) {
				sprintf(buf, s_6ab624, e->f_100, e, e->f_110, e->f_114, evt_CalcScriptMemSize(e));
				io_AppendText((char*) buf);
				total += evt_CalcScriptMemSize(e);
			}
		}
		io_AppendText((char*) s_6ab610, total);
		d2_UpdateWindowDrag((char*)w);
	}
	d2_CloseWindow(h);
}
