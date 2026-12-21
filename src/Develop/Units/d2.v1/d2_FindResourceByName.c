/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include <string.h>
/* clang-format on */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00468880 */
/* ADDRESS: GOLDDE 0x00468890 */
int d2_FindResourceByName(const char* name)
{
	char* row;
	int i;

	row = d2_FileObjTable;
	i = 0;
	while (i < 0x800) {
		if (row[0] != 0 && strcmp(name, row) == 0) {
			return i;
		}
		i++;
		row += 0x54;
	}
	return -1;
}
#else

/* ADDRESS: GOLDTL 0x00465950 */
/* ADDRESS: GOLDDETL 0x00459580 */
int d2_FindResourceByName(const char* name)
{
	int i;

	for (i = 0; i < 0x800; i++) {
		if (d2_FileObjTable[i * 0x54] != 0 && strcmp(name, d2_FileObjTable + i * 0x54) == 0) {
			return i;
		}
	}
	return -1;
}
#endif
