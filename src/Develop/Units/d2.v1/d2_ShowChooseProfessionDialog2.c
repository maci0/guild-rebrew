#if defined(REBREW_GOLD)
#include "Develop/client_types.h"

/* SIZE 0xf8 */
struct msg {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x26];
	char b36;
	char pad37[0x21];
	int f58;
	char b5c;
	char pad5d[3];
	int f60;
	char pad64[0x94];
};

typedef struct Ent {
	unsigned short id;
	short pad2;
	int handle;
} Ent;

typedef struct Req {
	unsigned short id;
	short pad2;
	int handle;
	char pad8;
	unsigned char female;
} Req;

#include "Develop/Units/d2.v1/d2_window_view.h"

/* SIZE 0x3cc */

typedef struct Slot {
	char pad0[0x5c];
	int shown;
	char pad60[0xcc - 0x60];
	char text[0x100];
	int color;
	int style;
	char pad1d4[0x2f4 - 0x1d4];
} Slot;
/* SIZE 0x2f4 */

typedef struct Font {
	char pad0[0x1d978];
	short w;
} Font;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* g_14a5adc[15];
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_AddElementToWindow(int x, int y, int id, int win);
int main_RunFrameLoop(void*, int);
char gm_GetRangeStatId(int, int);
void cm_SendCopyEntityData(struct msg*);
void d2_DestroyForm(int);

#if defined(REBREW_GOLD)
extern char str_privillegien_CHOOSEPROFESSION2[];
#define PROFESSION_FORM str_privillegien_CHOOSEPROFESSION2
#define PROFESSION_WIDTH (*(short*) (0xf8f128 + d2_CurrentWindowId * 0x3c4))
#define PROFESSION_HEIGHT (*(short*) (0xf8f12a + d2_CurrentWindowId * 0x3c4))
#define PROFESSION_CONTROL ((char*) d2_Controls + id * 0x2ec)
#define PROFESSION_SHOWN (*(int*) (PROFESSION_CONTROL + 0x4c))
#define PROFESSION_FLAGS (*(int*) (PROFESSION_CONTROL + 0x1c0))
#define PROFESSION_TEXT (PROFESSION_CONTROL + 0xbc)
#define PROFESSION_COLOR (*(int*) (PROFESSION_CONTROL + 0x1bc))
#define g_14a5adc ((char**) 0x143a97c)
#else
#define PROFESSION_FORM "privillegien\\CHOOSEPROFESSION2"
#define PROFESSION_WIDTH (((D2_WIN*) d2_Windows)[d2_CurrentWindowId].width)
#define PROFESSION_HEIGHT (((D2_WIN*) d2_Windows)[d2_CurrentWindowId].height)
#define PROFESSION_SHOWN (((D2_CONTROL_TL*) d2_Controls)[id].value_05c)
#define PROFESSION_FLAGS (((D2_CONTROL_TL*) d2_Controls)[id].flags_1d0)
#define PROFESSION_TEXT (((char*) &((D2_CONTROL_TL*) d2_Controls)[id] + 0xcc))
#define PROFESSION_COLOR (((D2_CONTROL_TL*) d2_Controls)[id].value_1cc)
#endif

int d2_ShowChooseProfessionDialog2(void* actor, void* request)
{
	Ent* e = actor;
	Req* p = request;
	int colw;
	int n;
	int dlg;
	int rowh;
	struct msg m;
	int x0;
	int id;
	char* d;
	char* s;
	int result;
	char c;
	int i;

	n = (gm_CalcPersonWealth(e->id) * 0.015f);
	dlg = d2_LoadForm(0, 0, PROFESSION_FORM);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	colw = (PROFESSION_WIDTH - 0x40) / 5;
	rowh = (PROFESSION_HEIGHT - 0x84) / 3;
	x0 = (colw - ((Font*) d2_FileObjTable)->w) / 2;
	io_AppendText((char*) (0x1a9a), (p->female != 0) + 0x1aa0, p->id, n);
	for (i = 1; i <= 15; i++) {
		id = d2_AddElementToWindow(
			(i - 1) % 5 * colw + x0 + 0x20,
			(i - 1) / 5 * rowh + x0 + 0x64,
			i - 1 + 0x5a2,
			d2_CurrentWindowId
		);
		PROFESSION_SHOWN = 1;
		PROFESSION_FLAGS = 3;
		s = g_14a5adc[i - 1];
		d = PROFESSION_TEXT;
		do {
			c = *s++;
			*d++ = c;
		} while (c != 0);
		PROFESSION_COLOR = 0x56;
	}
	result = 0;
	while (main_RunFrameLoop(d2_ShowChooseProfessionDialog2, main_LoopFlags) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (io_LeftButtonPressed != 0) {
			result = 1;
			for (i = 0; i <= 15; i++) {
				if (d2_DialogButtonAction == i + 0x5a2) {
					result = 1;
					m.b36 = 0x12;
					m.f8 = p->handle;
					m.b4 = 0x5e;
					m.fc = -1;
					m.f58 = e->handle;
					m.b5c = gm_GetRangeStatId(i + 1, result);
					m.f60 = n;
					cm_SendCopyEntityData(&m);
					d2_DialogCloseRequested = result;
					break;
				}
			}
		}
	}
	d2_DestroyForm(dlg);
	return result;
}
#else
#include "Develop/client_types.h"

