#if defined(REBREW_GOLD)
#define D2_POPUP_WINDOW_VALUE_ADDRESS ((int) d2_Windows + 0x27c)
#define D2_POPUP_WINDOW_STRIDE 0x3c4
#define D2_POPUP_WINDOW_VALUE_TYPE short
#elif defined(REBREW_GOLDDETL)
#define D2_POPUP_WINDOW_VALUE_ADDRESS ((int) d2_Windows + 0x28c)
#define D2_POPUP_WINDOW_STRIDE 0x3cc
#define D2_POPUP_WINDOW_VALUE_TYPE int
#else
#define D2_POPUP_WINDOW_VALUE_ADDRESS ((int) d2_Windows + 0x28c)
#define D2_POPUP_WINDOW_STRIDE 0x3cc
#define D2_POPUP_WINDOW_VALUE_TYPE int
#endif

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
extern int d2_EntityStatusPopupWinIds[0x20];

char d3_GetObjectScreenRect(int, int*);
void gm_FindOrCreateEntitySlot(int, int);
int d2_CreateWindow(int, int, int, int, int);
void d2_AddElementToWindow(int, int, int, int);
int gm_GetScaledEntitySkill(char*, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);

typedef struct {
	char pad[0x188];
	char active;
	char tail[0x93];
} Ent21c;

/* ADDRESS: GOLDTL 0x004cfab0 */
/* ADDRESS: GOLDDETL 0x004bcf90 */
/* ADDRESS: GOLDDE 0x004cec30 */
void d2_OpenEntityStatusPopup(int owner, Ent21c* targetEntity)
{
	int rect[4];
	int w;
	int h;
	int x0;
	int y0;
	int slot;

	if (!d3_GetObjectScreenRect(*(int*) (*(int*) ((int) targetEntity + 0x184) + 0x34), rect)) {
		return;
	}
	x0 = rect[0] - 0x10;
	y0 = rect[1] - 0x10;
	w = rect[2] - rect[0] + 0x20;
	if (w <= 0x6e) {
		w = 0x6e;
	}
	h = rect[3] - rect[1] + 0x20;
	for (slot = 0; slot < 0x20; slot++) {
		if (d2_EntityStatusPopupWinIds[slot] == -1) {
			int scaledValue;
			int rectValue;

			gm_FindOrCreateEntitySlot(owner, (int) targetEntity);
			d2_EntityStatusPopupWinIds[slot] = d2_CreateWindow(x0, y0, w, h, 0x10);
			d2_AddElementToWindow(0, 0, 0x7b0, d2_CurrentWindowId);
			d2_AddElementToWindow(w - 0x18, 0, 0x7b1, d2_CurrentWindowId);
			*(D2_POPUP_WINDOW_VALUE_TYPE*) (D2_POPUP_WINDOW_VALUE_ADDRESS +
											d2_CurrentWindowId * D2_POPUP_WINDOW_STRIDE) = 0x54;
			d2_DrawSegmentedBar(4, 4, gm_GetScaledEntitySkill((char*) targetEntity, 3), 0x4df);
			scaledValue = (gm_GetEntityHealthRatio((char*) targetEntity) * 100.0);
			rectValue = d2_AddWindowValueGauge(0, 0xe, 0x40, 0, 0x64, 0x75, 0x442, d2_CurrentWindowId);
			d2_SetElementValue(rectValue, 0, 0x64, scaledValue);
			return;
		}
	}
}
