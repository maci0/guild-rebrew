#include <stdio.h>
#include <string.h>

extern char str_s_HEAD_i_s_ICON_bmp[];
extern char str_zigeunermeister[];
extern char str_s_HEAD_i_ICON_bmp[];
#include "Develop/DieGildeAddOn/game/game_data.h"

int _strcmpi(const char* a, const char* b);

/* ADDRESS: GOLDDETL 0x004e9940 */
/* ADDRESS: GOLDDE 0x004fb770 */
int gm_FindHeadIconIndex(char* name)
{
	char base[128];
	char full[128];
	char suffix[128];
	char* p;
	int result;
	int i;
	int j;

	result = 0xff;
	strcpy(base, name);
	p = strrchr(base, '_');
	if (p != 0) {
		strcpy(suffix, p + 1);
		*p = 0;
	}
	for (i = 0; i < 4 && result == 0xff; i++) {
		sprintf(full, str_s_HEAD_i_s_ICON_bmp, base, i, suffix);
		if (strstr(base, str_zigeunermeister) != 0) {
			sprintf(full, str_s_HEAD_i_ICON_bmp, base, i);
		}
		for (j = 0; j < gm_HeadIconCount; j++) {
			if (gm_HeadIconEntries[j * 0x30] == 0) {
				break;
			}
			if (_strcmpi(full, gm_HeadIconEntries + j * 0x30) == 0) {
				result = j;
				break;
			}
		}
	}
	if (result == 0xff) {
		return 0;
	}
	return result;
}
