/* clang-format off */
#include <windows.h>
#include <stdio.h>
#include <string.h>
/* clang-format on */

/* SIZE 0x10 */
struct helpev {
	int a;
	int b;
	int c;
	int label;
};

extern char he_HelpEvents[];
extern char str_project_game[];

int txt_FindEntryIndex(char*);
int atoi(const char*);

/* ADDRESS: GOLDDETL 0x00555e20 */
/* ADDRESS: GOLDDE 0x00567810 */
void he_OpenHelpEvents(char* name)
{
	char delim[2] = ":";
	char line[0x100];
	char label[0x100];
	char path[0x104];
	char msg[0x400];
	FILE* f;
	int n;
	char* tok;
	int i;

	sprintf(path, "%s\\tutorial\\%s.ini", str_project_game, name);
	memset(((struct helpev*) he_HelpEvents), 0, sizeof(struct helpev[0x80]));
	f = fopen(path, "rt");
	if (f == 0) {
		MessageBoxA(0, "he_OpenHelpEvents(): Could not open help-definition!", "Error", 0x30);
		return;
	}
	n = 0;
	do {
		memset(line, 0, sizeof(line));
		fgets(line, 0x100, f);
		if (strstr(line, "//") == 0) {
			i = 0;
			for (tok = strtok(line, delim); tok != 0; tok = strtok(0, delim)) {
				if (i == 0) {
					strcpy(label, tok);
					((struct helpev*) he_HelpEvents)[n].label = txt_FindEntryIndex(label);
					if (((struct helpev*) he_HelpEvents)[n].label == -1) {
						sprintf(msg, "he_OpenHelpEvents(): invalid textlabel:%s", label);
					}
				}
				else if (i == 1) {
					((struct helpev*) he_HelpEvents)[n].a = atoi(tok);
				}
				else if (i == 2) {
					((struct helpev*) he_HelpEvents)[n].b = atoi(tok);
				}
				else if (i == 3) {
					((struct helpev*) he_HelpEvents)[n].c = atoi(tok);
				}
				i++;
			}
			n++;
			if (n > 0x80) {
				return;
			}
		}
	} while (!feof(f));
	fclose(f);
}
