#include "Develop/DieGildeAddOn/game/game_data.h"
__declspec(noreturn) void exit(int);

int main_VerifyMath64Protection(void)
{
	if (main_RunRainierProtectionCheck() != 0) {
		exit(-1);
	}
	return 0;
}
