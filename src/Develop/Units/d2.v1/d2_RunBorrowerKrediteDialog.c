#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "d2_gui.h"
typedef unsigned short u16;
typedef unsigned int u32;
void* d2_LoadForm(int a, int b, char* c);
void d2_CenterDialogWindows(int a);
void d2_SetForm(int a, int b);
int io_AppendText(char*, ...);
void d2_SetOverlayAnimation(int a, int b);
int main_RunFrameLoop(void* handler_fn, int flags);
void d2_CloseWindow(int w);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short x, short y, int image, int window);
int d2_CreateChildWindow(short x, short y, short width, short height, int flags, int parent);
#else
int d2_AddElementToWindow(int a, int b, int c, int d);
int d2_CreateChildWindow(int a, int b, int c, int d, int e, int f);
#endif
void d2_DestroyForm(int a);
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#else
/* SIZE 0x3cc */
typedef struct {
	char unk_000[0x18];
	int style;
	char unk_01c[0x270];
	int font;
	char unk_290[0x118];
	int margin[4];
	char unk_3b8[0x14];
} BORROWER_WINDOW;
extern BORROWER_WINDOW d2_Windows[];
#endif

typedef struct {
	int window;
	int element;
	char* kredit;
} BORROWER_ROW;

#if defined(REBREW_GOLD)
#define WINDOW_STYLE(w) (*(short*) d2_Windows[w].unk_010)
#else
#define WINDOW_STYLE(w) (d2_Windows[w].style)
#endif

/* ADDRESS: GOLDTL 0x005a4960 */
/* ADDRESS: GOLD 0x0059b780 */
/* ADDRESS: GOLDDE 0x0059b630 */
/* ADDRESS: GOLDDETL 0x00589670 */
void d2_RunBorrowerKrediteDialog(char* owner, int id)
{
	BORROWER_ROW rows[9];
	char* entries[9];
	int count;
	int width;
	int height;
	int form;
	int refresh;
	int i;

	refresh = 1;
	for (i = 0; i < 9; i++) {
		rows[i].window = -1;
		rows[i].element = -1;
		rows[i].kredit = 0;
	}
	form = (int) d2_LoadForm(0, 0, "locations\\geldleihe\\geldleihe_kreditaufnehmen");
	d2_CenterDialogWindows(form);
	d2_SetForm(form, 0);
	d2_Windows[d2_CurrentWindowId].margin[0] = 0xe;
	d2_Windows[d2_CurrentWindowId].margin[1] = 0x18;
	d2_Windows[d2_CurrentWindowId].margin[2] = 0x18;
	d2_Windows[d2_CurrentWindowId].margin[3] = 0xe;
	d2_SetForm(form, 1);
	io_AppendText((char*) 0x18d9);
	d2_SetOverlayAnimation(0, 0);
	while (main_RunFrameLoop((void*) d2_RunBorrowerKrediteDialog, 0x677c7)) {
		if (refresh) {
			for (i = 0; i < 9; i++) {
				if (rows[i].window != -1) {
					d2_CloseWindow(rows[i].window);
					d2_DestroyElement(rows[i].element);
					rows[i].window = -1;
					rows[i].element = -1;
					rows[i].kredit = 0;
				}
			}
			count = he_GetActiveKrediteByBorrower(id, owner, entries);
			width = *(short*) (d2_FileObjTable + 0x269d8);
			height = *(short*) (d2_FileObjTable + 0x269da);
			for (i = 0; i < count; i++) {
				d2_SetForm(form, 2);
				rows[i].element = d2_AddElementToWindow(0, i * (height + 4), 0x75a, d2_CurrentWindowId);
				rows[i].window = d2_CreateChildWindow(0, i * (height + 4), width, height, 0x110, d2_CurrentWindowId);
				rows[i].kredit = entries[i];
				d2_Windows[rows[i].window].font = 0x56;
				WINDOW_STYLE(rows[i].window) = 0x10;
				io_AppendText((char*) 0x18e0, *(int*) (rows[i].kredit + 0xb4));
				io_AppendText((char*) 0x18e1, rows[i].kredit + 0xc4);
				io_AppendText((char*) 0x18e2, *(int*) (rows[i].kredit + 0xc0));
			}
			refresh = 0;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(form);
	d3_EndCameraAndUiMode();
}
