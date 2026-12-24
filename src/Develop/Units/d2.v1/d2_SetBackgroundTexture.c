#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_window.h"

#include <stdio.h>
#if !defined(REBREW_GOLD)
extern char d2_Windows[];
#endif

void d3_ReleaseSceneResource(void* resource);
void* d3_CreateSceneResource(const char* name, int flag);
void ReportMessage(char* text);

/* ADDRESS: GOLD 0x004721d0 */
/* ADDRESS: GOLDDE 0x004721e0 */
void d2_SetBackgroundTexture(char* name, int index)
{
	char text[0x400];
	char* win;
	void* old;
	void* loaded;
	int scaled;

	scaled = index * 0x3c4;
	win = (char*) d2_Windows + scaled;
	old = ((GOLD_GUI_WINDOW*) win)->background_texture;
	if (old != 0) {
		d3_ReleaseSceneResource(old);
		((GOLD_GUI_WINDOW*) win)->background_texture = 0;
	}
	if (name != 0 && *name != 0) {
		loaded = d3_CreateSceneResource(name, 1);
		((GOLD_GUI_WINDOW*) win)->background_texture = loaded;
		if (loaded == 0) {
			sprintf(text, "d2_SetBackgroundTexture(): Could not open %s.BMP name");
			ReportMessage(text);
		}
		*(int*) (win + 0x394) = 0x3f000000;
	}
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/client_types.h"

#include <stdio.h>
extern Win_1015f40 d2_Windows[0x60];

void d3_SafeReleaseSceneResource(void* tex);
void* d3_LoadTextureWithDefaultTint(const char* name, int force_full_resolution);
#include "Develop/Units/Error/error_message.h"
typedef D2_FORM_RECORD Obj;

#include "d2_plot_radius.h"

void d2_LockSurface(void*);
int d2_WriteSurfacePixel(int x, int y, unsigned char r, unsigned char g, unsigned char b, void* s);
void d2_UnlockSurface(void*);

/* ADDRESS: GOLDTL 0x0046e7a0 */
/* ADDRESS: GOLDDETL 0x00461dd0 */
void d2_SetBackgroundTexture(const char* name, int win)
{
	char msg[0x400];
	D2_WIN* w;

	w = &((D2_WIN*) d2_Windows)[win];
	if (w->tex) {
		d3_SafeReleaseSceneResource(w->tex);
		w->tex = 0;
	}
	if (name && *name) {
		w->tex = d3_LoadTextureWithDefaultTint(name, 1);
		if (!w->tex) {
			sprintf(msg, "d2_SetBackgroundTexture(): Could not open %s.BMP name");
			ReportMessage(msg);
		}
		w->alpha = 0.5f;
	}
}
#endif
