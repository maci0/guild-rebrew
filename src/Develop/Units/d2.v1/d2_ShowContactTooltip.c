#include <string.h>
extern char g_6a9ae8[];
extern char g_6a9ad0[];
extern char g_6a9ac4[];

char* strcpy(char*, const char*);
#pragma intrinsic(strcpy)
int txt_FindEntryIndex(char*);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);

/* ADDRESS: GOLDDE 0x00577090 */
int d2_ShowContactTooltip(char* name)
{
	char base[0x80];
	char path[0x100];
	int idx;
	int h;

	strcpy(base, name);
	_strupr(base);
	sprintf(path, g_6a9ae8, base);
	idx = txt_FindEntryIndex(path);
	if (idx == -1) {
		return -1;
	}
	h = d2_LoadForm(0, 0, g_6a9ad0);
	d2_CenterDialogWindows(h);
	d2_SetForm(0, 1);
	io_AppendText(g_6a9ac4, idx);
	d2_SetForm(0, 2);
	io_AppendText((char*) (idx + 1));
	return h;
}
