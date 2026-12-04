#include "Develop/DieGildeAddOn/game/game_data.h"
void __stdcall exit(int);

int main_VerifyMath64Protection(void)
{
	if (main_RunRainierProtectionCheck() != 0) {
		exit(-1);
	}
	return 0;
}
