#include "Develop/Units/Msx/msx.h"
char* sb_FindSampleByName(int, int);

/* ADDRESS: GOLDDE 0x00420250 */
/* ADDRESS: GOLD 0x00426f60 */
/* ADDRESS: GOLDTL 0x004234a0 */
int sb_IsSampleType2(int bank, int name)
{
	char* entry;

	if (sb_WaveDriver == 0) {
		return 1;
	}
	entry = sb_FindSampleByName(bank, name);
	if (entry != 0 && entry[0x36] == 2) {
		return 1;
	}
	return 0;
}
