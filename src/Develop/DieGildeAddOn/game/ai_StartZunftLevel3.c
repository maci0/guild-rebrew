/* clang-format off */
#include "Develop/DieGildeAddOn/game/aemter.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
int amt_CheckHighOfficeEligibility(char* e);

/* ADDRESS: GOLD 0x004a0890 */
/* ADDRESS: GOLDTL 0x004a02d0 */
/* ADDRESS: GOLDDETL 0x0048ed00 */
/* ADDRESS: GOLDDE 0x004a0890 */
int ai_StartZunftLevel3(int a1, char* e, int a3, char* out)
{
	char c;
	char* p;
	int r;

	if (a3) {
		return 0;
	}
	if (a1) {
		return 0;
	}
	if (amt_CheckHighOfficeEligibility(e) != 1) {
		return 0;
	}
	c = e[0x169];
	if (c == 0x1e) {
		p = ai_PickOfficeRival(e);
		if (!p) {
			return 0;
		}
		out[0] = 7;
		*(int*) (out + 4) = *(int*) (p + 4);
		*(int*) (out + 0x10) = 1;
		return 0x38;
	}
	if (c == 0x20) {
		r = ai_SelectZunftPrivilege0x20Target(e);
	}
	else if (c == 0x1f || c == 0x21) {
		r = ai_SelectZunftPrivilegeGroup(e);
	}
	else {
		return 0;
	}
	if (!r) {
		return 0;
	}
	*(int*) (out + 4) = r;
	out[0] = 0x16;
	*(int*) (out + 0x10) = 4;
	return 0x38;
}
