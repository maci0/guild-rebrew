#include <string.h>
extern int g_773d40;
extern char* g_773d44;

// SIZE 0x44
#include "Develop/DieGildeAddOn/game/head_set.h"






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
		sprintf(icon, (char*) 0x69649c, base, i, kind);
		*slot = 0xff;
		for (j = 0, off = 0; j < g_773d40; j++, off += 0x30) {
			p = g_773d44 + off;
			if (*p == 0) {
				break;
			}
			if (strcmpi(icon, p) == 0) {
				goto found;
			}
		}
		sprintf(icon, (char*) 0x696488, base, i);
		*slot = 0xff;
		for (j = 0, off = 0; j < g_773d40; j++, off += 0x30) {
			p = g_773d44 + off;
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
