#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>

// SIZE 0x44
#include "Develop/DieGildeAddOn/game/head_set.h"
extern char str_s_HEAD_i_ICON_bmp[19];
extern char str_s_HEAD_i_s_ICON_bmp[22];


/* ADDRESS: GOLDTL 0x004fdd70 */
/* ADDRESS: GOLDDE 0x004e97f0 */
void __cdecl gm_ResolveHeadSetIcons(HEAD_SET* hs)
{
	char base[0x80];
	char kind[0x80];
	char icon[0x80];
	char* p;
	int j;
	int off;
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
	for (i = 0, slot = hs->head; i < 4; slot++, i++) {
		sprintf(icon, str_s_HEAD_i_s_ICON_bmp, base, i, kind);
		*slot = 0xff;
		for (j = 0, off = 0; j < gm_HeadIconCount; j++, off += 0x30) {
			p = gm_HeadIconEntries + off;
			if (*p == 0) {
				break;
			}
			if (strcmpi(icon, p) == 0) {
				goto found;
			}
		}
		sprintf(icon, str_s_HEAD_i_ICON_bmp, base, i);
		*slot = 0xff;
		for (j = 0, off = 0; j < gm_HeadIconCount; j++, off += 0x30) {
			p = gm_HeadIconEntries + off;
			if (*p == 0) {
				break;
			}
			if (strcmpi(icon, p) == 0) {
				goto found;
			}
		}
		continue;
	found:
		*slot = j;
	}
}
