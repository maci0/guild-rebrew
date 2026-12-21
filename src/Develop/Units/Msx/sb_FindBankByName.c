#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_sample_bank.h"

#include <string.h>

/* ADDRESS: GOLDDETL 0x0041f580 */
/* ADDRESS: GOLD 0x00426290 */
/* ADDRESS: GOLDTL 0x00422700 */
/* ADDRESS: GOLDDE 0x00426290 */
int* sb_FindBankByName(int bank_name)
{
	SB_SAMPLE_BANK* bank;

	bank = (SB_SAMPLE_BANK*) sb_BankListHead;
	while (bank != 0) {
		if (_strnicmp(bank->bank_name, (const char*) bank_name, sizeof(bank->bank_name)) == 0) {
			break;
		}
		bank = bank->next_bank;
	}
	return (int*) bank;
}
