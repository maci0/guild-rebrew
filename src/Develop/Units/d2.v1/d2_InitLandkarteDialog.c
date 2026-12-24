#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_surface.h"
typedef struct {
	int dlg;
	int flags;
	int win;
	char pad0c[0x4c];
	int msg;
	char text[4];
#if defined(REBREW_GOLD)
	char map_state[0x2748];
	int saved_context;
#endif
} MsgBox;
/* SIZE 0x60 */

extern char* d2_CurrentWindow;
extern int d2_CityMapPreviewSurface;

int d2_LoadForm(int, int, char*);
void d2_CenterForm(int, int);
void d2_SetForm(int, int);
int d2_CreateChildWindow(int, int, int, int, int, int);
int io_AppendText(char*, ...);

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#define LANDKARTE_FORM "Misc\\Landkarte2"
#define LANDKARTE_WINDOW d2_CurrentWindowId
#define LANDKARTE_CONTEXT (*(int*) &d2_WhiteSurface)
#define LANDKARTE_MAP_CONTEXT (d2_CityMapPreviewSurface)
#define LANDKARTE_WINDOW_MODE (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->map_preview_enabled)
#else
#define LANDKARTE_FORM "Misc\\Landkarte2"
#define LANDKARTE_WINDOW d2_CurrentWindowId
#define LANDKARTE_WINDOW_MODE (*(int*) (d2_CurrentWindow + 0x3c8))
#endif

/* ADDRESS: GOLDDETL 0x005957d0 */
/* ADDRESS: GOLD 0x005a79f0 */
/* ADDRESS: GOLDDE 0x005a78a0 */
int d2_InitLandkarteDialog(MsgBox* m)
{
#if defined(REBREW_GOLD)
	m->saved_context = LANDKARTE_CONTEXT;
	LANDKARTE_CONTEXT = LANDKARTE_MAP_CONTEXT;
#endif
	m->dlg = d2_LoadForm(0, 0, LANDKARTE_FORM);
	d2_CenterForm(m->dlg, 3);
	d2_SetForm(m->dlg, 0);
	m->win = d2_CreateChildWindow(0x4a, 0x4c, 0x206, 0x164, 0, LANDKARTE_WINDOW);
	LANDKARTE_WINDOW = m->win;
#if defined(REBREW_GOLD)
	LANDKARTE_WINDOW_MODE = 1;
#else
	LANDKARTE_WINDOW_MODE = d2_CityMapPreviewSurface;
#endif
	d2_SetForm(m->dlg, 0);
	if (m->msg == 0) {
		if (m->flags & 4) {
			d2_AddWindowFrame(LANDKARTE_WINDOW, 0x727);
		}
		else if (m->flags & 2) {
			d2_AddWindowFrame(LANDKARTE_WINDOW, 0x72b);
		}
		else if ((m->flags & 1) && m->text != 0) {
			d2_AddWindowFrame(LANDKARTE_WINDOW, 0x723);
		}
		else if ((m->flags & 8) && m->text != 0) {
			d2_AddWindowFrame(LANDKARTE_WINDOW, 0x723);
		}
		else {
			d2_AddWindowFrame(LANDKARTE_WINDOW, 0x71f);
		}
	}
	else {
		d2_AddWindowFrame(LANDKARTE_WINDOW, m->msg);
	}
	if (m->text != 0) {
		d2_SetForm(m->dlg, 1);
		d2_BringWindowToFront(LANDKARTE_WINDOW);
		io_AppendText(m->text);
	}
	if (m->flags & 0x10) {
		d2_SetForm(m->dlg, 2);
		d2_BringWindowToFront(LANDKARTE_WINDOW);
	}
	return m->dlg;
}
