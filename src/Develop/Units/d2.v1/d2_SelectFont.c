#ifdef REBREW_GOLD
int d2_GetResourceData(int index);

extern char* d2_FileObjTable;
extern char* d2_CurrentFontBank;
extern int d2_CurrentFont;
extern int d2_DefaultFontId;
extern int d2_DefaultFontSpaceWidth;
extern int d2_DefaultFontSpacing;
extern int g_f8f084;
/* ADDRESS: GOLD 0x00476020 */
/* ADDRESS: GOLDDE 0x00476030 */
int d2_SelectFont(int index)
{
	int rec;
	int slot;

	if (*(int*) (d2_FileObjTable + index * 0x54 + 0x3c) != 7) {
		return 0;
	}

	rec = d2_GetResourceData(index);
	slot = d2_DefaultFontId;
	d2_CurrentFontBank = (char*) rec;
	d2_CurrentFont = index;
	g_f8f084 = (unsigned short) *(unsigned short*) ((char*) rec + 0x2e);

	if (index != slot) {
		slot += 2;
		d2_DefaultFontSpaceWidth = 4;
	}
	if (index == slot) {
		d2_DefaultFontSpaceWidth = 8;
	}
	d2_DefaultFontSpacing = 2;

	return rec;
}
#else
typedef struct VfsEntry {
	char name[0x30];
	int offset;
	void* data;
	int size;
	int kind;
	int refs;
	int flags;
	int stamp;
	int link;
	int pad;
} VfsEntry;
/* SIZE 0x54 */

extern char* d2_CurrentFontBank;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d2_DefaultFontSpacing;

char* d2_GetResourceData(int idx);

/* ADDRESS: GOLDTL 0x00472880 */
/* ADDRESS: GOLDDETL 0x00465a40 */
char* d2_SelectFont(int idx)
{
	if (((VfsEntry*) d2_FileObjTable)[idx].kind != 7) {
		return 0;
	}
	d2_CurrentFontBank = d2_GetResourceData(idx);
	d2_CurrentFont = idx;
	d2_FontHeight = *(unsigned short*) (d2_CurrentFontBank + 8);
	if (idx == d2_DefaultFontId) {
		d2_DefaultFontSpaceWidth = 8;
	}
	else {
		d2_DefaultFontSpaceWidth = 4;
		if (idx == d2_DefaultFontId + 2) {
			d2_DefaultFontSpaceWidth = 8;
		}
	}
	d2_DefaultFontSpacing = 2;
	return d2_CurrentFontBank;
}
#endif
