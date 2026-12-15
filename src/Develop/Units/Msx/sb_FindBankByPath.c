#include <string.h>
#include "Develop/Units/Msx/msx.h"

/* ADDRESS: GOLDDE 0x0041f5b0 */
/* ADDRESS: GOLD 0x004262c0 */
/* ADDRESS: GOLDTL 0x00422730 */
int* sb_FindBankByPath(int needle)
{
	int* node;

	node = sb_BankListHead;
	while (node != 0) {
		if (strstr((char*) node + 0x32, (char*) needle) != 0) {
			break;
		}
		node = (int*) node[0x13c / 4];
	}
	return node;
}
