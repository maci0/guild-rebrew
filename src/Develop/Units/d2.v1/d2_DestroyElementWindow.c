#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"

#include <string.h>

extern char* d2_GoldUiDrawingSurface;
extern int d2_OpenWindowCount;

void m_FreeTracked(void* p);
void d2_DestroySurface(int surf);
void d3_ReleaseSceneResource(int res);
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);

/* ADDRESS: GOLD 0x00472df0 */
/* ADDRESS: GOLDDE 0x00472e00 */
int d2_DestroyElementWindow(int win)
{
	GOLD_GUI_WINDOW* w;

	if (win > 0x60) {
		return 0;
	}
	w = &d2_Windows[win];
	if (w->active == 0) {
		return 0;
	}
	while (w->count != 0) {
		d2_DestroyGuiElement(w->list[0]);
	}
	if (w->list != 0) {
		m_FreeTracked(w->list);
		w->list = 0;
	}
	if (w->window_flags & 0x1000) {
		d2_BlitSurfaceToSurface(0, 0, w->width, w->height, *(int*) &w->unk_01e[2], 0, 0, (int) d2_GoldUiDrawingSurface);
	}
	if (*(int*) &w->unk_01e[2] != 0) {
		d2_DestroySurface(*(int*) &w->unk_01e[2]);
	}
	if (*(int*) &w->unk_01e[6] != 0) {
		d2_DestroySurface(*(int*) &w->unk_01e[6]);
	}
	if (w->surface != 0) {
		d2_DestroySurface(w->surface);
	}
	if ((int) w->background_texture != 0) {
		d3_ReleaseSceneResource((int) w->background_texture);
	}
	if (w->text_buffer != 0) {
		m_FreeTracked(w->text_buffer);
		w->text_buffer = 0;
	}
	if (w->control[0] != -1) {
		d2_DestroyGuiElement(w->control[0]);
	}
	if (w->control[1] != -1) {
		d2_DestroyGuiElement(w->control[1]);
	}
	if (w->control[2] != -1) {
		d2_DestroyGuiElement(w->control[2]);
	}
	memset(w, 0, sizeof(GOLD_GUI_WINDOW));
	*(int*) w = win;
	w->child[2] = -1;
	d2_OpenWindowCount--;
	return 1;
}
