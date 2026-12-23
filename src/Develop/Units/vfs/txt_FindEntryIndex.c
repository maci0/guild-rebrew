extern char txt_TextRecords[][0x50];
#if defined(REBREW_GOLD)
/* clang-format off */
#include <string.h>
/* clang-format on */

/* ADDRESS: GOLD 0x0042e770 */
/* ADDRESS: GOLDDE 0x0042e770 */
int txt_FindEntryIndex(char* name)
{
	char* e;
	int i;

	i = 0;
	e = (char*) txt_TextRecords;
	do {
		if (_strcmpi(name, e) == 0) {
			return i;
		}
		e += 0x50;
		i++;
	} while ((int) e < ((int) txt_TextRecords + 0x168000));
	return -1;
}
#else

/* ADDRESS: GOLDTL 0x0042dc90 */
/* ADDRESS: GOLDDETL 0x00427a60 */
int txt_FindEntryIndex(const char* name)
{
	int i;

	for (i = 0; i < 0x4800; i++) {
		if (strcmpi(name, txt_TextRecords[i]) == 0) {
			return i;
		}
	}
	return -1;
}
#endif
