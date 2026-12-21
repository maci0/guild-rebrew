#include "Develop/Units/d2.v1/gold_window.h"

#include <stdio.h>
#if !defined(REBREW_GOLD)
extern char d2_Windows[];
#endif

void d3_ReleaseSceneResource(void* resource);
void* d3_CreateSceneResource(const char* name, int flag);
void ReportClientMessage(char* text);

/* ADDRESS: GOLD 0x004721d0 */
/* ADDRESS: GOLDDE 0x004721e0 */
void d2_LoadBackgroundTexture(char* name, int index)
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
			ReportClientMessage(text);
		}
		*(int*) (win + 0x394) = 0x3f000000;
	}
}
