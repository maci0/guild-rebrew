/* clang-format off */
#include "Develop/Units/d2.v1/d2_window_view.h"
/* clang-format on */

/* SIZE 0x3cc */

/* clang-format off */
#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/client_scene_loader.h"
/* clang-format on */
extern int g_773d8c;

int d2_CreateWindow(int, int, int, int, int);
void d2_SetElementFont(int, int);
int main_RunFrameLoop(void*, int);
int io_AppendText(char*, ...);
int d3sm_GetMemorySize(int);
int d2_UpdateWindowDrag(char*);
void d2_CloseWindow(int);

void d2_ShowMemoryStats(void)
{
	D2_WIN* w;
	int h;
	int total;
	int n;
	int v;
	char* p;

	h = d2_CreateWindow(0x20, 0x60, 0x280, 0x190, 0x414);
	d2_SetElementFont(((D2_WIN*) d2_Windows)[h].slot, 0x54);
	while (main_RunFrameLoop((void*) d2_ShowMemoryStats, 0x657c7) != 0) {
		w = &((D2_WIN*) d2_Windows)[h];
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		d2_CurrentWindowId = h;
		io_AppendText((char*) ((int) "$C"));
		io_AppendText("Memory used in this universe:$A");
		total = d3_GetSceneMemorySize(0x1ff, 0x80, 0);
		io_AppendText("Textures:$4T%i Bytes$A", total);
		v = d3_GetSceneMemorySize(0x1ff, 1, 0);
		total += v;
		io_AppendText("Object-Instances:$4T%i Bytes$A", v);
		v = d3_GetSceneMemorySize(0x1ff, 2, 0);
		total += v;
		io_AppendText("StockObjects:$4T%i Bytes$A", v);
		v = d3sm_GetMemorySize(*(int*) (((char*) d3_ActiveScene) + 0xb0));
		total += v;
		io_AppendText("Supermap:$4T%i Bytes$A", v);
		v = d3_GetTerrainMemorySize((D3_TERRAIN_TEX*) d3_CurrentFloor, 1);
		total += v;
		io_AppendText("Floor:$4T%i Bytes$A", v);
		v = d3_GetSceneMemorySize(0x1ff, 0x28, 0);
		total += v;
		io_AppendText("Animations:$4T%i Bytes$A", v);
		n = 0;
		for (p = d3_AnimListHead; p != d3_AnimListSentinel; p = *(char**) (p + 0x160)) {
			n += d3_GetAnimSize(p);
		}
		io_AppendText("Animations total:$4T%i Bytes$A", n);
		io_AppendText("Total:$4T%i Bytes$2A", total);
		io_AppendText("Charactercount:$4T%i$A", ch_CountCharacters(-1, 1));
		io_AppendText("Playercount:$4T%i$A", gm_EntityCount);
		io_AppendText("Objectcount:$4T%i$A", g_773d8c);
		d2_UpdateWindowDrag((char*) w);
	}
	d2_CloseWindow(h);
}
