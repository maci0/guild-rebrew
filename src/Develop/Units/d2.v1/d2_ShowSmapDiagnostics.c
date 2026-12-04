

#include <string.h>

#include "Develop/Units/d2.v1/d2_window_view.h"





// SIZE 0x3cc

#include "Develop/client_types.h"

extern int d3_ActiveScene;
extern int d2_SmapDebugObjectCount;
extern char* d2_SmapDebugObjects[];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char s_6ab5f8[];
extern char s_6ab5cc[];
extern char s_6ab588[];

int __cdecl d2_CreateWindow(int, int, int, int, int);
void __cdecl d2_SetElementFont(int, int);
void __cdecl d3_VisitSceneObjects(char*, int, int, void*, int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d3_TransformPoint(char*, char*, float*);
char __cdecl d3sm_3D2SuperMap(char*, float*, int*, int*, int*);
int __cdecl main_RunFrameLoop(void*, int);
int __cdecl d2_UpdateWindowDrag(char*);
void __cdecl d2_CloseWindow(int);

void __cdecl d2_ShowSmapDiagnostics(void)
{
	int w;
	int x;
	int y;
	int z;
	float v[4];
	char buf[0x80];
	int i;
	char* map;
	char* e;
	int c;
	D2_WIN* win;

	w = d2_CreateWindow(0x20, 0x60, 0x280, 0x190, 0x414);
	d2_SetElementFont(((D2_WIN*)d2_Windows)[w].slot, 0x54);
	d2_SmapDebugObjectCount = 0;
	d3_VisitSceneObjects(((char*)d3_ActiveScene), 0, 0x100, (void*) d2_CollectDebugObject, 0);
	io_AppendText(s_6ab5f8);
	io_AppendText(s_6ab5cc);
	for (i = 0; i < d2_SmapDebugObjectCount; i++) {
		memset(buf, 0, sizeof(buf));
		d2_CurrentWindowId = w;
		map = *(char**) (((char*)d3_ActiveScene) + 0xb0);
		e = d2_SmapDebugObjects[i];
		d3_TransformPoint(e, e + 0x4c, v);
		if (map != 0 && d3sm_3D2SuperMap(map, v, &x, &y, &z)) {
			c = *(int*) (*(char**) (map + 0x24) + (*(int*) (map + 0x20) * y + x) * 28);
			if (c == 0 || c == 10) {
				strcat(buf, "smap-pos is blocked  ");
			}
		}
		else {
			strcat(buf, "No smap or pos out of range  ");
		}
		io_AppendText(s_6ab588, d2_SmapDebugObjects[i], buf);
	}
	if (main_RunFrameLoop((void*) d2_ShowSmapDiagnostics, 0x657c7) != 0) {
		win = &((D2_WIN*)d2_Windows)[w];
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
			d2_UpdateWindowDrag((char*)win);
		} while (main_RunFrameLoop((void*) d2_ShowSmapDiagnostics, 0x657c7) != 0);
	}
	d2_CloseWindow(w);
}
