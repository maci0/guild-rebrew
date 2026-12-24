/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
extern const int gm_SpecialOfficeIds[3];

int amt_FindOfficeSlotByType(int id, int* out);
int gm_LookupEntityRecordById(int h);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/aemter.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x0049b970 */
/* ADDRESS: GOLDDE 0x004ad510 */
void amt_VacateSpecialOffice(void)
{
	int info[6];
	int n;

	n = (*(int*) &gm_GameTime);
	if (n >= 4) {
		n = n % 4;
		if (n != 0) {
			n = gm_SpecialOfficeIds[n - 1];
			if (amt_FindOfficeSlotByType(n, info) != 0) {
				if (gm_LookupEntityRecordById(info[1]) != 0) {
					amt_SendOfficeCommand(info[0], 0, 0, 1, 0xff);
				}
			}
		}
	}
}
