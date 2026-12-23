#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_ResourceOffset;
typedef struct {
	char pad00[0x38];
	int f38;
	char pad3c[0x3cc - 0x3c];
} D2_WINDOW_SURFACE_SLOT;

int d2_GetResourceData(int a);
void d2_DrawSpriteFromSet(int x, int y, int unused, int set, int idx);

extern int d2_Windows[96];
/* ADDRESS: GOLDTL 0x00472fa0 */
void d2_DrawResourceOnWindow(int x, int y, int resourceId)
{
	D2_WINDOW_SURFACE_SLOT* t;
	int resource;

	t = (D2_WINDOW_SURFACE_SLOT*) ((char*) d2_Windows + 0x3cc * d2_CurrentWindowId);
	resource = d2_GetResourceData(resourceId);
	d2_DrawSpriteFromSet(x, y, t->f38, resource, d2_ResourceOffset);
}
