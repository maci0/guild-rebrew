/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* Offsets of the size and of the background resource of a window. */
#ifdef REBREW_GOLD
#define WINDOW_WIDTH 0x8
#define WINDOW_RESOURCE 0x388
#else
#define WINDOW_WIDTH 0xc
#define WINDOW_RESOURCE 0x398
#endif

typedef struct WINDOW_BOUNDS {
	char pad0[WINDOW_WIDTH];
	D2_COORD width;
	D2_COORD height;
	char pad1[WINDOW_RESOURCE - WINDOW_WIDTH - 2 * sizeof(D2_COORD)];
	int resource;
	char pad2[D2_WINDOW_MARGINS - WINDOW_RESOURCE - 4];
	int margins[4];
	char pad3[D2_WINDOW_SIZE - D2_WINDOW_MARGINS - 0x10];
} WINDOW_BOUNDS;

typedef struct RESOURCE_SIZE {
	char pad0[0x50];
	short width;
	short height;
} RESOURCE_SIZE;
/* SIZE 0x54 */

/* ADDRESS: GOLD 0x0052ea60 */
/* ADDRESS: GOLDTL 0x005340f0 */
/* ADDRESS: GOLDDETL 0x0051c9e0 */
/* ADDRESS: GOLDDE 0x0052ea30 */
void d2_InitWindowBounds(int index)
{
	RESOURCE_SIZE* size;

	if (((WINDOW_BOUNDS*) d2_Windows)[index].resource != -1) {
		size = &((RESOURCE_SIZE*) d2_FileObjTable)[((WINDOW_BOUNDS*) d2_Windows)[index].resource];
		((WINDOW_BOUNDS*) d2_Windows)[index].width = size->width;
		((WINDOW_BOUNDS*) d2_Windows)[index].height = size->height;
		((WINDOW_BOUNDS*) d2_Windows)[index].margins[0] = 0x18;
		((WINDOW_BOUNDS*) d2_Windows)[index].margins[1] = 0x18;
		((WINDOW_BOUNDS*) d2_Windows)[index].margins[2] = 0x1b;
		((WINDOW_BOUNDS*) d2_Windows)[index].margins[3] = 0xb;
	}
}
