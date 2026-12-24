extern char* txt_TextEntries[];

/* clang-format off */
#include <string.h>
/* clang-format on */

int sprintf(char*, const char*, ...);
int txt_FindEntryIndex(char*);

/* ADDRESS: GOLDDETL 0x00502580 */
/* ADDRESS: GOLDDE 0x005142e0 */
int txt_GetCitySelectInfo(char* key, char* out)
{
	char buf[256];
	int r;

	sprintf(buf, "_STADTAUSWAHL_%s_INFO+0", key);
	_strupr(buf);
	r = txt_FindEntryIndex(buf);
	if (r != -1) {
		strcpy(out, txt_TextEntries[r]);
		return 1;
	}
	strcpy(out, key);
	return 1;
}
