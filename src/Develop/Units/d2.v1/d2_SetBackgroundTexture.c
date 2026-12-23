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
