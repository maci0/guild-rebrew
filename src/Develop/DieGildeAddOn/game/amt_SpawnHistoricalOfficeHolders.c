/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int amt_FindOfficeSlotByType(int, int*);
char* gm_LookupHistoricalEntry(int, int*);
char* gm_RandomMod(int);
void cm_RequestAllocSpieler(int, int, int, char*, int, int, int, int);

/* ADDRESS: GOLDDETL 0x0049b500 */
/* ADDRESS: GOLDDE 0x004ad0a0 */
void amt_SpawnHistoricalOfficeHolders(void)
{
	int kind;
	int a[6];
	int b[6];
	int limit;
	char* p;

	limit = (*(int*) &gm_GameTime) + 0x578;
	if (amt_FindOfficeSlotByType(0x26, a) == 0) {
		return;
	}
	if (amt_FindOfficeSlotByType(0x27, b) == 0) {
		return;
	}
	if (a[1] == -1 && gm_NextHistoricalRulerId != -1) {
		p = gm_LookupHistoricalEntry(gm_NextHistoricalRulerId, &kind);
		if (p != 0 && *(int*) (p + 4) <= limit) {
			cm_RequestAllocSpieler(0x15, gm_NextHistoricalRulerId, -1, gm_RandomMod(8) + 0x19, -1, 0, 0, 0);
		}
	}
	if (b[1] == -1 && gm_NextHistoricalOfficeId != -1) {
		p = gm_LookupHistoricalEntry(gm_NextHistoricalOfficeId, &kind);
		if (p != 0 && *(int*) (p + 4) <= limit) {
			cm_RequestAllocSpieler(0x16, gm_NextHistoricalOfficeId, -1, gm_RandomMod(8) + 0x19, -1, 0, 0, 0);
		}
	}
}
