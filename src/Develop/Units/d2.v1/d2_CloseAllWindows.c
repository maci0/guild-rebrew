#include "Develop/DieGildeAddOn/game/game_data.h"


void __cdecl d2_CloseWindow(int);

void __cdecl d2_CloseAllWindows(void)
{
	int i;
	int a;

	i = 0;
	for (a = (int) d2_WindowActiveView; a < ((int) d2_WindowActiveView + 0x16c80); a += 0x3cc, i++) {
		if (*(int*) a != 0) {
			d2_CloseWindow(i);
		}
	}
}
