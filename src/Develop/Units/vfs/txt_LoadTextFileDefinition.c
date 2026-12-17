/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
#include <string.h>
/* clang-format on */

extern char str_empty[];
extern char txt_TextSourceDir[];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */
extern char* txt_TextBuffer;

/* clang-format off */
#include <stdio.h>
/* clang-format on */
char* fgets(char*, int, char*);
__declspec(dllimport) int __stdcall MessageBoxA(void*, char*, char*, int);

/* ADDRESS: GOLDTL 0x0042bd20 */
/* ADDRESS: GOLDDETL 0x00425cb0 */
int txt_LoadTextFileDefinition(char* path)
{
	char* p;
	char* inc;
	char line[0xc8];
	char names[0x80][0x200];
	char* f;
	char* q;
	char* r;
	int n;
	int i;
	int len;

	txt_EntryCount = 0;
	p = strrchr(path, '\\');
	if (p) {
		len = (p - path);
		memcpy(txt_TextSourceDir, path, len + 1);
		txt_TextSourceDir[len + 1] = 0;
	}
	else {
		txt_TextSourceDir[0] = str_empty[0];
	}
	f = _wfopen(path, "rt");
	n = 0;
	if (!f) {
		MessageBoxA(0, "Could not open Textfiledefinition!", "Error", 0x30);
		m_FreeTracked(txt_TextBuffer);
		txt_TextBuffer = 0;
		return 0;
	}
	do {
		memset(line, 0, 0xc8);
		fgets(line, 0xc8, f);
		if (!strstr(line, "//")) {
			inc = strstr(line, "#include");
			if (inc) {
				p = strchr(inc, '"');
				if (!p) {
					m_FreeTracked(txt_TextBuffer);
					txt_TextBuffer = 0;
					return 0;
				}
				p++;
				q = strchr(p, '"');
				if (!q) {
					m_FreeTracked(txt_TextBuffer);
					txt_TextBuffer = 0;
					return 0;
				}
				*q = 0;
				r = strrchr(p, '.');
				*r = 0;
				strcpy(names[n++], p);
				if (n > 0x80) {
					m_FreeTracked(txt_TextBuffer);
					txt_TextBuffer = 0;
					return 0;
				}
			}
		}
	} while (!(f[0xc] & 0x10));
	fclose(f);
	for (i = 0; i < n; i++) {
		if (!txt_loadTextFile(names[i])) {
			return 0;
		}
	}
	hst_CommandlineErrorFlag = 1;
	return 1;
}
