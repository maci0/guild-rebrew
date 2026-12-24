#include "Develop/Units/d2.v1/d2_win.h"
extern char d2_UiCenterScale[];
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
extern GuiObj d2_Forms[];

typedef GOLD_GUI_WINDOW CenterWindow;
extern char d2_ScreenHalfWidth[];
extern char d2_UiCenterScale[];
void d2_PositionControl(short x, short y, int slot);

#define CENTER_WINDOW(idx) (&((CenterWindow*) d2_Windows)[idx])
#define CENTER_X(w) ((w)->x)
#define CENTER_Y(w) ((w)->y)
#define CENTER_W(w) ((w)->width)
#define CENTER_H(w) ((w)->height)
#define CENTER_ID(w) ((w)->id)
#define CENTER_ORIGIN (*(int*) &d2_ScreenHalfWidth)
#define CENTER_SCALE (*(float*) d2_UiCenterScale)
#define CENTER_SCREEN_WIDTH (*(short*) &d2_ViewportWidth)
#define CENTER_SCREEN_HEIGHT (*(short*) &d2_ScreenHeight)
#define CENTER_MOVE d2_PositionControl
#else
extern char d2_ScreenHalfWidth[];
extern char d2_UiCenterScale[];
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
void d2_PositionControl(int, int, int);
#include "Develop/client_types.h"
typedef D2_FORM_RECORD Obj;

extern D2_FORM_RECORD d2_Forms[];

void d2_CenterWindow(int win, int flags);
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
extern int d2_CurrentFormIndex;
extern Win_1015f40 d2_Windows[0x60];
typedef struct Slot {
	int id;
	int used;
	int value;
	char* data;
	int x;
	int y;
	int w;
	int h;
	int type;
	char pad24[0x38 - 0x24];
	int text;
	char pad3c[0x48 - 0x3c];
	int hidden;
	char pad4c[0x58 - 0x4c];
	int dirty;
	char pad5c[0x88 - 0x5c];
	int result;
	char* buf;
	char pad90[0x2f4 - 0x90];
} Slot;

int d2_GetControlValue(int id);

typedef int CenterWindow;
#define CENTER_WINDOW(idx) ((CenterWindow*) ((int) &d2_Windows + (idx) * D2_WINDOW_SIZE))
#define CENTER_X(w) ((w)[1])
#define CENTER_Y(w) ((w)[2])
#define CENTER_W(w) ((w)[3])
#define CENTER_H(w) ((w)[4])
#define CENTER_ID(w) (*(int*) ((char*) (w) + 0x27c))
#define CENTER_ORIGIN (*(int*) &d2_ScreenHalfWidth)
#define CENTER_SCALE (*(float*) &d2_UiCenterScale)
#define CENTER_SCREEN_WIDTH (*(int*) &d2_ViewportWidth)
#define CENTER_SCREEN_HEIGHT (*(int*) &d2_ScreenHeight)
#define CENTER_MOVE d2_PositionControl
#endif

/* ADDRESS: GOLDTL 0x00471c80 */
/* ADDRESS: GOLDDETL 0x00465180 */
/* ADDRESS: GOLD 0x00475720 */
/* ADDRESS: GOLDDE 0x00475730 */
void d2_CenterWindow(int idx, int flags)
{
	CenterWindow* p;
	float value;
	float bound;
	int t;

	p = CENTER_WINDOW(idx);
	if (flags & 1) {
		t = CENTER_W(p) / 2;
		value = (float) (CENTER_X(p) + t) - (float) CENTER_ORIGIN / CENTER_SCALE + (float) CENTER_ORIGIN - (float) t;
	}
	else {
		value = (float) CENTER_X(p);
	}
	if (flags & 2) {
		bound = (float) (CENTER_Y(p) + CENTER_H(p) / 2) * CENTER_SCALE - (float) (CENTER_H(p) / 2);
	}
	else {
		bound = (float) CENTER_Y(p);
	}
	if ((float) (CENTER_SCREEN_WIDTH - CENTER_W(p)) < value) {
		value = (float) (CENTER_SCREEN_WIDTH - CENTER_W(p));
	}
	if ((float) (CENTER_SCREEN_HEIGHT - CENTER_H(p)) < bound) {
		bound = (float) (CENTER_SCREEN_HEIGHT - CENTER_H(p));
	}
	CENTER_MOVE((int) value, (int) bound, CENTER_ID(p));
}

/* ADDRESS: GOLDTL 0x00471d80 */
/* ADDRESS: GOLD 0x00475840 */
/* ADDRESS: GOLDDE 0x00475850 */
/* ADDRESS: GOLDDETL 0x00465280 */
void d2_CenterForm(int k, int flags)
{
	d2_CenterWindow(d2_Forms[k].wins[0], flags);
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00471ee0 */
void d2_SetControlValue(int i, int v)
{
	*(&((D2_GUI_CONTROL*) d2_Controls)[(*(int*) (((char*) d2_Forms) + d2_CurrentFormIndex * D2_FORM_SIZE + 0x194) + i)]
		   .value_038) = v;
}

/* ADDRESS: GOLDTL 0x00471f20 */
char* d2_GetFormControl(int j, int k)
{
	D2_WIN* m;

	m = (D2_WIN*) (((char*) d2_Windows) +
				   ((int*) (((char*) d2_Forms) + d2_CurrentFormIndex * D2_FORM_SIZE + 4))[k] * D2_WINDOW_SIZE);
	if (j > m->count) {
		return 0;
	}
	return (char*) &((D2_GUI_CONTROL*) d2_Controls)[(m->children)[j]];
}

/* ADDRESS: GOLDTL 0x00471ff0 */
int d2_GetFormControlValue(int j, int k)
{
	D2_WIN* m;

	m = (D2_WIN*) (((char*) d2_Windows) +
				   ((int*) (((char*) d2_Forms) + d2_CurrentFormIndex * D2_FORM_SIZE + 4))[k] * D2_WINDOW_SIZE);
	if (j > m->count) {
		return 0;
	}
	return d2_GetControlValue((m->children)[j]);
}
#endif
