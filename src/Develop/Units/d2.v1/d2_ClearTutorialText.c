/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

extern int* const d2_TutorialState;

void d2_SetForm(int, int);
int io_AppendText(char*, ...);

/* ADDRESS: GOLDDETL 0x00565e80 */
/* ADDRESS: GOLDDE 0x00577850 */
int d2_ClearTutorialText(void)
{
	char* p;

	p = *(char**) ((int) d2_TutorialState + 0x1c);
	if (p == 0) {
		return -4;
	}
	p = *(char**) (p + 0x74);
	if (p == 0) {
		return -4;
	}
	d2_SetForm(*(int*) (p + 8), 1);
	io_AppendText((void*) str_dollar_C);
	d2_SetForm(*(int*) (*(int*) (*(int*) ((int) d2_TutorialState + 0x1c) + 0x74) + 8), 2);
	io_AppendText((void*) str_dollar_C);
	return 0;
}
