

#include "Develop/Units/d2.v1/d2_window_view.h"





// SIZE 0x3cc

#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d3/d3_object.h"
extern int d3_ActiveScene;
extern int d3_CurrentFloor;
extern int g_773d8c;
extern char s_6ab7e4[];
extern char s_6ab7cc[];
extern char s_6ab7ac[];
extern char s_6ab790[];
extern char s_6ab778[];
extern char s_6ab764[];
extern char s_6ab748[];
extern char s_6ab728[];
extern char s_6ab710[];
extern char s_6ab6f8[];
extern char s_6ab6e4[];
extern char s_6ab6d0[];

int __cdecl d2_CreateWindow(int, int, int, int, int);
void __cdecl d2_SetElementFont(int, int);
int __cdecl main_RunFrameLoop(void*, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d3sm_GetMemorySize(int);
int __cdecl d3_GetTerrainMemorySize(int, int);
int __cdecl d3_GetAnimSize(char*);
int __cdecl ch_CountCharacters(int, int);
int __cdecl d2_UpdateWindowDrag(char*);
void __cdecl d2_CloseWindow(int);

void __cdecl d2_ShowMemoryStats(void)
{
	D2_WIN* w;
	int h;
	int total;
	int n;
	int v;
	char* p;

	h = d2_CreateWindow(0x20, 0x60, 0x280, 0x190, 0x414);
	d2_SetElementFont(((D2_WIN*)d2_Windows)[h].slot, 0x54);
	while (main_RunFrameLoop((void*) d2_ShowMemoryStats, 0x657c7) != 0) {
		w = &((D2_WIN*)d2_Windows)[h];
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		d2_CurrentWindowId = h;
		io_AppendText((char*) ((int) "$C"));
		io_AppendText((char*) ((int) s_6ab7e4));
		total = d3_GetSceneMemorySize(0x1ff, 0x80, 0);
		io_AppendText((char*) ((int) s_6ab7cc), total);
		v = d3_GetSceneMemorySize(0x1ff, 1, 0);
		total += v;
		io_AppendText((char*) ((int) s_6ab7ac), v);
		v = d3_GetSceneMemorySize(0x1ff, 2, 0);
		total += v;
		io_AppendText((char*) ((int) s_6ab790), v);
		v = d3sm_GetMemorySize(*(int*) (((char*)d3_ActiveScene) + 0xb0));
		total += v;
		io_AppendText((char*) ((int) s_6ab778), v);
		v = d3_GetTerrainMemorySize(d3_CurrentFloor, 1);
		total += v;
		io_AppendText((char*) ((int) s_6ab764), v);
		v = d3_GetSceneMemorySize(0x1ff, 0x28, 0);
		total += v;
		io_AppendText((char*) ((int) s_6ab748), v);
		n = 0;
		for (p = g_1042320; p != g_1052a40; p = *(char**) (p + 0x160)) {
			n += d3_GetAnimSize(p);
		}
		io_AppendText((char*) ((int) s_6ab728), n);
		io_AppendText((char*) ((int) s_6ab710), total);
		io_AppendText((char*) ((int) s_6ab6f8), ch_CountCharacters(-1, 1));
		io_AppendText((char*) ((int) s_6ab6e4), gm_EntityCount);
		io_AppendText((char*) ((int) s_6ab6d0), g_773d8c);
		d2_UpdateWindowDrag((char*)w);
	}
	d2_CloseWindow(h);
}
