#include "Develop/Units/Msx/msx.h"

int _strnicmp(int, int, int);

/* ADDRESS: GOLDDE 0x0041f580 */
int* sb_FindBankByName(int key)
{
	int* node;

	node = sb_BankListHead;
	while (node != 0) {
		if (_strnicmp((int) node, key, 0x32) == 0) {
			break;
		}
		node = (int*) node[0x13c / 4];
	}
	return node;
}
