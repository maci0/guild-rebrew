/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* SIZE 0xc8 */

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern s_7e46c0 d2_StatusTextObjectCache[32];

void d2_SelectFont(int);
char d3_GetObjectScreenRect(char*, int*);
void d2_DrawWordWrappedText(int, int, int, int, int, char*, int);
void d3_TraverseSceneObjects(int, int, int, void*);
void d3_DrawBuildingUpgradeLabel(void);
#if defined(REBREW_GOLD)
extern int d2_LastTextWidth;
extern int d2_LastTextHeight;
void d2_AddSlotDirtyRect(int x, int y, int w, int h);
#endif

/* ADDRESS: GOLDDETL 0x0051b280 */
/* ADDRESS: GOLD 0x0052d210 */
/* ADDRESS: GOLDDE 0x0052d1e0 */
void d2_DrawBuildingUpgradeLabels(void)
{
	int r[4];
	s_7e46c0* p;
	char* e;
#if defined(REBREW_GOLD)
	int x;
	int y;
#endif

	d2_SelectFont(0x54);
	for (p = d2_StatusTextObjectCache; (int) p < (int) &d2_StatusTextObjectCache[32]; p++) {
		e = p->e;
#if defined(REBREW_GOLD)
		/* Gold also marks the label's rectangle dirty */
		if (e != 0 && (*(int*) (e + 0x1cc) != 0 || *(int*) (e + 0x218) == 0)) {
			if (d3_GetObjectScreenRect(e, r) != 0) {
				y = r[1];
				x = r[0] + (r[2] - r[0]) / 2 - 0x50;
				d2_DrawWordWrappedText(x, y, 0xa0, 0x60, d2_ScreenSurface, p->name, 0x28);
				d2_AddSlotDirtyRect(x, y, d2_LastTextWidth, d2_LastTextHeight);
			}
		}
#else
		if (e != 0 && (*(int*) (e + 0x1cc) != 0 || *(int*) (e + 0x218) == 0) && d3_GetObjectScreenRect(e, r) != 0) {
			d2_DrawWordWrappedText(r[0] + (r[2] - r[0]) / 2 - 0x50, r[1], 0xa0, 0x60, d2_ScreenSurface, p->name, 0x28);
		}
#endif
	}
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x20, (void*) d3_DrawBuildingUpgradeLabel);
}