/* SIZE 0xf8 */
struct msg {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x26];
	char b36;
	char pad37[0x21];
	int f58;
	char b5c;
	char pad5d[3];
	int f60;
	char pad64[0x94];
};

typedef struct Ent {
	unsigned short id;
	short pad2;
	int handle;
} Ent;

typedef struct Req {
	unsigned short id;
	short pad2;
	int handle;
	char pad8;
	unsigned char female;
} Req;

#include "Develop/Units/d2.v1/d2_window_view.h"

/* SIZE 0x3cc */

typedef struct Slot {
	char pad0[0x5c];
	int shown;
	char pad60[0xcc - 0x60];
	char text[0x100];
	int color;
	int style;
	char pad1d4[0x2f4 - 0x1d4];
} Slot;
/* SIZE 0x2f4 */

typedef struct Font {
	char pad0[0x1d978];
	short w;
} Font;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* g_14a5adc[15];
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_AddElementToWindow(int x, int y, int id, int win);
int main_RunFrameLoop(void*, int);
int gm_GetRangeStatId(int, int);
void cm_SendCopyEntityData(struct msg*);
void d2_DestroyForm(int);

#define PROFESSION_FORM "privillegien\\CHOOSEPROFESSION2"
#define PROFESSION_WIDTH (((D2_WIN*) d2_Windows)[d2_CurrentWindowId].width)
#define PROFESSION_HEIGHT (((D2_WIN*) d2_Windows)[d2_CurrentWindowId].height)
#define PROFESSION_SHOWN (((D2_CONTROL_TL*) d2_Controls)[id].value_05c)
#define PROFESSION_FLAGS (((D2_CONTROL_TL*) d2_Controls)[id].flags_1d0)
#define PROFESSION_TEXT (((char*) &((D2_CONTROL_TL*) d2_Controls)[id] + 0xcc))
#define PROFESSION_COLOR (((D2_CONTROL_TL*) d2_Controls)[id].value_1cc)
/* ADDRESS: GOLDDE 0x005bce80 */
/* ADDRESS: GOLDTL 0x005db8e0 */
int d2_ShowChooseProfessionDialog2(void* actor, void* request)
{
	Ent* e = actor;
	Req* p = request;
	int colw;
	int n;
	int dlg;
	int rowh;
	struct msg m;
	int x0;
	int id;
	char* d;
	char* s;
	int result;
	char c;
	int i;

	n = (gm_CalcPersonWealth(e->id) * 0.015f);
	dlg = d2_LoadForm(0, 0, PROFESSION_FORM);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	colw = (PROFESSION_WIDTH - 0x40) / 5;
	rowh = (PROFESSION_HEIGHT - 0x84) / 3;
	x0 = (colw - ((Font*) d2_FileObjTable)->w) / 2;
	io_AppendText((char*) (0x1a9a), (p->female != 0) + 0x1aa0, p->id, n);
	for (i = 1; i <= 15; i++) {
		id = d2_AddElementToWindow(
			(i - 1) % 5 * colw + x0 + 0x20,
			(i - 1) / 5 * rowh + x0 + 0x64,
			i - 1 + 0x5a2,
			d2_CurrentWindowId
		);
		PROFESSION_SHOWN = 1;
		PROFESSION_FLAGS = 3;
		s = g_14a5adc[i - 1];
		d = PROFESSION_TEXT;
		do {
			c = *s++;
			*d++ = c;
		} while (c != 0);
		PROFESSION_COLOR = 0x56;
	}
	i = 0;
	while (main_RunFrameLoop(d2_ShowChooseProfessionDialog2, main_LoopFlags) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (io_LeftButtonPressed != 0) {
			i = 1;
			for (result = 0; result <= 15; result++) {
				if (d2_DialogButtonAction == result + 0x5a2) {
					m.b36 = 0x12;
					m.f8 = p->handle;
					m.b4 = 0x5e;
					m.fc = -1;
					m.f58 = e->handle;
					m.b5c = gm_GetRangeStatId(result + 1, i);
					m.f60 = n;
					cm_SendCopyEntityData(&m);
					d2_DialogCloseRequested = i;
					break;
				}
			}
		}
	}
	d2_DestroyForm(dlg);
	return i;
}
#endif
