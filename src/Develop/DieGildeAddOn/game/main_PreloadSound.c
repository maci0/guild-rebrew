/* clang-format off */
#include "Develop/Units/Msx/msx.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
/* clang-format on */

extern int main_PreloadedSampleBanks[0x80];

int sb_LoadSampleBank(char*, int);

/* ADDRESS: GOLDDETL 0x005262c0 */
/* ADDRESS: GOLDDE 0x00537c70 */
int main_PreloadSound(char* path)
{
	char line[0x100];
	FILE* f;
	int* slot;
	char* s;
	char* e;

	memset(main_PreloadedSampleBanks, 0, sizeof(main_PreloadedSampleBanks));
	f = fopen(path, "rt");
	if (f == 0) {
		MessageBoxA(0, "main_PreloadSound(): Could not open sound-definition!", "Error", 0x30);
		return 0;
	}
	slot = main_PreloadedSampleBanks;
	do {
		memset(line, 0, sizeof(line));
		fgets(line, 0x100, f);
		if (strstr(line, "//") == 0) {
			s = strstr(line, "#include");
			if (s != 0) {
				s = strchr(s, '"');
				if (s == 0) {
					return 0;
				}
				s++;
				e = strchr(s, '"');
				if (e == 0) {
					return 0;
				}
				*e = 0;
				if (_strnicmp(s, "sprache\\", 8) == 0) {
					e = strchr(s, '\\');
					*slot = sb_LoadLocalizedSampleBank(e + 1, 0);
				}
				else {
					*slot = sb_LoadSampleBank(s, 0);
				}
				slot++;
				if ((int) slot > (int) &main_PreloadedSampleBanks[0x80]) {
					return 0;
				}
			}
		}
	} while (!feof(f));
	fclose(f);
	return 1;
}
