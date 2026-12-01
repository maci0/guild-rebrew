

// SIZE 0x3
typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char b;
} Rgb5b4f;

// SIZE 0x1c
typedef struct {
	int type;
	char pad4[0x18];
} Cell5b4f;

typedef struct {
	char pad0[0x20];
	int n;
	Cell5b4f* cells;
	unsigned char* data;
} Map5b4f;

extern int d3_ActiveScene;
extern int main_LoopFlags;
extern int d2_DialogButtonAction;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char g_6abad8[];
extern char g_6ababc[];
extern char g_6abaa8[];
extern char g_6aba94[];
extern char g_6aba80[];
extern char g_6aba70[];
extern char g_6aba5c[];
extern char g_6aba48[];

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_SetFormVisibility(int k, int flag);
void __cdecl d2_ShowSmapDiagnostics(void);
void __cdecl d2_ShowScriptMemory(void);
void __cdecl d2_ShowMemoryStats(void);
void __cdecl d2_ShowLagerInventoryDebug(void);
void __cdecl d2_RunTheatreCutscenePicker(void);
void __cdecl d2_ShowPlayerObjektCounts(void);
void __cdecl d2_ShowCharacterActionDebug(void);
void __cdecl d2_Plot(int, int, unsigned char, unsigned char, unsigned char);
void __cdecl d2_DestroyForm(int);

void __cdecl d2_RunSceneChecker(void)
{
	int frame;
	int h5;
	int h6;
	int h2;
	int h7;
	int h4;
	int h3;
	int h1;
	Rgb5b4f pal[256];
	int t;
	int d;
	Map5b4f* m;
	int i;
	int x;
	int y;
	int type;
	int v;
	int c;
	int k;

	frame = 0;
	t = main_LoopFlags;
	d = d2_LoadForm(0, 0, g_6abad8);
	d2_CenterDialogWindows(d);
	d2_SetForm(d, 0);
	h1 = d2_GetWindowListItem(d, 0, io_AppendText(g_6ababc, 2));
	h2 = d2_GetWindowListItem(d, 0, io_AppendText(g_6abaa8, 2));
	h3 = d2_GetWindowListItem(d, 0, io_AppendText(g_6aba94, 2));
	h4 = d2_GetWindowListItem(d, 0, io_AppendText(g_6aba80, 2));
	h5 = d2_GetWindowListItem(d, 0, io_AppendText(g_6aba70, 2));
	h6 = d2_GetWindowListItem(d, 0, io_AppendText(g_6aba5c, 2));
	h7 = d2_GetWindowListItem(d, 0, io_AppendText(g_6aba48, 2));
	while (main_RunFrameLoop(d2_RunSceneChecker, t) != 0) {
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == h1) {
				d2_ShowSmapDiagnostics();
			}
			if (d2_CurrentElementId == h2) {
				d2_ShowScriptMemory();
			}
			if (d2_CurrentElementId == h3) {
				d2_ShowMemoryStats();
			}
			if (d2_CurrentElementId == h4) {
				d2_ShowLagerInventoryDebug();
			}
			if (d2_CurrentElementId == h5) {
				d2_SetFormVisibility(d, 0);
				d2_RunTheatreCutscenePicker();
				d2_SetFormVisibility(d, 1);
			}
			else if (d2_CurrentElementId == h6) {
				d2_SetFormVisibility(d, 0);
				d2_ShowPlayerObjektCounts();
				d2_SetFormVisibility(d, 1);
			}
			else if (d2_CurrentElementId == h7) {
				d2_SetFormVisibility(d, 0);
				d2_ShowCharacterActionDebug();
				d2_SetFormVisibility(d, 1);
			}
		}
		d2_SetForm(d, 1);
		m = *(Map5b4f**) (((char*)d3_ActiveScene) + 0xb0);
		if (m != 0 && frame % 128 == 0) {
			for (i = 0; i < 256; i++) {
				pal[i].r = (unsigned char) i;
				pal[i].g = (unsigned char) i;
				pal[i].b = (unsigned char) i;
			}
			for (y = 0; y < m->n; y++) {
				for (x = 0; x < m->n; x++) {
					c = m->data[m->n * y + x];
					type = m->cells[m->n * y + x].type;
					if (type == 0 || type == 10 || type == 13) {
						v = pal[c].r + 0x20;
						if (v > 0xff) {
							k = 0xff;
						}
						else {
							k = v;
						}
						if (type != 13) {
							d2_Plot(x, y, k, 0, 0);
						}
						else {
							d2_Plot(x, y, k, 0, 0xff);
						}
					}
					else if (type == 11 || type == 12) {
						v = pal[c].r + 0x20;
						if (v > 0xff) {
							k = 0xff;
						}
						else {
							k = v;
						}
						if (type == 12) {
							d2_Plot(x, y, 0, k, 0);
						}
						else {
							d2_Plot(x, y, 0x60, k, 0);
						}
					}
					else {
						d2_Plot(x, y, pal[c].r, pal[c].g, pal[c].b);
					}
				}
			}
		}
		frame++;
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(d);
}
