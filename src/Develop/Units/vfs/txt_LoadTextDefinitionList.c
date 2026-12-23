/* clang-format off */
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern char str_empty[];
extern char* txt_TextBuffer;
extern int txt_EntryCount;
extern char txt_TextSourceDir[];
extern int hst_CommandlineErrorFlag;

int txt_LoadTextPointerTable(const char*);

/* ADDRESS: GOLD 0x0042c9c0 */
/* ADDRESS: GOLDDE 0x0042c9c0 */
int txt_LoadTextDefinitionList(const char* path)
{
	FILE* stream;
	char line[200];
	char files[128][512];
	char* slash;
	char* start;
	char* finish;
	int count;
	int i;

	count = 0;
	txt_EntryCount = 0;
	slash = strrchr(path, '\\');
	if (slash != 0) {
		memcpy((void*) txt_TextSourceDir, path, slash - path + 1);
		txt_TextSourceDir[slash - path + 1] = 0;
	}
	else {
		txt_TextSourceDir[0] = str_empty[0];
	}
	stream = fopen(path, "rt");
	if (stream == 0) {
		MessageBoxA(0, "Could not open Textfiledefinition!", "Error", 0x30);
		m_FreeTracked(*(void**) &txt_TextBuffer);
		*(void**) &txt_TextBuffer = 0;
		return 0;
	}
	do {
		memset(line, 0, sizeof(line));
		fgets(line, 200, stream);
		if (strstr(line, "//") == 0) {
			start = strstr(line, "#include");
			if (start != 0) {
				start = strchr(start, '"');
				if (start == 0) {
					m_FreeTracked(*(void**) &txt_TextBuffer);
					*(void**) &txt_TextBuffer = 0;
					return 0;
				}
				start++;
				finish = strchr(start, '"');
				if (finish == 0) {
					m_FreeTracked(*(void**) &txt_TextBuffer);
					*(void**) &txt_TextBuffer = 0;
					return 0;
				}
				*finish = 0;
				*strrchr(start, '.') = 0;
				strcpy(files[count++], start);
				if (count > 128) {
					m_FreeTracked(*(void**) &txt_TextBuffer);
					*(void**) &txt_TextBuffer = 0;
					return 0;
				}
			}
		}
	} while (!feof(stream));
	fclose(stream);
	for (i = 0; i < count; i++) {
		if (!txt_LoadTextPointerTable(files[i])) {
			return 0;
		}
	}
	hst_CommandlineErrorFlag = 1;
	return 1;
}
