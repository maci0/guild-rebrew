/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
/* clang-format on */

/* SIZE 0x44 */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/head_set.h"
/* clang-format on */
extern char str_s_HEAD_i_ICON_bmp[19];
extern char str_s_HEAD_i_s_ICON_bmp[22];

/* ADDRESS: GOLDTL 0x004fdd70 */
/* ADDRESS: GOLDDETL 0x004e97f0 */
/* ADDRESS: GOLDDE 0x004fb620 */
void gm_ResolveHeadSetIcons(HEAD_SET* hs)
{
	char base[0x80];
	char kind[0x80];
	char icon[0x80];
	char* p;
	int j;
	int i;
	int* slot;

	if (hs->head[0] != 0xff) {
		return;
	}
	strcpy(base, hs->name);
	p = strrchr(base, '_');
	if (p != 0) {
		strcpy(kind, p + 1);
		*p = 0;
	}
	for (i = 0, slot = hs->head; i < 4; i++, slot++) {
		sprintf(icon, str_s_HEAD_i_s_ICON_bmp, base, i, kind);
		*slot = 0xff;
		for (j = 0; j < gm_HeadIconCount; j++) {
			if (gm_HeadIconEntries[j * 0x30] == 0) {
				break;
			}
			if (strcmpi(icon, &gm_HeadIconEntries[j * 0x30]) == 0) {
				*slot = j;
				goto next;
			}
		}
		sprintf(icon, str_s_HEAD_i_ICON_bmp, base, i);
		*slot = 0xff;
		for (j = 0; j < gm_HeadIconCount; j++) {
			if (gm_HeadIconEntries[j * 0x30] == 0) {
				break;
			}
			if (strcmpi(icon, &gm_HeadIconEntries[j * 0x30]) == 0) {
				*slot = j;
				goto next;
			}
		}
	next:;
	}
}
