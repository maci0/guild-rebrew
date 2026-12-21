#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_sample_bank.h"

#include <string.h>

/* ADDRESS: GOLDDETL 0x0041f5b0 */
/* ADDRESS: GOLD 0x004262c0 */
/* ADDRESS: GOLDTL 0x00422730 */
/* ADDRESS: GOLDDE 0x004262c0 */
int* sb_FindBankByPath(int path_fragment)
{
	SB_SAMPLE_BANK* bank;

	bank = (SB_SAMPLE_BANK*) sb_BankListHead;
	while (bank != 0) {
		if (strstr(bank->file_path, (char*) path_fragment) != 0) {
			break;
		}
		bank = bank->next_bank;
	}
	return (int*) bank;
}
