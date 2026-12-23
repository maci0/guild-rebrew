/* clang-format off */
#include <string.h>
#include "Develop/Units/d2.v1/gold_gui.h"
extern char d2_ResourceFilePath[];
/* clang-format on */
int d2_MeasureTextWidth(const char*, int);

#if defined(REBREW_GOLD)
extern char* txt_TextEntries[18432];
#endif

/* ADDRESS: GOLD 0x00469fd0 */
/* ADDRESS: GOLDDE 0x00469fe0 */
void d2_SetFieldEntryText(int index, int text_index)
{
	char* record;
	char* window;
	char* cursor;
	int length;

	record = (char*) ((char*) d2_ResourceFilePath + 0x100) + index * 0x160;
	window = (char*) d2_Controls[*(int*) (record + 0x134)].parent;
	if (window == 0) {
		return;
	}
	cursor = *(char**) (record + 0x154);
	if (cursor == 0) {
		return;
	}
	if (*(int*) (record + 0x158) != 0) {
		memmove(
			cursor,
			cursor + *(int*) (record + 0x158),
			strlen(*(char**) (window + 0x2c)) - (cursor - *(char**) (window + 0x2c)) + 1
		);
	}
	length = strlen(txt_TextEntries[text_index]);
	*(int*) (record + 0x158) = length;
	memmove(
		*(char**) (record + 0x154) + length,
		*(char**) (record + 0x154),
		strlen(*(char**) (window + 0x2c)) - (*(char**) (record + 0x154) - *(char**) (window + 0x2c)) + 1
	);
	memcpy(*(char**) (record + 0x154), txt_TextEntries[text_index], *(int*) (record + 0x158));
	*(int*) (record + 0x10) = d2_MeasureTextWidth(txt_TextEntries[text_index], *(int*) (record + 0x138));
	d2_Controls[*(int*) (record + 0x134)].w = *(short*) (record + 0x10);
}
