/* clang-format off */
#include <stdio.h>
#include <string.h>
/* clang-format on */

extern int g_6f1b90;
extern char* g_6f1b94;

typedef struct HEAD_SET {
	int field_0;
	char name[0x30];
	int head[4];
} HEAD_SET;

int _strcmpi(const char* a, const char* b);
/* ADDRESS: GOLD 0x004fb620 */
void gm_ResolveHeadIconSlots(HEAD_SET* hs)
{
	char file[0x80];
	char base[0x80];
	char suffix[0x80];
	char* sep;
	int j;
	int i;
	int* slot;

	if (hs->head[0] != 0xff) {
		return;
	}
	strcpy(base, hs->name);
	sep = strrchr(base, '_');
	if (sep != 0) {
		strcpy(suffix, sep + 1);
		*sep = 0;
	}
	for (i = 0, slot = hs->head; i < 4; i++, slot++) {
		sprintf(file, "%s_HEAD%i_%s_ICON.bmp", base, i, suffix);
		*slot = 0xff;
		for (j = 0; j < g_6f1b90; j++) {
			if (g_6f1b94[j * 0x30] == 0) {
				break;
			}
			if (_strcmpi(file, &g_6f1b94[j * 0x30]) == 0) {
				*slot = j;
				goto next;
			}
		}
		sprintf(file, "%s_HEAD%i_ICON.bmp", base, i);
		*slot = 0xff;
		for (j = 0; j < g_6f1b90; j++) {
			if (g_6f1b94[j * 0x30] == 0) {
				break;
			}
			if (_strcmpi(file, &g_6f1b94[j * 0x30]) == 0) {
				*slot = j;
				goto next;
			}
		}
	next:;
	}
}
