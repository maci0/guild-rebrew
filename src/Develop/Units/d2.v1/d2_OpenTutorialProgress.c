#include "Develop/DieGildeAddOn/game/game_data.h"
extern int* d2_TutorialState;
extern char str_tutorial_progress[];
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
extern s_1015f4c d2_WindowMetricsView[];

int d2_LoadForm(int, int, char*);
void d2_CenterForm(int, int);
void d2_SetForm(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);

/* ADDRESS: GOLDDETL 0x00566300 */
/* ADDRESS: GOLDDE 0x00577cd0 */
void d2_OpenTutorialProgress(void)
{
	d2_TutorialState[26] = d2_LoadForm(0, 0, str_tutorial_progress);
	d2_CenterForm(d2_TutorialState[26], 3);
	d2_SetForm(d2_TutorialState[26], 0);
#if defined(REBREW_GOLD)
#define TUTORIAL_WIDTH() (*(short*) (((int) d2_Windows + 0x8) + d2_CurrentWindowId * 964))
#else
#define TUTORIAL_WIDTH() (((int*) d2_WindowMetricsView)[d2_CurrentWindowId * 243])
#endif
	d2_TutorialState[27] =
		d2_AddWindowValueGauge(TUTORIAL_WIDTH() / 2 - 200, 5, 0x190, 0, 0x190, 0x75, 0x42, d2_CurrentWindowId);
}
